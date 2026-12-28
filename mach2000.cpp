//---------------------------------------------------------------------------
//	mach2000.cpp
//
//	Mach 2000 with one processor (A) and with a second one for the reels (E)
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mach2000.h"
#include "Diag.h"
#include "shared.h"

#define CC_IRQ_MASK  0x10
#define CLOCK_A      2000000
#define CLOCK_E      1000000
#define REEL_TIME_A  4300			// cycles for a half step
#define REEL_TIME_E  2400
#define FRAME_TIME_A 2700			// from the last write to the display memory
#define FRAME_TIME_E 2000
#define NMI_TIME_A   6000
#define NMI_TIME_E   4096
#define IRQ2_TIME_A  25000
#define IRQ2_TIME_E  3500
#define SERIAL_BIT   1666			// 1200 baud
#define REEL_STEPS   200
#define REEL_OFFSET  3
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------

static void add_registers(const trace_t *ptr, int stack, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 40 )
    strncat(text, "                                        ", 40 - strlen(text));
  sprintf(line, "   %02x %02x %04X %04X", regs[2], regs[3], regs[4], regs[stack]);
  strcat(text, line);
}
//---------------------------------------------------------------------------

static bool find_symbol(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr >= 0x30 || (nbr & 0x0f) >= 3 )
    return false;
  reel = nbr >> 4;
  symbol = nbr & 0x0f;
  return true;
}
//---------------------------------------------------------------------------

// A command is a header with the function and the number of data bytes, the
// data and the sum of both. The upper halves of the characters are used.
void mach_io::start(void)
{
  receiving = true;
  count = 0;
  command_ptr = command;
  bytes_left = 0;
}
//---------------------------------------------------------------------------

void mach_io::move(reels *reel, Byte nbr, int steps, int direction)
{
  reel->reel[nbr].steps_left = steps;
  reel->reel[nbr].direction = direction;
}
// 530970, 5324a4
//---------------------------------------------------------------------------

// Returns true when a command was complete and is answered
bool mach_io::receive(Byte value, reels *reel)
{
  Byte sum = 0;
  int  i, last;
  unsigned int pos, target;

  if ( count & 1 ) {
    *command_ptr = (Byte)((*command_ptr & 0x0f) | (value & 0xf0));
    command_ptr++;
    bytes_left--;
  }
  else {
    *command_ptr = (Byte)(value >> 4);
    if ( count == 0 )
      bytes_left = (Byte)((value >> 4) + 2);
  }
  count++;
  if ( bytes_left )
    return false;

  receiving = false;
  count >>= 1;
  for ( i = 0; i < count - 1; i++ )
    sum += command[i];
  if ( sum == 0 )
    sum = 0xff;
  if ( sum != command[count - 1] )
    return false;

  reply[0] = sum;
  reply[1] = (Byte)((command[0] & 0xf0) + 1);
  reply[2] = 0;
  reply[3] = reply[1];
  reply_ptr = reply;
  reply_left = 8;
  switch ( command[0] >> 4 ) {
    case 1 :						// move
      for ( i = 0; i < MACH_REELS; i++ )
        move(reel, (Byte)i, (((command[i + 1] & 0x0f) << 8) + command[i + 5]) * 2,
             command[i + 1] & 0x80 ? -1 : 1);
      break;
    case 4 :						// read the positions
      for ( i = 0; i < MACH_REELS; i++ )
        reply[i + 2] = (Byte)((reel->reel[i].pos >> 1) + REEL_OFFSET);
      reply_left = 14;
      break;
    case 8 :						// move to a position
      for ( i = 0; i < MACH_REELS; i++ ) {
        pos = (reel->reel[i].pos >> 1) + REEL_OFFSET;
        target = (command[i + 1] << 8) + command[i + 5];
        if ( command[i + 1] & 0x80 )
          move(reel, (Byte)i, ((pos - target + REEL_STEPS) % REEL_STEPS) * 2, -1);
        else
          move(reel, (Byte)i, ((REEL_STEPS - pos + target) % REEL_STEPS) * 2, 1);
      }
      break;
    case 9 :						// which reels are moving
      for ( i = 0; i < MACH_REELS; i++ )
        if ( reel->reel[i].steps_left )
          reply[2] |= (Byte)(1 << i);
      break;
    case 15 :
      if ( command[0] == 0xf1 && command[1] == 0 )
        reply[2] = 0x10;
      break;
  }
  reply[1] = (Byte)((command[0] & 0xf0) + ((reply_left - 6) >> 1));
  last = (reply_left - 2) / 2;
  sum = 0;
  for ( i = 1; i < last; i++ )
    sum += reply[i];
  reply[i] = sum;
  return true;
}
// 5305a4, 5320c4
//---------------------------------------------------------------------------

