//---------------------------------------------------------------------------
//	scorpion4.cpp
//
//	BFM Scorpion 4
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "scorpion4.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 Chip select 1: program
 Chip select 2: RAM, and the multiplexer chips
   10000 lamps, inputs            11000 seven segments, DIP switches
   10200 dimming of the lamps     11200 dimming of the segments
   10240 coins, payout sense      11240 YMZ280B
   10290 clear the interrupt      112f0 DVTs
   102e0 multiplexer status       11300 volume, coin lockout
   102f0 coin inhibits            11310 payout enable 2
   10300 payout latch             11330 meters or SEC, reel 4
   10310 payout enable 1          11360 brightness of the segments
   10330 meters or SEC            11370 second alpha connector
   10360 brightness of the lamps
   10370 blanking
 Chip select 3: DUARTs at 0 and 4000
 Chip select 4: 8000 LED matrix or note acceptor, c000 reels 7 and 8
 M-Bus: 12 security device, a2 clock (PCF8583), a8 EEPROM (24C64)
*/

#define PAY_ENABLED			'M'
#define HOPPERS_SERIAL		0x50	// Hoppers when they are not on the payout lines
#define WATCHDOG_CYCLES		33340000
#define MUX_CYCLES			15000
#define NOTE_HELD_CYCLES	1667000	// a note is reported this long
#define NOTE_CYCLES			8335000	// until a note is in the cashbox without its sound
#define NOTE_IN				0x1111	// tags for EffectDone
#define NOTE_OUT			0x2222

extern char buffer[];

static const Byte rotary_codes[4] = { 0, 1, 3, 2 };		// ae0afc
static const Byte stake_keys[8] = { 0, 8, 0x10, 0x18, 4, 0, 0, 0 };	// ae0bb8

// The program contains one of these where it reads the characters of its key
static const Byte key_code1[7] = { 0x02, 0x81, 0x00, 0x00, 0x00, 0x0f, 0xd0 };	// ae0ba4
static const Byte key_code2[10] = {						// ae0bab
  0x02, 0x80, 0x00, 0x00, 0x00, 0x0f, 0xde, 0x31, 0x08, 0x00
};

static const reel_profile scorpion4_profile = {			// ae0b0c
  { 750000, 750000, 750000 }, 5, 1,
  { { 3, { 0.25f, -0.35f, 0.0f, 0.0f, 0.0f }, { 15, 10, 0, 0, 0 } },
    { 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0 } } }
};

static Byte to_bcd(int value)
{
  return ((value / 10) << 4) | (value % 10);
}

static Word swap16(Word value)
{
  return (value << 8) | (value >> 8);
}

static unsigned int swap32(unsigned int value)
{
  return (value << 24) | ((value & 0xff00) << 8) | ((value >> 8) & 0xff00) | (value >> 24);
}
//---------------------------------------------------------------------------

__fastcall TSCORPION4::TSCORPION4(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                  TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL), board(this),
    matrix(BFM_SCORPION4)
{
  board_type = BFM_SCORPION4;
  has_debugger = BFM_SCORPION4;
  has_debugger2 = BFM_DOTMATRIX;
  SetProcess(&board, &matrix);
  board.debugr::clock = 16670000;
  board.reel.parent = this;
  board.reel.set_profile(&scorpion4_profile);
  SetCoinTimes(12, 100, 100, 0);
  SetNoteTimes(14, 70, 1, 0);
  board.parent = this;
  board.serial.OnTransmit = board.serial_transmit;
  board.duart.OnTransmit[0] = board.duart_transmitA;
  board.duart.OnTransmit[1] = board.duart_transmitB;
  board.duart2.OnTransmit[0] = board.duart2_transmitA;
  board.duart2.OnTransmit[1] = board.duart2_transmitB;
  board.pak.OnTransmit = board.pak_transmit;
  board.pak.set_clock(board.debugr::clock);
  ccTalk::SetClock(board.debugr::clock);
}
// 606618
//---------------------------------------------------------------------------

SCORPION4::SCORPION4(TSystem *Aparent)
  : serial_hopper1(Aparent, HOPPER_ADDRESS), serial_hopper2(Aparent, HOPPER_ADDRESS + 1),
    validator(Aparent, VALIDATOR_ADDRESS)
{
}
// 60686c
//---------------------------------------------------------------------------

Byte __fastcall TSCORPION4::Geta4(void)
{
  return 1;
}
// 6069fc
//---------------------------------------------------------------------------

bool __fastcall TSCORPION4::Get9c(int value)
{
  if ( (value >= 0x1e && value <= 0x20) || value == 0x32 )
    return board.validator.ready && !unkd4;
  return value >= 0x2f && value <= 0x31 && !board.note_wait && !board.note_held && !unkd4;
}
// 606a00
//---------------------------------------------------------------------------

bool __fastcall TSCORPION4::Get98(int value)
{
  if ( (value >= 0x1e && value <= 0x20) || value == 0x32 )
    return board.validator.note_present;
  return value >= 0x2f && value <= 0x31;
}
// 606a64
//---------------------------------------------------------------------------

bool __fastcall TSCORPION4::HasTwoProcessors(void)
{
  return matrix.rom_size != 0;
}
// 606a8c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
  if ( board.rtc_used )
    TSystem::saveram(snapshot, board.rtc, sizeof(board.rtc), NULL, 0, "rtc");
  if ( board.eeprom_used )
    TSystem::saveram(snapshot, board.eeprom, sizeof(board.eeprom), NULL, 0, "eep");
}
// 606a9c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::InitReels(bool)
{
  SetReels(&board.reel, 10, 5, 0);
}
// 606ba8
//---------------------------------------------------------------------------

