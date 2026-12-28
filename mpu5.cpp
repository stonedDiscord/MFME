//---------------------------------------------------------------------------
//	mpu5.cpp
//
//	Barcrest MPU 5
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "mpu5.h"
#include "diag.h"
#include "interface.h"
#include "sample.h"
#include "shared.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

#define MPU5_CLOCK	0x800188
#define NBR_NOTES	49

static const reel_profile mpu5_profile = {				// ac78c4
  { 750000, 1000000, 750000 }, 5, 1,
  { { 3, { 0.2f, -0.25f, 0.0f, 0.0f, 0.0f }, { 60, 40, 0, 0, 0 } },
    { 0, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0 } } }
};

// Sample rates that the DSP can play, a semitone apart, and their codes

static const int note_frequencies[NBR_NOTES] = {		// ac7800
  2000, 2118, 2244, 2378, 2519, 2669, 2828, 2996, 3174, 3363,
  3563, 3775, 4000, 4237, 4489, 4756, 5039, 5339, 5656, 5993,
  6349, 6727, 7127, 7550, 8000, 8475, 8979, 9513, 10079, 10678,
  11313, 11986, 12699, 13454, 14254, 15101, 16000, 16951, 17959, 19027,
  20158, 21357, 22627, 23972, 25398, 26908, 28508, 30203, 32000
};
static const Byte note_codes[NBR_NOTES] = {				// ac7968
  0x0f, 0x0e, 0x0d, 0x0c, 0x0c, 0x0b, 0x0a, 0x0a, 0x09, 0x09, 0x08, 0x08,
  0x07, 0x1e, 0x06, 0x1c, 0x1c, 0x05, 0x1a, 0x2f, 0x04, 0x2d, 0x18, 0x2c,
  0x03, 0x3e, 0x16, 0x29, 0x4f, 0x02, 0x4d, 0x27, 0x14, 0x4b, 0x38, 0x6e,
  0x01, 0x7e, 0x8f, 0x24, 0x47, 0x12, 0x69, 0x23, 0x34, 0xac, 0x78, 0xef,
  0x00
};
static int frequencies[0x100];							// b70f20
//---------------------------------------------------------------------------

static void print(const char *format, ...)
{
  va_list args;

  va_start(args, format);
  vsprintf(buffer, format, args);
  va_end(args);
  DataWindow->AddMessage(buffer, 0xb0);
}
//---------------------------------------------------------------------------

static bool is_compare(const Byte *ptr)
{
  return ptr[0] == 0xb0 && ( ptr[1] == 0x92 || ptr[1] == 0x94 || ptr[1] == 0x95 );
}
//---------------------------------------------------------------------------

// Memory is big endian

static inline Byte get8(const Byte *ptr)
{
  return *ptr;
}

static inline Word get16(const Byte *ptr)
{
  return ( ptr[0] << 8 ) | ptr[1];
}

static inline unsigned int get32(const Byte *ptr)
{
  return ( ptr[0] << 24 ) | ( ptr[1] << 16 ) | ( ptr[2] << 8 ) | ptr[3];
}

static inline void put8(Byte *ptr, Byte value)
{
  *ptr = value;
}

static inline void put16(Byte *ptr, Word value)
{
  ptr[0] = value >> 8;
  ptr[1] = value;
}

static inline void put32(Byte *ptr, unsigned int value)
{
  put16(ptr, value >> 16);
  put16(ptr + 2, value);
}
//---------------------------------------------------------------------------

__fastcall TMPU5::TMPU5(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL), board(this)
{
  int i;

  board_type = BARCREST_MPU5;
  has_debugger = BARCREST_MPU5;
  SetProcess(&board, NULL);
  board.debugr::clock = MPU5_CLOCK;
  board.reel.parent = this;
  board.reel.set_profile(&mpu5_profile);
  SetCoinTimes(10, 100, 25, 0);
  SetNoteTimes(11, 100, 5, 0);
  board.duart.OnTransmit[0] = board.duart_transmitA;
  board.duart.OnTransmit[1] = board.duart_transmitB;
  board.serial.OnTransmitA = board.serial_transmitA;
  board.serial.OnTransmitB = board.serial_transmitB;
  board.serial.OnOutput = board.serial_output;
  board.pak.OnTransmit = board.pak_transmit;
  board.pak.set_clock(board.debugr::clock);
  memset(frequencies, 0, sizeof(frequencies));
  board.ram_type = ExtendedRAM;
  for ( i = 0; i < NBR_NOTES; i++ )
    frequencies[note_codes[i]] = note_frequencies[i];
}
// 5cb0e8
//---------------------------------------------------------------------------

int __fastcall TMPU5::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5cb374
//---------------------------------------------------------------------------

void __fastcall TMPU5::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, ExtendedRAM ? 0x20000 : 0x10000, NULL, 0, "ram");
}
// 5cb384
//---------------------------------------------------------------------------

void __fastcall TMPU5::InitReels(bool state)
{
  SetReels(&board.reel, NBR_REELS, 0, -1);
  if ( state )
    do_autolamp();
}
// 5cb444
//---------------------------------------------------------------------------