Byte mach_io::transmit(void)
{
  Byte value = 0;

  if ( reply_left ) {
    if ( reply_left & 1 ) {
      value = (Byte)(*reply_ptr & 0xf0);
      reply_ptr++;
    }
    else
      value = (Byte)((*reply_ptr & 0x0f) << 4);
    reply_left--;
  }
  return value;
}
// 530898, 5323cc
//---------------------------------------------------------------------------

// Moves the reels a half step, all = show the half steps too
bool mach_io::update(reels *reel, bool all)
{
  reel_t *ptr = reel->reel;
  unsigned int mask = 1;
  bool changed = false;

  for ( int i = 0; i < MACH_REELS; i++, ptr++, mask <<= 1 )
    if ( ptr->steps_left ) {
      ptr->steps_left--;
      ptr->pos = (ptr->pos + ptr->direction + ptr->steps) % ptr->steps;
      if ( ptr->pos == REEL_OFFSET )
        reel->optos |= mask;
      else
        reel->optos &= ~mask;
      ptr->reelpos = (ptr->steps + ptr->offset - ptr->pos + ptr->steps) % ptr->steps;
      if ( all || !(ptr->pos & 1) ) {
        changed = true;
        reel->post(ptr);
      }
    }
  return changed;
}
// 5308e4, 532420
//---------------------------------------------------------------------------

// Returns true when the lamps have changed
bool mach_io::write_pia(mc6821 *pia, lamps *lamp, Word address, Byte value)
{
  pia->write((Word)(address & 3), value);
  if ( pia->orb_changed ) {
    column = (Byte)((pia->orb >> 4) & 7);
    if ( pia->orb_changed & pia->orb & 0x80 )
      lamp_low = pia->ora;
  }
  if ( pia->ca2_changed && !pia->ca2 )
    return lamp->write16((Word)(lamp_high << 8 | lamp_low), column, 0);
  return false;
}
//---------------------------------------------------------------------------

// The other bits of the port are different for the two boards
Byte mach_io::read_switches(void)
{
  return (Byte)(((matrix[2] >> column) & 1) << 7 | ((matrix[1] >> column) & 1) << 6 |
                ((matrix[0] >> column) & 1) << 5);
}
//---------------------------------------------------------------------------

__fastcall TMACH2000A::TMACH2000A(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = ACE_MACH2000A;
  has_debugger = ACE_MACH2000A;
  SetProcess(&board, NULL);
  board.clock = CLOCK_A;
  board.reel.parent = this;
  board.channel = 0;
  board.gi1.AY8910_set_clock(board.clock, 0);
  board.gi2.AY8910_set_clock(board.clock, 0);
  SetCoinTimes(2, 100, 5, 0);
  board.pak.set_clock(board.clock);
}
// 52f604
//---------------------------------------------------------------------------

int __fastcall TMACH2000A::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 52f818
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 52f828
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::InitReels(bool state)
{
  SetReels(&board.reel, MACH_REELS, 8, 0);
  if ( state )
    do_autolamp();
}
// 52f894
//---------------------------------------------------------------------------

int __fastcall TMACH2000A::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  return board.rom_size;
}
// 52f8c0
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 52f8ec
//---------------------------------------------------------------------------

void MACH2000A::hard_reset(Byte)
{
  refresh = 0;
  reset();
  pia.reset();
  display.reset(0);
  seg7.reset(true);
  display.set_enable(1, 0);
  gi1.AY8910_reset(1);
  gi2.AY8910_reset(2);
  meter.reset();
  pak.reset();
  nmi_timer = 0;
  irq2_timer = 0;
  nmi_enable = false;
  nmi = false;
  nmi_flag = false;
  unk7d204a = 0;
  irq2 = false;
  unk7d1ff4 = 0;
  io.inhibits = 0;
  io.receiving = false;
  io.count = 0;
  io.unk3d = 0;
  io.reply_left = 0;
  reel_timer = 0;
  old_meters = 0;
  serial_state = 0;
  serial_timer = 0;
  frame_in = 0;
  frame_out = 0;
  frame_timer = 0;
}
// 52f908
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::hard_reset(void)
{
  board.hard_reset(1);
}
// 52fa1c
//---------------------------------------------------------------------------

