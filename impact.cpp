//---------------------------------------------------------------------------
//	impact.cpp
//
//	JPM Impact
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "impact.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 000000 - 0fffff program
 400000 - 40ffff RAM
 480000 DUART: datapak, note acceptor, inhibits on its outputs
 480020 DIP switches, keys, inputs
 480040 optos of the reels
 480060 PPI: hoppers, alpha display
 480080 sound: 81 sample, 83 bank and volume, 85 not busy
 4800a0 status, reels, payout and meters or SEC, lamps
 4800ab segments, 4800ad brightness of the next column, 4800af column
 4801c0 coins
 4801e0 second DUART
*/

#define ROM_SIZE			0x100000
#define RAM_START			0x400000
#define RAM_END				0x410000
#define IO_START			0x480000
#define IO_END				0x480200
#define UPDATE_CYCLES		600
#define HOPPER_CYCLES		10000
#define REEL_CYCLES			5000
#define SOUND_CYCLES		2000	// from the command until the sample starts
#define HOPPER1_ABSENT		0x40	// bits of Hoppers
#define HOPPER2_ABSENT		0x10
#define METERS_IDLE			0x10	// DUART input, no meter is on

static const reel_profile impact_profile = {			// a85f54
  { 450000, 450000, 450000 }, 7, 2,
  { { 3, { 0.2f, -0.15f, 0.0f, 0.0f, 0.0f }, { 140, 100, 0, 0, 0 } },
    { 5, { 0.4f, -0.2f, 0.1f, -0.05f, 0.0f }, { 180, 180, 180, 180, 0 } } }
};

static const Byte lamp_levels[16] = {					// a85ff8
  0x5a, 0x65, 0x70, 0x7b, 0x86, 0x91, 0x9c, 0xa7,
  0xb2, 0xbd, 0xc8, 0xd3, 0xde, 0xe9, 0xf4, 0xff
};

static Word swap16(Word value)
{
  return (value << 8) | (value >> 8);
}

static unsigned int swap32(unsigned int value)
{
  return (value << 24) | ((value & 0xff00) << 8) | ((value >> 8) & 0xff00) | (value >> 24);
}

// The last bytes of the RAM can be read or written at an odd address, unk fields
// follow it as in v20.1

#define WORD_AT(ptr)		(*(Word *)(ptr))
#define DWORD_AT(ptr)		(*(unsigned int *)(ptr))
//---------------------------------------------------------------------------

__fastcall TIMPACT::TIMPACT(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                            TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = JPM_IMPACT;
  has_debugger = JPM_IMPACT;
  SetProcess(&board, NULL);
  board.reel.parent = this;
  SetCoinTimes(9, 100, 5, 0);
}
// 4e02f8
//---------------------------------------------------------------------------

IMPACT::IMPACT()
  : hopper1(1, 40, 80), hopper2(2, 25, 80)
{
  debugr::clock = 10000000;
  duart.OnTransmit[0] = duart_transmitA;
  duart.OnTransmit[1] = duart_transmitB;
  duart2.OnTransmit[0] = duart2_transmitA;
  duart2.OnTransmit[1] = duart2_transmitB;
  pak.OnTransmit = pak_transmit;
  notes.OnTransmit = notes_transmit;
  reel.set_profile(&impact_profile);
  pak.set_clock(debugr::clock);
  lamp.level_table = 1;
}
// 4e0528
//---------------------------------------------------------------------------

void __fastcall TIMPACT::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 4e0424
//---------------------------------------------------------------------------

void __fastcall TIMPACT::InitReels(bool state)
{
  SetReels(&board.reel, 10, 7, 0);
  if ( state )
    do_autolamp();
}
// 4e0490
//---------------------------------------------------------------------------

// v20.1 did not limit the number of ROMs, a third one was read behind the memory

int __fastcall TIMPACT::load_roms(void)
{
  board.rom_size = LoadPairs(ROMList, board.rom, ROM_SIZE / 2, false, 0, 0,
                             ROMList->Count > 2 ? 2 : 0);
  if ( board.rom_size < ROM_SIZE )
    memset(board.rom + board.rom_size, 0xff, ROM_SIZE - board.rom_size);
  return board.rom_size;
}
// 4e04bc
//---------------------------------------------------------------------------

void __fastcall TIMPACT::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 4e050c
//---------------------------------------------------------------------------

