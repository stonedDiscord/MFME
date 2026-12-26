//---------------------------------------------------------------------------
//	cpu.cpp
//
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "cpu.h"
//---------------------------------------------------------------------------

int __fastcall cpu_8bit::unk00(void)
{
  return 0;
}
// 42dc60
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::unk04(void)
{
}
// 42dc64
//---------------------------------------------------------------------------

int __fastcall cpu_8bit::read_word(int addr)
{
  int hi = read(addr);
  return (Word)((hi << 8) | read(addr + 1));
}
// 42dc68
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::write_word_hw(int addr, int value)
{
  write(addr, (Word)value >> 8);
  write(addr + 1, value);
}
// 42dca0
//---------------------------------------------------------------------------

Byte __fastcall cpu_8bit::read(int)
{
  return 0;
}
// 42dccc
//---------------------------------------------------------------------------

Byte __fastcall cpu_8bit::read_bank(int, int)
{
  return 0;
}
// 42dcd0
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::write(int, Byte)
{
}
// 42dcd4
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::write_word(int addr, int value)
{
  write2(addr, (Word)value >> 8);
  write2(addr + 1, value);
}
// 42dd98
//---------------------------------------------------------------------------

int __fastcall cpu_8bit::read2_word(int addr)
{
  int hi = read2(addr);
  return (Word)((hi << 8) | read2(addr + 1));
}
// 42ddc4
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::writeport(int, Byte, Byte)
{
}
// 42dcec
//---------------------------------------------------------------------------

Byte __fastcall cpu_8bit::readport(int)
{
  return 0;
}
// 42dd40
//---------------------------------------------------------------------------

void __fastcall cpu_8bit::init_flags(Byte zero, Byte negative, Byte carry, int, int)
{
  for ( int i = 0; i < 0x200; i++ ) {
    nz[i] = (i & 0xff) == 0 ? zero : (i & 0x80) ? negative : 0;
    if ( i > 0xff )
      nz[i] |= carry;
  }
}
// 42dcf4
//---------------------------------------------------------------------------

__fastcall cpu_8bit::cpu_8bit(void)
{
  insn = NULL;
  unk84 = 0;
  unk8c = 0;
  unk90 = 0;
  unk94 = 0;
}
// 42dd44
//---------------------------------------------------------------------------