// The program sends the characters for the data logger bit by bit, with odd parity
void MACH2000A::clock_serial(int time)
{
  Byte bit;

  if ( serial_timer <= 0 )
    return;
  serial_timer -= time;
  if ( serial_timer > 0 )
    return;
  bit = (Byte)((port6 & 0x20) >> 5);
  switch ( serial_state ) {
    case 0 :						// start bit
      if ( !bit ) {
        serial_parity = 0;
        serial_state++;
        serial_timer += SERIAL_BIT;
      }
      break;
    case 10 :						// stop bit
      serial_state = 0;
      if ( bit && serial_parity )
        pak.receive(serial_data, debugr::cycles);
      else {
        sprintf(buffer, "Bad Serial Data");
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    default :
      if ( serial_state != 9 )
        serial_data = (Byte)(serial_data >> 1 | bit << 7);
      serial_state++;
      serial_parity ^= bit;
      serial_timer += SERIAL_BIT;
  }
}
//---------------------------------------------------------------------------

int MACH2000A::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 2000) == 0 )
    if ( meter.update() )
      system->do_meter();
  if ( reel_timer >= REEL_TIME_A ) {
    reel_timer -= REEL_TIME_A;
    if ( io.update(&reel, false) )
      system->do_reel();
  }

  trace_ptr->pc = pc.w.l;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = x.w.l;
    regs[7] = s.w.l;
  }
  time = step();

  reel_timer += time;
  if ( frame_timer > 0 ) {
    frame_timer -= time;
    if ( frame_timer <= 0 ) {
      memcpy(frames[frame_in++], &ram[0x1f00], 0x100);
      if ( frame_in >= MACH_FRAMES )
        frame_in = 0;
      system->do_matrix();
    }
  }
  for ( i = 0; i < time; i++ ) {
    if ( gi1.tick() )
      synth[0].update(sound_cycles + i, gi1.output);
    if ( gi2.tick() )
      synth[1].update(sound_cycles + i, gi2.output);
  }
  clock_serial(time);
  if ( nmi_enable ) {
    nmi_timer += time;
    if ( nmi_timer >= NMI_TIME_A ) {
      nmi_timer -= NMI_TIME_A;
      nmi_flag = true;
      nmi = true;
    }
  }
  irq2_timer += time;
  if ( irq2_timer >= IRQ2_TIME_A ) {
    irq2_timer -= IRQ2_TIME_A;
    irq2 = true;
  }

  if ( nmi ) {
    ENTER_INTERRUPT(0xfffc);
    nmi = false;
  }
  else if ( !(cc & CC_IRQ_MASK) ) {
    if ( (tcsr1 & 0x48) == 0x48 || (tcsr2 & 0x28) == 0x28 )
      ENTER_INTERRUPT(0xfff4);
    else if ( (tcsr3 & 0xc0) == 0xc0 )
      ENTER_INTERRUPT(0xffec);
    else if ( irq2 && (rp5cr & 2) )
      ENTER_INTERRUPT(0xffea);
    else if ( (trcsr1 & 0x24) == 0x24 )
      ENTER_INTERRUPT(0xfff0);
  }
  if ( execute_list.count )
    check_execute(pc.w.l, 0);
  return time;
}
// 52fa34
//---------------------------------------------------------------------------

void MACH2000A::trace_text(const trace_t *ptr, char *text)
{
  add_registers(ptr, 7, text);
}
// 52fd9c
//---------------------------------------------------------------------------

Byte __fastcall MACH2000A::read(int addr)
{
  Word address = (Word)addr;
  Byte value = 0;

  if ( address >= 0x30 && address <= 0x37 ) {
    if ( address == 0x30 )
      value = (Byte)(matrix[4] | 0x40);
  }
  else if ( address >= 0x38 && address <= 0x3b ) {
    pia.orb_in = 0;
    value = pia.read(address);
  }
  else if ( address >= 0x28 && address < 0x2000 )
    value = ram[address];
  else
    value = memory[address];
  check_read(address, value, 0);
  return value;
}
// 52fdf4
//---------------------------------------------------------------------------

void MACH2000A::message(const char *text, Word address, Byte value)
{
  sprintf(buffer, text, address, value, pc.w.l);
  DataWindow->AddMessage(buffer, 0xb0);
}
//---------------------------------------------------------------------------

