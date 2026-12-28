//---------------------------------------------------------------------------
//	dotmatrix.cpp
//
//	BFM dot matrix board
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "dotmatrix.h"
#include "systembase.h"
#include "diag.h"
#include "shared.h"

extern char buffer[];
//---------------------------------------------------------------------------

DOTMATRIX::DOTMATRIX(Byte machine_type)
{
  clock = 2000000;
  machine = machine_type;
}
// 45afe4
//---------------------------------------------------------------------------

void DOTMATRIX::hard_reset(Byte)
{
  reset();
  irq = false;
  nmi = false;
  blocks = 0;
  bcount = 0;
  unk781043 = 0;
  latch = 0;
  readpos = 0;
  writepos = 0;
  status = 0;
  pos = 0;
  memset(map, 0, sizeof(map));
  frame_in = 0;
  frame_out = 0;
  updated = false;
  set_busy(false);
  system->do_matrix();
}
// 45b070
//---------------------------------------------------------------------------

int DOTMATRIX::execute(void)
{
  int time;
  int *regs;

  trace_ptr->pc = pc.w.l;
  time = step();
  nmi_timer += time;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = m09.d.b.h;
    regs[3] = m09.d.b.l;
    regs[4] = m09.x.w.l;
    regs[5] = m09.y.w.l;
    regs[6] = m09.u.w.l;
    regs[7] = m09.s.w.l;
    regs[8] = m09.cc;
  }
  if ( nmi_timer >= 1000 ) {
    nmi_timer -= 1000;
    nmi = true;
  }
  if ( nmi )
    ENTER_INTERRUPT(M6809_NMI);
  else if ( irq )
    ENTER_INTERRUPT(M6809_IRQ);
  check_execute(pc.w.l, 0);
  return time;
}
// 45b108
//---------------------------------------------------------------------------

void DOTMATRIX::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 42 )
    strncat(text, "                                                    ", 42 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %02X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8]);
  strcat(text, line);
}
// 45b1c4
//---------------------------------------------------------------------------

Byte __fastcall DOTMATRIX::read(int addr)
{
  Word offset = addr;
  Byte value = 0;

  if ( offset >= 0x4000 )
    value = memory[offset];
  else if ( offset < 0x2000 )
    value = ram[offset];
  else if ( offset == 0x3000 ) {
    if ( readpos != writepos ) {
      value = input[readpos++];
      if ( readpos >= MATRIX_INPUT )
        readpos = 0;
      if ( readpos == writepos )
        irq = false;
      else {
        sprintf(buffer, "Another char read %d write %d", readpos, writepos);
        DataWindow->AddMessage(buffer, 0xb0);
      }
    }
  } else if ( errors )
    state = MS_EXECUTE_BP;
  check_read(offset, value, pc.w.l);
  return value;
}
// 45b228
//---------------------------------------------------------------------------

void __fastcall DOTMATRIX::write(int addr, Byte value)
{
  Word offset = addr;

  if ( offset < 0x2000 )
    ram[offset] = value;
  else if ( offset < 0x4000 )
    switch ( offset ) {
      case 0x2000:
        if ( value & 1 )
          latch = 0;
        if ( (value ^ status) & 8 )
          set_busy(value & 8);
        status = value;
        break;
      case 0x2800:
        if ( map[pos] != value ) {
          updated = true;
          map[pos] = value;
        }
        pos++;
        if ( ++bcount >= 9 ) {
          bcount = 0;
          if ( ++blocks >= 21 ) {
            blocks = 0;
            pos = 0;
            if ( updated ) {
              memcpy(frames[frame_in++], map, sizeof(map));
              if ( frame_in >= MATRIX_FRAMES )
                frame_in = 0;
              system->do_matrix();
              updated = false;
            }
          }
        }
        break;
      case 0x3800:
        nmi = false;
        break;
      default:
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  check_write(offset, value, 0);
}
// 45b318
//---------------------------------------------------------------------------

int DOTMATRIX::getpc(void)
{
  return pc.w.l;
}
// 45b48c
//---------------------------------------------------------------------------

int DOTMATRIX::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
    case 1:
      return 0x10000;
    case 2:
      return 0x2000;
  }
  return 0;
}
// 45b494
//---------------------------------------------------------------------------

int DOTMATRIX::getmemory(unsigned int address, int, int)
{
  if ( address >= 0x4000 && address < 0x10000 )
    return memory[address];
  if ( address < 0x2000 )
    return ram[address];
  return -1;
}
// 45b4ac
//---------------------------------------------------------------------------

void DOTMATRIX::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < 0x2000 )
    ram[address] = value;
}
// 45b4e4
//---------------------------------------------------------------------------

int DOTMATRIX::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 0);
}
// 45b4fc
//---------------------------------------------------------------------------

void DOTMATRIX::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 45b50c
//---------------------------------------------------------------------------

// A character from the machine

void DOTMATRIX::receive(Byte chr)
{
  input[writepos++] = chr;
  if ( writepos >= MATRIX_INPUT )
    writepos = 0;
  irq = true;
  latch = 1;
}
// 45b524
//---------------------------------------------------------------------------

// The busy line of the board is one of the machine's inputs

void DOTMATRIX::set_busy(bool on)
{
  int nbr;

  if ( MatrixBusyLine != 0xff )
    nbr = MatrixBusyLine;
  else
    switch ( machine ) {
      case BFM_SCORPION2:
        nbr = 0x40;
        break;
      case 12:					// not ported yet
        nbr = 0x0e;
        break;
      case 16:
        nbr = 0x14;
        break;
      default:
        return;
    }
  if ( on )
    matrix[nbr >> 3] |= 1 << (nbr & 7);
  else
    matrix[nbr >> 3] &= ~(1 << (nbr & 7));
}
// 45b55c
//---------------------------------------------------------------------------
