 //---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <sys/stat.h>
#include <stdlib.h>
#include <io.h>
#include "systembase.h"
#include "configuration.h"
#include "iomonitor.h"
#include "debug.h"
#include "scorpion4.h"
#include "sim.h"
#include "diag.h"
#include "shared.h"
#include "sample.h"

//---------------------------------------------------------------------------
//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TSCORPION4::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

extern char buffer[];

__fastcall TSCORPION4::TSCORPION4(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
//  Priority = tpLowest;
  board_type = BFM_SCORPION4;
  MainDebug->SetProcess(this,1);
  board.setparent(this);
  Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TSCORPION4::Run()
{
int cycles;

  SetReels(&board.reel, 10, 5);

  while ( !Terminated ) {
    cycles += board.execute();
    if ( cycles > Speed ) {
      Sleep(1);
      cycles = 0;
    }
  }
}
//---------------------------------------------------------------------------

void SCORPION4::setparent(TSCORPION4 *Aparent)
{
  parent = Aparent;
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::saveram(void)
{
  TSystem::saveram(board.ram,sizeof(board.ram));
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::load_intelhex(void)
{
FILE		*fp;
int		addr;
struct stat statbuf;
Byte	n;
String filename;
int size, count, total_size;

  addr = 1;
  total_size = 0;
  for ( count = 0; count < ROMList->Count; count++ ) {
	fp = fopen(ROMList->Strings[count].c_str(), "rb");
    if ( fp != NULL ) {
      stat( ROMList->Strings[count].c_str(), &statbuf);
      size = statbuf.st_size;

      for ( ; size != 0; size-- ) {
		n = fgetc(fp);
		board.rom[addr] = n;
        addr+=2;
	  }
      fclose(fp);
    }
    total_size += size;
    switch ( count ) {
      case 0:
        addr = 0;
        break;
      case 1:
        addr = 0x100001;
        break;
      case 2:
        addr = 0x100000;
        break;
      case 3:
        addr = 0x200001;
        break;
      case 4:
        addr = 0x200000;
        break;
    }
  }

  filename = Game.SubString(1, Game.Pos(".")) + "ram";

  fp = fopen(filename.c_str(), "rb");
  if (fp) {
    fread( board.ram, sizeof(board.ram), 1, fp);
    fclose(fp);
  }

/*
  if ( !FileExists("rom.hex") ) {
    fp = fopen("rom.hex", "wb");
    fwrite(rom, total_size, 1, fp);
    fclose(fp);
  }
*/
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::hard_reset(void)
{
  board.refresh = 0;
  board.reset();
  board.meter.reset();
  board.display.reset();
  board.duart.reset();
  board.hopper.reset();
  board.sec.reset();
  board.serialhopper.reset();
  if ( Sound )
    Sound->ymz280b_reset();
  do_display();
//  board.cycles = 0;
  board.reel.clear();
  board.sim->setportb(0x8040);
}

//---------------------------------------------------------------------------
int SCORPION4::execute(void)
{
	int cycles;

    switch ( parent->state ) {
      case 0:
        refresh++;
        if ( refresh == 5000 ) {
          if ( lamp.update() )
            parent->do_lamp();
          if ( seg7.update() )
            parent->do_led_display();
//          duart.update();
          if ( meter.update() )
            parent->do_meter();
          hopper.update();
          if ( cointimer ) {
            cointimer--;
            if ( cointimer == 15 ) {
              coin &= ~coinTag;
            }
          }
          display.update();
          if ( display.display_changed )
              parent->do_display();
          refresh = 0;
        }
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m68k_cpu.pc;
        cycles = mc68307::execute();
        parent->Total_cycles += cycles;
        duart.tick(cycles);
        if ( duart.recvb ) {
          duart.ReceiveCharB(duart.tbb);
          serialhopper.dochar(duart.tbb);
          duart.recvb = false;
        }
        serialhopper.tick(cycles);
       if ( serialhopper.data ) {
          duart.ReceiveCharB(serialhopper.txchar);
          serialhopper.data = false;
        }   
        if ( mux_int ) {
          mux_int = false;
          signal_interrupt(sim->sim.reg.licr2 & 7,(sim->sim.reg.pivr & 0xf0) | 0x09);
        }
        if ( duart.isr & duart.imr )
          signal_interrupt( sim->sim.reg.licr2 & 7, (sim->sim.reg.pivr & 0xf0) | 0x09 );
        if ( parent->state == 2 )
          break;
        if ( m68k_cpu.pc == parent->bp )
          parent->state = 4;
        break;
      case 1:
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m68k_cpu.pc;
        cycles = mc68307::execute();
        parent->Total_cycles += cycles;
        duart.tick(cycles);
        if ( duart.isr & duart.imr )
          signal_interrupt( sim->sim.reg.licr2 & 7, (sim->sim.reg.pivr & 0xf0) | 0x09 );
        if ( parent->state == 1 )
          parent->state = 4;
      case 2: // Read Break
      case 3: // Write Break
      case 4: // Execute break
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

  return cycles;
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateTrace(void)
{
char buffer[80];
int count;
int addr;
Word pos;

  MainDebug->Code->Items->Clear();
  pos = sts + 1;
  for ( count = 0; count < TRACE_SIZE; count++ ) {
    addr = trace[pos++ % TRACE_SIZE].pc;
    board.dasm( addr, buffer);
    MainDebug->Code->Items->Add(buffer);
  }

}
//---------------------------------------------------------------------------
int  SCORPION4::m68k_read_immediate_8(int address, int cs)
{
  switch ( cs ) {
    case 1:
      return rom[address];
    case 2:
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      return ram[address];
    default:
      parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------
int  SCORPION4::m68k_read_immediate_16(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = rom[address];
      value = rom[address+1] + (value << 8);
      return value;
    case 2:
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      value = ram[address];
      value = ram[address+1] + (value << 8);
      return value;
    default:
      parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------
int  SCORPION4::m68k_read_immediate_32(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = rom[address];
      value = rom[address+1] + (value << 8);
      value = rom[address+2] + (value << 8);
      value = rom[address+3] + (value << 8);
      return value;
    case 2:
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      value = ram[address];
      value = ram[address+1] + (value << 8);
      value = ram[address+2] + (value << 8);
      value = ram[address+3] + (value << 8);
      return value;
    default:
      parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------

/* Read an instruction (16-bit word immeditately after PC) */
int  SCORPION4::m68k_read_instruction(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = rom[address];
      value = rom[address+1] + (value << 8);
      return value;
    default:
      parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------

/* Write to anywhere */
void SCORPION4::m68k_write_memory_8(int address, int value, int cs)
{
  if ( (address & parent->write_mask) == parent->write_bp ) {
    parent->write_addr = address;
    parent->write_value = value;
    parent->write_count++;
    if ( parent->writebp )
      parent->state = 3;
  }

  switch ( cs ) {
    case 1: // Illegal ROM access
      break;
    case 2: // Ram
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 ) {
        ram[address] = value;
      } else {
        switch ( address & 0xffff0 ) {
          case 0x10000:  // Mux 1 ?
          case 0x10010:
          case 0x10020:
          case 0x10030:
          case 0x10040:
          case 0x10050:
          case 0x10060:
          case 0x10070:
          case 0x10080:
          case 0x10090:
          case 0x100a0:
          case 0x100b0:
          case 0x100c0:
          case 0x100d0:
          case 0x100e0:
          case 0x100f0:
          case 0x10100:
          case 0x10110:
          case 0x10120:
          case 0x10130:
          case 0x10140:
          case 0x10150:
          case 0x10160:
          case 0x10170:
          case 0x10180:
          case 0x10190:
          case 0x101a0:
          case 0x101b0:
          case 0x101c0:
          case 0x101d0:
          case 0x101e0:
          case 0x101f0:
//          sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            if ( lamp.write(value, (address & 0xf0) >> 4, 128 * (address >= 0x10100), 16) )
              parent->do_lamp();
            break;
          case 0x10280:
//            sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x10290:
//            sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x102f0: // LK0 - LK4
//            sprintf(buffer, "LK0 - LK4 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x10300:
            hopper.writeP03(value);
            if ( DataWindow->Misc->Checked ) {
              sprintf(buffer, "*** P0-P3 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
          case 0x10310: // PAYEN 1
            hopper.writepayen1(value);
            if ( DataWindow->Misc->Checked ) {
              sprintf(buffer, "PAYEN1 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
          case 0x10320:
//            sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x10330:
            if ( SECFitted ) {
//              sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
              sec.setclock(~value&0x20);
              if ( sec.updated )
                parent->do_sec();
            } else {
              Meter = (Meter & 0xc0) | (value & 0x3f);
              meter.write(Meter);
              if ( meter.meter_on )
                sim->pbin &= ~0x0040;
              else
                sim->pbin |= 0x0040;
              if ( MonitorActive )
                parent->do_io_meters();
            }
            break;
          case 0x10370:
//            sprintf(buffer, "LAMPEN %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x10380:  // ??
            break;
          case 0x11000:  // Mux 1 ?
          case 0x11010:
          case 0x11020:
          case 0x11030:
          case 0x11040:
          case 0x11050:
          case 0x11060:
          case 0x11070:
          case 0x11080:
          case 0x11090:
          case 0x110a0:
          case 0x110b0:
          case 0x110c0:
          case 0x110d0:
          case 0x110e0:
          case 0x110f0:
          case 0x11100:
          case 0x11110:
          case 0x11120:
          case 0x11130:
          case 0x11140:
          case 0x11150:
          case 0x11160:
          case 0x11170:
          case 0x11180:
          case 0x11190:
          case 0x111a0:
          case 0x111b0:
          case 0x111c0:
          case 0x111d0:
          case 0x111e0:
          case 0x111f0:
//                sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//                DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            if ( seg7.writebfm(value, (address & 0xf0) >> 4, address >= 0x11100) )
              parent->do_led_display();
            break;
          case 0x11240:
            if ( address & 2 ) {
              Sound->ymz280b_writedata(value);
//            sprintf(buffer, "yam write data %02X", value);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            } else {
              Sound->ymz280b_writereg(value);
//            sprintf(buffer, "yam write reg %02X", value);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
          case 0x11280:
//            sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x112f0: // LK5 + DVT0-DVT3
//            sprintf(buffer, "LK5 + DVT0-DVT3 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x11300: // Volume
            if ( (value ^ vcn) & 1 ) {
              if ( value & 1 ) {
                if ( value & 2 ) {
                  volume--;
                  if ( volume < 0 )
                    volume = 0;
                } else {
                  volume++;
                  if ( volume > 100 )
                    volume = 100;
                }
                Sound->SetMasterVolume(volume);
//                sprintf(buffer, "Volume %d u/d %02x to %08x(%d) @ %08x", volume, value, address, cs, m68k_cpu.pc);
//                DataWindow->AddMessage((AnsiString)buffer, 0xb0);
              }
              vcn = value;
            }
            break;
          case 0x11310: // PAYEN 2
            hopper.writepayen2(value);
            if ( DataWindow->Misc->Checked ) {
              sprintf(buffer, "PAYEN2 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
          case 0x11330: // Reel 4
            if ( SECFitted ) {
//              sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
//              sec.enable(value&0x20);
              sec.setdata(~value&0x10);
            } else {
              Meter = (Meter & 0x3f) | ((value & 0x30) << 2);
              meter.write(Meter);
              if ( meter.meter_on )
                sim->pbin &= ~0x0040;
              else
                sim->pbin |= 0x0040;
            }
            reel.write(value & 0x0f, 3);
            if ( reel.changed[3] )
              parent->do_reel();
//          sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//          DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x11370: // AC2 Alpha 2 data
//            sprintf(buffer, "AC2 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          case 0x11380: // VCN dig pot access ?
//            sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
//            DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            break;
          default:
            if ( DataWindow->Misc->Checked ) {
              sprintf(buffer, "write8 %02x to %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
        }
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      if ( address < 0x20 ) {
        duart.write(address>>1,value);
        if ( duart.op_changed ) {
          reel.writez(~duart.op);
          if ( reel.changed[4] || reel.changed[5] )
            parent->do_reel();
          if ( MonitorActive )
            IOMonitor->UpdateReel3(~duart.op, reel.reels[4].pos, reel.reels[5].pos);
        }
      }
//      sprintf(buffer, "write8 %02x to %08x(%d)", value, address, cs);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      display2.write_all(value & 4, value & 1, value & 2);
//      sprintf(buffer, "write8 %02x to %08x(%d)", value, address, cs);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------
void SCORPION4::m68k_write_memory_16(int address, int value, int cs)
{
  if ( (address & parent->write_mask) == parent->write_bp ) {
    parent->write_addr = address;
    parent->write_value = value;
    parent->write_count++;
    if ( parent->writebp )
      parent->state = 3;
  }

  switch ( cs ) {
    case 1:  // Illegal ROM access
      break;
    case 2:  // RAM
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 ) {
        ram[address] = value >> 8;
        ram[address+1] = value & 0xff;
      } else {
        sprintf(buffer, "write16 %04x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      if ( DataWindow->Misc->Checked ) {
        sprintf(buffer, "write16 %04x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      if ( DataWindow->Misc->Checked ) {
        sprintf(buffer, "write16 %04x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------
void SCORPION4::m68k_write_memory_32(int address, int value, int cs)
{
  if ( (address & parent->write_mask) == parent->write_bp ) {
    parent->write_addr = address;
    parent->write_value = value;
    parent->write_count++;
    if ( parent->writebp )
      parent->state = 3;
  }
  switch ( cs ) {
    case 1:  // Illegal ROM access
      break;
    case 2:  // RAM
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 ) {
        ram[address] = value >> 24;
        ram[address+1] = (value >> 16) & 0xff;
        ram[address+2] = (value >> 8) & 0xff;
        ram[address+3] = value & 0xff;
      } else {
        sprintf(buffer, "write32 %02x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      if ( DataWindow->Misc->Checked ) {
        sprintf(buffer, "write32 %08x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      if ( DataWindow->Misc->Checked ) {
        sprintf(buffer, "write32 %08x to %08x(%d)", value, address, cs);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
}
//---------------------------------------------------------------------------
int SCORPION4::m68k_read_memory_8(int address, int cs)
{
uint value = 0, init_addr = address;
int row;
const int st[] = { 0, 8, 16, 24, 4 };

  switch ( cs ) {
    case 1:
      value = rom[address & 0x1fffff];
      break;
    case 2:
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 )
        value = ram[address];
      else {
        switch ( address & 0xff000 ) {
          case 0x10000:  // Mux 1 ?
            switch ( address & 0xf00 ) {
              case 0x000:
                row = (address & 0xf0) >> 4;
                switch ( address & 0xf0 ) {
                  case 0x30:
                    value = ((matrix[row] & 0x1f) | st[STkey] ) + (matrix[row+8] << 5);
                    break;
                  case 0x00:
                  case 0x10:
                  case 0x20:
                    value = (matrix[row] & 0x1f) + (matrix[row+8] << 5);
                    break;
                  case 0x50:
                    value = ((matrix[row] & 0x1f) | JPkey ) + ((matrix[row+4] & 0x18) << 2);
                    break;
                  case 0x60:
                    value = ((matrix[row] & 0x1f) | PCkey ) + ((matrix[row+4] & 0x18) << 2);
                    break;
                  case 0x40:
                  case 0x70:
                    value = (matrix[row] & 0x1f) + ((matrix[row+4] & 0x18) << 2);
                    break;
                }
                break;
              case 0x100:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
              case 0x200:
                switch ( address & 0xf0 ) {
                  case 0x40:
                    if ( address & 1 ) {
                      value = hopper.readpay();    // SW24V & 12V & HOP0-4
                      if ( DataWindow->Misc->Checked ) {
                        sprintf(buffer, "SW24V & 12V & HOP0-4 %02x from %08x(%d) @ %08x", value, address, cs, m68k_cpu.pc);
                        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                      }
                    } else {
//                      sprintf(buffer, "COIN from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
//                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                      value = ~coin & 0x3f;
                      if ( SECFitted )
                        value |= (sec.readdata() << 6);
                    }
                    break;
                  case 0xe0:
                    value = 0x80;  // Blanking etc
                    break;
                  default:
                    if ( DataWindow->Misc->Checked ) {
                      sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    }
                }
                break;
              case 0x300:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
              default:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
            }
            break;
          case 0x11000:  // Mux 2 ?
            switch ( address & 0xf00 ) {
              case 0x000:
                switch ( address & 0xf0 ) {
                  case 0x00:
                    value = DIP1 & 0x1f;
                    break;
                  case 0x10:
                    value = (DIP1 >> 5) | ((DIP2 & 3) << 3);
                    break;
                  case 0x20:
                    value = (DIP2 & 0x7c) >> 2;
                    break;
                  case 0x30:
                    value = DIP2 >> 7;
                    break;
                  case 0x40:
                    value = TestSW ^ (DoorSwitch | CashSwitch);
//                    sprintf(buffer, "TestSW %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
//                    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    break;
                  default:
                    if ( DataWindow->Misc->Checked ) {
                      sprintf(buffer, "SWITCH MAT2 %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    }
                }
                break;
              case 0x100:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
              case 0x200:
                switch ( address & 0xf0 ) {
                  case 0x40:
                    if ( address & 2 ) {
                      value = Sound->ymz280b_readstatus();
//                      sprintf(buffer, "yam read status @ %08x", m68k_cpu.pc);
//                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    } else {
                      value = Sound->ymz280b_readdata();
//                      sprintf(buffer, "yam read mem @ %08x = %02x", m68k_cpu.pc, value);
//                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    }
                    break;
                  default:
                    if ( DataWindow->Misc->Checked ) {
                      sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                    }
                    break;
                }
                break;
              case 0x300:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
              default:
                if ( DataWindow->Misc->Checked ) {
                  sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
                  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
                }
                break;
            }
            break;
          default:
            if ( DataWindow->Misc->Checked ) {
              sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
              DataWindow->AddMessage((AnsiString)buffer, 0xb0);
            }
            break;
        }
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      if ( address < 0x20 ) {
        duart.ip = reel.optos;
        value = duart.read(address>>1);
      }
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      if ( DataWindow->Misc->Checked ) {
        sprintf(buffer, "read8 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
//      value = 0x80;
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( parent->readbp )
      parent->state = 2;
    parent->read_addr = init_addr;
    parent->read_value = value;
    parent->read_count++;
  }
  return value;
}
//---------------------------------------------------------------------------
int SCORPION4::m68k_read_memory_16(int address, int cs)
{
uint value = 0, init_addr = address;

  switch ( cs ) {
    case 1:
      address &= 0x7fffff;
      value = rom[address];
      value = rom[address+1] + (value << 8);
      break;
    case 2: // RAM
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 ) {
        value = ram[address];
        value = ram[address+1] + (value << 8);
      } else {
        sprintf(buffer, "read16 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      sprintf(buffer, "read16 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      sprintf(buffer, "read16 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( parent->readbp )
      parent->state = 2;
    parent->read_addr = init_addr;
    parent->read_value = value;
    parent->read_count++;
  }
  return value;
}
//---------------------------------------------------------------------------
int SCORPION4::m68k_read_memory_32(int address, int cs)
{
uint value = 0, init_addr = address;

  switch ( cs ) {
    case 1:
      address &= 0x7fffff;
      value = rom[address];
      value = rom[address+1] + (value << 8);
      value = rom[address+2] + (value << 8);
      value = rom[address+3] + (value << 8);
      break;
    case 2:
      address = address - ((sim->sim.reg.br1 & 0x1ffc) << 11);
      if ( address < 0x10000 ) {
        value = ram[address];
        value = ram[address+1] + (value << 8);
        value = ram[address+2] + (value << 8);
        value = ram[address+3] + (value << 8);
      } else {
        sprintf(buffer, "read16 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 3:
      address = address - ((sim->sim.reg.br2 & 0x1ffc) << 11);
      sprintf(buffer, "read32 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    case 4:
      address = address - ((sim->sim.reg.br3 & 0x1ffc) << 11);
      sprintf(buffer, "read32 from %08x(%d) @ %08x", address, cs, m68k_cpu.pc);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      break;
    default:
      if ( parent->errors )
        parent->state = 4;
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( parent->readbp )
      parent->state = 2;
    parent->read_addr = init_addr;
    parent->read_value = value;
    parent->read_count++;
  }
  return value;
}

//---------------------------------------------------------------------------

void SCORPION4::padat_updated(unsigned int changed, unsigned int value)
{
  if ( changed ) {
    reel.writex(value);
    if ( reel.changed[0] || reel.changed[1] ) {
      parent->do_reel();
    }
    if ( MonitorActive )
      IOMonitor->UpdateReel1(value, reel.reels[0].pos, reel.reels[1].pos);
  }
//  sprintf(buffer, "padat now %04x", value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

//---------------------------------------------------------------------------

void SCORPION4::pbdat_updated(unsigned int changed, unsigned int value)
{
  if ( changed & 0xf00 ) {
    reel.write((value >> 8) & 0xf, 2);
    if ( reel.changed[2] )
      parent->do_reel();
    if ( MonitorActive )
      IOMonitor->UpdateReel2((value >> 8) & 0xff, reel.reels[2].pos, reel.reels[3].pos);
  }
  if ( changed & 0x3 ) {
    sprintf(buffer, "pbdat now %04x", value);
    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
  if ( changed & 0x7000 ) {
    display.write_all(value & 0x4000, value & 0x1000, value & 0x2000);
    if ( display.display_changed || display.intensity_changed || display.char_changed )
      parent->do_display();
  }
//  sprintf(buffer, "pbdat now %04x", value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

//---------------------------------------------------------------------------

void SCORPION4::mbus_write(int device, int address, Byte data)
{
  sprintf(buffer, "write to device %d at %04x %02x", device, address, data);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  if ( device == 0xA0 )
    eeram[address] = data;
}

//---------------------------------------------------------------------------

Byte SCORPION4::mbus_read(int device, int address)
{
  sprintf(buffer, "read from device %d at %04x", device, address);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  if ( device == 0xA0 )
    return eeram[address];
}

//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateDisplay(void)
{
  UpdateDisplays(&board.display);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateWave(void)
{
  ;
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateLamp(void)
{
  UpdateLamps(&board.lamp, 256);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateIOMeters(void)
{
  IOMonitor->UpdateMeters(board.Meter);
}

//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
//---------------------------------------------------------------------------

void __fastcall TSCORPION4::UpdateSEC(void)
{
  UpdateSECs(&board.sec);
}
//---------------------------------------------------------------------------

int __fastcall TSCORPION4::getpc(void)
{
  return board.m68k_cpu.pc;
}
//---------------------------------------------------------------------------
int __fastcall TSCORPION4::getmemory(int address)
{
  uint cs = board.getcs(address,0);
  if ( cs )
    return board.m68k_read_memory_8(address,cs);
  else
    return 0;
}
//---------------------------------------------------------------------------
void __fastcall TSCORPION4::setmemory(int address, Byte value)
{
  uint cs = board.getcs(address,0);
  if ( cs )
    board.m68k_write_memory_8(address,value,cs);
}
//---------------------------------------------------------------------------
int __fastcall TSCORPION4::dasm(int pc, char *buffer)
{
  return board.dasm( pc, buffer);
}
//---------------------------------------------------------------------------
void __fastcall TSCORPION4::ClearRAM(void)
{
}

