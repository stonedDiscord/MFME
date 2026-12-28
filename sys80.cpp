//---------------------------------------------------------------------------
//	sys80.cpp
//
//	JPM System 80
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "sys80.h"
#include "diag.h"
#include "shared.h"

/*
 0000 - 37ff program. With 16K there are two pages from 2000.
 3800 - 3fff RAM

 CRU 000 inputs, reels
     020 DIP switches
     050 interrupt enables, watchdog, I/O enable
     140 sound
     1e0 DUART: datapak
     All other outputs do what sys80io says.
*/

#define RAM_BASE			0x3000
#define RAM_START			0x3800
#define RAM_END				0x4000
#define PAGE_START			0x2000
#define PAGE_SIZE			0x1000
#define TIMER1_CYCLES		0x400
#define TIMER2_CYCLES		25000
#define HOPPER_CYCLES		2500
#define UPDATE_CYCLES		5000
#define LAMP_PERIOD			25000

#define INT_TIMER1			0x01
#define INT_TIMER2			0x02
#define INT_DUART			0x04

#define TIMER1_LINE			3
#define TIMER2_LINE			4
#define DUART_LINE			5
//---------------------------------------------------------------------------

__fastcall TSYS80::TSYS80(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                          TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = JPM_SYS80;
  has_debugger = JPM_SYS80;
  SetProcess(&board, NULL);
  board.debugr::clock = 2500000;
  board.reel.parent = this;
  board.channel = 0;
  board.duart1.OnTransmit = board.transmit;
  board.gi.AY8910_set_clock(board.debugr::clock, 1250000);
  board.pak.set_clock(board.debugr::clock);
  SetCoinTimes(2, 100, 100, 0);
}
// 61e4d4
//---------------------------------------------------------------------------

void __fastcall TSYS80::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 61e664
//---------------------------------------------------------------------------

int __fastcall TSYS80::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 61e6d0
//---------------------------------------------------------------------------

void __fastcall TSYS80::InitReels(bool)
{
  SetReels(&board.reel, 4, 0, 7);
}
// 61e6e0
//---------------------------------------------------------------------------

int __fastcall TSYS80::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.rom, false, sizeof(board.rom), 0, 0);
  return board.rom_size;
}
// 61e6f8
//---------------------------------------------------------------------------

void __fastcall TSYS80::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 61e724
//---------------------------------------------------------------------------

SYS80::SYS80()
  : hopper(1, 100, 150)
{
}
// 61e740
//---------------------------------------------------------------------------

void SYS80::hard_reset(Byte)
{
  reset(NULL, TMS9980_ID);
  meter.reset();
  seg7.reset(true);
  gi.AY8910_reset(1);
  hopper.reset();
  duart1.reset(1, debugr::clock);
  timer1 = 0;
  timer2 = 0;
  lev1_int = 0;
  lev2_int = 0;
  tones[0] = 0;
  tones[1] = 0;
  hopper_motor = 0;
  unk7c02bc = 0;
  page = 0;
  io_enable = 0;
  old_reelport = 0;
  reelport = 0;
  sound_bdir = 0;
  sound_bc2 = 0;
  sound_bc1 = 0;
  meter_port = 0;
  triac_port = 0;
  hopper_timer = 0;
  memset(disp_data, 0, sizeof(disp_data));
  memset(disp_shift, 0, sizeof(disp_shift));
}
// 61e82c
//---------------------------------------------------------------------------

void __fastcall TSYS80::hard_reset(void)
{
  board.hard_reset(1);
}
// 61e934
//---------------------------------------------------------------------------