void MACH2000A::write_output(Word address, Byte value)
{
  switch ( address & 7 ) {
    case 0 :
      message("Write %x value %02x @ %04x\n", address, value);
      break;
    case 1 :
      if ( value & 0xe0 )
        message("Write %x value %02x @ %04x\n", address, value);
      if ( triac.write((Word)(value & 0x0f), true) )
        system->do_triac();
      break;
    case 2 :
      gi1.write_bus(psg_data, (Byte)(value & 8), (Byte)(value & 1), (Byte)(value & 2));
      gi2.write_bus(psg_data, (Byte)(value & 4), (Byte)(value & 1), (Byte)(value & 2));
      break;
    case 3 :
      psg_data = value;
      break;
    case 4 :
      if ( value != io.inhibits ) {
        sprintf(buffer, "Inhibits %02x\n", value);
        DataWindow->AddMessage(buffer, 0xb0);
        io.inhibits = value;
      }
      break;
    case 5 :
      if ( value != old_meters ) {
        meter.write(value);
        old_meters = value;
      }
      break;
    case 6 :
      irq2 = false;
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall MACH2000A::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address >= 0x30 && address <= 0x37 ) {
    write_output(address, value);
    if ( (address & 7) == 2 )
      value &= 0x0f;				// for the breakpoints
  }
  else if ( address >= 0x38 && address <= 0x3b ) {
    if ( io.write_pia(&pia, &lamp, address, value) )
      system->do_lamp();
    if ( pia.cb2_changed && !pia.cb2 )
      nmi_enable = true;
  }
  else if ( address >= 0x28 && address < 0x2000 ) {
    ram[address] = value;
    if ( address >= 0x1f00 && address < 0x1ff5 )
      frame_timer = FRAME_TIME_A;
  }
  else {
    sprintf(buffer, "Write %x to %x @ %x", value, address, pc.w.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  check_write(address, value, 0);
}
// 52fea4
//---------------------------------------------------------------------------

void __fastcall MACH2000A::writeport(int port, Byte value, Byte changed)
{
  switch ( (Byte)port ) {
    case 5 :
      if ( (changed & 0x40) && !(value & 0x40) )
        io.lamp_high = pia.ora;
      if ( ~value & changed & 0x10 )
        io.start();
      break;
    case 6 :
      if ( serial_state == 0 && (~value & changed & 0x20) )
        serial_timer = SERIAL_BIT / 2;	// middle of the start bit
      break;
  }
}
// 5301a4
//---------------------------------------------------------------------------

void __fastcall MACH2000A::writeinternal(int addr, Byte value)
{
  if ( (Word)addr == 0x13 && io.receiving )
    io.receive(value, &reel);
}
// 53021c
//---------------------------------------------------------------------------

Byte __fastcall MACH2000A::readinternal(int addr, Byte value)
{
  if ( (Word)addr == 0x12 )
    value = io.transmit();
  return value;
}
// 530284
//---------------------------------------------------------------------------

Byte __fastcall MACH2000A::readport(int port)
{
  Byte value = 0;

  switch ( (Byte)port ) {
    case 2 :
      value = (Byte)(io.read_switches() | ((DIP2 >> (7 - io.column)) & 1) << 1 |
                     ((DIP1 >> (7 - io.column)) & 1));
      break;
    case 5 :
      value = (Byte)((port5 & 0xdf) | (meter.meter_on ? 0 : 0x20));
      break;
    case 6 :
      value = (Byte)(port6 | 7);
      break;
  }
  return value;
}
// 5302e0
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5303a8
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5303b4
//---------------------------------------------------------------------------

bool __fastcall TMACH2000A::AutoLamp(int nbr, int &reel, int &symbol)
{
  return find_symbol(nbr, reel, symbol);
}
// 5303c0
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5303f8
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 530404
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateMatrix(void)
{
  while ( board.frame_out != board.frame_in ) {
    UpdateMatrixs(0x10, board.frames[board.frame_out++], 0);
    if ( board.frame_out >= MACH_FRAMES )
      board.frame_out = 0;
  }
}
// 53041c
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 530464
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 530470
//---------------------------------------------------------------------------

int MACH2000A::getpc(void)
{
  return pc.w.l;
}
// 53047c
//---------------------------------------------------------------------------

int MACH2000A::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x2000;
  }
  return 0;
}
// 530484
//---------------------------------------------------------------------------

static bool is_register(unsigned int address)
{
  return address == 0 || address == 2 || (address >= 4 && address <= 7) || address == 0x18;
}
//---------------------------------------------------------------------------

int MACH2000A::getmemory(unsigned int address, int, int)
{
  if ( is_register(address) )
    return ram[address];
  if ( address >= 0x40 && address < 0x140 && (rp5cr & 0x40) )
    return mc6303::ram[address - 0x40];
  if ( address >= 0x28 && address < 0x2000 )
    return ram[address];
  if ( address >= 0x2000 && address < 0x10000 )
    return memory[address];
  return -1;
}
// 53049c
//---------------------------------------------------------------------------