// The lamps behind the reels, three for each one
bool __fastcall TMPU5::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( nbr >= 0x1e0 && nbr < 0x210 ) {
    nbr -= 0x1e0;
    reel = nbr & 7;
    if ( reel < 5 ) {
      symbol = nbr >> 3;
      if ( symbol > 2 ) {
        symbol -= 3;
        reel += 5;
      }
      if ( symbol < 3 )
        return true;
    }
  }
  return false;
}
// 5cb470
//---------------------------------------------------------------------------

int __fastcall TMPU5::load_roms(void)
{
  board.rom_size = LoadPairs(ROMList, board.rom, 0x80000, false, 0, 0, 0);
  Effects->LoadMPU5(board.rom, board.rom_size);
  board.pic_code = 0;
  if ( PICCode[0] == 0 )
    find_pic_code();
  return board.rom_size;
}
// 5cb4c4
//---------------------------------------------------------------------------

// The program reads a code from the PIC and compares it with cmp.l (An),D0.
// Find that instruction behind the text "OLD ", the code is read when it is
// executed.

void TMPU5::find_pic_code(void)
{
  const Byte *rom = board.rom;
  const Byte *ptr;
  int         tries = 0;
  int         found = 0;
  Word        last = 0;

  print("Searching for PIC code");
  for ( ptr = rom; ptr - rom < board.rom_size; ptr++ )
    if ( memcmp(ptr, "OLD ", 4) == 0 )
      break;
  if ( ptr - rom < board.rom_size ) {
    ptr += 3;
    do {
      ptr++;
      while ( tries < 100 && !is_compare(ptr) ) {
        ptr++;
        tries++;
      }
      if ( ptr[0] + ptr[1] * 256 != last ) {
        last = ptr[0] + ptr[1] * 256;
        found++;
      }
    } while ( found < 2 );
    if ( tries < 100 && is_compare(ptr) ) {
      board.pic_code = ptr - rom;
      PICType = 1;
      print("PIC code Found @ %08x", board.pic_code);
    }
  }
  if ( board.pic_code == 0 )
    print("PIC code Not Found");
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::load_ram(void)
{
  LoadRAM("ram", board.ram, ExtendedRAM ? 0x20000 : 0x10000, NULL, 0, true);
}
// 5cb670
//---------------------------------------------------------------------------

MPU5::MPU5(TSystem *Aparent)
  : hopper1(0), hopper2(1),
    serial_hopper1(Aparent, HOPPER_ADDRESS), serial_hopper2(Aparent, HOPPER_ADDRESS + 1),
    coin_mech(Aparent, COIN_MECH_ADDRESS), validator(Aparent, VALIDATOR_ADDRESS)
{
  for ( int i = 0; i < NBR_BARBUS; i++ ) {
    lamp_boards[i] = NULL;
    reel_boards[i] = NULL;
  }
  parent = Aparent;
  next_lamp = 0x40;
  power_fail = false;
}
// 5cb6b4
//---------------------------------------------------------------------------

MPU5::~MPU5()
{
  remove_boards(false);
}
// 5cb8ac
//---------------------------------------------------------------------------

void MPU5::remove_boards(bool redraw)
{
  for ( int i = 0; i < NBR_BARBUS; i++ ) {
    if ( lamp_boards[i] ) {
      if ( redraw )
        lamp_boards[i]->HardReset();
      delete lamp_boards[i];
      lamp_boards[i] = NULL;
    }
    if ( reel_boards[i] ) {
      if ( redraw )
        reel_boards[i]->HardReset();
      delete reel_boards[i];
      reel_boards[i] = NULL;
    }
  }
  next_lamp = 0x40;
}
// 5cb980
//---------------------------------------------------------------------------

void MPU5::reset_displays(void)
{
  for ( int i = 1; i < 4; i++ ) {
    display[i].reset(0);
    display[i].enabled = true;
  }
  display[0].reset(200000);
  display[0].enabled = true;
  parent->do_display();
}
//---------------------------------------------------------------------------

void MPU5::hard_reset(Byte mode)
{
  if ( mode == 3 ) {
    serial_hopper1.LoadKeys();
    serial_hopper2.LoadKeys();
    coin_mech.LoadKeys();
    validator.LoadKeys();
  }
  if ( ram_type != ExtendedRAM ) {		// The first half is not used by the 64K board
    if ( ExtendedRAM ) {
      memcpy(ram + 0x10000, ram, 0x10000);
      memset(ram, 0, 0x10000);
    } else {
      memcpy(ram, ram + 0x10000, 0x10000);
      memset(ram + 0x10000, 0, 0x10000);
    }
    ram_type = ExtendedRAM;
  }
  ram_mask = ExtendedRAM ? 0x1ffff : 0xffff;
  refresh = 0;
  tick_timer = 0;
  mc68340::reset();
  sim40.portb_in = 1;
  meter.reset();
  sim40.porta_in = 0xff;
  reset_displays();
  duart.reset(1);
  duart.set_clock(debugr::clock);
  pak.reset();
  hopper1.reset();
  hopper2.reset();
  sec.reset(0);
  parent->do_sec();
  if ( lamp.reset(true) )
    parent->do_lamp();
  if ( seg7.reset(true) )
    parent->do_led_display();
  serial_hopper1.Reset(2796333, false);
  serial_hopper2.Reset(2796333, false);
  coin_mech.Reset(false);
  validator.Reset(false);
  asic.reset();
  pic.reset();
  current_sense = 0;
  matrix[10] = 0;
  dsp_skip = 0;
  unk11a7fbc = 0;
  reel_time = 0;
  unk11a7fc4 = 6;
  Effects->StopAllMPU5();
  strobe_on = false;
  remove_boards(true);
  Barbus::ResetReceiver();
}
// 5cba64
//---------------------------------------------------------------------------

void __fastcall TMPU5::hard_reset(void)
{
  board.hard_reset(1);
}
// 5cbd00
//---------------------------------------------------------------------------

void __fastcall TMPU5::Insert8c(int value)
{
  board.validator.Insert(value);
}
// 5cbd1c
//---------------------------------------------------------------------------

bool __fastcall TMPU5::Insert90(int value)
{
  board.coin_mech.Insert(value);
  return true;
}
// 5cbd28
//---------------------------------------------------------------------------

bool __fastcall TMPU5::Get9c(int value)
{
  if ( ( value >= 0x1e && value <= 0x20 ) || value == 0x32 )
    return board.validator.ready && !unkd4;
  return value >= 0x2f && value <= 0x31 && !unkd4;
}
// 5cbd38
//---------------------------------------------------------------------------

Byte __fastcall TMPU5::Geta4(void)
{
  return !( board.sim40.porta_out & 1 ) || board.validator.HasEscrow() ? 2 : 0;
}
// 5cbd80
//---------------------------------------------------------------------------

bool __fastcall TMPU5::Get98(int value)
{
  if ( ( value >= 0x1e && value <= 0x20 ) || value == 0x32 )
    return board.validator.note_present;
  return value >= 0x2f && value <= 0x31;
}
// 5cbda0
//---------------------------------------------------------------------------

// Run the reel boards and give them the optos

void MPU5::update_reels(void)
{
  barbus_reel *ptr;
  reel_t      *rptr;
  bool         changed = false;
  Byte         mask;

  for ( int unit = 0; unit < NBR_REEL5; unit++ ) {
    Reel5 *board = reel_boards[unit];
    if ( !board || !board->Run() )
      continue;
    for ( int i = 0; i < board->count; i++ ) {
      ptr = board->reel[i];
      if ( !ptr->changed )
        continue;
      rptr = &reel.reel[unit * 5 + i];
      changed |= reel.write_nibble(ptr->ramp, unit * 5 + i);
      mask = 8 << i;
      if ( ( rptr->pos < 3 || rptr->pos > rptr->steps - 2 ) &&
           ( reel.opto_mask & ( 1 << ( unit * 5 + i ) ) ) ) {
        ptr->opto = true;
        board->opto &= ~mask;
        board->last_opto |= mask;
      } else {
        ptr->opto = false;
        board->opto |= mask;
      }
    }
  }
  if ( reel.active ) {
    changed |= reel.update();
    if ( changed )
      parent->do_reel();
  }
}
//---------------------------------------------------------------------------

// The program is about to compare the code of the PIC. Take the one it has read
// and make it match.

void MPU5::find_code(void)
{
  int reg = -1;

  if ( rom[pic_code] == 0xb0 )
    switch ( rom[pic_code + 1] ) {
      case 0x92: reg = 2; break;
      case 0x94: reg = 4; break;
      case 0x95: reg = 5; break;
    }
  if ( reg >= 0 ) {
    PICCode[0] = m68k_cpu.dr[0] >> 24;
    PICCode[1] = m68k_cpu.dr[0] >> 16;
    PICCode[2] = m68k_cpu.dr[0] >> 8;
    PICCode[3] = m68k_cpu.dr[0];
    write_block(m68k_cpu.ar[reg], (const Byte *)PICCode, 4);
    PICCode[4] = 0;
    parent->do_pak();
    print("PIC code: %s", PICCode);
  } else
    print("Couldn't determine PIC code", m68k_cpu.pc);
  pic_code = 0;
}
//---------------------------------------------------------------------------

int MPU5::execute(void)
{
  int  time;
  Byte ch;

  if ( tick_timer >= 20000 ) {
    if ( meter.update() )
      parent->do_meter();
    pic.update(cycles);
    if ( Barbus::Tick() )
      state = MS_EXECUTE_BP;
    tick_timer -= 20000;
  }
  if ( reel_time >= 20000 ) {
    reel_time -= 20000;
    update_reels();
  }

  trace_ptr->pc = m68k_cpu.pc;
  if ( m68k_cpu.pc == pic_code )
    find_code();
  if ( clock_changed ) {
    DataWindow->AddMessage(0xb0, "Clock changed %d -> %d", debugr::clock, mc68340::clock);
    set_clock(mc68340::clock);
    duart.set_clock(debugr::clock);
    serial.clock_changed();
    clock_changed = false;
  }

  time = mc68340::execute();
  reel_time += time;
  refresh += time;
  tick_timer += time;
  hopper_timer += time;
  if ( display[0].countdown > 0 ) {
    display[0].countdown -= time;
    if ( display[0].countdown <= 0 )
      if ( display[0].update(true) )
        parent->do_display();
  }
  if ( coin_mech.inhibit_changed ) {
    coin_mech.inhibit_changed = false;
    if ( lamp.write_lines(coin_mech.shown_inhibit, 0x240, 16) )
      parent->do_lamp();
  }
  if ( validator.inhibit_changed ) {
    validator.inhibit_changed = false;
    if ( lamp.write_lines(validator.shown_inhibit, 0x210, 16) )
      parent->do_lamp();
  }

  if ( sim40.watchdog_expired && ( sim40.sim40.reg.sypcr & 0x40 ) ) {
    state = MS_RESET;
    sim40.sim40.reg.rsr = 0x20;
    print("Watchdog Reset @ %08x", m68k_cpu.pc);
    return time;
  }

  if ( trace_on )
    memcpy((Byte *)trace_ptr + 8, m68k_cpu.dr, 0x40);
  if ( duart.active )
    duart.tick(time);
  if ( pak.timer )
    pak.tick(time);
  if ( duart.isr & duart.imr )
    sim40.ext_signal_interrupt(IRQType * 2 + 3, duart.ivr);
  if ( hopper_timer > 0x4082 ) {
    hopper_timer -= 0x4083;
    hopper1.update();
    hopper2.update();
  }
  if ( ccTalk::ready_devices && duart.rx_timer[1] == 0 )
    if ( ccTalk::Transmit(ch) )
      duart.QueueB(ch);
  if ( ccTalk::busy_devices || ccTalk::event_devices )
    ccTalk::UpdateAll(time);
  if ( execute_list.count )
    check_execute(m68k_cpu.pc, 0);
  return time;
}
// 5cbdc8
//---------------------------------------------------------------------------

void __fastcall MPU5::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    duart.QueueA(data);
}
// 5cc444
//---------------------------------------------------------------------------