// Part of 4e0790 and 4e0d14

void IMPACT::reset_duarts(void)
{
  duart.reset(1);
  duart.set_clock(debugr::clock);
  duart.set_ip(METERS_IDLE);
  duart2.reset(2);
  duart2.set_clock(debugr::clock);
}
//---------------------------------------------------------------------------

void IMPACT::hard_reset(Byte)
{
  refresh = 0;
  meter_count = 0;
  hopper_timer = 0;
  reset(M68K_CPU_MODE_68000);
  meter.reset();
  reset_duarts();
  sec.reset(0);
  notes.reset();
  display.reset(100000);
  ppi.reset();
  ppi.portc_in = 0xf0;
  hopper1.reset();
  hopper2.reset();
  busy = false;
  unk952014 = 0;
  volume = 0;
  sound_latch = 0;
  sound_wait = 0;
  payslide = 0;
  payen = 0;
  pay_latch = 0;
  volume_steps = 0;
  volume_known = false;
  volume_dir = 0;
  inhibits = 0;
  lamp_data = 0;
  system->do_display();
  memset(levels, 0, sizeof(levels));
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
}
// 4e0790
//---------------------------------------------------------------------------

void __fastcall TIMPACT::hard_reset(void)
{
  board.hard_reset(1);
}
// 4e0914
//---------------------------------------------------------------------------

int IMPACT::execute(void)
{
  int time, i;
  int *regs;

  if ( refresh >= UPDATE_CYCLES ) {
    refresh -= UPDATE_CYCLES;
    if ( notes.changed ) {
      notes.changed = false;
      lamp.write_lines((notes.display_on ? 0x80 : 0) | notes.inhibits, 0x108, 8);
      system->do_lamp();
    }
    meter_count++;
    if ( meter_count >= 20 ) {
      meter_count = 0;
      if ( meter.update() )
        system->do_meter();
    }
  }
  trace_ptr->pc = m68k_cpu.pc;
  time = mc68000::execute();
  refresh += time;
  hopper_timer += time;
  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }
  if ( hopper_timer >= HOPPER_CYCLES ) {
    hopper_timer -= HOPPER_CYCLES;
    hopper1.update();
    hopper2.update();
  }
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    for ( i = 0; i < 8; i++ ) {
      regs[2 + i] = m68k_cpu.dr[i];
      regs[10 + i] = m68k_cpu.ar[i];
    }
    regs[18] = getccr();
  }
  if ( pak.timer )
    pak.tick(time);
  if ( duart.active )
    duart.tick(time);
  if ( duart2.active )
    duart2.tick(time);
  if ( sound_wait > 0 ) {
    sound_wait -= time;
    if ( sound_wait <= 0 ) {
      sound_wait = 0;
      Effects->PlaySample(tune, 0, false, 0, 0);
    }
  }
  reel_timer -= time;
  if ( reel_timer <= 0 ) {
    reel_timer += REEL_CYCLES;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( (duart.isr & duart.imr) || (duart2.isr & duart2.imr) )
    signal_interrupt(5, 0x1d);
  if ( execute_list.count )
    check_execute(m68k_cpu.pc, 0);
  return time;
}
// 4e0930
//---------------------------------------------------------------------------

void __fastcall IMPACT::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    duart.QueueA(data);
}
// 4e0c04
//---------------------------------------------------------------------------

void __fastcall IMPACT::notes_transmit(const Byte *data, Byte length)
{
  duart.QueueB(data, length, 1);
}
// 4e0c18
//---------------------------------------------------------------------------

void __fastcall IMPACT::duart_transmitA(Byte data)
{
  pak.receive(data, cycles);
  if ( DatapakPort == 2 )
    duart.QueueA(data);
}
// 4e0c28
//---------------------------------------------------------------------------

void __fastcall IMPACT::duart_transmitB(Byte data)
{
  if ( duart.baud[1] == 9600 )
    notes.receive(data, cycles);
  else if ( duart.baud[1] == 1200 )
    DataWindow->AddMessage(0xb0, "Duart RxB %02x %c", data, data);
}
// 4e0c5c
//---------------------------------------------------------------------------

void __fastcall IMPACT::duart2_transmitA(Byte data)
{
  DataWindow->AddMessage(0xb0, "Duart2 RxA %02x %c", data, data);
}
// 4e0cb4
//---------------------------------------------------------------------------