void MACH2000A::setmemory(int address, Byte value, int)
{
  if ( address >= 0x28 && address < 0x2000 )
    if ( address >= 0x40 && address < 0x140 && (rp5cr & 0x40) )
      mc6303::ram[address - 0x40] = value;
    else
      ram[address] = value;
}
// 530528
//---------------------------------------------------------------------------

int MACH2000A::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 1);
}
// 530564
//---------------------------------------------------------------------------

void MACH2000A::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 530574
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::ClearRAM(void)
{
  board.ClearRAM();
}
// 53058c
//---------------------------------------------------------------------------

void __fastcall TMACH2000A::SetState(char state)
{
  board.state = state;
}
// 5308d4
//---------------------------------------------------------------------------

char __fastcall TMACH2000A::GetState(void)
{
  return board.state;
}
// 5308dc
//---------------------------------------------------------------------------

bool __fastcall TMACH2000A::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 53099c
//---------------------------------------------------------------------------

__fastcall TMACH2000E::TMACH2000E(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                  TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL)
{
  board_type = ACE_MACH2000E;
  has_debugger = ACE_MACH2000E;
  has_debugger2 = ACE_MACH2000E_REELS;
  SetProcess(&board, &reel_board);
  board.clock = CLOCK_E;
  board.channel = 0;
  reel_board.clock = CLOCK_E;
  reel_board.channel = 1;
  board.parent = this;
  reel_board.parent = this;
  reel_board.reel.parent = this;
  board.gi1.AY8910_set_clock(CLOCK_E, CLOCK_E);
  board.gi2.AY8910_set_clock(CLOCK_E, CLOCK_E);
  process = &board;
  SetCoinTimes(2, 100, 5, 0);
  board.pak.set_clock(board.clock);
}
// 530be4
//---------------------------------------------------------------------------

int __fastcall TMACH2000E::GetReelPosition(int nbr)
{
  return reel_board.reel.reel[nbr].pos;
}
// 530e7c
//---------------------------------------------------------------------------

bool __fastcall TMACH2000E::HasTwoProcessors(void)
{
  return true;
}
// 530e8c
//---------------------------------------------------------------------------

// The internal memory of the processor is saved too
void __fastcall TMACH2000E::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), board.unk2cd, 0x140, "ram");
}
// 530e90
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::InitReels(bool state)
{
  SetReels(&reel_board.reel, MACH_REELS, 0, 0);
  if ( state )
    do_autolamp();
}
// 530f04
//---------------------------------------------------------------------------

int __fastcall TMACH2000E::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  reel_board.rom_size = LoadROMs(ROMList2, reel_board.memory, true, sizeof(reel_board.memory), 0, 0);
  return reel_board.rom_size;
}
// 530f30
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), board.unk2cd, 0x140, true);
}
// 530f80
//---------------------------------------------------------------------------

void MACH2000E::hard_reset(Byte)
{
  refresh = 0;
  reset();
  seg7.reset(true);
  gi1.AY8910_reset(1);
  gi2.AY8910_reset(2);
  meter.reset();
  pak.reset();
  irq2_timer = 0;
  irq2 = false;
  ticks = 0;
  tick_flag = 0;
  expected = 0;
  old_meters = 0;
}
// 530fa4
//---------------------------------------------------------------------------

void MACHREELS::hard_reset(Byte)
{
  reset();
  pia.reset();
  nmi_timer = 0;
  nmi_enable = false;
  nmi = false;
  unk7a7a38 = 0;
  pia.set_cb1((Byte)~unk7a79ed);
  unk7a79ee = 0;
  io.receiving = false;
  io.count = 0;
  io.command_ptr = io.command;
  io.unk3d = 0;
  io.reply_left = 0;
  reel_timer = 0;
  frame_in = 0;
  frame_out = 0;
}
// 531028
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::hard_reset(void)
{
  board.hard_reset(1);
  reel_board.hard_reset(1);
}
// 5310b4
//---------------------------------------------------------------------------