int __fastcall TSCORPION4::load_roms(void)
{
  board.rom_size = LoadPairs(ROMList, board.rom, 0x80000, true, 0, 0, 0);
  matrix.rom_size = LoadROMs(ROMList2, matrix.memory, true, 0x10000, 0x10000, 0);
  board.has_matrix = matrix.rom_size != 0;
  board.find_key();
  return matrix.rom_size;
}
// 606bc0
//---------------------------------------------------------------------------

// Part of 606bc0, which did not expect a program of less than 12 bytes

void SCORPION4::find_key(void)
{
  Byte *ptr = rom;
  int i;

  key_address = -1;
  for ( i = 0; i < rom_size - 12; i++, ptr++ )
    if ( (!memcmp(ptr, key_code1, sizeof(key_code1)) && (ptr[7] == 0x31 || ptr[7] == 0x34)) ||
         !memcmp(ptr, key_code2, sizeof(key_code2)) ) {
      CharAddr = i;
      if ( !Character[0] && !Character[1] )
        key_address = i;
      break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
  LoadRAM("rtc", board.rtc, sizeof(board.rtc), NULL, 0, true);
  LoadRAM("eep", board.eeprom, sizeof(board.eeprom), NULL, 0, true);
}
// 606cf0
//---------------------------------------------------------------------------

void SCORPION4::hard_reset(Byte mode)
{
  if ( mode == 3 ) {
    serial_hopper1.LoadKeys();
    serial_hopper2.LoadKeys();
    validator.LoadKeys();
  }
  refresh = 0;
  reset();
  meter.reset();
  display.reset(100000);
  display2.reset(100000);
  duart.reset(1);
  duart.set_clock(debugr::clock);
  duart2.reset(2);
  duart2.set_clock(debugr::clock);
  hopper.reset();
  sec.reset(0);
  serial_hopper1.Reset(debugr::clock / 6, DESDevices & 4);
  serial_hopper2.Reset(debugr::clock / 6, DESDevices & 8);
  validator.Reset(DESDevices & 2);
  pak.reset();
  if ( Effects )
    Effects->ResetYMZ();
  system->do_display();
  sim.setportb(0x8040);
  payen1 = 0;
  payen2 = 0;
  pay_latch = 0;
  column = 0;
  mux_timer = 0;
  watchdog = 0;
  mux_int = false;
  mux_pending = false;
  rtc_address = 0;
  unk96c99c[0] = 0;
  unk96c99c[1] = 0;
  reel_timer = 0;
  blanking = 0;
  inhibits = 0;
  dvts = 0;
  note_control = 0;
  note_code = 0;
  note_wait = 0;
  note_held = false;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  memset(frame.data, 0, sizeof(frame.data));
  system->do_matrix2();
  memset(dongle_out, 0, sizeof(dongle_out));
  eeprom_used = false;
  rtc_used = false;
  led_bytes = 0;
  led_columns = 0;
  led_commands = 0;
  led_ptr = frame.data;
  frame_in = 0;
  frame_out = 0;
}
// 606d4c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::hard_reset(void)
{
  board.hard_reset(1);
  matrix.hard_reset(1);
}
// 606fe8
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::Insert8c(int value)
{
  board.validator.Insert(value);
}
// 607014
//---------------------------------------------------------------------------

// The sound of the note acceptor has ended

void __fastcall TSCORPION4::EffectDone(int tag)
{
  if ( tag == NOTE_OUT )
    board.note_held = false;
  else if ( tag == NOTE_IN ) {
    board.note_held = true;
    board.note_wait = NOTE_HELD_CYCLES;
  }
  Set94(false);
}
// 607020
//---------------------------------------------------------------------------

int SCORPION4::execute(void)
{
  int time, i;
  int *regs;
  uint address;
  Byte ch;

  if ( refresh >= 50000 ) {
    refresh -= 50000;
    if ( meter.update() )
      system->do_meter();
  }
  if ( hopper_timer >= 0x411e ) {
    hopper_timer -= 0x411e;
    hopper.update();
  }
  if ( reel_timer >= 50000 ) {
    reel_timer -= 50000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( validator.inhibit_changed ) {
    validator.inhibit_changed = false;
    if ( lamp.write_lines(validator.shown_inhibit, 0x210, 16) )
      system->do_lamp();
  }

  regs = (int *)trace_ptr;
  regs[0] = m68k_cpu.pc;
  regs[0x58 / 4] = 0;
  time = mc68307::execute();
  refresh += time;
  mux_timer += time;
  reel_timer += time;
  hopper_timer += time;

  if ( display.update(time) )
    system->do_display();
  if ( display2.update(time) )
    system->do_display();
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    for ( i = 0; i < 5; i++ )
      regs[2 + i] = m68k_cpu.dr[i];
    for ( i = 0; i < 4; i++ )
      regs[7 + i] = m68k_cpu.ar[i];
    regs[11] = m68k_cpu.ar[6];
    regs[12] = m68k_cpu.ar[7];
  }
  if ( note_wait > 0 ) {
    note_wait -= time;
    if ( note_wait <= 0 ) {
      if ( note_held ) {
        note_held = false;
        note_wait = 0;
      } else {
        note_held = true;
        note_wait = NOTE_HELD_CYCLES;
      }
    }
  }
  if ( m68k_cpu.pc == (uint)key_address ) {	// the operand is the address of the key
    address = m68k_cpu.ar[(m68ki_read_8(m68k_cpu.pc + 7) & 7)];
    for ( i = 0; i < 16; i++ )
      Character[i] = m68ki_read_8(address++);
    state = MS_RESET;
    system->do_pak();
    key_address = -1;
  }
  if ( duart.active )
    duart.tick(time);
  if ( duart2.active )
    duart2.tick(time);
  if ( ccTalk::busy_devices || ccTalk::event_devices )
    ccTalk::UpdateAll(time);
  if ( pak.timer )
    pak.tick(time);
  if ( RNGType && duart.rx_timer[0] == 0 )
    switch ( RNGType ) {
      case 1:
        if ( rng.count )
          duart.QueueA(rng.reply());
        break;
      case 2:
        duart.QueueA(rng.next());
        break;
    }
  if ( ccTalk::ready_devices && duart.rx_timer[1] == 0 && duart.rx_enabled[1] )
    if ( ccTalk::Transmit(ch) )
      duart.QueueB(ch);

  if ( mux_timer > MUX_CYCLES ) {
    mux_int = true;
    mux_pending = true;
    column = (column + 1) & 0x0f;
    sim.int8_pending |= 0x80;
    mux_timer -= MUX_CYCLES;
  }
  if ( mux_int || (duart.isr & duart.imr) || (duart2.isr & duart2.imr) )
    sim.pbin &= 0x7fff;
  else
    sim.pbin |= 0x8000;
  if ( sim.vector_set && (sim.sim.reg.licr2 & 7) && (sim.sim.reg.pbcnt & 0x8000) ) {	// INT8
    if ( mux_pending ) {
      if ( !signal_interrupt(sim.sim.reg.licr2 & 7, (sim.sim.reg.pivr & 0xf0) | 9) )
        mux_pending = false;
    } else if ( (duart.isr & duart.imr) || (duart2.isr & duart2.imr) )
      signal_interrupt(sim.sim.reg.licr2 & 7, (sim.sim.reg.pivr & 0xf0) | 9);
  }
  if ( watchdog ) {
    watchdog -= time;
    if ( watchdog <= 0 ) {
      DataWindow->AddMessage(0xb0, "Watchdog reset1");
      state = MS_RESET;
    }
  }
  if ( timer.wdog_expired )
    DataWindow->AddMessage(0xb0, "Watchdog reset2");
  if ( execute_list.count )
    check_execute(m68k_cpu.pc, 0);
  return time;
}
// 607058
//---------------------------------------------------------------------------

// Device 0b is the program outside when there is one, port says which of the
// serial ports it is

void SCORPION4::send_external(Byte port, Byte data, int baud)
{
  if ( !ExternalSerial )
    return;
  if ( ExternalSerial == 1 )
    system->SendExternal3(0x0b, data, port, baud);
  else
    system->SendExternal2(ExternalSerial + 10, data, baud);
}
//---------------------------------------------------------------------------

void __fastcall SCORPION4::duart_transmitA(Byte data)
{
  if ( RNGType == 1 )
    rng.receive(data);
  else
    send_external(4, data, duart.baud[0]);
  duart.tx_ready[0] = false;
}
// 607558
//---------------------------------------------------------------------------

// The bus has one wire: the program also receives what it sends

void __fastcall SCORPION4::duart_transmitB(Byte data)
{
  ccTalk::Receive(data, debugr::cycles, 0);
  duart.ReceiveCharB(data);
  duart.DelayB(20);
}
// 6075c8
//---------------------------------------------------------------------------

void __fastcall SCORPION4::duart2_transmitA(Byte data)
{
  send_external(2, data, duart2.baud[0]);
}
// 607600
//---------------------------------------------------------------------------

void __fastcall SCORPION4::duart2_transmitB(Byte data)
{
  send_external(3, data, duart2.baud[1]);
}
// 607650
//---------------------------------------------------------------------------

void __fastcall SCORPION4::serial_transmit(Byte data)
{
  if ( !S4SerialPort )
    pak.receive(data, debugr::cycles);
  else
    DataWindow->AddMessage(0xb0, "<- LJpot %02x", data);
}
// 6076a0
//---------------------------------------------------------------------------

void __fastcall SCORPION4::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    serial.ReceiveChar(data);
}
// 6076e0
//---------------------------------------------------------------------------

