//---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <sys/stat.h>
#include <stdlib.h>
#include <io.h>
#include "systembase.h"
#include "debug.h"
#include "diag.h"
#include "iomonitor.h"
#include "space.h"
#include "shared.h"

extern char buffer[];

const char *spec6303regs[] = {
  "P1DDR(*)", "P2DDR", "PORT1(*)", "PORT2", "P3DDR(*)", "P4DDR(*)", "PORT3(*)", "PORT4(*)",
  "TCSR1", "FRCH", "FRCL", "OCR1H", "OCR1L", "ICRH", "ICRL", "TCSR2", "RMCR",
  "TRCSR1", "RDR", "TDR", "RP5CR", "PORT5", "P6DDR", "PORT6", "PORT7", "OCR2H",
  "OCR2L", "TCSR3", "TCONR", "T2CNT", "TRCSR2", "TSTREG(**)", "P5DDR", "P6CSR",
  "RES22", "RES23", "RES24", "RES25", "RES26", "RES27"
};

//---------------------------------------------------------------------------
//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TSPACE::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

__fastcall TSPACE::TSPACE(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
//  Priority = tpLowest;
  board_type = ACE_SPACE;
  MainDebug->SetProcess(this,1);
  board.setparent(this);
  Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TSPACE::Run()
{
int count;

  SetReels(&board.reel, 5, 5);

  while ( !Terminated ) {
    count = 0;
    Sleep(10);
    while ( !Terminated && count < Speed ) {
    board.execute();
      count++;
    }
  }
}
//---------------------------------------------------------------------------

void SPACE::setparent(TSPACE *AParent)
{
  parent = AParent;
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::saveram(void)
{
FILE		*fp;
String      filename;

  filename = CurrGamePath + Game.SubString(1, Game.Pos(".")) + "ram";
  chmod(filename.c_str(),S_IWRITE);
  fp = fopen(filename.c_str(), "wb");
  if (fp) {
    fwrite( &board.memory[0], 0x2000, 1, fp);
    fclose(fp);
  }
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::load_intelhex(void)
{
FILE		*fp;
int		addr;
struct stat statbuf;
String filename;
int size;
int count;

  addr = 0;
  size = 0;
  for ( count = 0; count < ROMList->Count; count++ ) {
	fp = fopen(ROMList->Strings[count].c_str(), "rb");
    if ( fp != NULL ) {
      stat( ROMList->Strings[count].c_str(), &statbuf);
      size += statbuf.st_size;
      fclose(fp);
    }
  }

  if ( size < 0x10000 )
    addr = 0x10000 - size;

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
    fread( &board.memory[0], 0x2000, 1, fp);
    fclose(fp);
  }
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::hard_reset(void)
{
  board.refresh = 0;
  board.m6800_subtype = M6800_TYPE_6303;
  board.reset();
  board.pia.reset();
  board.gi1.AY8910_reset();
  board.gi2.AY8910_reset();
//  board.misc.reset();
  board.meter.reset();
  board.display.reset();

  board.current_sense = 0;
}

//---------------------------------------------------------------------------
int SPACE::execute(void)
{
	  Byte	do_int;
    int     cycs;

    do_int = 0;
    refresh++;
    if ( refresh == 100000 )
      refresh = 0;
    switch ( parent->state ) {
      case 0:
        misc.update();
        if ( misc.zero_changed ) {
          if ( !misc.zero ) {
//            ptm.clock1();
//            pia1.set_cb1(0);
          } else {
//            pia1.set_cb1(1);
          }
        }
        if ( misc.timer_changed ) {
            if ( misc.timer ) {
//              pia2.set_ca1(1);
            } else {
//              pia2.set_ca1(0);
//            ptm.clock2();
            }
        }
        if ( (refresh % 1000) == 0 ) {
          lamp.update();
          seg7.update();
          if ( meter.update() )
            parent->do_meter();
        }
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m6800.pc.w.l;
        cycs = mc6800::execute();
        cycles += cycs;
        parent->Total_cycles += cycs;
//	    ptm.clock(cycs);
//      misc.clock(cycs);
//        if ( (ptm.sr & 0x80) && !(m6800.cc & 0x10) )
//          do_int |= 1;
        if ( !(m6800.cc & 0x10) && ((refresh % 20000) == 0) ) {
          // do_int |= 2; // Should this be commented?
        }
        if ( parent->state == 2 )
          break;
	    if ( do_int )
          ENTER_INTERRUPT(0xffea);
        if ( m6800.pc.w.l == parent->bp )
          parent->state = 2;
        break;
      case 1:
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m6800.pc.w.l;
        cycs = mc6800::execute();
        cycles += cycs;
//	    ptm.clock(cycs);
//      misc.clock(cycs);
//      if ( ptm.sr & 0x80 )
//        do_int |= 1;
//	    if ( do_int )
//        ENTER_INTERRUPT(0xfff8);
        if ( parent->in_int )
          break;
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
        break;
    }
    if ( (refresh % 1000) == 0 && !NoSound )
//      Form1->UpdateSoundBuffermpu3(cycles);

  return 0;
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateTrace(void)
{
char buffer[80];
int count;
int addr;
Word pos;

  MainDebug->Code->Items->Clear();
  pos = sts + 1;
  for ( count = 0; count < TRACE_SIZE; count++ ) {
    addr = trace[pos++ % TRACE_SIZE].pc;
    addr &= 0xFFFF;
    board.dasm( addr, buffer);
    MainDebug->Code->Items->Add(buffer);
  }

}
//---------------------------------------------------------------------------

Byte SPACE::read(Word addr)
{
Byte		ret = 0;

  //if ( addr < 0x2000 )
    ret = memory[addr];
/*  else if ( (addr & 0xc000) == 0x8000 ) {
	switch ( addr & 0xf800 ) {
		case 0x8800:
          ret = ptm.read((addr & 0x1f)>>2);
          break;
        case 0x9000:		// IC 3
          switch ( decoder.column ) {
            case 0:
            case 1:
            case 2:
            case 3:
              pia1.ora_in = (MainForm->matrix[decoder.column] << 2) + misc.zero;
              break;
            case 4:
              pia1.ora_in = ((MainForm->DIP1 & 1) << 7) + ((MainForm->DIP1 & 2) << 5) +
                            ((MainForm->DIP1 & 4) << 3) + ((MainForm->DIP1 & 8) << 1) +                            misc.zero;
                            ((MainForm->DIP1 & 16) >> 1) + ((MainForm->DIP1 & 32 ) >> 3) + misc.zero;                           misc.zero;
              break;
            case 5:
              pia1.ora_in = ((MainForm->DIP1 & 0x80) >> 1) + ((MainForm->DIP1 & 0x40) << 1) + misc.zero;
              break;
            case 6:
              pia1.ora_in = ((MainForm->DIP2 & 1) << 7) + ((MainForm->DIP2 & 2) << 5) +
                            ((MainForm->DIP2 & 4) << 3) + ((MainForm->DIP2 & 8) << 1) +                            misc.zero;
                            ((MainForm->DIP2 & 16) >> 1) + ((MainForm->DIP2 & 32 ) >> 3) + misc.zero;                           misc.zero;
              break;
            case 7:
              pia1.ora_in = ((MainForm->DIP2 & 0x80) >> 1) + ((MainForm->DIP2 & 0x40) << 1) + misc.zero;
              break;
          }
          ret = pia1.read(addr & 3);
          break;
        case 0x9800:		// IC 4
          pia2.ora_in = decoder.enabled << 7;
          ret = pia2.read(addr & 3);
          break;
        case 0xa000:		// IC 5
          pia3.orb_in = (pia3.orb & 0x80 ) ? reel.optos : 0;
          ret = pia3.read(addr & 3);
          break;
        case 0xa800:		// IC 6
          pia4.ora_in = MainForm->matrix[4];
          pia4.orb_in = MainForm->matrix[5];
          ret = pia4.read(addr & 3);
          break;
        default:
          if ( parent->errors )
            parent->state = 4;
          break;
	}
  } else if ( addr == MainForm->CharAddr )
     ret = memory[0x8001 + (m6800.x.w.l & 0x7fff)];
    else
     ret = memory[0x8000 + (addr & 0x7fff)];

*/
  if ( (addr & parent->read_mask) == parent->read_bp ) {
    if ( (ret & parent->read_value_mask) == parent->read_value_bp ) {
      parent->read_addr = addr;
      parent->read_value = ret;
      if ( parent->readbp )
        parent->state = 2;
    }
  }
  if (addr < 0x27) {
    if ((addr!=0x00) && (addr!=0x02) && (addr!=0x04) && (addr!=0x05) &&
        (addr!=0x06) && (addr!=0x07)) {
      sprintf(buffer, "<---- Read %02x from (%s)", ret, spec6303regs[addr]);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
    }
  }
  return ret;
}
//---------------------------------------------------------------------------


void SPACE::write(Word addr, Byte x)
{

  if ( addr < 0x2000 ) {
    if (addr < 0x27) {
      switch ( addr ) {
        case 0x00: // Port 1 DDR
        case 0x02: // Port 1
        case 0x04: // Port 3 DDR
        case 0x05: // Port 4 DDR
        case 0x06: // Port 3
        case 0x07: // Port 4
          memory[addr] = x;
          break;
        case 0x01: // Port 2 DDR
          port2ddr = x;
          break;
        case 0x03: // Port 2
          port2 = x;
          break;
        case 0x15: // Port 5
          port5 = x;
          break;
        case 0x17: // Port 6
          port6 = x;
          break;
      }
      if ((addr!=0x00) && (addr!=0x02) && (addr!=0x04) && (addr!=0x05) &&
        (addr!=0x06) && (addr!=0x07)) {
        sprintf(buffer, "----> Wrote %02x to (%s)", x, spec6303regs[addr]);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
    } else
      memory[addr] = x;
  } else {
    sprintf(buffer, "Wrote %02x to %04x (MMIO?)", x, addr);
    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
/*  else if ( (addr & 0xc000) == 0x8000 ) {
	switch ( addr & 0xf800 ) {
	  case 0x8800:			// IC2
        ptm.write((addr & 0x1f)>>2, x);
        if ( ptm.lat1_changed || ptm.t1_changed ) {
          misc.SetPeriod(0, ptm.lat1, ptm.cr1, ptm.lat1_changed, ptm.t1_changed, cycles );
          ptm.lat1_changed = false;
          ptm.t1_changed = false;
        }
        if ( ptm.lat2_changed || ptm.t2_changed ) {
          misc.SetPeriod(1, ptm.lat2, ptm.cr2, ptm.lat2_changed, ptm.t2_changed, cycles);
          ptm.lat2_changed = false;
          ptm.t2_changed = false;
        }
        if ( ptm.lat3_changed || ptm.t3_changed ) {
          misc.SetPeriod(2, ptm.lat3, ptm.cr3, ptm.lat3_changed, ptm.t3_changed, cycles);
          ptm.lat3_changed = false;
          ptm.t3_changed = false;
        }
		break;
	  case 0x9000:			// IC3 pa switches pb triacs
		pia1.write(addr & 3, x);
        if ( pia1.cb2_changed )
          printf("It's changed\n");
        if ( pia1.orb_changed) {
          if ( MonitorActive )
            IOMonitor->UpdateTriacs(pia1.orb + ( pia2.cb2 << 8) + ( pia3.cb2 << 9));
          triac.write(pia1.orb + ( pia2.cb2 << 8) + ( pia3.cb2 << 9));
        }
		if ( pia1.ca2_changed ) {
          decoder.write_A0(pia1.ca2);
          if ( decoder.column == 0 ) {
            parent->do_lamp();
            parent->do_led_display();
          }
          if ( MonitorActive )
            IOMonitor->UpdateLampSelects(decoder.column);
        }
		break;
	  case 0x9800:			// IC4 pa 7seg  pb lamps
		pia2.write(addr & 3, x);
        if ( pia2.ora_changed ) {
          if ( MainForm->SPACE_AUX == 0 )
            seg7.write_data_mpu3(pia2.ora, decoder.column);
          else {
            if ( MonitorActive )
              IOMonitor->UpdateMeters(pia2.ora ^ 0xff);
            meter.write((pia2.ora ^ 0xff) & 0x3f);
            if ( meter.meter_on && MainForm->MeterSense != -1 && ((pia2.ora^0xff) & MainForm->MeterMask))
              MainForm->MatrixChange3(MainForm->MeterSense, true);
            else
              MainForm->MatrixChange3(MainForm->MeterSense, false);
          }
        }
		if ( pia2.orb_changed ) {
          if ( MonitorActive )
            IOMonitor->UpdateLampDrives1(pia2.orb);
          lamp.write(pia2.orb,decoder.column,0);
        }
		if ( pia2.ca2_changed ) {
          decoder.write_A1(pia2.ca2);
          if ( decoder.column == 0 ) {
            parent->do_lamp();
            parent->do_led_display();
          }
          if ( MonitorActive )
            IOMonitor->UpdateLampSelects(decoder.column);
        }
        if ( pia2.cb2_changed ) {
          if ( MonitorActive )
            IOMonitor->UpdateTriacs(pia1.orb + ( pia2.cb2 << 8) + ( pia3.cb2 << 9));
          triac.write(pia1.orb + ( pia2.cb2 << 8) + ( pia3.cb2 << 9));
        }
		break;
	  case 0xa000:			// IC5 pa steppers pb optos
		pia3.write(addr & 3, x);
        if ( pia3.ora_changed ) {
          if ( MonitorActive )
            IOMonitor->UpdateReel1(pia3.ora, 0, 0);
          reel.write(pia3.ora);
          if ( reel.changed[0] || reel.changed[1] ||
               reel.changed[2] || reel.changed[3] )
            parent->do_reel();
        }
        if ( pia3.orb_changed )
          ;
        if ( pia3.ca2_changed ) {
          decoder.write_A2(pia3.ca2);
          if ( decoder.column == 0 ) {
            parent->do_lamp();
            parent->do_led_display();
          }
          if ( MonitorActive )
            IOMonitor->UpdateLampSelects(decoder.column);
        }
        if ( pia3.cb2_changed ) {
          if ( MonitorActive )
            IOMonitor->UpdateTriacs(pia1.orb);
          triac.write(pia1.orb + ( pia2.cb2 << 8) + ( pia3.cb2 << 9));
        }
        break;
	  case 0xa800:			// IC6 pa aux1 pb aux2
		pia4.write(addr & 3, x);
        if ( pia4.ora_changed ) {
          display.write(pia4.ora);
          if ( display.display_changed || display.intensity_changed )
            parent->do_display();
          }
//        if ( pia4.orb_changed )
//          printf("ORB changed to %d",pia4.orb);
		break;
      case 0xb000:
        break;
	  default:
        if ( parent->errors )
          parent->state = 4;
		break;
	}
  }
  */
  if ( (addr & parent->write_mask) == parent->write_bp ) {
    if ((x & parent->write_value_mask) == parent->write_value_bp ) {
      parent->write_addr = addr;
      parent->write_value = x;
      if ( parent->writebp )
        parent->state = 3;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1);
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateLamp(void)
{
  UpdateLamps(&board.lamp, 64);
}

//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
//---------------------------------------------------------------------------
int __fastcall TSPACE::getpc(void)
{
  return board.m6800.pc.w.l;
}
//---------------------------------------------------------------------------
int __fastcall TSPACE::getmemory(int address)
{
  if ( address >= 0 && address < 0x10000 ) {
//    if ( address >= 0x800 ) {
//      address &= 0x7fff;
//      address += 0x8000;
//    }
    return board.memory[address];
  } else
    return -1;
}
//---------------------------------------------------------------------------
void __fastcall TSPACE::setmemory(int address, Byte value)
{
  board.memory[address] = value;
}

//---------------------------------------------------------------------------
int __fastcall TSPACE::dasm(int pc, char *buffer)
{
  return board.dasm(pc,buffer);
}
//---------------------------------------------------------------------------
void __fastcall TSPACE::ClearRAM(void)
{
int i;

  for ( i = 0; i < 0x2000; i++ )
    board.memory[i] = 0;
}