void __fastcall MPU5::duart_transmitA(Byte data)
{
  pak.receive(data, cycles);
  if ( DatapakPort == 2 )
    duart.QueueA(data);
}
// 5cc458
//---------------------------------------------------------------------------

// The ccTalk bus is a single wire, so everything comes back
void __fastcall MPU5::duart_transmitB(Byte data)
{
  if ( ExternalSerial == 0 ) {
    ccTalk::Receive(data, cycles, 0);
    duart.ReceiveCharB(data);
    duart.DelayB(20);
  }
}
// 5cc48c
//---------------------------------------------------------------------------

void __fastcall MPU5::serial_transmitA(Byte data)
{
  if ( Barbus::Receive(data) )
    message(Barbus::rx_buffer, Barbus::received);
}
// 5cc4cc
//---------------------------------------------------------------------------

void __fastcall MPU5::serial_transmitB(Byte data)
{
  switch ( ExternalSerial ) {
    case 0:
      if ( DatapakPort == 2 )
        serial.receiveB(data);
      break;
    case 1:
      system->SendExternal(11, data, serial.tx_baudB);
      break;
    default:
      system->SendExternal2(11, data, serial.tx_baudB);
      break;
  }
}
// 5cc4f0
//---------------------------------------------------------------------------

void __fastcall MPU5::serial_output(Byte, Byte)
{
}
// 5cdcd0
//---------------------------------------------------------------------------

