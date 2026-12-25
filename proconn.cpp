 //---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <sys/stat.h>
#include <stdlib.h>
#include <io.h>
#include "systembase.h"
#include "diag.h"
#include "debug.h"
#include "iomonitor.h"
#include "Proconn.h"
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
//      void __fastcall TProconn::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------
__fastcall TProconn::TProconn(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
    board_type = PROJECT_PROCONN;
    MainDebug->SetProcess(this,1);
    board.setparent(this);
    Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TProconn::Run()
{
int count, cycles;

  SetReels(&board.reel, 4, 0);

  state = MS_EXECUTE_BP;

  while ( !Terminated ) {
    cycles += board.execute();
    if ( cycles > Speed ) {
      Sleep(1);
      cycles = 0;
    }
  }
//  while ( !Terminated ) {
//    count = 0;
//    Sleep(10);
//    while ( !Terminated && count < Speed ) {
//      board.execute();
//      count++;
//    }
//  }
}
//---------------------------------------------------------------------------
void Proconn::setparent(TProconn *Aparent)
{
  parent = Aparent;
}
//---------------------------------------------------------------------------
void __fastcall TProconn::hard_reset(void)
{
  board.refresh = 0;
  board.Z80_Reset();
  board.gi.AY8910_reset();
  board.gi.AY8910_set_clock(765000);
  board.ctc.reset();
  board.pio1.reset();
  board.pio2.reset();
  board.pio3.reset();
  board.pio4.reset();
  board.pio5.reset();
  board.meter.reset();
  board.reel.reset();
  board.display.reset();
  for (int i=0; i< 5; i++) {
//    board.reel.reels[i].startopto = 91;
//    board.reel.reels[i].endopto = 95;
    board.reel.pos[i] = 48;
  }
  board.cycles = 0;
  board.refresh = 0;
}
//---------------------------------------------------------------------------
void __fastcall TProconn::saveram(void)
{
  TSystem::saveram(&board.memory[0xf000], 0x800);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::load_intelhex(void)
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

  filename = Game.SubString(1, Game.Pos(".")) + "ram";

  fp = fopen(filename.c_str(), "rb");
  if (fp) {
    fread( &board.memory[0xf000], 0x800, 1, fp);
    fclose(fp);
  }
}
//---------------------------------------------------------------------------
int Proconn::execute(void)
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

      if ( (refresh % 1000) == 0 ) {
        seg7.update();
        if ( meter.update() )
          parent->do_meter();
      }
      if ((refresh % 2000) == 0) {
        if (lamp.update())
          parent->do_lamp();
      }

      parent->sts = ++parent->sts % TRACE_SIZE;
      parent->trace[parent->sts].pc = R.PC.W.l;
      cycles = z80cpu::Z80_Step();
      ctc.tick(cycles);
      parent->Total_cycles += cycles;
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
      ctc.tick(cycles);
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

  // And update sound
  if ( (refresh % 1200) == 0 && !NoSound )
    UpdateSoundBuffersys1(0);

  return cycles;
}
//---------------------------------------------------------------------------