void SCORPION4::reset_peripherals(void)
{
  DataWindow->AddMessage(0xb0, "CPU Reset @ %08x", m68k_cpu.pc);
}
// 6076f4
//---------------------------------------------------------------------------

void SCORPION4::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[200];

  if ( strlen(text) < 66 )
    strncat(text, "                                                       ", 66 - strlen(text));
  sprintf(line, "DO %08x D1 %08x D2 %08x D3 %08x D4 %08x A0 %08X A1 %08X A2 %08X A3 %08X A6 %08X A7 %08X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9], regs[10],
          regs[11], regs[12]);
  strcat(text, line);
}
// 607718
//---------------------------------------------------------------------------

uint8 SCORPION4::m68k_read_immediate_8(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return rom[address & 0x1fffff];
    case 2:
      return ram[(address - sim.cs_base[1]) & 0xffff];
  }
  state = MS_EXECUTE_BP;
  return 0;
}
// 607794
//---------------------------------------------------------------------------

uint16 SCORPION4::m68k_read_immediate_16(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return swap16(*(Word *)(rom + (address & 0x1fffff)));
    case 2:
      return swap16(*(Word *)(ram + ((address - sim.cs_base[1]) & 0xffff)));
  }
  state = MS_EXECUTE_BP;
  return 0;
}
// 6077c4
//---------------------------------------------------------------------------

uint SCORPION4::m68k_read_immediate_32(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return swap32(*(unsigned int *)(rom + (address & 0x1fffff)));
    case 2:
      return swap32(*(unsigned int *)(ram + ((address - sim.cs_base[1]) & 0xffff)));
  }
  state = MS_EXECUTE_BP;
  return 0;
}
// 60781c
//---------------------------------------------------------------------------