void __fastcall IMPACT::duart2_transmitB(Byte data)
{
  DataWindow->AddMessage(0xb0, "Duart2 RxB %02x %c", data, data);
}
// 4e0ce4
//---------------------------------------------------------------------------

void IMPACT::reset_peripherals(void)
{
  DataWindow->AddMessage(0xb0, "CPU Reset @ %08x", m68k_cpu.pc);
  reset_duarts();
  display.reset(100000);
  system->do_display();
  volume_steps = 0;
  volume_known = false;
  volume_dir = 0;
}
// 4e0d14
//---------------------------------------------------------------------------

void IMPACT::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[300];

  if ( strlen(text) < 66 )
    strncat(text, "                                                       ", 66 - strlen(text));
  sprintf(line, "DO %08x D1 %08x D2 %08x D3 %08x D4 %08x D5 %08x D6 %08x D7 %08x  "
                "A0 %08X A1 %08X A2 %08X A3 %08X A4 %08X A5 %08X A6 %08X A7 %08X CCR %04x",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9], regs[10],
          regs[11], regs[12], regs[13], regs[14], regs[15], regs[16], regs[17], regs[18]);
  strcat(text, line);
}
// 4e0dbc
//---------------------------------------------------------------------------

uint8 IMPACT::m68k_read_immediate_8(uint address)
{
  if ( address >= ROM_SIZE )
    return 0;
  num_clks++;
  return rom[address];
}
// 4e0e50
//---------------------------------------------------------------------------

uint16 IMPACT::m68k_read_immediate_16(uint address)
{
  if ( address >= ROM_SIZE )
    return 0;
  num_clks++;
  return swap16(WORD_AT(rom + address));
}
// 4e0e6c
//---------------------------------------------------------------------------

uint IMPACT::m68k_read_immediate_32(uint address)
{
  if ( address >= ROM_SIZE )
    return 0;
  num_clks += 2;
  return swap32(DWORD_AT(rom + address));
}
// 4e0ea0
//---------------------------------------------------------------------------

/* Read an instruction (16-bit word immeditately after PC) */
uint16 IMPACT::m68k_read_instruction(uint address)
{
  if ( address < ROM_SIZE ) {
    num_clks++;
    return swap16(WORD_AT(rom + address));
  }
  if ( errors )
    state = MS_EXECUTE_BP;
  return 0;
}
// 4e0ed0
//---------------------------------------------------------------------------

bool IMPACT::playing(void)
{
  return Effects->SamplePlaying(0) || sound_wait;
}
//---------------------------------------------------------------------------

void IMPACT::write_sound(Byte value)
{
  if ( !tune )
    busy = false;
  else if ( !playing() ) {
    tune = 0;
    busy = false;
  }
  if ( !busy ) {
    tune = SampleMap[page][value];
    busy = true;
    sound_wait = SOUND_CYCLES;
  }
}
//---------------------------------------------------------------------------

// Bank of the samples, and an electronic volume control that is turned one step
// at a time. The program first turns it down as far as it goes, then up: this
// gives the number of steps.

void IMPACT::write_volume(Byte value)
{
  int dir;

  page = (value >> 1) & 3;
  if ( !(value & 1) && tune ) {
    sound_wait = 0;
    tune = 0;
    Effects->StopSample(0);
  }
  if ( ((sound_latch ^ value) & 0x10) && !(value & 0x50) ) {
    if ( value & 0x20 ) {
      dir = 1;
      if ( volume < 99 )
        volume++;
    } else {
      dir = -1;
      if ( volume > 0 )
        volume--;
    }
    if ( !volume_known ) {
      if ( volume_dir == -dir ) {
        volume_known = true;
        DataWindow->AddMessage(0xb0, "Vol Max Steps %d", volume_steps);
      } else
        volume_steps++;
      volume_dir = dir;
    }
    Effects->SetSampleVolume(volume_steps ? volume * 255 / volume_steps : 0);
  }
  sound_latch = value;
}
//---------------------------------------------------------------------------