byte Proconn::Z80_In (word Port)
{
char buffer[150];
byte RetV;

  Port = Port ^ 0xff;
  switch (Port & 0xf8) {
    case 0x80:
      pio1.in[0] = ~(matrix[strobe] & 0x3f);
      if (Port & 0x100)
        RetV = pio1.c_r((Port & 0x200) >> 9);
      else
        RetV = pio1.d_r((Port & 0x200) >> 9);
      break;
    case 0x40:
      if ( Port & 0x100)
        RetV = pio2.c_r((Port & 0x200) >> 9);
      else
        RetV = pio2.d_r((Port & 0x200) >> 9);
      break;
    case 0x20:
      pio3.in[1] = ~matrix[8]; // Coin Mech
      RetV = ((reel.optos & 0x08) << 4);
      RetV |= ((reel.optos & 0x10) << 2);
      RetV |= ((reel.optos & 0x20) );
      RetV |= ((reel.optos & 0x40) >> 2);
      pio3.in[0] = RetV ^ 0xf0;// ^ 0xff;
      if ( Port & 0x100)
        RetV = pio3.c_r((Port & 0x200) >> 9);
      else
        RetV = pio3.d_r((Port & 0x200) >> 9);
      if ((Port & 0x200) == 0) {
//          sprintf(buffer, "Opto Read %02x (Optos are %04x) @ %04x", RetV, reel.optos, R.PC.W.l);
//        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 0x10:
      if ( Port & 0x100)
        RetV = pio4.c_r((Port & 0x200) >> 9);
      else
        RetV = pio4.d_r((Port & 0x200) >> 9);
      break;
    case 0x08:
      if ( Port & 0x100)
        RetV = pio5.c_r((Port & 0x200) >> 9);
      else
        RetV = pio5.d_r((Port & 0x200) >> 9);
      break;
    default:
      switch (Port & 0x07) {
        case 0x06:
          // VFD Reset
          break;
        case 0x04:
          // Sound
          RetV = gi.AY8910Read();
          break;
        case 0x01:
          RetV = ctc.r(((Port & 0x200) >> 9) | ((Port & 0x100) >> 7));
          break;
        case 0x00:
          // SIO
          RetV = 0x04;
          break;
        default:
          sprintf(buffer, "Unhandled I/O read from %04x @ %04x", Port, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
          break;
      }
      break;
  }

  return RetV;
}
//---------------------------------------------------------------------------
void Proconn::Z80_Out (word Port,byte Value)
{
char buffer[150];
byte reelval;
byte rp1, rp2;

  Port = Port ^ 0xff;
  switch (Port & 0xf8) {
    case 0x80:
      if (Port & 0x100)
        pio1.c_w((Port & 0x200) >> 9, Value);
      else
        pio1.d_w((Port & 0x200) >> 9, Value);
      if (((Port & 0x200) == 0x200) || (Port & 0x100)) {
          sprintf(buffer, "Reel Pattern %02x", pio1.out[1]);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      reelval = ((pio1.out[1] & 0x01) << 2) | ((pio1.out[1] & 0x02) << 2);
      reelval |= (reelval >> 2);
      reelval ^= 0x03;
      rp1 = reelval << 4;
//      reel.write( reelval, 3 );
      reelval = ((pio1.out[1] & 0x04) | (pio1.out[1] & 0x08));
      reelval |= (reelval >> 2);
      reelval ^= 0x03;
      rp1 |= (reelval & 0x0f);
//      reel.write_x( reelval, 2 );
      reelval = ((pio1.out[1] & 0x10) >> 2) | ((pio1.out[1] & 0x20) >> 2);
      reelval |= (reelval >> 2);
      reelval ^= 0x03;
      rp2 = reelval << 4;
//      reel.write( reelval, 1 );
      reelval = ((pio1.out[1] & 0x40) >> 4) | ((pio1.out[1] & 0x80) >> 4);
      reelval |= (reelval >> 2);
      reelval ^= 0x03;
      rp2 |= (reelval & 0x0f);
//      reel.write_y( reelval, 0 );
      reel.write_x( rp2 );
      reel.write_y( rp1 );
      if (reel.changed[0] || reel.changed[1] || reel.changed[2] || reel.changed[3])
        parent->do_reel();
      if (MonitorActive) {
        IOMonitor->UpdateReel2(rp2, reel.pos[0], reel.pos[1]);
        IOMonitor->UpdateReel1(rp1, reel.pos[2], reel.pos[3]); // bogus
      }
      break;
    case 0x40:
     if ( Port & 0x100)
        pio2.c_w((Port & 0x200) >> 9, Value);
      else
        pio2.d_w((Port & 0x200) >> 9, Value);
/*
      reelval = ((pio2.out[1] & 0x01) << 3) | ((pio2.out[1] & 0x02));
      reelval |= (reelval >> 1);
      reelval ^= 0x05;
      reel.write( reelval, 4 );
      if (reel.changed[5])
        parent->do_reel();
*/
      display.write_all(1, (pio2.out[1] & 0x08) ^ 0x08, (pio2.out[1] & 0x04) ^ 0x04);
      if ( display.display_changed || display.intensity_changed )
         parent->do_display();

      if (MonitorActive) {
        IOMonitor->UpdateAux1(pio2.out[0]);
        IOMonitor->UpdateAux2(pio2.out[1]);
      }
      break;
    case 0x20:
      if ( Port & 0x100)
        pio3.c_w((Port & 0x200) >> 9, Value);
      else
        pio3.d_w((Port & 0x200) >> 9, Value);
      strobe = pio3.out[0] & 0x07;
      if (MonitorActive) {
        IOMonitor->UpdateLampSelects(pio3.out[0] & 0x07);
        IOMonitor->UpdateAux3(pio3.out[1] & 0x0f);
      }
      break;
    case 0x10:
      if ( Port & 0x100)
        pio4.c_w((Port & 0x200) >> 9, Value);
      else
        pio4.d_w((Port & 0x200) >> 9, Value);
      if (MonitorActive) {
        IOMonitor->UpdateTriacs(pio4.out[0]);
        IOMonitor->Update7segs(pio4.out[1]);
      }
      seg7.writejpm(pio4.out[1], strobe);
      if (seg7.updated[strobe])
        parent->do_led_display();
      break;
    case 0x08:
      if ( Port & 0x100)
        pio5.c_w((Port & 0x200) >> 9, Value);
      else
        pio5.d_w((Port & 0x200) >> 9, Value);
      if (MonitorActive) {
        IOMonitor->UpdateLampDrives1(pio5.out[0] | (pio5.out[1] << 8));
      }
      if ((lamp.write(pio5.out[0], strobe, 0)) || (lamp.write(pio5.out[1], strobe + 8, 0)))
        parent->do_lamp();
      break;
    default:
      switch (Port & 0x07) {
        case 0x06:
          // VFD Reset
          vfdreset = 1;
          if ((Port & 0xff00) == 0xfb00)
            vfdreset = 0;
         display.write_all(vfdreset, 1, 1);
         if ( display.display_changed || display.intensity_changed )
            parent->do_display();
          break;
        case 0x03:
        case 0x02:
          // Sound
          gi.AY8910Write(Port & 0x01, Value);
          break;
        case 0x01:
          ctc.w(((Port & 0x200) >> 9) | ((Port & 0x100) >> 7), Value);
          break;
        case 0x00:
          // SIO
          sprintf(buffer, "SIO Write %02x (%c) @ %04x", Value, Value, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
          break;
        default:
          sprintf(buffer, "Unhandled I/O write value %02x (%c) to %04x @ %04x", Value, Value, Port, R.PC.W.l);
          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
          break;
      }
      break;
  }
}
//---------------------------------------------------------------------------
unsigned Proconn::Z80_RDMEM(word A)
{
Byte ret = 0;

  switch (A & 0xf800) {
    case 0xf000:
        ret = memory[A & 0xf7ff];
      break;
    default:
        ret = memory[A];
        break;
  }

  return ret;
}
//---------------------------------------------------------------------------
void Proconn::Z80_WRMEM(word A,byte V)
{
char buffer[150];

  switch (A & 0xf800) {
    // Write To RAM
    case 0xf000:
      memory[A & 0xf7ff] = V;
      break;
    // Write To ROM!!
    default:
      sprintf(buffer, "Attempted ROM write value %02x to %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
  }
}
//---------------------------------------------------------------------------
unsigned Proconn::Z80_RDSTACK(word A)
{
  return Z80_RDMEM(A);
}
//---------------------------------------------------------------------------
void Proconn::Z80_WRSTACK(word A,byte V)
{
  Z80_WRMEM(A,V);
}
//---------------------------------------------------------------------------
void Proconn::Z80_Patch (Z80_Regs *Regs)
{
  // Nothing required here for now
}
//---------------------------------------------------------------------------
void Proconn::Z80_Reti (void)
{
  ctc.reti();
}
//---------------------------------------------------------------------------
void Proconn::Z80_Retn (void)
{
}
//---------------------------------------------------------------------------
int Proconn::Z80_Interrupt(void)
{
int rv;

  if (ctc.interrupt_check()) {
    rv = ctc.interrupt();
  } else
    rv = Z80_IGNORE_INT;

  return rv;
}
//---------------------------------------------------------------------------
bool Proconn::Z80_InstHook(int PC)
{
}
//---------------------------------------------------------------------------

int Proconn::dasm(int pc, char *buffer)
{
  return Z80_Dasm(&memory[pc], buffer, pc);
}

//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateDisplay(void)
{
 UpdateDisplays(&board.display,1);
}

void __fastcall TProconn::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateLamp(void)
{
  UpdateLamps(&board.lamp, 256);
  UpdateLedDisplays(&board.seg7);
}

//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
//---------------------------------------------------------------------------

int __fastcall TProconn::getpc(void)
{
  return board.R.PC.W.l;
}
//---------------------------------------------------------------------------
int __fastcall TProconn::getmemory(int address)
{
  if ( address >= 0 && address < 0x10000 )
    return board.memory[address];
  else
    return -1;
}
//---------------------------------------------------------------------------
void __fastcall TProconn::setmemory(int address, Byte value)
{
  board.memory[address] = value;
}
//---------------------------------------------------------------------------
int __fastcall TProconn::dasm(int pc, char *buffer)
{
  return board.dasm(pc,buffer);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::ClearRAM(void)
{
  for (int i = 0xf000; i < 0xf800; i++ )
    board.memory[i] = 0;
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateIOMeters(void)
{
//  IOMonitor->UpdateMeters(board.pia5.orb);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateIOTriacs(void)
{
//  IOMonitor->UpdateTriacs(board.pia6.orb);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateIOSinks(void)
{
//  IOMonitor->UpdateLampSelects(board.decoder.column);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateIOSelects(void)
{
//  IOMonitor->UpdateLampDrives1((board.pia1.orb << 8) + board.pia1.ora);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateIOReels(void)
{
//  IOMonitor->UpdateReel1(board.pia5.ora, board.reel.pos[2], board.reel.pos[3]);
//  IOMonitor->UpdateReel2(board.pia4.orb, board.reel.pos[0], board.reel.pos[1]);
//  IOMonitor->UpdateReel3(board.pia1.ora);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::SaveToStream(Byte *&ptr)
{
  savestate(ptr,board.memory);
  savestate(ptr,board.refresh);
//  board.SaveToStream(ptr);
  board.seg7.SaveToStream(ptr);
//  board.reel.SaveToStream(ptr);
  board.meter.SaveToStream(ptr);
  board.lamp.SaveToStream(ptr);
  board.triac.SaveToStream(ptr);
  board.gi.SaveToStream(ptr);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::LoadFromStream(Byte *&ptr)
{
  readstate(ptr,board.memory);
  readstate(ptr,board.refresh);
//  board.LoadFromStream(ptr);
  board.seg7.LoadFromStream(ptr);
//  board.reel.LoadFromStream(ptr);
  board.meter.LoadFromStream(ptr);
  board.lamp.LoadFromStream(ptr);
  board.triac.LoadFromStream(ptr);
  board.gi.LoadFromStream(ptr);
}
//---------------------------------------------------------------------------
void __fastcall TProconn::UpdateTrace(void)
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


