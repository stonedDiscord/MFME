//---------------------------------------------------------------------------
//	mmm.cpp
//
//	Maygay MMM
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mmm.h"
#include "Diag.h"
#include "shared.h"

#define CLOCK       2500000
#define SOUND_CLOCK 1789777
#define RAM_SIZE    0x100

static const reel_profile mmm_profile = {				// ac5798
  { 130000, 130000, 130000 }, 4, 2,
  { { 3, { 0.2f, -0.35f, 0.0f, 0.0f, 0.0f }, { 12, 8, 0, 0, 0 } },
    { 5, { 0.3f, -0.5f, 0.3f, -0.15f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};

static const Byte symbol_tabs[24] = {					// ac583c
  0, 3, 1, 3, 1, 3, 0, 3, 1, 3, 2, 3, 0, 3, 2, 3, 1, 3, 0, 3, 2, 3, 2, 3
};

static const Byte opto_lines[16] = {						// ac5854	two bits for each reel
  0x00, 0x03, 0x0c, 0x0f, 0x30, 0x33, 0x3c, 0x3f, 0xc0, 0xc3, 0xcc, 0xcf, 0xf0, 0xf3, 0xfc, 0xff
};
//---------------------------------------------------------------------------

__fastcall TMMM::TMMM(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  int i;

  board_type = MAYGAY_MMM;
  has_debugger = MAYGAY_MMM;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&mmm_profile);
  board.gi.AY8910_set_clock(board.clock, SOUND_CLOCK);
  board.pak.set_clock(board.clock);
  memset(board.strobe_number, 0, sizeof(board.strobe_number));
  for ( i = 0; i < 8; i++ )
    board.strobe_number[1 << i] = (Byte)(i + 1);
  for ( i = 0; i < 0x60; i++ )
    board.tabs[i] = symbol_tabs[i / 4];
  SetCoinTimes(-1, 100, 5, 0);
}
// 5bdcd8
//---------------------------------------------------------------------------

int __fastcall TMMM::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5bdf18
//---------------------------------------------------------------------------

void MMM::hard_reset(Byte)
{
  Z80_Reset();
  gi.AY8910_reset(1);
  ctc.reset();
  pak.reset();
  old_triacs = 0;
  triac_lines = 0;
  in_service = 0;
  strobe_writes = 0;
  strobe = 0;
  serial_bits = 0;
  output = 0;
}
// 5bdf28
//---------------------------------------------------------------------------

void __fastcall TMMM::hard_reset(void)
{
  board.hard_reset(1);
}
// 5bdf90
//---------------------------------------------------------------------------

void __fastcall TMMM::saveram(int snapshot)
{
  TSystem::saveram(snapshot, &board.memory[board.ram_start], RAM_SIZE, NULL, 0, "ram");
}
// 5bdfa8
//---------------------------------------------------------------------------

void __fastcall TMMM::InitReels(bool state)
{
  SetReels(&board.reel, 4, 8, 0);
  if ( state )
    do_autolamp();
}
// 5be020
//---------------------------------------------------------------------------

// The RAM follows after four ROM sockets
int __fastcall TMMM::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, 0x10000, 0, 0);
  board.ram_start = (Word)((unsigned int)board.rom_size / ROMList->Count * 4);
  return board.rom_size;
}
// 5be04c
//---------------------------------------------------------------------------

void __fastcall TMMM::load_ram(void)
{
  LoadRAM("ram", &board.memory[board.ram_start], RAM_SIZE, NULL, 0, true);
}
// 5be098
//---------------------------------------------------------------------------