void MPU5::reset_peripherals(void)
{
  print("CPU Reset @ %08x", m68k_cpu.pc);
  sim40.sim40.reg.rsr = 2;
  duart.reset(1);
  duart.set_clock(debugr::clock);
  hopper1.reset();
  hopper2.reset();
  asic.reset();
  pic.reset();
  if ( lamp.reset(true) )
    parent->do_lamp();
  if ( seg7.reset(true) )
    parent->do_led_display();
  reset_displays();
}
// 5cc548
//---------------------------------------------------------------------------

void MPU5::trace_text(const trace_t *ptr, char *text)
{
  const unsigned int *regs = (const unsigned int *)ptr + 2;
  char  buff[500];

  strncat(text, "                                                       ",
          0x42 - strlen(text));
  sprintf(buff, "DO %08x D1 %08x D2 %08x D3 %08x D4 %08x D5 %08x D6 %08x D7 %08x "
                "A0 %08X A1 %08X A2 %08X A3 %08X A4 %08x A5 %08x A6 %08X A7 %08X",
          regs[0], regs[1], regs[2], regs[3], regs[4], regs[5], regs[6], regs[7],
          regs[8], regs[9], regs[10], regs[11], regs[12], regs[13], regs[14], regs[15]);
  strcat(text, buff);
}
// 5cc658
//---------------------------------------------------------------------------

bool MPU5::dma_busy(int channel)
{
  return channel || ( serial.op & 0x40 );
}
// 5cc6f4
//---------------------------------------------------------------------------

void MPU5::porta_write(uint8 value)
{
  aux = value;
  if ( lamp.write_lines(value, 0x220, 8) )
    parent->do_lamp();
}
// 5cc708
//---------------------------------------------------------------------------