uint16 SCORPION4::m68k_read_instruction(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return swap16(*(Word *)(rom + (address & 0x1fffff)));
    case 2:
      return swap16(*(Word *)(ram + (address & 0xffff)));
  }
  state = MS_EXECUTE_BP;
  return 0;
}
// 60786c
//---------------------------------------------------------------------------

// Bits 0-5 of the meter latch are in one multiplexer chip, 6 and 7 in the other

void SCORPION4::write_meters(Byte value)
{
  meter_latch = value;
  meter.write(meter_latch);
  if ( meter.meter_on )
    sim.pbin &= 0xffbf;			// METER_SENSE
  else
    sim.pbin |= 0x40;
}
//---------------------------------------------------------------------------

void SCORPION4::write_mux1(uint offset, Byte value)
{
  int reg = (offset >> 4) & 0x3f;

  if ( reg < 0x20 ) {
    if ( lamp.write_bank(reg & 0x0f, reg >> 4, value) )
      system->do_lamp();
    return;
  }
  switch ( reg ) {
    case 0x20:					// lamps that follow the brightness
    case 0x21:
      if ( !(column & 1) )
        lamp.dimmable[column * 2 + (reg & 1)] = value;
      break;
    case 0x22:
    case 0x23:
      if ( column & 1 )
        lamp.dimmable[column * 2 + (reg & 1)] = value;
      else
        lamp.dimmable[column * 2 + 2 + (reg & 1)] = value;
      break;
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2c:
    case 0x32:
    case 0x38:
    case 0x39:
      break;
    case 0x2f:
      if ( value != inhibits ) {
        inhibits = value;
        if ( lamp.write_lines(value & 0x3f, 0x100, 8) )
          system->do_lamp();
        DataWindow->AddMessage(0xb0, "Inhibits %02x @ %08x", value & 0x3f, m68k_cpu.pc);
      }
      break;
    case 0x30:
      pay_latch = value & 0x0f;
      if ( Hoppers != HOPPERS_SERIAL )
        hopper.writeP03(value);
      break;
    case 0x31:
      payen1 = value;
      if ( Hoppers != HOPPERS_SERIAL )
        hopper.writepayen1(value);
      break;
    case 0x33:
      if ( SECFitted ) {
        sec.setclock(~value & 0x20, debugr::cycles);
        if ( sec.updated )
          system->do_sec();
      } else
        write_meters((meter_latch & 0xc0) | (value & 0x3f));
      break;
    case 0x36:
      if ( lamp.set_brightness(column, value) )
        system->do_lamp();
      break;
    case 0x37:
      blanking = value;
      break;
    default:
      DataWindow->AddMessage(0xb0, "write8 %02x to %08x(%d) @ %08x", value, offset, 2, m68k_cpu.pc);
      break;
  }
}
//---------------------------------------------------------------------------

void SCORPION4::write_mux2(uint offset, Byte value)
{
  int reg = (offset >> 4) & 0x3f;
  Byte lines;

  if ( reg < 0x20 ) {
    if ( S4LEDType != 1 || reg >= 0x18 )
      if ( seg7.write_segments(reg & 0x0f, reg >> 4, value, S4LEDType) )
        system->do_led_display();
    if ( S4LEDType == 1 )
      if ( seg7.write_latch(value, reg & 0x0f, reg >> 4) )
        system->do_led_display();
    return;
  }
  switch ( reg ) {
    case 0x20:
    case 0x21:
      if ( !(column & 1) )
        if ( seg7.set_dimmable(column * 2 + (reg & 1), value, reg & 3) )
          system->do_led_display();
      break;
    case 0x22:
    case 0x23:
      if ( seg7.set_dimmable(column * 2 + (column & 1 ? 0 : 2) + (reg & 1), value, reg & 3) )
        system->do_led_display();
      break;
    case 0x24:
      if ( offset & 2 )
        Effects->WriteYMZ(value);
      else
        Effects->SelectYMZ(value);
      break;
    case 0x2f:
      if ( value != dvts ) {
        DataWindow->AddMessage(0xb0, "DVTs %02x to %08x(%d) @ %08x", value, offset, 2, m68k_cpu.pc);
        dvts = value;
      }
      break;
    case 0x30:
      if ( (volume_latch ^ value) & 4 )
        coin_lockout = (value & 4) && MechType ? 0x20 : 0;
      if ( (volume_latch ^ value) & value & 1 ) {		// digital volume control
        if ( value & 2 ) {
          if ( --volume < 0 )
            volume = 0;
        } else if ( ++volume > 100 )
          volume = 100;
        Effects->SetSampleVolume(volume * 0xff / 100);
      }
      volume_latch = value;
      break;
    case 0x31:
      payen2 = value;
      if ( Hoppers != HOPPERS_SERIAL )
        hopper.writepayen2(value);
      break;
    case 0x33:
      if ( SECFitted ) {
        sec.enable(~value & 0x20);
        sec.setdata(~value & 0x10);
      } else
        write_meters((meter_latch & 0x3f) | ((value & 0x30) << 2));
      if ( reel.write_swapped(value, 3) )
        system->do_reel();
      break;
    case 0x36:
      if ( seg7.set_brightness(column, value) )
        system->do_led_display();
      break;
    case 0x37:
      if ( value != aux_lines ) {
        lines = ~value;
        aux_latch.write(lines & 4, lines & 1, lines & 2);
        if ( aux_latch.ready ) {
          aux_latch.ready = false;
          DataWindow->AddMessage(0xb0, "s2ac2 %02x", aux_latch.data);
        }
        aux_lines = value;
      }
      break;
  }
}
//---------------------------------------------------------------------------