int MMM::execute(void)
{
  int time, i;
  int *regs;

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  reel_timer -= time;
  ctc.tick(time);
  if ( pak.timer )
    pak.tick(time);
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.B.h;
    regs[3] = R.AF.B.l;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.IX.W.l;
    regs[8] = R.IY.W.l;
    regs[9] = R.SP.W.l;
    trace_ptr->regs[0] = (Byte)in_service;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 5be0c0
//---------------------------------------------------------------------------

byte __fastcall MMM::Z80_In(word Port)
{
  Byte value = 0;

  switch ( Port & 0x0f ) {
    case 5 :
      value = gi.AY8910Read();
      break;
    case 6 :
      value = (Byte)ctc.read(Port >> 4);
      break;
    case 7 :
      value = (Byte)(strobe ? matrix[strobe - 1] : 0xff);
      break;
    case 8 :
      value = (Byte)(((tabs[reel.reel[3].pos] << 6) | (tabs[reel.reel[2].pos] << 4) |
                      (tabs[reel.reel[1].pos] << 2) | tabs[reel.reel[0].pos]) & opto_lines[reel.opto_mask & 0x0f]);
      break;
    case 12 :
      value = 2;
      break;
    case 14 :
      break;
    default :
      DataWindow->AddMessage(0xb0, "Read from port %d @ %04x\n", Port & 0x0f, R.PC.W.l);
      break;
  }
  return value;
}
// 5be1dc
//---------------------------------------------------------------------------

void MMM::write_triacs(void)
{
  if ( triac.write(triac_lines, true) )
    system->do_triac();
  old_triacs = triac_lines;
}
//---------------------------------------------------------------------------

// One write for each bit: start, 8 data bits, parity and stop
void MMM::write_serial(Byte line)
{
  serial_line = line;
  if ( serial_bits == 0 && serial_line == 0 ) {
    serial_bits = 10;
    serial_ones = 0;
    return;
  }
  switch ( serial_bits ) {
    case 1 :
      if ( serial_line )
        pak.receive(serial_data, debugr::cycles);
      else
        DataWindow->AddMessage(0xb0, "No Stop Bit\n");
      break;
    case 2 :
      if ( (serial_ones & 1) == serial_line )
        DataWindow->AddMessage(0xb0, "Parity error\n");
      break;
    default :			// also while the line is idle
      serial_data = (Byte)((serial_data >> 1) | (serial_line << 7));
      if ( serial_line )
        serial_ones++;
      break;
  }
  if ( serial_bits )
    serial_bits--;
}
//---------------------------------------------------------------------------

void __fastcall MMM::Z80_Out(word Port, byte Value)
{
  switch ( Port & 0x0f ) {
    case 0 :
      if ( Value ) {
        strobe = strobe_number[Value];
        strobe_writes = 2;
      }
      else
        strobe = 0;
      break;
    case 1 :
      if ( strobe_writes ) {
        if ( strobe ) {
          if ( lamp.write_history(Value, (Byte)(strobe - 1), 0) )
            system->do_lamp();
        }
        else
          DataWindow->AddMessage(0xb0, "Write lamp strobe 0 @ %04x", R.PC.W.l);
        strobe_writes--;
      }
      break;
    case 2 :
      if ( strobe_writes ) {
        if ( strobe ) {
          if ( seg7.write16(Value, (Byte)(strobe - 1)) )
            system->do_led_display();
        }
        else
          DataWindow->AddMessage(0xb0, "Write led strobe 0 @ %04x", R.PC.W.l);
        strobe_writes--;
      }
      break;
    case 3 :
      gi.write_bus(Value, 1, 1, 1);
      break;
    case 4 :
      gi.write_bus(Value, 1, 1, 0);
      if ( gi.porta_changed ) {
        triac_lines = (Word)((triac_lines & 0x1f00) | gi.porta);
        write_triacs();
      }
      break;
    case 6 :
      ctc.write(Port >> 4, Value);
      break;
    case 9 :
    case 10 :
      if ( Value )
        if ( reel.write_swapped2(Value, (Byte)(Port & 2)) )
          system->do_reel();
      break;
    case 11 :
      if ( (output ^ Value) & 0x40 )
        output = (Byte)(Value & 0x40);
      triac_lines = (Word)((triac_lines & 0xff) | ((Value & 0x1f) << 8));
      if ( triac_lines != old_triacs )
        write_triacs();
      break;
    case 13 :
      write_serial((Byte)(Value ^ 1));
      break;
    default :
      DataWindow->AddMessage(0xb0, "Write %02x to port %d @ %04x", Value, Port & 0x0f, R.PC.W.l);
      break;
  }
}
// 5be2f0
//---------------------------------------------------------------------------

byte __fastcall MMM::Z80_RDMEM(word A)
{
  Byte value = memory[A];

  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  return value;
}
// 5be6b0
//---------------------------------------------------------------------------

// v20.1 only checks the end of the RAM, the ROMs in front of it can be written
void __fastcall MMM::Z80_WRMEM(word A, byte V)
{
  if ( A - ram_start < RAM_SIZE )
    memory[A] = V;
  else
    DataWindow->AddMessage(0xb0, "Write %02x to %04x @ %04x", V, A, R.PC.W.l);
  if ( write_list.count )
    check_write(A, V, R.PC.W.l);
}
// 5be6e0
//---------------------------------------------------------------------------

void __fastcall MMM::Z80_Reti(void)
{
  ctc.reti();
  if ( in_service )
    in_service--;
}
// 5be750
//---------------------------------------------------------------------------

int __fastcall MMM::Z80_Interrupt(void)
{
  int vector = Z80_IGNORE_INT;

  if ( R.IFF1 == 1 )
    if ( ctc.interrupt_check() ) {
      vector = ctc.interrupt(debugr::cycles);
      in_service++;
    }
  return vector;
}
// 5be770
//---------------------------------------------------------------------------

int MMM::disasm(int pc, char *buff, char **labels, int)
{
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 5be7ac
//---------------------------------------------------------------------------

void __fastcall TMMM::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5be7cc
//---------------------------------------------------------------------------

void __fastcall TMMM::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5be7d8
//---------------------------------------------------------------------------

void __fastcall TMMM::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5be7e4
//---------------------------------------------------------------------------

void __fastcall TMMM::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5be7f0
//---------------------------------------------------------------------------

bool __fastcall TMMM::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr < 9 ) {
    reel = (unsigned int)nbr / 3;
    symbol = (unsigned int)nbr % 3;
    return true;
  }
  return false;
}
// 5be7fc
//---------------------------------------------------------------------------

int MMM::getpc(void)
{
  return R.PC.W.l;
}
// 5be834
//---------------------------------------------------------------------------

int MMM::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return RAM_SIZE;
  }
  return 0;
}
// 5be83c
//---------------------------------------------------------------------------

int MMM::getmemory(unsigned int address, int, int)
{
  if ( address < 0x10000 )
    return memory[address];
  return -1;
}
// 5be854
//---------------------------------------------------------------------------

void MMM::setmemory(int address, Byte value, int)
{
  memory[address] = value;
}
// 5be870
//---------------------------------------------------------------------------

void MMM::ClearRAM(void)
{
  memset(&memory[ram_start], 0, RAM_SIZE);
}
// 5be880
//---------------------------------------------------------------------------

void __fastcall TMMM::ClearRAM(void)
{
  board.ClearRAM();
}
// 5be8a0
//---------------------------------------------------------------------------

void MMM::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[150];

  if ( strlen(text) < 46 )
    strncat(text, "                                             ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
  strcat(text, line);
}
// 5be8b8
//---------------------------------------------------------------------------

void __fastcall TMMM::SetState(char state)
{
  board.state = state;
}
// 5be928
//---------------------------------------------------------------------------

char __fastcall TMMM::GetState(void)
{
  return board.state;
}
// 5be930
//---------------------------------------------------------------------------