uint8 MPU5::porta_read(void)
{
  Byte value = ~matrix[11];

  if ( value != 0xff )
    print("Note Acc %02x", value);
  return value;
}
// 5cc73c
//---------------------------------------------------------------------------

uint8 MPU5::ip_read(void)
{
  Byte value = power_fail ? 0 : 1;

  if ( DatapakPort == 2 && !( serial.op & 2 ) )
    value |= 2;
  return value;
}
// 5cdcd8
//---------------------------------------------------------------------------

// A message on the Barbus. The boards are fitted when they are addressed.
void MPU5::message(Byte *ptr, Byte length)
{
  int  unit = ( ptr[1] >> 1 ) & 7;
  Byte reply = 0;

  switch ( ptr[1] >> 4 ) {

    case 0:
      if ( !lamp_boards[unit] ) {
        if ( Mux5Absent && Mux5Absent == unit )
          break;
        lamp_boards[unit] = new Mux5(unit, Mux5Type, next_lamp, parent,
                                     &lamp, &seg7, &display[1]);
        next_lamp += Mux5Type ? 0xc0 : 0x80;
      }
      reply = lamp_boards[unit]->Process(ptr, length);
      break;

    case 1:
      if ( !reel_boards[unit] )
        reel_boards[unit] = new Reel5(unit, parent, &lamp);
      reply = reel_boards[unit]->Process(ptr, length);
      break;

    case 0x0f:		// All of them
      Barbus::Send(ptr[1] & 0x0f, ptr, length);
      break;
  }
  if ( reply )
    serial.SendMessageA(ptr, reply, true);
}
// 5cc77c
//---------------------------------------------------------------------------

// RAM is repeated, but the base address of the chip select need not be a multiple
// of its size

unsigned int MPU5::ram_offset(unsigned int address, int cs)
{
  return ( address - ( ~ram_mask & sim40.cs_base[cs - 1] ) ) & ram_mask;
}
//---------------------------------------------------------------------------

void MPU5::error(void)
{
  if ( errors )
    state = MS_EXECUTE_BP;
}
//---------------------------------------------------------------------------

uint8 MPU5::m68k_read_immediate_8(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return get8(&rom[address & 0x7fffff]);
    case 4:
      return get8(&ram[ram_offset(address, cs)]);
  }
  print("Read (BYTE) from %d %d", address, cs);
  error();
  return 0;
}
// 5cc94c
//---------------------------------------------------------------------------

uint16 MPU5::m68k_read_immediate_16(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return get16(&rom[address & 0x7fffff]);
    case 4:
      return get16(&ram[ram_offset(address, cs)]);
  }
  print("Read (WORD) from %d %d", address, cs);
  error();
  return 0;
}
// 5cc9bc
//---------------------------------------------------------------------------

uint MPU5::m68k_read_immediate_32(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return get32(&rom[address & 0x7fffff]);
    case 3:
    case 4:
      return get32(&ram[ram_offset(address, cs)]);
  }
  print("Read (DWORD) from %d %d", address, cs);
  error();
  return 0;
}
// 5cca58
//---------------------------------------------------------------------------

uint16 MPU5::m68k_read_instruction(uint address, int cs)
{
  switch ( cs ) {
    case 1:
      return get16(&rom[address & 0x7fffff]);
    case 3:
    case 4:
      return get16(&ram[ram_offset(address, cs)]);
  }
  error();
  return 0;
}
// 5ccb18
//---------------------------------------------------------------------------

void MPU5::write_duart(unsigned int offset, Byte value)
{
  Byte changed;

  duart.write(offset, value);
  changed = duart.op_changed;
  if ( changed & 0x0f ) {
    lamp.write_lines(~duart.op, 0x230, 4);
    parent->do_lamp();
  }
  if ( HopperMPU5 != 4 && HopperMPU5 != 7 ) {
    if ( changed & 1 )
      hopper1.motordrive(~duart.op & 1);
    if ( changed & 4 )
      hopper2.motordrive(~duart.op & 4);
  }
  if ( changed & 0x10 )
    print("Aux strobe %d Aux %d @ %08x", duart.op & 0x10, aux, m68k_cpu.pc);
  if ( changed & 0x20 )
    display[0].set_enable(duart.op & 0x20, duart.op & 0x40);
  if ( changed & 0x40 )
    if ( display[0].write_clock(duart.op & 0x40, duart.op & 0x80, cycles) )
      parent->do_display();
}
//---------------------------------------------------------------------------