void SCORPION4::show_frame(void)
{
  memcpy(&frames[frame_in], &frame, sizeof(led_frame));
  if ( ++frame_in >= LEDFRAMES )
    frame_in = 0;
  system->do_matrix2();
}
//---------------------------------------------------------------------------

// LED matrix with MAX7219 chips: words of a register and its value

void SCORPION4::write_leds(Byte value)
{
  int level;

  led_latch.write(value & 4, value & 1, value & 2);
  if ( !(value & 4) ) {
    if ( led_bytes > 12 )
      DataWindow->AddMessage(0xb0, "Display Bytes %d !", led_bytes);
    led_bytes = 0;
    if ( led_columns >= LEDFRAME_COLUMNS ) {
      led_columns = 0;
      led_ptr = frame.data;
      show_frame();
    }
    if ( led_commands >= 6 ) {
      led_commands = 0;
      show_frame();
    }
  }
  if ( !led_latch.ready )
    return;
  led_latch.ready = false;
  led_word = (led_word << 8) | led_latch.data;
  led_bytes++;
  if ( led_bytes & 1 )
    return;
  switch ( led_word >> 8 ) {
    case 0x00:
    case 0x09:
    case 0x0b:
    case 0x0d:
    case 0x0e:
    case 0x0f:
      break;
    case 0x0a:					// intensity
      if ( led_bytes <= 12 ) {
        level = (led_word & 0x0f) * 16 + 16;
        frame.brightness[led_bytes / 2 - 1] = level > 0xff ? 0xff : level;
      }
      led_commands++;
      break;
    case 0x0c:					// on or off
      led_commands++;
      break;
    default:
      if ( led_columns < LEDFRAME_COLUMNS ) {
        *led_ptr++ = led_word;
        led_columns++;
      }
      break;
  }
}
//---------------------------------------------------------------------------

void SCORPION4::write_notes(Byte value)
{
  Byte changed = note_control ^ value;

  if ( (changed & 8) && !(value & 8) )
    if ( !EffectEnabled(HopperSounds, 0x10) ||
         !Effects->PlayEffect(0x1a, NOTE_IN, parent->EffectDone) ) {
      note_held = false;
      note_wait = NOTE_CYCLES;
    }
  if ( (changed & 0x10) && !(value & 0x10) )
    if ( !EffectEnabled(HopperSounds, 0x10) ||
         !Effects->PlayEffect(0x1e, NOTE_OUT, parent->EffectDone) )
      note_held = false;
  note_control = value;
}
//---------------------------------------------------------------------------