void IMPACT::write_lamps(uint address, Byte value)
{
  int next, i;

  switch ( (address & 0x1f) >> 1 ) {
    case 5:
      segments = value;
      break;
    case 6:
      next = (column + 1) & 0x0f;
      levels[next] = value;
      level = lamp_levels[levels[column] & 0x0f];
      break;
    case 7:
      if ( value & 0x10 ) {
        column = value & 0x0f;
        if ( lamp.strobe16[0].write(column, lamp_data, cycles, level) )
          system->do_lamp();
        if ( seg7.write_digit(segments, column) )
          system->do_led_display();
      } else if ( lamp.strobe16[0].stop(column, cycles) ) {
        for ( i = 0; i < 16; i++ )
          seg7.write_digit(0, i);
        system->do_lamp();
        system->do_led_display();
      }
      break;
    default:
      show_byte("Write BYTE %02x to %08x @ %08x", address, value);
      break;
  }
}
//---------------------------------------------------------------------------

void IMPACT::enable_hoppers(Byte mask1, Byte mask2, Byte test)
{
  if ( !(Hoppers & HOPPER1_ABSENT) )
    hopper1.enable(ppi.porta & mask1, ppi.porta & test);
  if ( !(Hoppers & HOPPER2_ABSENT) )
    hopper2.enable(ppi.porta & mask2, ppi.porta & test);
}
//---------------------------------------------------------------------------

void IMPACT::show_byte(const char *text, uint address, uint value)
{
  DataWindow->AddMessage(0xb0, text, value, address, m68k_cpu.pc);
}
//---------------------------------------------------------------------------

/* Write to anywhere */
void IMPACT::m68k_write_memory_8(uint address, uint8 value)
{
  uint offset = (address & 0x1f) >> 1;

  if ( write_list.count )
    check_write(address, value, m68k_cpu.pc);
  if ( address >= RAM_START && address < RAM_END ) {
    ram[address - RAM_START] = value;
    return;
  }
  if ( address < IO_START || address >= IO_END ) {
    show_byte("Write BYTE %02x to %08x @ %08x", address, value);
    return;
  }
  switch ( (address & 0x1e0) >> 5 ) {
    case 0:
      duart.write(offset, value);
      if ( duart.op_changed & 0xfc ) {
        inhibits = duart.op >> 2;
        DataWindow->AddMessage(0xb0, "Inhibits %02x ", inhibits);
        lamp.write_lines(inhibits, 0x100, 8);
        system->do_lamp();
      }
      if ( duart.op_changed & 3 )
        DataWindow->AddMessage(0xb0, "Divert ? %02x ", duart.op & 3);
      break;
    case 3:
      ppi.write(offset, value);
      if ( ppi.portc_changed & 7 )
        if ( display.writejpm(ppi.portc | 4, cycles) )
          system->do_display();
      if ( ppi.portc_changed & 0xf8 )
        DataWindow->AddMessage(0xb0, "ppi portC %02x ", ppi.portc);
      if ( ppi.portb_changed )
        DataWindow->AddMessage(0xb0, "ppi portB %02x ", ppi.portb);
      if ( ppi.porta_changed & 2 )
        DataWindow->AddMessage(0xb0, "Divert %02x ", (ppi.porta & 2) >> 1);
      if ( ppi.porta_changed & 0xc5 )
        enable_hoppers(0x01, 0x44, 0x80);
      break;
    case 4:
      if ( offset == 0 )
        write_sound(value);
      else if ( offset == 1 )
        write_volume(value);
      else
        show_byte("Write BYTE %02x to %08x @ %08x", address, value);
      break;
    case 5:
      write_lamps(address, value);
      break;
    case 15:
      duart2.write(offset, value);
      break;
    default:
      show_byte("Write BYTE %02x to %08x @ %08x", address, value);
      break;
  }
}
// 4e0f18
//---------------------------------------------------------------------------

void IMPACT::write_payout(Word value)
{
  Word changed = pay_latch ^ value;
  Byte lines;

  if ( changed & 0x1f ) {
    if ( changed & 0x10 ) {
      payen = value & 0x10;
      enable_hoppers(payen ? 0x01 : 0, payen ? 0x44 : 0, 0x90);
    }
    payslide = value & 0x0f;
    triac.write(payen ? payslide : 0, true);
  }
  if ( SECFitted ) {
    if ( changed & 0x8c00 ) {
      lines = ~(value >> 10);
      sec.enable(lines & 0x20);
      sec.write(lines & 2, lines & 1, cycles);
      if ( sec.updated )
        system->do_sec();
    }
  } else {
    meter.write(value >> 10);
    if ( meter.meter_on )
      duart.clear_ip((Byte)~METERS_IDLE);
    else
      duart.set_ip(METERS_IDLE);
  }
  pay_latch = value;
}
//---------------------------------------------------------------------------