void MPU5::write_asic(unsigned int offset, Byte value)
{
  asic.write(offset, value);
  if ( asic.highside_written || asic.lowside_changed ) {
    strobe_time = cycles;
    if ( asic.lowselect ) {
      column = asic.lowselect - 1;
      if ( lamp.strobe8[0].write_overscan(column, asic.highside, cycles, 1) )
        parent->do_lamp();
      strobe_on = true;
    } else if ( strobe_on ) {
      if ( lamp.strobe8[0].write_overscan(-1, 0, cycles, 1) )
        parent->do_lamp();
      strobe_on = false;
    }
  }
  if ( asic.lowside_changed && asic.lowselect && asic.update_leds() )
    if ( seg7.write_rows(asic.leds, ~asic.lowside, asic.lowselect - 1) )
      parent->do_led_display();
  if ( asic.dsp_command ) {
    switch ( asic.dsp_state ) {
      case 0:
        asic.dsp_result = 0x99;
        asic.dsp_state = 1;
        break;
      case 1:
        asic.dsp_result = 0x99;
        asic.dsp_state = 2;
        break;
      case 2:
        asic.dsp_result = dsp_message();
        break;
    }
    asic.dsp_command = false;
  }
  if ( asic.status_led_changed ) {
    asic.status_led_changed = false;
    system->do_status();
  }
  if ( asic.meters_changed ) {
    if ( !SECFitted )
      meter.write(asic.meters);
    else if ( asic.meters_changed & 6 ) {
      sec.enable(~asic.meters & 4);
      sec.write(~asic.meters & 1, ~asic.meters & 2, cycles);
      if ( sec.updated )
        system->do_sec();
    }
  }
  if ( asic.coin_changed )
    if ( lamp.write_lines(asic.coin, 0x228, 8) )
      system->do_lamp();
}
//---------------------------------------------------------------------------

void MPU5::m68k_write_memory_8(uint address, uint8 value, int cs)
{
  unsigned int offset;

  check_write(address, value, 0);
  switch ( cs ) {

    case 1:
      error();
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xd0:
          pic.write(offset, value, cycles);
          if ( PICType )
            num_clks += 250;
          break;
        case 0xe0:
          write_duart(offset & 0x0f, value);
          break;
        case 0xf0:
          write_asic(offset & 0x0f, value);
          break;
        default:
          print("Write BYTE to IO %d(%d)\n", offset, cs);
          break;
      }
      break;

    case 3:
    case 4:
      put8(&ram[ram_offset(address, cs)], value);
      break;

    case 8:
      break;

    default:
      print("Write BYTE %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.ppc);
      error();
      break;
  }
}
// 5ccbbc
//---------------------------------------------------------------------------

void MPU5::m68k_write_memory_16(uint address, uint16 value, int cs)
{
  unsigned int offset;

  check_write16(address, value, 0);
  switch ( cs ) {

    case 1:
      error();
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xd0:
          pic.write(offset, value, cycles);
          if ( PICType )
            num_clks += 250;
          break;
        case 0xf0:
          asic.write16(offset & 0x0f, value);
          if ( asic.status_led_changed ) {
            asic.status_led_changed = false;
            system->do_status();
          } else
            print("Write WORD to ASIC %02x %04x(%d)\n", offset & 0x0f, value, cs);
          break;
        default:
          print("Write WORD to IO %d %d\n", offset, cs);
          break;
      }
      break;

    case 3:
    case 4:
      put16(&ram[ram_offset(address, cs)], value);
      break;

    case 8:
      break;

    default:
      print("Write WORD %04x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.ppc);
      error();
      break;
  }
}
// 5cd0cc
//---------------------------------------------------------------------------

void MPU5::m68k_write_memory_32(uint address, uint value, int cs)
{
  unsigned int offset;

  check_write32(address, value, 0);
  switch ( cs ) {

    case 1:
      error();
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xf0:
          asic.write32(offset & 0x0f, value);
          if ( asic.status_led_changed ) {
            asic.status_led_changed = false;
            system->do_status();
          } else
            print("Write DWORD to ASIC %02x %08x(%d)\n", offset & 0x0f, value, cs);
          break;
        default:
          print("Write DWORD to IO %d %d\n", offset, cs);
          break;
      }
      break;

    case 3:
    case 4:
      put32(&ram[ram_offset(address, cs)], value);
      break;

    case 8:
      break;

    default:
      print("Write DWORD %08x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.ppc);
      error();
      break;
  }
}
// 5cd2d4
//---------------------------------------------------------------------------

Byte MPU5::read_duart(unsigned int offset)
{
  Byte ip = 0;

  if ( DIP1 & ( 0x100 >> asic.lowselect ) )
    ip |= 1;
  if ( SECFitted ? !sec.readdata(0) : asic.meters != 0 )	// METER_SENSE
    ip |= 0x10;
  if ( ( duart.op & 0x0f ) != 0x0f )						// PAYING
    ip |= 0x20;
  if ( !AuxFitted )
    ip |= 6;
  if ( DatapakPort == 2 )
    ip &= ~( ( matrix[12] & 3 ) * 2 );
  if ( offset == 0x0d || offset == 4 )						// LAMP_SENSE
    if ( asic.highside && asic.lowselect && !AutoLampTest )
      if ( lamp.pulsed(asic.highside, asic.lowselect) )
        ip |= 8;
  duart.write_ip(ip);
  return duart.read(offset);
}
//---------------------------------------------------------------------------

// The optos of the hoppers, HopperMPU5 selects how they are wired