void SCORPION4::m68k_write_memory_8(uint address, uint8 value, int cs)
{
  uint offset;
  int *regs;

  check_write(address, value, m68k_cpu.pc);
  switch ( cs ) {
    case 1:
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 ) {
        ram[offset] = value;
        break;
      }
      regs = (int *)trace_ptr;
      regs[0x58 / 4] = offset & 0xffff0;
      regs[0x5c / 4] = value;
      if ( offset < 0x10400 ) {
        watchdog = WATCHDOG_CYCLES;
        write_mux1(offset, value);
      } else if ( offset < 0x11400 ) {		// also mirrors of the second chip
        watchdog = WATCHDOG_CYCLES;
        write_mux2(offset, value);
      } else {
        if ( DataWindow->Misc->Checked )
          DataWindow->AddMessage(0xb0, "write8 %02x to %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
        stop();
      }
      break;
    case 3:
      offset = address - sim.cs_base[2];
      if ( offset < 0x20 ) {
        duart.write(offset >> 1, value);
        if ( duart.op_changed )
          if ( reel.write_swapped2(~duart.op, 4) )
            system->do_reel();
      } else if ( offset >= 0x4000 && offset < 0x4020 )
        duart2.write((offset & 0x1f) >> 1, value);
      else {
        stop();
        DataWindow->AddMessage(0xb0, "?? write8 %02x to %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      }
      break;
    case 4:
      offset = address - sim.cs_base[3];
      if ( offset == 0x8000 ) {
        if ( AuxFitted )
          write_notes(value);
        else
          write_leds(value);
      } else if ( offset == 0xc000 ) {
        if ( reel.write_swapped2(value, 6) )
          system->do_reel();
      } else
        DataWindow->AddMessage(0xb0, "Write BYTE %02x to %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      break;
    default:
      stop();
      break;
  }
}
// 6078c4
//---------------------------------------------------------------------------

void SCORPION4::m68k_write_memory_16(uint address, uint16 value, int cs)
{
  uint offset;

  check_write16(address, value, m68k_cpu.pc);
  switch ( cs ) {
    case 1:
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 )
        *(Word *)(ram + offset) = swap16(value);
      else
        stop();
      break;
    default:
      DataWindow->AddMessage(0xb0, "Write WORD %04x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
      stop();
      break;
  }
}
// 60879c
//---------------------------------------------------------------------------

void SCORPION4::m68k_write_memory_32(uint address, uint value, int cs)
{
  uint offset;

  check_write32(address, value, m68k_cpu.pc);
  switch ( cs ) {
    case 1:
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 )
        *(unsigned int *)(ram + offset) = swap32(value);
      else
        stop();
      break;
    default:
      DataWindow->AddMessage(0xb0, "Write DWORD %08x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
      stop();
      break;
  }
}
// 60884c
//---------------------------------------------------------------------------

Byte SCORPION4::read_mux1(uint offset)
{
  int reg = (offset >> 4) & 0x3f;
  Byte value = 0xff;

  switch ( reg ) {
    case 0x00:					// inputs, columns 8 - 11 are on spare lines
    case 0x01:
    case 0x02:
    case 0x03:
    case 0x04:
    case 0x05:
    case 0x06:
    case 0x07:
      value = ::matrix[reg] & 0x1f;
      if ( reg < 4 )
        value |= ::matrix[reg + 8] << 5;
      else
        value |= (::matrix[reg + 4] & 0x18) << 2;
      if ( reg == 3 )
        value |= stake_keys[STkey & 7];
      else if ( reg == 5 )
        value |= JPkey;
      else if ( reg == 6 )
        value |= PCkey;
      break;
    case 0x24:
      if ( offset & 1 ) {
        value = (payen2 == PAY_ENABLED ? 0x40 : 0) | 0x20 | (::matrix[13] & 0x9f);
        if ( CabinetType == 1 )
          value |= 4;
        if ( Hoppers == HOPPERS_SERIAL )
          value |= (pay_latch & 8 ? 1 : 0) | 2;
        else
          value |= hopper.readpay();
      } else {
        value = ~((::matrix[12] ^ 0xc0) | coin_lockout);
        if ( SECFitted )
          value |= sec.readdata(6);
      }
      break;
    case 0x29:
      mux_int = false;
      break;
    case 0x2e:
      value = (blanking ? 0 : 0x80) | (mux_int ? 1 : 0) | (column << 3);
      break;
    default:
      stop();
      break;
  }
  return value;
}
//---------------------------------------------------------------------------

Byte SCORPION4::read_mux2(uint offset, uint)
{
  Byte value = 0xff;

  if ( (offset & 0xf00) == 0x000 )
    switch ( (offset >> 4) & 0x0f ) {
      case 0:
        value = DIP1 & 0x1f;
        break;
      case 1:
        value = (DIP1 >> 5) | ((DIP2 & 3) << 3);
        break;
      case 2:
        value = (DIP2 & 0x7c) >> 2;
        break;
      case 3:
        value = DIP2 >> 7;
        break;
      case 4:
        value = coins | ::matrix[16];
        break;
      case 5:
      case 6:
      case 7:
        value = 0;
        break;
      case 0x0e:
        value = 0x80;
        DataWindow->AddMessage(0xb0, "Blanking etc %02x from %08x(%d) @ %08x", value, offset, 2, m68k_cpu.pc);
        break;
      default:
        stop();
        break;
    }
  else if ( (offset & 0xff0) == 0x240 ) {
    if ( offset & 2 )
      value = Effects->channel_busy ? Effects->StatusYMZ() : 0;
    else
      value = Effects->ReadYMZ();
  } else
    stop();
  return value;
}
//---------------------------------------------------------------------------

uint8 SCORPION4::m68k_read_memory_8(uint address, int cs)
{
  Byte value = 0xff;
  uint offset;

  switch ( cs ) {
    case 1:
      value = rom[address & 0x1fffff];
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 )
        value = ram[offset];
      else if ( offset < 0x10400 )
        value = read_mux1(offset);
      else if ( offset < 0x11400 )
        value = read_mux2(offset, address);
      else
        stop();
      break;
    case 3:
      offset = address - sim.cs_base[2];
      if ( offset < 0x20 ) {
        duart.write_ip(reel.optos & 0x3f);
        if ( RotaryCtl )
          duart.set_ip(((::matrix[15] ^ 1) & 1) << 5);
        value = duart.read(offset >> 1);
      } else if ( offset >= 0x4000 && offset < 0x4020 )
        value = duart2.read((offset & 0x1f) >> 1);
      else
        DataWindow->AddMessage(0xb0, "?? read8 %02x from %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      break;
    case 4:
      offset = address - sim.cs_base[3];
      if ( offset == 0x8000 ) {
        if ( AuxFitted ) {
          note_input = (BitReverse[::matrix[14]] * 2) & 0x0e;
          if ( note_wait == 0 && note_input ) {
            note_code = note_input;
            note_held = true;
            note_wait = NOTE_HELD_CYCLES;
          }
          value = (~note_control & 0x80) | (note_held ? note_code : 0) | 1;
        }
      } else if ( offset == 0xc001 ) {
        if ( RotaryCtl )
          value = rotary_codes[RotaryPos & 3];
        else
          value = reel.optos >> 6;
      } else
        DataWindow->AddMessage(0xb0, "Read BYTE %02x from %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      break;
    default:
      stop();
      break;
  }
  check_read(address, value, m68k_cpu.pc);
  return value;
}
// 6088f4
//---------------------------------------------------------------------------

uint16 SCORPION4::m68k_read_memory_16(uint address, int cs)
{
  Word value = 0;
  uint offset;

  switch ( cs ) {
    case 1:
      value = swap16(*(Word *)(rom + (address & 0x1fffff)));
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 )
        value = swap16(*(Word *)(ram + offset));
      else
        DataWindow->AddMessage(0xb0, "Read WORD %02x from %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      break;
    default:
      DataWindow->AddMessage(0xb0, "Read WORD %02x from %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
      stop();
      break;
  }
  check_read16(address, value, m68k_cpu.pc);
  return value;
}
// 608fe4
//---------------------------------------------------------------------------

uint SCORPION4::m68k_read_memory_32(uint address, int cs)
{
  unsigned int value = 0;
  uint offset;

  switch ( cs ) {
    case 1:
      value = swap32(*(unsigned int *)(rom + (address & 0x1fffff)));
      break;
    case 2:
      offset = address - sim.cs_base[1];
      if ( offset < 0x10000 )
        value = swap32(*(unsigned int *)(ram + offset));
      else
        DataWindow->AddMessage(0xb0, "Read DWORD %02x from %08x(%d) @ %08x", value, offset, cs, m68k_cpu.pc);
      break;
    default:
      DataWindow->AddMessage(0xb0, "Read DWORD %02x from %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
      stop();
      break;
  }
  check_read32(address, value, m68k_cpu.pc);
  return value;
}
// 6090cc
//---------------------------------------------------------------------------

void SCORPION4::padat_updated(uint16 changed, uint16 value)
{
  if ( (Byte)changed )
    if ( reel.write_swapped2(value, 0) )
      system->do_reel();
}
// 6091a4
//---------------------------------------------------------------------------

void SCORPION4::pbdat_updated(uint16 changed, uint16 value)
{
  if ( changed & 0x80 ) {
    seg7.write_lines((value & 0x80) >> 7, 0x100, 1);
    system->do_led_display();
  }
  if ( changed & 0xf00 )
    if ( reel.write_swapped(value >> 8, 2) )
      system->do_reel();
  if ( changed & 0x5000 ) {
    alpha_latch.write(value & 0x4000, value & 0x1000, value & 0x2000);
    if ( changed & 0x4000 ) {
      if ( value & 0x4000 ) {
        display.enable(1);
        display2.enable(1, 0);
      } else if ( has_matrix )
        parent->matrix.state = MS_RESET;
      else {
        if ( display.enable(0) )
          system->do_display();
        if ( display2.enable(0, 0) )
          system->do_display();
      }
    }
    if ( alpha_latch.ready ) {
      alpha_latch.ready = false;
      if ( has_matrix )
        parent->matrix.receive(alpha_latch.data);
      else {
        if ( display.do_char(alpha_latch.data, debugr::cycles) )
          system->do_display();
        if ( display2.do_char(alpha_latch.data) )
          system->do_display();
        alpha_time = debugr::cycles;
      }
    }
  }
}
// 6091cc
//---------------------------------------------------------------------------

void SCORPION4::mbus_start(uint8 device, uint8 rw, bool *ack)
{
  if ( device != 0x12 && device != 0xa2 && device != 0xa8 ) {
    *ack = false;
    DataWindow->AddMessage(0xb0, "MBUS START unknown device %02x %s", device, rw ? "read" : "write");
  }
}
// 609368
//---------------------------------------------------------------------------

// address is the one of the device plus the number of bytes since the start

void SCORPION4::mbus_write(uint8 device, int address, uint8 data)
{
  Word year, month, day;
  Byte pos, chr, sum, x;
  int i;

  switch ( device ) {
    case 0x12:
      if ( address >= 0x12 && address < 0x22 )
        dongle_in[address - 0x12] = data;
      if ( address != 0x21 )
        break;
      memset(dongle_out, 0, sizeof(dongle_out));
      pos = 0;
      for ( i = 0; i < 0x73; i++ ) {
        chr = dongle_in[i < 15 ? i : 15];
        dongle_out[pos] ^= chr;
        x = (dongle_out[pos] >> 1) | (dongle_out[pos] << 7);
        sum = (chr >> 4) | (chr << 4);
        sum += Character[x & 0x0f];
        sum += Character[x >> 4];
        pos = (pos + 1) & 7;
        dongle_out[pos] ^= sum;
      }
      break;
    case 0xa2:
      if ( address == 0xa2 ) {
        rtc_address = data;
        break;
      }
      rtc_used = true;
      switch ( rtc_address ) {
        case 0:
          rtc_control = data;
          break;
        case 1:					// the time is the one of the computer
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
          break;
        case 9:					// year, 1996 when the program does not know it
          Now().DecodeDate(&year, &month, &day);
          rtc[9] = (Byte)(data & 0x7f ? year - 1996 : 0) | (data & 0x80);
          break;
        default:				// v20.1 did not limit the address
          rtc[rtc_address & 0xff] = data;
          break;
      }
      rtc_address++;
      break;
    case 0xa8:
      if ( address == 0xa8 )
        eeprom_address = data << 8;
      else if ( address == 0xa9 )
        eeprom_address = (eeprom_address & 0x1f00) | data;
      else {
        if ( eeprom[eeprom_address & 0x1fff] != data ) {
          eeprom_used = true;
          eeprom[eeprom_address & 0x1fff] = data;
        }
        eeprom_address = (eeprom_address & 0x1fe0) | ((eeprom_address + 1) & 0x1f);
      }
      break;
    default:
      DataWindow->AddMessage(0xb0, "write to device %02x at %04x %02x @ %08x", device, address, data, m68k_cpu.pc);
      break;
  }
}
// 6093b8
//---------------------------------------------------------------------------

void SCORPION4::mbus_read(uint8 device, int address, uint8 *data)
{
  Word hour, minute, second, msec, year, month, day;
  TDateTime now;

  switch ( device ) {
    case 0x12:
      address -= 0x12;
      if ( address >= 0 && address < 8 )
        *data = dongle_out[address];
      else if ( address == 12 )
        *data = 2;
      else if ( address == 13 )
        *data = 0xd7;
      else
        *data = 0;
      break;
    case 0xa2:
      now = Now();
      now.DecodeTime(&hour, &minute, &second, &msec);
      now.DecodeDate(&year, &month, &day);
      switch ( rtc_address ) {
        case 0:
          *data = rtc_control;
          break;
        case 1:
          *data = msec;
          break;
        case 2:
          *data = to_bcd(second);
          break;
        case 3:
          *data = to_bcd(minute);
          break;
        case 4:
          *data = to_bcd(hour);
          break;
        case 5:
          *data = to_bcd(day);
          if ( !(rtc_control & 8) )
            *data |= rtc[9] << 6;
          break;
        case 6:
          *data = to_bcd(month);
          if ( !(rtc_control & 8) )
            *data |= (now.DayOfWeek() - 1) << 5;
          break;
        case 7:
        case 8:
          *data = 0;
          break;
        default:
          *data = rtc[rtc_address & 0xff];
          break;
      }
      rtc_address++;
      break;
    case 0xa8:
      *data = eeprom[eeprom_address & 0x1fff];
      eeprom_address = (eeprom_address + 1) & 0x1fff;
      break;
    default:
      *data = 0xff;
      DataWindow->AddMessage(0xb0, "read from device %02x(%02x) at %04x @ %08x", device, *data, address, m68k_cpu.pc);
      break;
  }
}
// 60964c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateMatrix(void)
{
  while ( matrix.frame_out != matrix.frame_in ) {
    UpdateMatrixs(0x0d, matrix.frames[matrix.frame_out++], MATRIX_BYTES);
    if ( matrix.frame_out >= MATRIX_FRAMES )
      matrix.frame_out = 0;
  }
}
// 6098b8
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateMatrix2(void)
{
  while ( board.frame_out != board.frame_in ) {
    UpdateLedMatrixs(0x24, board.frames[board.frame_out].data,
                     board.frames[board.frame_out].brightness);
    if ( ++board.frame_out >= LEDFRAMES )
      board.frame_out = 0;
  }
}
// 609904
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateDisplay(void)
{
  UpdateDotAlphas(&board.display, 0);
  UpdateDisplays(&board.display2, 0);
}
// 60996c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 609990
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 60999c
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 6099a8
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 6099b4
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 6099c0
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateSEC(void)
{
  TSystem::UpdateSEC(&board.sec);
}
// 6099cc
//---------------------------------------------------------------------------

int __fastcall TSCORPION4::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 6099d8
//---------------------------------------------------------------------------

int SCORPION4::getpc(void)
{
  return m68k_cpu.pc;
}
// 6099e8
//---------------------------------------------------------------------------

int SCORPION4::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
      return 0x8fffff;
    case 1:
      return rom_size;
    case 2:
      return sizeof(ram);
    case 5:
      return sizeof(eeprom);
  }
  return 0;
}
// 6099f4
//---------------------------------------------------------------------------

int SCORPION4::getmemory(unsigned int address, int space, int)
{
  int cs;

  if ( (char)space == 5 )
    return eeprom[address & 0x1fff];
  cs = getcs(address, 0);
  return cs ? m68k_read_memory_8(address, cs) : -1;
}
// 609a24
//---------------------------------------------------------------------------

void SCORPION4::setmemory(int address, Byte value, int)
{
  int cs = getcs(address, 0);

  if ( cs )
    m68k_write_memory_8(address, value, cs);
}
// 609a7c
//---------------------------------------------------------------------------

int SCORPION4::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff);
}
// 609ab0
//---------------------------------------------------------------------------

void SCORPION4::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
  memset(rtc, 0, sizeof(rtc));
  memset(eeprom, 0xff, sizeof(eeprom));
  validator.ClearKeys();
  serial_hopper1.ClearKeys();
  serial_hopper2.ClearKeys();
  memset(Character, 0, sizeof(Character));
  key_address = CharAddr;
}
// 609abc
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::ClearRAM(void)
{
  board.ClearRAM();
}
// 609b44
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::SetState(char state)
{
  board.state = state;
  matrix.state = state;
}
// 609b60
//---------------------------------------------------------------------------

char __fastcall TSCORPION4::GetState(void)
{
  return board.state;
}
// 609b70
//---------------------------------------------------------------------------

// Lamps of the reels: three for each one, in columns 0 to 5 of three groups

bool __fastcall TSCORPION4::AutoLamp(int nbr, int &reel, int &symbol)
{
  int group = nbr >> 4;
  int pos = nbr & 0x0f;

  if ( group < 2 || group > 4 || pos > 5 )
    return false;
  reel = pos / 3 + (group - 2) * 2;
  symbol = pos % 3;
  return true;
}
// 609b78
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::Seta8(int channel)
{
  if ( channel == 0 )
    board.duart2.QueueA(0x85);
  else if ( channel == 1 )
    board.duart2.QueueB(0x85);
}
// 609be0
//---------------------------------------------------------------------------

// A character from a program or device outside, see send_external

void __fastcall TSCORPION4::Setac(int ch, int port, int)
{
  Byte data = ch;

  switch ( (Byte)port ) {
    case 1:
    case 2:
      board.duart2.QueueA(&data, 1);
      break;
    case 3:
      board.duart2.QueueB(&data, 1, 0);
      break;
    case 4:
      board.duart.QueueA(&data, 1);
      break;
  }
}
// 609c04
//---------------------------------------------------------------------------

bool __fastcall TSCORPION4::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 609c68
//---------------------------------------------------------------------------

void rng_device::receive(Byte ch)
{
  if ( ch != 0x20 && ch != 0x47 )
    return;
  data[0] = random(256);
  data[1] = random(256);
  data[2] = ~data[0];
  data[3] = ~data[1];
  count = 4;
  pos = 0;
}
// 5f68ec
//---------------------------------------------------------------------------

Byte rng_device::reply(void)
{
  if ( !count )
    return 0;
  count--;
  return data[pos++];
}
// 5f6930
//---------------------------------------------------------------------------

Byte rng_device::next(void)
{
  Byte ret;

  if ( pos == 0 ) {
    data[0] = 4;
    data[1] = 3;
    data[2] = 2;
    data[3] = 1;
    data[4] = random(256);
    data[5] = random(256);
    data[6] = random(256);
    data[7] = random(256);
    data[8] = 0;
  }
  ret = data[pos++];
  if ( pos == 9 )
    pos = 0;
  return ret;
}
// 5f694c
//---------------------------------------------------------------------------