void IMPACT::m68k_write_memory_16(uint address, uint16 value)
{
  if ( write_list.count )
    check_write16(address, value, m68k_cpu.pc);
  if ( address >= RAM_START && address < RAM_END ) {
    WORD_AT(ram + (address - RAM_START)) = swap16(value);
    return;
  }
  if ( address >= 0x4800a0 && address < 0x4800c0 )
    switch ( (address & 0x1f) >> 1 ) {
      case 0:
        if ( (status ^ value) & 0x200 )
          system->do_status();
        status = value;
        return;
      case 1:
        if ( reel.write_swapped4(value) )
          system->do_reel();
        return;
      case 2:
        if ( reel.write_swapped2((Byte)value, 4) )
          system->do_reel();
        return;
      case 3:
        write_payout(value);
        return;
      case 4:
        lamp_data = value;
        return;
    }
  show_byte("Write WORD %04x to %08x @ %08x", address, value);
}
// 4e1634
//---------------------------------------------------------------------------

void IMPACT::m68k_write_memory_32(uint address, uint value)
{
  if ( write_list.count )
    check_write32(address, value, m68k_cpu.pc);
  if ( address >= RAM_START && address < RAM_END )
    DWORD_AT(ram + (address - RAM_START)) = swap32(value);
  else if ( address == 0x4800a2 ) {
    if ( reel.write_swapped8(value) )
      system->do_reel();
  } else
    show_byte("Write DWORD %08x to %08x @ %08x", address, value);
}
// 4e193c
//---------------------------------------------------------------------------

Byte IMPACT::read_inputs(uint offset)
{
  Byte value = offset < 10 ? matrix[offset] : 0;

  switch ( offset ) {
    case 0:
      value |= DIP1;
      break;
    case 1:
      value |= PCkey;
      break;
    case 2:
      value |= (STkey << 4) | JPkey;
      break;
    case 9:
      value |= MechType << 5;
      break;
  }
  return ~value;
}
//---------------------------------------------------------------------------

uint8 IMPACT::m68k_read_memory_8(uint address)
{
  static const Byte coin_inputs[4] = { 13, 14, 11, 12 };
  uint offset = (address >> 1) & 0x0f;
  Byte value = 0;
  bool known = true;

  if ( address < ROM_SIZE ) {
    value = rom[address];
    num_clks++;
  } else if ( address >= RAM_START && address < RAM_END )
    value = ram[address - RAM_START];
  else if ( address < IO_START || address >= IO_END )
    known = false;
  else
    switch ( (address >> 5) & 0x0f ) {
      case 0:
        value = duart.read(offset);
        break;
      case 1:
        value = read_inputs(offset);
        break;
      case 2:
        if ( offset == 0 )
          value = reel.optos;
        else
          known = false;
        break;
      case 3:
        ppi.portb_in = hopper1.opto(0, false) | 0xe0 |
                       hopper2.opto(3, Hoppers == HOPPER1_ABSENT);
        if ( SECFitted )
          ppi.portb_in |= sec.readdata(2);
        else
          ppi.portb_in |= 4;
        ppi.portc_in = (~matrix[10] & 0x20) | Hoppers;
        value = ppi.read(offset);
        break;
      case 4:
        if ( offset != 2 )
          known = false;
        else if ( !tune ) {
          busy = false;
          value = 1;
        } else if ( !playing() ) {
          tune = 0;
          busy = false;
          value = 1;
        }
        break;
      case 14:
        if ( offset >= 12 )
          value = ~matrix[coin_inputs[offset - 12]];
        else {
          known = false;
          value = 0xff;
        }
        break;
      case 15:
        value = duart2.read(offset);
        break;
      default:
        known = false;
        break;
    }
  if ( !known )
    DataWindow->AddMessage(0xb0, "Read BYTE from %08x @ %08x", address, m68k_cpu.pc);
  if ( read_list.count )
    check_read(address, value, m68k_cpu.pc);
  return value;
}
// 4e19ec
//---------------------------------------------------------------------------