int MACH2000E::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 2000) == 0 )
    if ( meter.update() )
      parent->do_meter();

  trace_ptr->pc = pc.w.l;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = x.w.l;
    regs[5] = s.w.l;
  }
  time = step();

  rtc.tick(time);
  irq2_timer += time;
  if ( irq2_timer > IRQ2_TIME_E ) {
    irq2_timer -= IRQ2_TIME_E;
    irq2 = true;
    ticks++;
    if ( ticks == 4 && (port2 & 2) ) {
      tick_flag = 4;
      ticks = 0;
    }
    else
      tick_flag = 0;
  }
  for ( i = 0; i < time; i++ ) {
    if ( gi1.tick() )
      synth[0].update(sound_cycles + i, gi1.output);
    if ( gi2.tick() )
      synth[1].update(sound_cycles + i, gi2.output);
  }
  if ( (matrix[4] ^ expected) & 0x0f )
    port5 &= 0xfe;
  else
    port5 |= 1;

  if ( !(cc & CC_IRQ_MASK) ) {
    if ( !(port5 & 1) && (rp5cr & 1) )
      ENTER_INTERRUPT(0xfff8);
    else if ( (tcsr1 & 0x48) == 0x48 || (tcsr2 & 0x28) == 0x28 )
      ENTER_INTERRUPT(0xfff4);
    else if ( (tcsr3 & 0xc0) == 0xc0 )
      ENTER_INTERRUPT(0xffec);
    else if ( (tcsr1 & 0x24) == 0x24 )
      ENTER_INTERRUPT(0xfff2);
    else if ( irq2 && (rp5cr & 2) ) {
      ENTER_INTERRUPT(0xffea);
      irq2 = false;
    }
    else if ( (trcsr1 & 0x24) == 0x24 )
      ENTER_INTERRUPT(0xfff0);
  }
  if ( execute_list.count )
    check_execute(pc.w.l, 0);
  return time;
}
// 5310e0
//---------------------------------------------------------------------------

void MACH2000E::trace_text(const trace_t *ptr, char *text)
{
  add_registers(ptr, 5, text);
}
// 531334
//---------------------------------------------------------------------------

Byte __fastcall MACH2000E::read(int addr)
{
  Word address = (Word)addr;
  Byte value = 0;

  if ( address >= 0x30 && address <= 0x37 )
    switch ( address & 7 ) {
      case 0 :
        value = (Byte)(tick_flag | 0x80 | (meter.meter_on ? 0 : 2) | 8);
        break;
      case 6 :
        value = (Byte)(matrix[4] | 0x80);
        sprintf(buffer, "Read port 36 @ %04x\n", pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 7 :
        sprintf(buffer, "Read port 37 @ %04x\n", pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
    }
  else if ( address >= 0x200 && address < 0x212 )
    value = rtc.read((Word)(address - 0x200));
  else if ( address >= 0x2000 && address < 0x2800 )
    value = ram[address - 0x2000];
  else if ( address >= 0x8000 )
    value = memory[address];
  check_read(address, value, 0);
  return value;
}
// 53138c
//---------------------------------------------------------------------------

void __fastcall MACH2000E::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address >= 0x30 && address <= 0x37 )
    switch ( address & 7 ) {
      case 1 :
        if ( triac.write((Word)(value & 0x0f), true) )
          parent->do_triac();
        break;
      case 2 :
        value &= 0x0f;
        if ( (value & 0x0b) == 0x0b || (value & 0x0b) == 0x09 )
          gi1.write_bus(psg_data, (Byte)(value & 8), (Byte)(value & 1), (Byte)(value & 2));
        if ( (value & 7) == 7 || (value & 7) == 5 )
          gi2.write_bus(psg_data, (Byte)(value & 4), (Byte)(value & 1), (Byte)(value & 2));
        break;
      case 3 :
        psg_data = value;
        break;
      case 5 :
        if ( value != old_meters ) {
          meter.write(value);
          old_meters = value;
        }
        break;
      case 7 :
        expected = (Byte)(value & 0x0f);
        break;
    }
  else if ( address >= 0x200 && address < 0x212 )
    rtc.write((Word)(address - 0x200), value);
  else if ( address >= 0x2000 && address < 0x2800 )
    ram[address - 0x2000] = value;
  check_write(address, value, 0);
}
// 5314d4
//---------------------------------------------------------------------------

void __fastcall MACH2000E::writeport(int port, Byte value, Byte changed)
{
  switch ( (Byte)port ) {
    case 2 :
      if ( (changed & 2) && !(value & 2) )
        irq2 = false;
      if ( value & changed & 1 ) {
        gi1.AY8910_reset(1);
        gi2.AY8910_reset(1);
      }
      break;
    case 6 :						// data for the second processor
      parent->reel_board.port6_in = value;
      if ( (parent->board.p6csr & 0x30) == 0x30 && (parent->reel_board.p6csr & 8) )
        parent->reel_board.p6csr |= 0x80;
      break;
  }
}
// 531654
//---------------------------------------------------------------------------