int SYS80::execute(void)
{
  int time, i;
  int *regs;

  trace_ptr->pc = PC;
  trace_ptr->page = page;
  if ( PC >= RAM_START )
    state = MS_EXECUTE_BP;
  time = execute_one();
  duart1.tick(time);
  if ( pak.timer )
    pak.tick(time);
  hopper_timer += time;
  if ( hopper_timer >= HOPPER_CYCLES ) {
    hopper_timer -= HOPPER_CYCLES;
    hopper.update();
  }
  if ( lamp.pwm.count )
    if ( lamp.settle(debugr::cycles) )
      system->do_lamp();
  if ( trace_on ) {
    ((int *)trace_ptr)[0x16] = WP;
    for ( i = 0; i < 16; i++ ) {
      Word value = read16((Word)(WP + i * 2));
      regs = (int *)trace_ptr;
      regs[2 + i] = value;
    }
  }
  reel_timer -= time;
  if ( reel_timer <= 0 ) {
    if ( meter.update() )
      system->do_meter();
    reel_timer += UPDATE_CYCLES;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  timer1 += time;
  timer2 += time;
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);

  if ( duart1.pending )
    int_pending |= INT_DUART;
  else if ( int_pending & INT_DUART ) {
    int_pending &= ~INT_DUART;
    set_irq_line(DUART_LINE, 0);
  }
  if ( timer1 >= TIMER1_CYCLES ) {
    timer1 -= TIMER1_CYCLES;
    if ( lev1_int )
      int_pending |= INT_TIMER1;
  }
  if ( timer2 >= TIMER2_CYCLES ) {
    timer2 -= TIMER2_CYCLES;
    if ( lev2_int )
      int_pending |= INT_TIMER2;
  }
  if ( int_pending & INT_TIMER1 )
    set_irq_line(TIMER1_LINE, 1);
  else if ( int_pending & INT_TIMER2 )
    set_irq_line(TIMER2_LINE, 1);
  else if ( int_pending & INT_DUART )
    set_irq_line(DUART_LINE, 1);
  if ( execute_list.count )
    check_execute(PC, page);
  return time;
}
// 61e94c
//---------------------------------------------------------------------------

void __fastcall SYS80::transmit(Byte data)
{
  pak.receive(data, debugr::cycles);
  if ( DatapakPort == 2 )
    duart1.receive(data);
}
// 61ebb8
//---------------------------------------------------------------------------

void SYS80::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[256];

  if ( strlen(text) < 50 )
    strncat(text, "                                                   ", 50 - strlen(text));
  sprintf(line, "   %04x %04x %04x %04x %04X %04X %04x %04x %04x %04x"
                " %04X %04X %04X %04X %04X %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9], regs[10],
          regs[11], regs[12], regs[13], regs[14], regs[15], regs[16], regs[17], regs[0x16]);
  strcat(text, line);
}
// 61ebec
//---------------------------------------------------------------------------

Byte SYS80::readport(Word address)
{
  int value = 1, line;

  switch ( address & 0x1e0 ) {
    case 0x00 :
      if ( address < 8 )
        matrix[0] = (Byte)((reel.not_optos & reel.opto_mask) | (matrix[0] & ~reel.opto_mask));
      if ( HopperOptoLine < (int)sizeof(matrix) * 8 ) {	// ff = none
        line = HopperOptoLine & 7;
        matrix[HopperOptoLine / 8] = (Byte)((matrix[HopperOptoLine / 8] & ~(1 << line))
                                          | (hopper.opto(0, false) << line));
      }
      // v20.1 reads behind the matrix for addresses above 1ff
      return (Byte)((matrix[(address >> 3) & 3] >> (address & 7)) & 1);
    case 0x20 :
      if ( address < 0x28 )
        value = (RotaryMPS2 << 4) | DIP3;
      else if ( address < 0x30 )
        value = DIP1;
      else
        value = 0xff;
      return (Byte)((value >> (address & 7)) & 1);
    case 0x80 :
    case 0xa0 :
      break;
    case 0x140 :
      sprintf(buffer, "Read Sound %04x value %02x @ %04x", address, value, PC);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
    case 0x1e0 :
      return duart1.read(address & 0x1f);
    default :
      sprintf(buffer, "Readport ?? %04x value %02x @ %04x", address, value, PC);
      DataWindow->AddMessage(buffer, 0xb0);
  }
  return (Byte)value;
}
// 61ec80
//---------------------------------------------------------------------------

#define SET_BIT(port, mask, value) ( ((port) & ~(mask)) | ((mask) & -(value)) )

void SYS80::writeport(Word address, Byte value)
{
  switch ( address ) {
    case 0x50 :
      if ( value != lev1_int ) {
        if ( !value ) {
          set_irq_line(TIMER1_LINE, 0);
          int_pending &= ~INT_TIMER1;
        }
        lev1_int = value;
      }
      return;
    case 0x51 :
      if ( value != lev2_int ) {
        if ( !value ) {
          set_irq_line(TIMER2_LINE, 0);
          int_pending &= ~INT_TIMER2;
        }
        lev2_int = value;
      }
      return;
    case 0x52 :
      watchdog = value;
      return;
    case 0x53 :
      io_enable = value;
      return;
  }

  switch ( address & 0xf1e0 ) {
    case 0x140 :
      address &= 0x1f;
      if ( address < 8 ) {
        soundport = (Byte)SET_BIT(soundport, 1 << address, value);
        break;
      }
      if ( address == 8 )
        sound_bc1 = value;
      else if ( address == 9 )
        sound_bc2 = value;
      else if ( address == 10 )
        sound_bdir = value;
      else
        break;
      gi.write_bus(soundport, sound_bc2, sound_bdir, sound_bc1);
      break;
    case 0x1e0 :
      duart1.write(address & 0x1f, value);
      break;
    default :
      write_output((Word)(address & 0x1ff), value);
  }
}
// 61ee38
//---------------------------------------------------------------------------

