//---------------------------------------------------------------------------
//	inder.cpp
//
//	Inder
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "inder.h"
#include "Diag.h"
#include "shared.h"

#define CLOCK        3680000
#define SOUND_CLOCK  2000000
#define IRQ_TIME     15000
#define UPDATE_TIME  8800
#define RAM_START    0x4000
#define RAM_SIZE     0x500
#define NVRAM_START  0x4400		// the part that is saved
#define NVRAM_SIZE   0x100
//---------------------------------------------------------------------------

__fastcall TInder::TInder(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = INDER_Z80;
  has_debugger = INDER_Z80;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.channel = 0;
  board.hopper1.SetTimes(80, 20, 120, 1);
  board.hopper2.SetTimes(80, 20, 120, 1);
}
// 4e22bc
//---------------------------------------------------------------------------

void __fastcall TInder::InitReels(bool)
{
}
// 4e2470
//---------------------------------------------------------------------------

INDER::INDER()
  : hopper1(0), hopper2(1)
{
}
// 4e2474
//---------------------------------------------------------------------------

void INDER::hard_reset(Byte)
{
  Z80_Reset();
  sn.reset();
  sn.set_clock(CLOCK, SOUND_CLOCK);
  meter.reset();
  hopper1.reset();
  hopper2.reset();
  update_timer = 0;
  irq_timer = 0;
  irq = false;
}
// 4e2540
//---------------------------------------------------------------------------

void __fastcall TInder::hard_reset(void)
{
  board.hard_reset(1);
}
// 4e25a4
//---------------------------------------------------------------------------

void __fastcall TInder::saveram(int snapshot)
{
  TSystem::saveram(snapshot, &board.memory[NVRAM_START], NVRAM_SIZE, NULL, 0, "ram");
}
// 4e25bc
//---------------------------------------------------------------------------

int __fastcall TInder::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, sizeof(board.memory), 0, 0);
  return board.rom_size;
}
// 4e2628
//---------------------------------------------------------------------------

void __fastcall TInder::load_ram(void)
{
  LoadRAM("ram", &board.memory[NVRAM_START], NVRAM_SIZE, NULL, 0, true);
}
// 4e2654
//---------------------------------------------------------------------------

int INDER::execute(void)
{
  int time, i;
  int *regs;

  if ( update_timer >= UPDATE_TIME ) {
    update_timer -= UPDATE_TIME;
    hopper1.update();
    hopper2.update();
    if ( meter.update() )
      system->do_meter();
  }

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  irq_timer += time;
  update_timer += time;
  if ( irq_timer >= IRQ_TIME ) {
    irq = true;
    irq_timer -= IRQ_TIME;
  }
  for ( i = 0; i < time; i++ )
    if ( sn.tick() )
      synth[0].update(sound_cycles + i, sn.value);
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
  }
  check_execute(R.PC.W.l, 0);
  return time;
}
// 4e2670
//---------------------------------------------------------------------------

byte __fastcall INDER::Z80_In(word)
{
  return 0;
}
// 4e278c
//---------------------------------------------------------------------------

void __fastcall INDER::Z80_Out(word, byte)
{
}
// 4e2790
//---------------------------------------------------------------------------

byte __fastcall INDER::Z80_RDMEM(word A)
{
  Byte value = 0xff;

  if ( A < 0x3000 || (A >= RAM_START && A < RAM_START + RAM_SIZE) )
    value = memory[A];
  else if ( A >= 0x4800 && A < 0x4807 ) {
    if ( column == 0 )
      value = (Byte)~DIP1;
    else {
      if ( column == 5 ) {
        value = hopper1.optoread(8, 0);
        value |= (Byte)(matrix[5] & 0xf5);
        value |= hopper2.optoread(2, 0);
        matrix[5] = value;
      }
      value = (Byte)~matrix[column];
    }
  }
  else {
    sprintf(buffer, "Read8 from %04x @ %04x", A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  check_read(A, value, 0);
  return value;
}
// 4e2794
//---------------------------------------------------------------------------

// Every latch drives eight lamps, some of them do something else as well
void INDER::write_output(Byte number, Byte value)
{
  bool changed;

  if ( number == 0 ) {
    hopper1.motordrive((Byte)((value & 2) == 0));
    hopper2.motordrive((Byte)((value & 1) == 0));
    meter.write((Word)(((value & 0x20) >> 5) | ((value & 0x80) >> 6)));
  }
  if ( number == 4 ) {
    changed = seg7.write_bcd((Byte)(value & 0x0f), 1, true, false);
    changed |= seg7.write_bcd((Byte)(value >> 4), 0, true, false);
    if ( changed )
      system->do_led_display();
  }
  if ( lamp.write_lines(value, number * 8, 8) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

void __fastcall INDER::Z80_WRMEM(word A, byte V)
{
  if ( A >= RAM_START && A < RAM_START + RAM_SIZE )
    memory[A] = V;
  else if ( A >= 0x4800 && A < 0x4808 )
    column = A & 7;
  else if ( A >= 0x4900 && A < 0x4908 )
    write_output((Byte)(A & 7), V);
  else if ( A == 0x4b00 )
    sn.write(BitReverse[V], debugr::cycles);
  else {
    sprintf(buffer, "Write8 %02x to %04x @ %04x", V, A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  check_write(A, V, 0);
}
// 4e2878
//---------------------------------------------------------------------------

int __fastcall INDER::Z80_Interrupt(void)
{
  if ( R.IFF1 == 1 && irq ) {
    irq = false;
    return 0xff;
  }
  return Z80_IGNORE_INT;
}
// 4e2a14
//---------------------------------------------------------------------------

void __fastcall TInder::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 4e2a34
//---------------------------------------------------------------------------

void __fastcall TInder::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 4e2a40
//---------------------------------------------------------------------------

void __fastcall TInder::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 4e2a4c
//---------------------------------------------------------------------------

void __fastcall TInder::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 4e2a58
//---------------------------------------------------------------------------

int INDER::getpc(void)
{
  return R.PC.W.l;
}
// 4e2a64
//---------------------------------------------------------------------------

int INDER::memory_size(Byte space)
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
// 4e2a6c
//---------------------------------------------------------------------------

int INDER::getmemory(unsigned int address, int, int)
{
  if ( address < sizeof(memory) )
    return memory[address];
  return -1;
}
// 4e2a84
//---------------------------------------------------------------------------

void INDER::setmemory(int address, Byte value, int)
{
  memory[address] = value;
}
// 4e2aa0
//---------------------------------------------------------------------------

int INDER::disasm(int pc, char *buff, char **labels, int)
{
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 4e2ab0
//---------------------------------------------------------------------------

void INDER::ClearRAM(void)
{
  memset(&memory[RAM_START], 0, RAM_SIZE);
}
// 4e2ad0
//---------------------------------------------------------------------------

void __fastcall TInder::ClearRAM(void)
{
  board.ClearRAM();
}
// 4e2ae8
//---------------------------------------------------------------------------

void INDER::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[150];

  if ( strlen(text) < 46 )
    strncat(text, "                                             ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
  strcat(text, line);
}
// 4e2b00
//---------------------------------------------------------------------------

void __fastcall TInder::SetState(char state)
{
  board.state = state;
}
// 4e2b70
//---------------------------------------------------------------------------

char __fastcall TInder::GetState(void)
{
  return board.state;
}
// 4e2b78
//---------------------------------------------------------------------------