void __fastcall MACH2000E::writeinternal(int addr, Byte value)
{
  Word address = (Word)addr;

  switch ( address ) {
    case 0x13 :
      pak.receive(value, debugr::cycles);
      break;
    case 0x21 :
      sprintf(buffer, "Write P6CSR value %02x @ %04x\n", value, pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  if ( address < 0x140 )
    check_write(address, value, 0);
}
// 5316d8
//---------------------------------------------------------------------------

Byte __fastcall MACH2000E::readinternal(int addr, Byte value)
{
  check_read((Word)addr, value, 0);
  return value;
}
// 5317a8
//---------------------------------------------------------------------------

Byte __fastcall MACH2000E::readport(int port)
{
  switch ( (Byte)port ) {
    case 2 :
      return port2;
    case 5 :
      return (Byte)(port5 | port5_in);
    case 6 :
      return port6_in;
  }
  return 0;
}
// 5317e4
//---------------------------------------------------------------------------

bool __fastcall TMACH2000E::AutoLamp(int nbr, int &reel, int &symbol)
{
  return find_symbol(nbr, reel, symbol);
}
// 531818
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 531850
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 53185c
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 531868
//---------------------------------------------------------------------------

int MACH2000E::getpc(void)
{
  return pc.w.l;
}
// 531874
//---------------------------------------------------------------------------

int MACH2000E::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x800;
  }
  return 0;
}
// 53187c
//---------------------------------------------------------------------------

int MACH2000E::getmemory(unsigned int address, int, int)
{
  if ( is_register(address) )
    return ram[address];
  if ( address >= 0x40 && address < 0x140 && (rp5cr & 0x40) )
    return mc6303::ram[address - 0x40];
  if ( address >= 0x200 && address < 0x212 )
    return rtc.read((Word)(address - 0x200));
  if ( address >= 0x28 && address < 0x800 )
    return ram[address];
  if ( address >= 0x2000 && address < 0x2800 )
    return ram[address - 0x2000];
  if ( address >= 0x8000 && address < 0x10000 )
    return memory[address];
  return -1;
}
// 531894
//---------------------------------------------------------------------------

void MACH2000E::setmemory(int address, Byte value, int)
{
  if ( address >= 0x40 && address < 0x140 && (rp5cr & 0x40) )
    mc6303::ram[address - 0x40] = value;
  else if ( address >= 0x2000 && address < 0x2800 )
    ram[address - 0x2000] = value;	// v20.1 does not subtract and hits the other board
}
// 531974
//---------------------------------------------------------------------------

int MACH2000E::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 1);
}
// 5319b4
//---------------------------------------------------------------------------

int MACHREELS::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 1);
}
// 5319c4
//---------------------------------------------------------------------------

void MACH2000E::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 5319d4
//---------------------------------------------------------------------------

void MACHREELS::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 5319ec
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::ClearRAM(void)
{
  board.ClearRAM();
  reel_board.ClearRAM();
}
// 531a04
//---------------------------------------------------------------------------

int MACHREELS::execute(void)
{
  int time;
  int *regs;

  if ( reel_timer > REEL_TIME_E ) {
    reel_timer -= REEL_TIME_E;
    if ( io.update(&reel, true) )
      parent->do_reel();
  }

  trace_ptr->pc = pc.w.l;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = x.w.l;
    regs[5] = s.w.l;
  }
  time = step();

  reel_timer += time;
  if ( frame_timer >= 0 ) {
    frame_timer -= time;
    if ( frame_timer <= 0 ) {
      memcpy(frames[frame_in++], &ram[0x700], 0x100);
      if ( frame_in >= MACH_FRAMES )
        frame_in = 0;
      parent->do_matrix();
    }
  }
  if ( nmi_enable ) {
    nmi_timer += time;
    if ( nmi_timer > NMI_TIME_E ) {
      nmi_timer -= NMI_TIME_E;
      nmi = true;
    }
  }

  if ( nmi ) {
    ENTER_INTERRUPT(0xfffc);
    nmi = false;
  }
  else if ( !(cc & CC_IRQ_MASK) ) {
    if ( (p6csr & 0xc0) == 0xc0 )
      ENTER_INTERRUPT(0xfff8);
    else if ( (tcsr1 & 0x48) == 0x48 || (tcsr2 & 0x28) == 0x28 )
      ENTER_INTERRUPT(0xfff4);
    else if ( (tcsr3 & 0xc0) == 0xc0 )
      ENTER_INTERRUPT(0xffec);
  }
  check_execute(pc.w.l, 0);
  return time;
}
// 531a2c
//---------------------------------------------------------------------------

void MACHREELS::trace_text(const trace_t *, char *)
{
}
// 531bd4
//---------------------------------------------------------------------------

