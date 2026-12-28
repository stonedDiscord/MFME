//---------------------------------------------------------------------------
//	ecoinsnd.cpp
//
//	Electrocoin sound board: a second Z80 with two SN76489, which gets its
//	commands through two latches of the main board.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "ecoinsnd.h"
#include "Diag.h"
#include "shared.h"

#define IRQ_CYCLES	0x2000
#define IRQ_VECTOR	1
#define RAM_START	0x6000
#define RAM_END		0x6400
//---------------------------------------------------------------------------

void ECOINSND::hard_reset(Byte)
{
  refresh = 0;
  irq = false;
  nmi = false;
  irqcnt = 0;
  Z80_Reset();
  snd1.reset();
  snd2.reset();
  snd1.set_clock(debugr::clock, debugr::clock);
  snd2.set_clock(debugr::clock, debugr::clock);
}
// 45e550
//---------------------------------------------------------------------------

int ECOINSND::execute(void)
{
  int time, i;
  int *regs;

  if ( irqcnt >= IRQ_CYCLES ) {
    irq = true;
    irqcnt -= IRQ_CYCLES;
  }
  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  for ( i = 0; i < time; i++ ) {
    if ( snd1.tick() )
      synth[0].update(sound_cycles + i, snd1.value);
    if ( snd2.tick() )
      synth[1].update(sound_cycles + i, snd2.value);
  }
  irqcnt += time;

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.B.l;
    regs[3] = R.AF.B.h;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.SP.W.l;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 45e5b8
//---------------------------------------------------------------------------

byte __fastcall ECOINSND::Z80_In(word Port)
{
  sprintf(buffer, "Read Port %02x", Port);
  DataWindow->AddMessage(buffer, 0xb0);
  return 0xff;
}
// 45e6b0
//---------------------------------------------------------------------------

void __fastcall ECOINSND::Z80_Out(word Port, byte Value)
{
  sprintf(buffer, "Wrote %02x to Port %02x", Value, Port);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 45e6e0
//---------------------------------------------------------------------------

byte __fastcall ECOINSND::Z80_RDMEM(word A)
{
  byte value = 0;

  if ( A < sizeof(memory) )
    value = memory[A];
  else if ( A < RAM_START )
    value = command[A & 1];
  else if ( A < RAM_END )
    value = ram[A - RAM_START];
  else {
    sprintf(buffer, "Read from Unhandled MMIO %04x @ %04x", A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  return value;
}
// 45e710
//---------------------------------------------------------------------------

void __fastcall ECOINSND::Z80_WRMEM(word A, byte V)
{
  if ( A < sizeof(memory) ) {
    sprintf(buffer, "Attempted ROM write value %02x to %04x @ %04x", V, A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  else if ( A < RAM_START )
    ;
  else if ( A < RAM_END )
    ram[A - RAM_START] = V;
  else if ( A >= 0x8000 && A < 0xa000 ) {
    if ( A > 0x8001 ) {
      sprintf(buffer, "Wrote %02x to Sound %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    if ( A & 1 )
      snd2.write(V, 0);
    else
      snd1.write(V, 0);
  }
  else {
    sprintf(buffer, "Wrote %02x to MMIO %04x @ %04x", V, A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( write_list.count )
    check_write(A, V, R.PC.W.l);
}
// 45e7f8
//---------------------------------------------------------------------------

int __fastcall ECOINSND::Z80_Interrupt(void)
{
  int vector = Z80_IGNORE_INT;

  if ( nmi )
    vector = Z80_NMI_INT;
  else if ( irq && R.IFF1 )
    vector = IRQ_VECTOR;
  irq = false;					// an interrupt is lost when it is disabled
  nmi = false;
  return vector;
}
// 45e980
//---------------------------------------------------------------------------

int ECOINSND::disasm(int pc, char *buff, char **labels, int)
{
  // v20.1 always reads from the ROM, even behind its end
  if ( pc >= RAM_START && pc < RAM_END - 4 )
    return Z80_Dasm(&ram[pc - RAM_START], buff, pc, labels);
  if ( (unsigned int)pc >= sizeof(memory) )
    return 0;
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 45e9bc
//---------------------------------------------------------------------------

int ECOINSND::getpc(void)
{
  return R.PC.W.l;
}
// 45e9dc
//---------------------------------------------------------------------------

int ECOINSND::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
      return 0x10000;
    case 1 :
      return sizeof(memory);
    case 2 :
      return sizeof(ram);
  }
  return 0;
}
// 45e9e4
//---------------------------------------------------------------------------

int ECOINSND::getmemory(unsigned int address, int, int)
{
  if ( address < sizeof(memory) )
    return memory[address];
  if ( address >= RAM_START && address < RAM_END )
    return ram[address - RAM_START];
  return -1;
}
// 45ea08
//---------------------------------------------------------------------------

void ECOINSND::setmemory(int address, Byte value, int)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_START] = value;
}
// 45ea40
//---------------------------------------------------------------------------

void ECOINSND::ClearRAM(void)
{
}
// 45ea60
//---------------------------------------------------------------------------