void MPU5::read_optos(void)
{
  switch ( HopperMPU5 ) {
    case 0:
      asic.pin = hopper1.optoread(1, duart.op & 2);
      break;
    case 1:
      asic.pin = 3 - hopper1.optoread2(1, 0) - hopper1.optoread(2, 0);
      break;
    case 2:
      asic.pin = hopper1.optoread(1, duart.op & 2) + hopper2.optoread(4, duart.op & 8);
      break;
    case 3:
      asic.pin = hopper1.optoread(1, 0);
      break;
    case 4:
      asic.pin = 0x0f;
      break;
    case 5:
      asic.pin = hopper1.optoread(1, duart.op & 2) | 0x0e;
      break;
    case 6:
      asic.pin = hopper1.optoread(1, duart.op & 2) + hopper2.optoread(8, duart.op & 8);
      break;
    case 7:
      asic.pin = ~matrix[13] & 0x0f;
      break;
  }
}
//---------------------------------------------------------------------------

uint8 MPU5::m68k_read_memory_8(uint address, int cs)
{
  Byte value = 0;
  unsigned int offset;

  switch ( cs ) {

    case 1:
      value = get8(&rom[address & 0x7fffff]);
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xd0:
          value = pic.read(offset);
          if ( PICType )
            num_clks += 250;
          break;
        case 0xe0:
          value = read_duart(offset & 0x0f);
          break;
        case 0xf0:
          read_optos();
          value = asic.read(offset & 0x0f);
          break;
        default:
          if ( !no_breakpoints )
            print("Read BYTE from IO %d @ %08x", offset, m68k_cpu.pc);
          error();
          break;
      }
      break;

    case 3:
    case 4:
      value = get8(&ram[ram_offset(address, cs)]);
      break;

    default:
      print("Read BYTE from %08x(%d) @ %08x\n", address, cs, m68k_cpu.pc);
      value = 0xff;
      error();
      break;
  }
  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 5cd494
//---------------------------------------------------------------------------

uint16 MPU5::m68k_read_memory_16(uint address, int cs)
{
  Word value = 0;
  unsigned int offset;

  switch ( cs ) {

    case 1:
      value = get16(&rom[address & 0x7fffff]);
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xd0:
          value = pic.read(offset);
          if ( PICType )
            num_clks += 250;
          break;
        case 0xf0:
          value = asic.read16(offset & 0x0f);
          break;
        default:
          print("Read WORD from IO %d %d\n", offset, cs);
          break;
      }
      break;

    case 3:
    case 4:
      value = get16(&ram[ram_offset(address, cs)]);
      break;

    default:
      print("Read WORD from %08x(%d) @ %08x\n", address, cs, m68k_cpu.ppc);
      value = cs;
      error();
      break;
  }
  if ( read_list.count )
    check_read16(address, value, 0);
  return value;
}
// 5cd880
//---------------------------------------------------------------------------

uint MPU5::m68k_read_memory_32(uint address, int cs)
{
  unsigned int value = 0;
  unsigned int offset;

  switch ( cs ) {

    case 1:
      value = get32(&rom[address & 0x7fffff]);
      break;

    case 2:
      offset = address - sim40.cs_base[1];
      switch ( offset & 0xf0 ) {
        case 0xf0:
          value = asic.read32(offset & 0x0f);
          break;
        default:
          print("Read DWORD from IO %d %d\n", offset, cs);
          break;
      }
      break;

    case 3:
    case 4:
      value = get32(&ram[ram_offset(address, cs)]);
      break;

    default:
      print("Read DWORD from %d(%d) @ %08x\n", address, cs, m68k_cpu.pc);
      value = cs;
      error();
      break;
  }
  if ( read_list.count )
    check_read32(address, value, 0);
  return value;
}
// 5cda1c
//---------------------------------------------------------------------------

// As in v20.1 the ROM is read when no chip select matches, not with that of the
// ROM. v20.1 does not limit the address.

void MPU5::read_block(unsigned int address, Byte *ptr, int size)
{
  int cs = sim40.getcs(address, 0);

  switch ( cs ) {
    case 0:
      memcpy(ptr, &rom[address & 0x7fffff], size);
      break;
    case 3:
    case 4:
      memcpy(ptr, &ram[ram_offset(address, cs)], size);
      break;
    default:
      print("No CS for Read address %08x @ %08x\n", address, m68k_cpu.pc);
      break;
  }
}
// 5cdb78
//---------------------------------------------------------------------------

void MPU5::write_block(unsigned int address, const Byte *ptr, int size)
{
  if ( sim40.getcs(address, 0) == 4 )
    memcpy(&ram[ram_offset(address, 4)], ptr, size);
  else
    print("No CS for Write address %08x @ %08x\n", address, m68k_cpu.pc);
}
// 5cdc48
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateDisplay(void)
{
  UpdateDisplays(board.display, 4, -1);
}
// 5cdd00
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateStatus(void)
{
  TSystem::UpdateStatus(board.asic.status_led);
}
// 5cdd18
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5cdd24
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5cdd30
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5cdd3c
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 5cdd48
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5cdd54
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateSEC(void)
{
  TSystem::UpdateSEC(&board.sec);
}
// 5cdd60
//---------------------------------------------------------------------------