uint16 IMPACT::m68k_read_memory_16(uint address)
{
  Word value = 0;

  if ( address < ROM_SIZE ) {
    value = swap16(WORD_AT(rom + address));
    num_clks++;
  } else if ( address >= RAM_START && address < RAM_END )
    value = swap16(WORD_AT(ram + (address - RAM_START)));
  else
    DataWindow->AddMessage(0xb0, "Read WORD from %08x @ %08x", address, m68k_cpu.ppc);
  if ( read_list.count )
    check_read16(address, value, m68k_cpu.pc);
  return value;
}
// 4e1da8
//---------------------------------------------------------------------------

uint IMPACT::m68k_read_memory_32(uint address)
{
  uint value = 0;

  if ( address < ROM_SIZE ) {
    value = swap32(DWORD_AT(rom + address));
    num_clks += 2;
  } else if ( address >= RAM_START && address < RAM_END )
    value = swap32(DWORD_AT(ram + (address - RAM_START)));
  else
    DataWindow->AddMessage(0xb0, "Read DWORD from %08x @ %08x", address, m68k_cpu.pc);
  if ( read_list.count )
    check_read32(address, value, m68k_cpu.pc);
  return value;
}
// 4e1e50
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateStatus(void)
{
  TSystem::UpdateStatus((Byte)(board.status >> 5));
}
// 4e1ef0
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 4e1f00
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 4e1f18
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 4e1f24
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 4e1f30
//---------------------------------------------------------------------------

// Lamps of the reels: three for each one, in columns 0 to 5 of three groups

bool __fastcall TIMPACT::AutoLamp(int nbr, int &reel, int &symbol)
{
  int group = nbr >> 4;
  int pos = nbr & 0x0f;

  if ( nbr < 0 || group > 2 || pos > 5 )
    return false;
  reel = pos / 3 + group * 2;
  symbol = 2 - pos % 3;
  return true;
}
// 4e1f3c
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 4e1fa4
//---------------------------------------------------------------------------

void __fastcall TIMPACT::UpdateSEC(void)
{
  TSystem::UpdateSEC(&board.sec);
}
// 4e1fb0
//---------------------------------------------------------------------------

void __fastcall TIMPACT::SetState(char state)
{
  board.state = state;
}
// 4e1fbc
//---------------------------------------------------------------------------

char __fastcall TIMPACT::GetState(void)
{
  return board.state;
}
// 4e1fc4
//---------------------------------------------------------------------------

int IMPACT::getpc(void)
{
  return m68k_cpu.pc;
}
// 4e1fcc
//---------------------------------------------------------------------------

int IMPACT::memory_size(Byte space)
{
  return space == 1 ? 0x100000 : 0x404000;
}
// 4e1fd4
//---------------------------------------------------------------------------

int IMPACT::getmemory(unsigned int address, int, int)
{
  return m68k_read_memory_8(address);
}
// 4e1fe8
//---------------------------------------------------------------------------

void IMPACT::setmemory(int address, Byte value, int)
{
  m68k_write_memory_8(address, value);
}
// 4e2008
//---------------------------------------------------------------------------

int IMPACT::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff);
}
// 4e2018
//---------------------------------------------------------------------------

void IMPACT::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 4e2024
//---------------------------------------------------------------------------

void __fastcall TIMPACT::ClearRAM(void)
{
  board.ClearRAM();
}
// 4e203c
//---------------------------------------------------------------------------

int __fastcall TIMPACT::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 4e2058
//---------------------------------------------------------------------------

// Answer of a modem

void __fastcall TIMPACT::Seta8(int)
{
  static const Byte text[] = "CRK\r\n";

  if ( board.duart.baud[1] == 1200 )
    board.duart.QueueB(text, 5, 0);
  else if ( board.duart2.baud[0] == 1200 )
    board.duart2.QueueA(text, 5);
}
// 4e2068
//---------------------------------------------------------------------------

void __fastcall TIMPACT::InsertNote(int value)
{
  board.notes.insert(value);
}
// 4e20a4
//---------------------------------------------------------------------------

bool __fastcall TIMPACT::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 4e20b0
//---------------------------------------------------------------------------

bool __fastcall TIMPACT::Get9c(int value)
{
  return (value >= 0x2f && value <= 0x31) || (value >= 0x3b && value <= 0x3d);
}
// 4e20c0
//---------------------------------------------------------------------------

Byte __fastcall TIMPACT::Geta4(void)
{
  return board.notes.enabled && board.notes.inhibits ? 3 : 0;
}
// 4e20dc
//---------------------------------------------------------------------------