void SYS80::write_lamp(Word address, Byte value)
{
  if ( lamp.write_pwm(address, value, debugr::cycles, LAMP_PERIOD) )
    Fruit->do_lamp();
}
//---------------------------------------------------------------------------

// The level changes when the output goes off

void SYS80::write_tone(int nbr, int synth_nbr, int level, Byte value)
{
  if ( tones[nbr] == value )
    return;
  synth[synth_nbr].update(sound_cycles, -tones[nbr] & level);
  tones[nbr] = value;
}
//---------------------------------------------------------------------------

void SYS80::write_output(Word address, Byte value)
{
  char type = sys80io[address].type;
  Byte nbr = sys80io[address].value;
  Byte *shift, *data;
  int i;

  switch ( type ) {
    case S80_UNUSED :
      break;
    case S80_METER :
      if ( nbr ) {
        meter_port = (Word)SET_BIT(meter_port, 1 << ((nbr - 1) & 0x0f), value);
        if ( meter_port != old_meter_port ) {
          meter.write(meter_port);
          old_meter_port = meter_port;
        }
      }
      break;
    case S80_TRIAC :
    case S80_TRIAC_LAMP :
      if ( nbr ) {
        triac_port = (Byte)SET_BIT(triac_port, 1 << ((nbr - 1) & 7), value);
        if ( triac_port != old_triac_port ) {
          triac.write(triac_port, true);
          system->do_triac();
          old_triac_port = triac_port;
        }
        if ( type == S80_TRIAC_LAMP )
          write_lamp(address, value);
      }
      break;
    case S80_SEG :
      if ( nbr & 8 )
        value ^= 1;
      segments = (Byte)SET_BIT(segments, 1 << (nbr & 7), value);
      break;
    case S80_BCD :
      if ( nbr & 8 )
        value ^= 1;
      bcd = (Byte)SET_BIT(bcd, 1 << (nbr & 7), value);
      break;
    case S80_SEG_DIGIT :
      if ( value )
        if ( seg7.write_column((Byte)~segments, (Byte)(7 - (nbr & 7)), (Byte)(nbr >> 3)) )
          system->do_led_display();
      break;
    case S80_BCD_DIGIT :
      if ( value )
        // v20.1 reads behind its table when more than four lines are used
        if ( seg7.write_bcd((Byte)(bcd & 0x0f), nbr, true, false) )
          system->do_led_display();
      break;
    case S80_SOUND :
      if ( nbr == 0 )
        write_tone(0, 0, 0x4000, value);
      else if ( nbr == 1 )
        write_tone(1, 2, 0x8000, value);
      break;
    case S80_HOPPER :
      if ( value != hopper_motor ) {
        hopper.enable(value, 0);
        hopper_motor = value;
      }
      break;
    case S80_REEL :
      reelport = (Word)SET_BIT(reelport, 1 << (address & 0x0f), value);
      if ( (address & 3) == 3 && old_reelport != reelport ) {
        if ( reel.write_reversed4(reelport) )
          system->do_reel();
        old_reelport = reelport;
      }
      break;
    case S80_DISP_CLOCK :
      if ( value ) {
        shift = &disp_shift[(nbr & 7) * 2];
        data = &disp_data[(nbr & 7) * 2];
        shift[0] = (Byte)((shift[0] >> 1) | data[0]);
        shift[1] = (Byte)((shift[1] >> 1) | data[1]);
      }
      break;
    case S80_DISP_DATA :
      disp_data[nbr & 0x0f] = (Byte)((1 - value) << 7);
      break;
    case S80_DISP_STROBE :
      if ( value ) {
        shift = &disp_shift[(nbr & 7) * 2];
        for ( i = 0; i < 8; i++ )
          if ( shift[1] & (1 << i) )
            if ( seg7.write_digit(BitReverse[shift[0]], (Byte)(7 - i)) )
              system->do_led_display();
      }
      break;
    case S80_PAGE :
      page = value ^ 1;
      break;
    case S80_DEBUG :
      sprintf(buffer, "Debug port %d(%04x) value %02x @ %04x", address, address, value, PC);
      DataWindow->AddMessage(buffer, 0xb0);
      write_lamp(address, value);
      break;
    case S80_LAMP :
      write_lamp(address, value);
      break;
    default :
      sprintf(buffer, "Write port %d(%04x) value %02x @ %04x", address, address, value, PC);
      DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 61efc0
//---------------------------------------------------------------------------

int SYS80::rom_address(Word address, Byte page)
{
  if ( address >= PAGE_START && rom_size == 0x4000 && page )
    return address + PAGE_SIZE;
  return address;
}
//---------------------------------------------------------------------------

Byte SYS80::read(Word address)
{
  Byte value = 0xff;

  if ( address < RAM_START )
    value = rom[rom_address(address, page)];
  else if ( address < RAM_END )
    value = ram[address - RAM_BASE];
  else if ( errors )
    state = MS_EXECUTE_BP;
  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 61f524
//---------------------------------------------------------------------------

Word SYS80::read16(Word address)
{
  Word value = 0xffff;
  const Byte *ptr;

  if ( address < RAM_START ) {
    ptr = &rom[rom_address(address, page)];
    value = (Word)((ptr[0] << 8) | ptr[1]);
  } else if ( address < RAM_END ) {
    ptr = &ram[address - RAM_BASE];
    value = (Word)((ptr[0] << 8) | ptr[1]);
  } else if ( errors )
    state = MS_EXECUTE_BP;
  if ( read_list.count )
    check_read16(address, value, 0);
  return value;
}
// 61f5b0
//---------------------------------------------------------------------------

Byte SYS80::read_immediate(Word address, Byte page)
{
  if ( address < RAM_START )
    return rom[rom_address(address, page)];
  if ( address < RAM_END )
    return ram[address - RAM_BASE];
  return 0xff;
}
// 61f65c
//---------------------------------------------------------------------------

void SYS80::write(Word address, Byte value)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_BASE] = value;
  else if ( address >= RAM_END )
    state = MS_EXECUTE_BP;
  if ( write_list.count )
    check_write(address, value, 0);
}
// 61f6b8
//---------------------------------------------------------------------------

void SYS80::write16(Word address, Word value)
{
  if ( write_list.count )
    check_write16(address, value, 0);
  if ( address >= RAM_START && address < RAM_END ) {
    ram[address - RAM_BASE] = (Byte)(value >> 8);
    ram[address - RAM_BASE + 1] = (Byte)value;
  } else if ( address >= RAM_END )
    state = MS_EXECUTE_BP;
}
// 61f700
//---------------------------------------------------------------------------

void __fastcall TSYS80::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 61f764
//---------------------------------------------------------------------------

void __fastcall TSYS80::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 61f770
//---------------------------------------------------------------------------

void __fastcall TSYS80::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 61f77c
//---------------------------------------------------------------------------

void __fastcall TSYS80::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 61f788
//---------------------------------------------------------------------------

void __fastcall TSYS80::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 61f794
//---------------------------------------------------------------------------

int SYS80::getpc(void)
{
  return PC;
}
// 61f7a0
//---------------------------------------------------------------------------

int SYS80::memory_size(Byte space)
{
  if ( space < 2 )
    return 0x4000;
  if ( space == 2 )
    return RAM_END - RAM_START;
  return 0;
}
// 61f7a8
//---------------------------------------------------------------------------

int SYS80::getmemory(unsigned int address, int, int)
{
  if ( address >= RAM_START && address < RAM_END )
    return ram[address - RAM_BASE];
  if ( address < RAM_START )
    return rom[address];
  return -1;
}
// 61f7c0
//---------------------------------------------------------------------------

void SYS80::setmemory(int address, Byte value, int)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_BASE] = value;
}
// 61f7f8
//---------------------------------------------------------------------------

int SYS80::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, (Byte)page);
}
// 61f818
//---------------------------------------------------------------------------

int SYS80::getpage(void)
{
  return page;
}
// 61f82c
//---------------------------------------------------------------------------

void SYS80::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 61f834
//---------------------------------------------------------------------------

void __fastcall TSYS80::ClearRAM(void)
{
  board.ClearRAM();
}
// 61f84c
//---------------------------------------------------------------------------

void __fastcall TSYS80::SetState(char state)
{
  board.state = state;
}
// 61f864
//---------------------------------------------------------------------------

char __fastcall TSYS80::GetState(void)
{
  return board.state;
}
// 61f86c
//---------------------------------------------------------------------------
