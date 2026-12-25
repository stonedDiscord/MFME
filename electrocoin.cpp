 //---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <sys/stat.h>
#include <stdio.h>
#include <io.h>
#include "systembase.h"
#include "debug.h"
#include "diag.h"
#include "iomonitor.h"
#include "electrocoin.h"
#include "shared.h"

extern char buffer[];

//---------------------------------------------------------------------------
//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TECOIN::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

__fastcall TECOIN::TECOIN(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
//    Priority = tpLowest;
    board_type = ECOIN_SOUND;
    MainDebug->SetProcess(this,2);
    board.setparent(this);
    Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TECOIN::Run()
{
int cycles;

  board.refresh = 0;
  hard_reset();

  while ( !Terminated ) {
    cycles += board.execute();
    if ( cycles > Speed2 ) {
      Sleep(1);
      cycles = 0;
    }
  }
}
//---------------------------------------------------------------------------

void ECOIN::setparent(TECOIN *AParent)
{
  parent = AParent;
}
//---------------------------------------------------------------------------

void __fastcall TECOIN::load_intelhex(void)
{
FILE		*fp;
int		addr, count;
struct stat statbuf;
String filename;
int size;

  addr = 0;
  size = 0;

  for ( count = ROMList->Count; count ; count-- ) {
	fp = fopen(ROMList->Strings[count-1].c_str(), "rb");
    if ( fp != NULL ) {
      stat( ROMList->Strings[count-1].c_str(), &statbuf);
      size = statbuf.st_size;
      fread( &board.memory[addr], size, 1, fp);
      addr += size;
      fclose(fp);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TECOIN::hard_reset(void)
{
  board.refresh = 0;
  board.nmi = board.irq = false;
  board.innmi = board.inirq = false;
  board.irqcnt = board.nmicnt = 0;
  board.Z80_Reset();
  board.cycles = 0;
}

//---------------------------------------------------------------------------
int ECOIN::execute(void)
{
  int tv;
	int cycles;

  refresh++;
  if ( refresh == 800000 ) {
    refresh = 0;
  }

  switch ( parent->state ) {
    case 0:
      parent->Stopped = false;

      if (irqcnt >= 75000) {
        irq=true;
        irqcnt -= 75000;
      }
/*
      if ((nmicnt >= 3072) && (R.IM==1)) {
        nmi=true;
        nmicnt = 0;
      }
*/
      parent->sts = ++parent->sts % TRACE_SIZE;
      parent->trace[parent->sts].pc = R.PC.W.l;
      cycles = z80cpu::Z80_Step();
      parent->Total_cycles += cycles;
      nmicnt += cycles;
      irqcnt += cycles;

      parent->trace[parent->sts].a  = R.AF.B.l;
      parent->trace[parent->sts].b  = R.AF.B.h;
      parent->trace[parent->sts].x  = R.BC.W.l;
      parent->trace[parent->sts].y  = R.DE.W.l;
      parent->trace[parent->sts].u  = R.HL.W.l;
      parent->trace[parent->sts].s  = R.SP.W.l;
      if ( parent->state == 2 )
        break;
      if ( R.PC.W.l == parent->bp )
        parent->state = 2;
      break;
    case 1:
      parent->sts = ++parent->sts % TRACE_SIZE;
      parent->trace[parent->sts].pc = R.PC.W.l;
      cycles = z80cpu::Z80_Step();
      nmicnt += cycles;
      irqcnt += cycles;
      parent->Total_cycles += cycles;
      parent->trace[parent->sts].a  = R.AF.B.l;
      parent->trace[parent->sts].b  = R.AF.B.h;
      parent->trace[parent->sts].x  = R.BC.W.l;
      parent->trace[parent->sts].y  = R.DE.W.l;
      parent->trace[parent->sts].u  = R.HL.W.l;
      parent->trace[parent->sts].s  = R.SP.W.l;
    case 2:
    case 3:
    case 4:
      parent->do_debug();
      MainDebug->Halt();
      parent->state = 10;
      break;
    case 5:
      parent->hard_reset();
    case 6:
      MainDebug->RunClick(NULL);
      break;
    default:
      parent->Stopped = true;
      break;
  }

  return 0;
}
//---------------------------------------------------------------------------

void __fastcall TECOIN::UpdateDebug(void)
{
  MainDebug->Debug_Display();
}
//---------------------------------------------------------------------------

void __fastcall TECOIN::UpdateTrace(void)
{
char buffer[150];
int count;
int addr;
Word pos;
char args[50];

  MainDebug->Code->Items->Clear();
  pos = sts + 1;
  for ( count = 0; count < TRACE_SIZE; count++ ) {
    addr = trace[pos].pc;
    addr &= 0xFFFF;
    board.dasm( addr, buffer);
    strncat( buffer, "                                        ", 40 - strlen(buffer));
    sprintf( args, "   %02x %02x %04x %04x %04X %04X",
             trace[pos].a, trace[pos].b,trace[pos].x,trace[pos].y,trace[pos].u,trace[pos].s);
    strcat( buffer, args);
    MainDebug->Code->Items->Add(buffer);
    pos = ( pos + 1 ) % TRACE_SIZE;
  }
}
//---------------------------------------------------------------------------

byte ECOIN::Z80_In (word Port)
{
//  irq = false;
  sprintf(buffer, "Read Port %04x", Port);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  return 0xff;
}

void ECOIN::Z80_Out (word Port,byte Value)
{
  sprintf(buffer, "Wrote %02x to Port %04x", Value, Port);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

unsigned ECOIN::Z80_RDMEM(word A)
{
char buffer[150];
Byte ret = 0;

  switch (A & 0xe000) {
    // Read from ROM
    case 0x0000:
    case 0x2000:
    case 0x4000:
    case 0x6000:
      // Read from ROM
      ret = memory[A];
      break;
    case 0x8000:
      // Read from RAM
      ret = memory[A];
      break;
    default:
    // MMIO
          sprintf(buffer, "Read from Unhandled MMIO %04x @ %04x", A, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }

  return ret;
}

void ECOIN::Z80_WRMEM(word A,byte V)
{
char buffer[150];

  switch (A & 0xe000) {
    // Write To ROM!!
    case 0x0000:
    case 0x2000:
    case 0x4000:
    case 0x6000:
      sprintf(buffer, "Attempted ROM write value %02x to %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    // Write To RAM
    case 0x8000:
      memory[A] = V;
      break;
    default:
      sprintf(buffer, "Wrote %02x to MMIO %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
}

unsigned ECOIN::Z80_RDSTACK(word A)
{
  return Z80_RDMEM(A);
}

void ECOIN::Z80_WRSTACK(word A,byte V)
{
  Z80_WRMEM(A,V);
}

void ECOIN::Z80_Patch (Z80_Regs *Regs)
{
  // Nothing required here for now
}

void ECOIN::Z80_Reti (void)
{
    inirq = false;
}

void ECOIN::Z80_Retn (void)
{
    innmi = false;
}

int ECOIN::Z80_Interrupt(void)
{
int rv;

  if ((nmi) && (!innmi)) {
    rv = Z80_NMI_INT;
  } else
  if ((irq) && (R.IFF1)) {
    inirq = true;
    rv = Z80_INT_REQ;
  } else
    rv = Z80_IGNORE_INT;

  irq = false;
  nmi = false;
  return rv;
}

bool ECOIN::Z80_InstHook(int PC)
{
}
//---------------------------------------------------------------------------

int ECOIN::dasm(int pc, char *buffer)
{
  return Z80_Dasm(&memory[pc], buffer, pc);
}

//---------------------------------------------------------------------------
void __fastcall TECOIN::UpdateMatrix(void)
{
//  UpdateMatrixs(board.map);
}
//---------------------------------------------------------------------------
int __fastcall TECOIN::getpc(void)
{
  return board.R.PC.W.l;
}
//---------------------------------------------------------------------------
int __fastcall TECOIN::getmemory(int address)
{
  if ( address <= 0xffff )
    return board.memory[address];
  else
    return -1;
}
//---------------------------------------------------------------------------
void __fastcall TECOIN::setmemory(int address, Byte value)
{
  board.memory[address] = value;
}
//---------------------------------------------------------------------------
int __fastcall TECOIN::dasm(int pc, char *buffer)
{
  return board.dasm(pc,buffer);
}
//---------------------------------------------------------------------------
void __fastcall TECOIN::ClearRAM(void)
{
  for ( int i = 8000; i < 0x9000; i++ )
    board.memory[i] = 0;
}
//---------------------------------------------------------------------------
void __fastcall TECOIN::SaveToStream(Byte *&ptr)
{
  savestate(ptr,board.memory);
  savestate(ptr,board.refresh);
  SaveToStream(ptr);
}
//---------------------------------------------------------------------------
void __fastcall TECOIN::LoadFromStream(Byte *&ptr)
{
  readstate(ptr,board.memory);
  readstate(ptr,board.refresh);
  LoadFromStream(ptr);
}
//---------------------------------------------------------------------------