int MPU5::getpc(void)
{
  return m68k_cpu.pc;
}
// 5cdd6c
//---------------------------------------------------------------------------

int MPU5::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
      return -1;
    case 1:
      return rom_size;
    case 2:
      return ExtendedRAM ? 0x20000 : 0x10000;
  }
  return 0;
}
// 5cdd74
//---------------------------------------------------------------------------

int MPU5::getmemory(unsigned int address, int space, int)
{
  int cs = 0;

  switch ( (char)space ) {
    case 0:
      cs = sim40.getcs(address, 0);
      break;
    case 1:
      cs = 1;
      break;
    case 2:
      return address < 0x20000 ? ram[address] : -1;
  }
  if ( cs == 0 )
    return -1;
  return m68k_read_memory_8(address, cs);
}
// 5cdda4
//---------------------------------------------------------------------------

void MPU5::setmemory(int address, Byte value, int)
{
  int cs = sim40.getcs(address, 0);

  if ( cs )
    m68k_write_memory_8(address, value, cs);
}
// 5cde20
//---------------------------------------------------------------------------

int MPU5::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff);
}
// 5cde58
//---------------------------------------------------------------------------

void MPU5::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
  ccTalk::ResetAddresses();
  validator.ClearKeys();
  coin_mech.ClearKeys();
  serial_hopper1.ClearKeys();
  serial_hopper2.ClearKeys();
}
// 5cde64
//---------------------------------------------------------------------------

void __fastcall TMPU5::ClearRAM(void)
{
  board.ClearRAM();
}
// 5cdeb0
//---------------------------------------------------------------------------

int MPU5::getstack(void)
{
  return m68k_cpu.ar[7] ? (int)m68k_cpu.ar[7] : getstacktop();
}
// 5cdecc
//---------------------------------------------------------------------------

int MPU5::getstacktop(void)
{
  return 0xfffffd9e;
}
// 5cdee8
//---------------------------------------------------------------------------

void __fastcall TMPU5::SetState(char state)
{
  board.sim40.sim40.reg.rsr = 0x40;
  board.state = state;
}
// 5cdef0
//---------------------------------------------------------------------------

char __fastcall TMPU5::GetState(void)
{
  return board.state;
}
// 5cdf00
//---------------------------------------------------------------------------

// Let the program see the power fail before we stop
bool __fastcall TMPU5::CanTerminate(void)
{
  board.power_fail = true;
  board.time_to_live = 2;
  return false;
}
// 5cdf08
//---------------------------------------------------------------------------

// A command for the sound DSP, the program leaves its address in a vector.
// v20.1 does not check the channel.
Byte MPU5::dsp_message(void)
{
  unsigned int address = m68k_cpu.vbr + 0x5c;
  int  channel;
  Byte result = 0;

  address = m68k_read_immediate_32(address, sim40.getcs(address, 0));
  read_block(address, dsp_data, 0x12);
  channel = dsp_data[0] >> 5;
  asic.dsp_last = dsp_data[0];
  if ( dsp_skip ) {
    dsp_skip--;
    return 3;
  }
  switch ( dsp_data[0] & 0x1f ) {

    case 0:
      result = 0x99;
      break;

    case 1:			// Play a sample
    case 2:
      asic.init = false;
      if ( channel < NBR_VOICES ) {
        if ( ( dsp_data[0] & 0x1f ) == 2 )
          play_time[channel] = cycles;
        Effects->PlayMPU5(get32(&dsp_data[2]), channel, left[channel], right[channel],
                          frequency[channel]);
      }
      break;

    case 3:
      Effects->ResumeMPU5(channel);
      result = 3;
      break;

    case 4:
      for ( channel = 0; channel < NBR_VOICES; channel++ )
        Effects->ResumeMPU5(channel);
      result = 3;
      break;

    case 5:
      Effects->StopMPU5(channel);
      result = 3;
      break;

    case 6:
      Effects->StopAllMPU5();
      result = 3;
      break;

    case 7:
      if ( channel < NBR_VOICES )
        frequency[channel] = frequencies[dsp_data[1]];
      result = 3;
      break;

    case 8:
    case 9:
      if ( channel < NBR_VOICES ) {
        if ( ( dsp_data[0] & 0x1f ) == 8 )
          left[channel] = dsp_data[0x0e] * 2;
        else
          right[channel] = dsp_data[0x10] * 2;
        Effects->SetVolumeMPU5(channel, left[channel], right[channel]);
      }
      result = 3;
      break;

    case 0x0a:
    case 0x0d:
    case 0x0e:
      break;

    case 0x0b:
      dsp_skip = 1;
      break;

    case 0x0c:
      result = 3;
      break;

    default:
      result = 1;
      break;
  }
  asic.dsp_reply = result;
  return result;
}
// 5cdf1c
//---------------------------------------------------------------------------

void __fastcall TMPU5::Setac(int ch, int, int)
{
  uint8 data = ch;

  board.serial.QueueB(&data, 1);
}
// 5ce1ac
//---------------------------------------------------------------------------

bool __fastcall TMPU5::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 5ce1cc
//---------------------------------------------------------------------------
