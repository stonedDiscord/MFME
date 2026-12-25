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
#include "ecoinsnd.h"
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
//      void __fastcall TECOINSND::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

__fastcall TECOINSND::TECOINSND(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
//    Priority = tpLowest;
    board_type = ECOIN_SOUND;
    MatrixDebug->SetProcess(this,2);
    board.setparent(this);
    Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TECOINSND::Run()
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

void ECOINSND::setparent(TECOINSND *AParent)
{
  parent = AParent;
}
//---------------------------------------------------------------------------

void __fastcall TECOINSND::load_intelhex(void)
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

void __fastcall TECOINSND::hard_reset(void)
{
  board.refresh = 0;
  board.nmi = board.irq = false;
  board.innmi = board.inirq = false;
  board.irqcnt = board.nmicnt = 0;
  board.Z80_Reset();
  board.cycles = 0;
  board.snd1.SN76496_init(2000000, 0xff, 64000);
  board.snd2.SN76496_init(2000000, 0xff, 64000);
}

//---------------------------------------------------------------------------
int ECOINSND::execute(void)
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
      MatrixDebug->Halt();
      parent->state = 10;
      break;
    case 5:
      parent->hard_reset();
    case 6:
      MatrixDebug->RunClick(NULL);
      break;
    default:
      parent->Stopped = true;
      break;
  }
  if ( (refresh % 1000) == 0 && !NoSound )
    UpdateSoundBufferEcoin(0);

  return 0;
}
//---------------------------------------------------------------------------

void __fastcall TECOINSND::UpdateDebug(void)
{
  MatrixDebug->Debug_Display();
}
//---------------------------------------------------------------------------

void __fastcall TECOINSND::UpdateTrace(void)
{
char buffer[150];
int count;
int addr;
Word pos;
char args[50];

  MatrixDebug->Code->Items->Clear();
  pos = sts + 1;
  for ( count = 0; count < TRACE_SIZE; count++ ) {
    addr = trace[pos].pc;
    addr &= 0xFFFF;
    board.dasm( addr, buffer);
    strncat( buffer, "                                        ", 40 - strlen(buffer));
    sprintf( args, "   %02x %02x %04x %04x %04X %04X",
             trace[pos].a, trace[pos].b,trace[pos].x,trace[pos].y,trace[pos].u,trace[pos].s);
    strcat( buffer, args);
    MatrixDebug->Code->Items->Add(buffer);
    pos = ( pos + 1 ) % TRACE_SIZE;
  }
}
//---------------------------------------------------------------------------

byte ECOINSND::Z80_In (word Port)
{
//  irq = false;
  sprintf(buffer, "Read Port %02x", Port);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  return 0xff;
}

void ECOINSND::Z80_Out (word Port,byte Value)
{
  sprintf(buffer, "Wrote %02x to Port %02x", Value, Port);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

unsigned ECOINSND::Z80_RDMEM(word A)
{
char buffer[150];
Byte ret = 0;

  switch (A & 0xe000) {
    // Read from ROM
    case 0x0000:
    case 0x2000:
      // Read from RAM/ROM
      ret = memory[A];
      break;
    case 0x6000:
      if (A < 0x6400) {
        ret = memory[A];
      } else {
          sprintf(buffer, "Read from Unhandled MMIO %04x @ %04x", A, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    default:
    // MMIO
          sprintf(buffer, "Read from Unhandled MMIO %04x @ %04x", A, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }

  return ret;
}

void ECOINSND::Z80_WRMEM(word A,byte V)
{
char buffer[150];

  switch (A & 0xe000) {
    // Write To ROM!!
    case 0x0000:
    case 0x2000:
      sprintf(buffer, "Attempted ROM write value %02x to %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    // Write To RAM
    case 0x6000:
      if (A < 0x6400) {
        memory[A] = V;
      } else {
        sprintf(buffer, "Wrote %02x to MMIO %04x @ %04x", V, A, R.PC.W.l);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    // MMIO
    case 0x8000:
      if (A == 0x8001)
        snd2.SN76496Write(V);
      else if (A == 0x8000)
        snd1.SN76496Write(V);
      else {
        sprintf(buffer, "Wrote %02x to MMIO %04x @ %04x", V, A, R.PC.W.l);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    default:
      sprintf(buffer, "Wrote %02x to MMIO %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
}

unsigned ECOINSND::Z80_RDSTACK(word A)
{
  return Z80_RDMEM(A);
}

void ECOINSND::Z80_WRSTACK(word A,byte V)
{
  Z80_WRMEM(A,V);
}

void ECOINSND::Z80_Patch (Z80_Regs *Regs)
{
  // Nothing required here for now
}

void ECOINSND::Z80_Reti (void)
{
    inirq = false;
}

void ECOINSND::Z80_Retn (void)
{
    innmi = false;
}

int ECOINSND::Z80_Interrupt(void)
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

bool ECOINSND::Z80_InstHook(int PC)
{
}
//---------------------------------------------------------------------------

int ECOINSND::dasm(int pc, char *buffer)
{
  return Z80_Dasm(&memory[pc], buffer, pc);
}

//---------------------------------------------------------------------------
void __fastcall TECOINSND::UpdateMatrix(void)
{
//  UpdateMatrixs(board.map);
}
//---------------------------------------------------------------------------
int __fastcall TECOINSND::getpc(void)
{
  return board.R.PC.W.l;
}
//---------------------------------------------------------------------------
int __fastcall TECOINSND::getmemory(int address)
{
  if ( address <= 0xffff )
    return board.memory[address];
  else
    return -1;
}
//---------------------------------------------------------------------------
void __fastcall TECOINSND::setmemory(int address, Byte value)
{
  board.memory[address] = value;
}
//---------------------------------------------------------------------------
int __fastcall TECOINSND::dasm(int pc, char *buffer)
{
  return board.dasm(pc,buffer);
}
//---------------------------------------------------------------------------
void __fastcall TECOINSND::ClearRAM(void)
{
  for ( int i = 6000; i < 0x7000; i++ )
    board.memory[i] = 0;
}
//---------------------------------------------------------------------------
void __fastcall TECOINSND::SaveToStream(Byte *&ptr)
{
  savestate(ptr,board.memory);
  savestate(ptr,board.refresh);
  SaveToStream(ptr);
}
//---------------------------------------------------------------------------
void __fastcall TECOINSND::LoadFromStream(Byte *&ptr)
{
  readstate(ptr,board.memory);
  readstate(ptr,board.refresh);
  LoadFromStream(ptr);
}
//---------------------------------------------------------------------------