Byte __fastcall MACHREELS::read(int addr)
{
  Word address = (Word)addr;
  Byte value = 0;

  if ( address >= 0x30 && address <= 0x33 ) {
    pia.orb_in = (Byte)reel.optos;
    value = pia.read(address);
  }
  else if ( address >= 0x4000 && address < 0x4800 )
    value = ram[address - 0x4000];
  else if ( address >= 0x8000 )
    value = memory[address];
  check_read(address, value, 0);
  return value;
}
// 531bd8
//---------------------------------------------------------------------------

void __fastcall MACHREELS::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address >= 0x30 && address <= 0x33 ) {
    if ( io.write_pia(&pia, &lamp, address, value) )
      parent->do_lamp();
    if ( pia.cb2_changed && !pia.cb2 )
      nmi_enable = true;
  }
  else if ( address >= 0x4000 && address < 0x4800 ) {
    ram[address - 0x4000] = value;
    if ( address >= 0x4700 )
      frame_timer = FRAME_TIME_E;
  }
  check_write(address, value, 0);
}
// 531c4c
//---------------------------------------------------------------------------

void __fastcall MACHREELS::writeport(int port, Byte value, Byte changed)
{
  switch ( (Byte)port ) {
    case 5 :
      if ( changed & value & 4 )
        io.lamp_high = pia.ora;
      if ( changed & 0x20 )			// has taken the data of the first processor
        if ( value & 0x20 )
          parent->board.port5_in = 0x10;
        else {
          parent->board.port5_in = 0;
          parent->board.p6csr |= 0x80;
        }
      if ( (changed & 2) && !(value & 2) )
        io.start();
      break;
    case 6 :
      parent->board.port6_in = value;
      break;
  }
}
// 531d64
//---------------------------------------------------------------------------

Byte __fastcall MACHREELS::readport(int port)
{
  switch ( (Byte)port ) {
    case 2 :
      return (Byte)(io.read_switches() | ((DIP1 >> io.column) & 1) << 1 |
                    ((DIP2 >> io.column) & 1));
    case 5 :
      return (Byte)(port5 | 0xc0);
    case 6 :
      return port6_in;
  }
  return 0;
}
// 531e00
//---------------------------------------------------------------------------

void __fastcall MACHREELS::writeinternal(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address == 0x13 && io.receiving )
    if ( io.receive(value, &reel) ) {
      io.command_ptr = io.command;
      io.count = 0;
    }
  if ( address < 0x140 )
    check_read(address, value, 0);	// not check_write in v20.1
}
// 531e98
//---------------------------------------------------------------------------

Byte __fastcall MACHREELS::readinternal(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address == 0x12 )
    value = io.transmit();
  if ( address < 0x140 )
    check_read(address, value, 0);
  return value;
}
// 531f30
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateReel(void)
{
  UpdateReels(&reel_board.reel);
}
// 531fa0
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateLamp(void)
{
  UpdateLamps(&reel_board.lamp);
}
// 531fac
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::UpdateMatrix(void)
{
  while ( reel_board.frame_out != reel_board.frame_in ) {
    UpdateMatrixs(0x10, reel_board.frames[reel_board.frame_out++], 0);
    if ( reel_board.frame_out >= MACH_FRAMES )
      reel_board.frame_out = 0;
  }
}
// 531fb8
//---------------------------------------------------------------------------

int MACHREELS::getpc(void)
{
  return pc.w.l;
}
// 532000
//---------------------------------------------------------------------------

int MACHREELS::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x800;
  }
  return 0;
}
// 532008
//---------------------------------------------------------------------------

int MACHREELS::getmemory(unsigned int address, int, int)
{
  if ( is_register(address) )
    return ram[address];
  if ( address >= 0x40 && address < 0x140 && (rp5cr & 0x40) )
    return mc6303::ram[address - 0x40];
  if ( address >= 0x4000 && address < 0x4800 )
    return ram[address - 0x4000];
  if ( address >= 0x8000 && address < 0x10000 )
    return memory[address];
  return -1;
}
// 532020
//---------------------------------------------------------------------------

void MACHREELS::setmemory(int address, Byte value, int)
{
  if ( address >= 0 && address < (int)sizeof(memory) )	// not checked in v20.1
    memory[address] = value;
}
// 5320b4
//---------------------------------------------------------------------------

void __fastcall TMACH2000E::SetState(char state)
{
  board.state = state;
  reel_board.state = state;
}
// 532408
//---------------------------------------------------------------------------

char __fastcall TMACH2000E::GetState(void)
{
  return board.state;
}
// 532418
//---------------------------------------------------------------------------
