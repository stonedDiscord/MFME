 //---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <sys/stat.h>
#include <stdlib.h>
#include <io.h>
#include "interface.h"
#include "configuration.h"
#include "iomonitor.h"
#include "diag.h"
#include "debug.h"
#include "mpu5.h"
#include "shared.h"

char buffer[30000];
char *ptr = buffer;
//---------------------------------------------------------------------------
//   Important: Methods and properties of objects in VCL can only be
//   used in a method called using Synchronize, for example:
//
//      Synchronize(UpdateCaption);
//
//   where UpdateCaption could look like:
//
//      void __fastcall TMPU5::UpdateCaption()
//      {
//        Form1->Caption = "Updated in a thread";
//      }
//---------------------------------------------------------------------------

__fastcall TMPU5::TMPU5(String AGame, String AGamePath, TStringList *AROM_list)
	: TSystem(AGame, AGamePath, AROM_list)
{
//  Priority = tpLowest;
  board_type = BARCREST_MPU5;
  MainDebug->SetProcess(this,1);
  board.setparent(this);
  Suspended = false;
}
//---------------------------------------------------------------------------
void __fastcall TMPU5::Run()
{
int cycles;

  SetReels(&board.reel, NBR_REELS, 0);

  while ( !Terminated ) {
    cycles += board.execute();
    if ( cycles > Speed ) {
      Sleep(1);
      cycles = 0;
    }
  }
}
//---------------------------------------------------------------------------

void MPU5::setparent(TMPU5 *AParent)
{
  parent = AParent;
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::saveram(void)
{
  TSystem::saveram(board.ram, 0x10000);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::load_intelhex(void)
{
FILE *fp;
int addr;
struct stat statbuf;
Byte n;
String filename;
int size, count, total_size;

  addr = 0;
  total_size = 0;
  for ( count = 0; count < ROMList->Count; count++ ) {
	fp = fopen(ROMList->Strings[count].c_str(), "rb");
    if ( fp != NULL ) {
      stat( ROMList->Strings[count].c_str(), &statbuf);
      size = statbuf.st_size;

      if ( ROMList->Count == 1 ) {
        for ( ; size != 0; size-- ) {
	      n = fgetc(fp);
	      board.rom[addr] = n;
          addr++;
	    }
        fclose(fp);
        total_size = statbuf.st_size;
      } else {
        for ( ; size != 0; size-- ) {
	      n = fgetc(fp);
	      board.rom[addr] = n;
          addr+=2;
	    }
        fclose(fp);
        total_size += 0x80000;
        switch ( count ) {
          case 0:
            addr = 1;
            break;
          case 1:
            addr = 0x100000;
            break;
          case 2:
            addr = 0x100001;
            break;
          case 3:
            addr = 0x200000;
            break;
          case 4:
            addr = 0x200001;
            break;
          case 5:
            addr = 0x300000;
            break;
          case 6:
            addr = 0x300001;
            break;
        }
      }
    }
  }

  LoadMPU5Sound(total_size);

  filename = Game.SubString(1, Game.Pos(".")) + "ram";

  fp = fopen(filename.c_str(), "rb");
  if (fp) {
    for ( addr = 0; addr < 0x10000; addr++ ) {
      n = fgetc(fp);
      board.ram[addr] = n;
    }
    fclose(fp);
  }

  if ( !FileExists("rom.hex") ) {
    fp = fopen("rom.hex", "wb");
    if ( fp ) {
      for ( count = 0; count < total_size; count++ )
       fputc( board.rom[count], fp);
      fclose(fp);
    }
  }

}
//---------------------------------------------------------------------------

void __fastcall TMPU5::hard_reset(void)
{
  board.refresh = 0;
  board.reset();
  board.meter.reset();
  board.display[0].reset();
  board.display[1].reset();
  board.display[2].reset();
  board.duart.reset();
  board.hoppr.reset();
  board.hoppr2.reset();
  board.sec.reset();
//  board.hoppr.coin_on_period = 200;
//  board.hoppr.coin_off_period = 300;
//  board.hoppr.start_delay = 1000;
  board.asic.reset();
  board.pic.reset();
  board.parent->do_display();
//  board.cycles = 0;
  board.current_sense = 0;
  matrix[10] = 0;
  cointimer = 0;
}

//---------------------------------------------------------------------------
int MPU5::execute(void)
{
	int cycles;
	Byte	do_int;
    struct reel5::reel *rptr, *rptr2;

    do_int = 0;
    switch ( parent->state ) {
      case 0:
        refresh++;
        if ( (refresh % 1300) == 0 ) {  // 4200
          rptr = &reelp.reels[0];
          rptr2 = &reel2.reels[0];
          for ( int i = 0; i < 5; i++, rptr++, rptr2++ ) {
            int mask = 8 << i;
            if ( reel.pos[i] < 3 || reel.pos[i] > 93 ) {
              rptr->opto = true;
              reelp.opto &= ~mask;
              reelp.last_opto |= mask;
            } else {
              rptr->opto = false;
              reelp.opto |= mask;
            }
            if ( reel.pos[i+5] < 3 || reel.pos[i+5] > 93 ) {
              rptr2->opto = true;
              reel2.opto &= ~mask;
              reel2.last_opto |= mask;
            } else {
              rptr2->opto = false;
              reel2.opto |= mask;
            }
          }
          reelp.Update();
          reel2.Update();
          rptr = &reelp.reels[0];
          rptr2 = &reel2.reels[0];
          for ( int i = 0; i < 5; i++, rptr++, rptr2++ ) {
            if ( rptr->changed ) {
              reel.state(rptr->ramp, i);
            }
            if ( rptr2->changed ) {
              reel.state(rptr2->ramp, i+5);
            }
          }
          if ( reel.changed[0] || reel.changed[1] || reel.changed[2] ||
               reel.changed[3] || reel.changed[4] || reel.changed[5] ||
               reel.changed[6] || reel.changed[7] || reel.changed[8] ||
               reel.changed[9] )
            parent->do_reel();

          if ( lamp.update(64) )
            parent->do_lamp();
          if ( seg7.update() )
            parent->do_led_display();
        }
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m68k_cpu.pc;
//        if ( (m68k_cpu.pc & 0xffff) == /*0xbb1a*/ 0xc0f4) {
//          char c = m68k_cpu.dr[0];
//          if ( c == '\n' ) {
//            DataWindow->Lines->Add(AnsiString(buffer));
//            ptr = buffer;
//          } else
//            ptr+=sprintf(ptr,"%c", c);
//        }
        if ( m68k_cpu.pc == CharAddr )
          m68k_cpu.dr[0] = 0x4f4c4420;
        cycles = mc68340::execute();
        duart.tick(cycles);
        if ( duart.isr & duart.imr )
          sim40->ext_signal_interrupt( 3 + 2 * IRQType, duart.ivr );
        parent->Total_cycles += cycles;
        sound_ref += cycles;
        if ( sound_ref > 1000 ) {
          sound_ref -= 1000;
          hoppr.update();
          hoppr2.update();
        }
        if ( serial->messageA ) {
          message( serial->bufferA, serial->lenA);
          serial->lenA = 0;
        }
        if ( parent->state == 2 )
          break;
        if ( m68k_cpu.pc == parent->bp )
          parent->state = 4;
        break;
      case 1:
        parent->sts = ++parent->sts % TRACE_SIZE;
        parent->trace[parent->sts].pc = m68k_cpu.pc;
//        if ( (m68k_cpu.pc & 0xffff) == 0xc0f4) {
//          char c = m68k_cpu.dr[0];
//          if ( c == '\n' ) {
//            DataWindow->Lines->Add(buffer);
//            ptr = buffer;
//          } else
//            ptr+=sprintf(ptr,"%c", c);
//        }
        cycles = mc68340::execute();
        duart.tick(cycles);
        parent->Total_cycles += cycles;
        if ( duart.isr & duart.imr )
          sim40->ext_signal_interrupt( 3, duart.ivr );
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
void __fastcall MPU5::message(Byte *ptr, Byte length)
{
int len, offset, reply, skip, unit;
unsigned char *ptr2;

  if ( (ptr[2] & 0xf) == 0xf ) {
    len = ptr[3];
    offset = 4;
  } else {
    len = ptr[2] & 0xf;
    offset = 3;
  }

  unit = (ptr[1] >> 1) & 3;
  switch ( (ptr[1] & 0xf0) >> 4) {
    case 0:
      switch ( ptr[2] & 0xf0 ) {
        case 0xA0:      // Alpha message
          display[1 + unit].enabled = true;
          display[1 + unit].writebuf( &ptr[offset], len);
          if ( display[1 + unit].display_changed || display[1].intensity_changed )
            parent->do_display();
          break;
        case 0xB0:      // LED messages
          ptr2 = &ptr[offset];
          if ( len && *ptr2 > 0 ) { // All leds
            skip = seg7.writebuf( ptr2, 8, unit );
            len -= skip;
            ptr2 += skip;
            parent->do_led_display();
          } else if ( len ) {
            ptr2 += 2;
            len -= 2;
          }
          if ( len && *ptr2 > 0) { // Lamp messages 1
            skip = lamp.writebuf( ptr2, 64, unit );
            len -= skip;
            ptr2 += skip;
            parent->do_lamp();
          } else if ( len ) {
            ptr2 += 2;
            len -= 2;
          }
          if ( len && *ptr2 > 0) { // Lamp messages 2
            skip = lamp.writebuf( ptr2, 128, unit );
            len -= skip;
            ptr2 += skip;
            parent->do_lamp();
          }
          break;
      }
      break;
    case 1:
      if ( unit == 0 ) {
        reply = reelp.Message( ptr, length );
        if ( reelp.lamp_changed )
          parent->do_reel_lamp();
      } else if ( unit == 1 ) {
        reply = reel2.Message( ptr, length );
        if ( reel2.lamp_changed )
          parent->do_reel_lamp();
      }
      serial->SendMessage( ptr, reply);
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateTrace(void)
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
int  MPU5::m68k_read_immediate_8(int address, int cs)
{
  switch ( cs ) {
    case 1:
      return rom[address];
    case 4:
      return ram[address & 0xffff];
    default:
      sprintf(buffer, "Read (BYTE) from %d %d\n", address, cs);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
}

int  MPU5::m68k_read_immediate_16(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = (rom[address] << 8) + rom[address+1];
      return value;
    case 4:
      address &= 0xffff;
      value = (ram[address] << 8) + ram[address+1];
      return value;
    default:
      sprintf(buffer, "Read (WORD) from %d %d\n", address, cs);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
}

int  MPU5::m68k_read_immediate_32(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = (rom[address] << 24) + (rom[address+1] << 16) + (rom[address+2] << 8) + rom[address+3];
      return value;
    case 4:
      address &= 0xffff;
      value = (ram[address] << 24) + (ram[address+1] << 16) + (ram[address+2] << 8) + ram[address+3];
      return value;
    default:
      sprintf(buffer, "Read (DWORD) from %d %d\n", address, cs);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
}

/* Read an instruction (16-bit word immeditately after PC) */
int  MPU5::m68k_read_instruction(int address, int cs)
{
uint value;

  switch ( cs ) {
    case 1:
      value = (rom[address] << 8) + rom[address+1];
      return value;
    case 4:
      address &= 0xffff;
      value = (ram[address] << 8) + ram[address+1];
      return value;
    default:
//      printf("Dodgy read\n");
      break;
  }
}

/* Write to anywhere */
void MPU5::m68k_write_memory_8(int address, int value, int cs)
{
  int old_address = address;
  if ( (address & parent->write_mask) == parent->write_bp ) {
    if ((value & parent->write_value_mask) == parent->write_value_bp ) {
      parent->write_addr = address;
      parent->write_value = value;
      if ( parent->writebp )
        parent->state = 3;
    }
  }

  switch ( cs ) {
    case 1: // Illegal ROM access
      break;
    case 2:
      address = address - (sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
        case 0xd0:
          pic.write(address,value);
          break;
        case 0xe0:  // Duart
          duart.write( address & 0xf, value);
          if ( duart.op_changed && MonitorActive )
            IOMonitor->UpdateAux1(duart.op);
          if ( duart.op_changed & 1 ) // Hopper Motor
            hoppr.motordrive( 1 - (duart.op & 1));
          if ( duart.op_changed & 4 ) // Hopper Motor
            hoppr2.motordrive( 4 - (duart.op & 4));
          if ( duart.op_changed & 0x60 ) {
            if ( duart.op_changed & 0x20 )
              display[0].enable( (duart.op & 0x20) >> 5);
            if ( duart.op_changed & 0x40 )
		      display[0].write_clock((duart.op & 0x40) >> 6,(duart.op & 0x80) >> 7);
            if ( display[0].display_changed || display[0].intensity_changed ) {
              parent->do_display();
              display[0].display_changed = false;
            }
          }
          break;
        case 0xf0:  // ASIC
          asic.write( address & 0xf, value);
          if ( asic.lowside_changed /*&& asic.highside*/ ) {
            if ( asic.lowselect ) {
              if ( lamp.write( asic.highside, asic.lowselect - 1, 0 ) )
                parent->do_lamp();
            }
          }
//          if ( asic.leds || asic.leds_changed ) {
//            sprintf(buffer,"lowside %x, leds %x", asic.lowside, asic.leds);
//            DataWindow->Lines->Add(AnsiString(buffer));
//          }
          if ( asic.lowside_changed && asic.lowselect ) {
            if ( seg7.writeca( asic.leds, ~asic.lowside, asic.lowselect - 1, 0) )
              parent->do_led_display();
          }
//          if ( asic.ledselect && ~asic.lowside ) {
//            sprintf(buffer,"lowside %x, leds %x", asic.lowside, asic.leds);
//            DataWindow->Lines->Add(AnsiString(buffer));
//            if ( seg7.write_data( ~asic.lowside, asic.ledselect - 1, 0 ) )
//              parent->do_led_display();
//          }
          if ( asic.dsp_command ) {
            asic.dsp_command = false;
            uint buff = m68k_read_immediate_32(0x5c,1);
            uint8 cs = getcs(buff, 0);
            uint8 command = m68k_read_memory_8(buff,cs);
            uint8 channel = m68k_read_memory_8(buff+1,cs);
            if ( channel == 4 )
              channel = 3;
            uint sample;
//            DataWindow->Lines->Add("Command 0x" + IntToHex(command,2) + " Channel " + IntToStr(channel));
            switch ( command ) {
              case 0x0c: // eDischarge
                asic.dsp_result = 0x03; // Complete
                break;
              case 0x02: // Start ENC
              case 0x22:
              case 0x42:
                asic.init = false;
                sample = m68k_read_memory_32(buff+2,cs);
                sprintf(buffer, "Start command %02x channel %02x sample %08x\n", command, channel, sample);
                DataWindow->AddMessage(AnsiString(buffer), 0xb0);
                MainForm->PlayMPU5(sample,channel);
                asic.dsp_result = 0x03; // Complete
                break;
              case 0x05:
              case 0x25:
              case 0x45:
                sprintf(buffer, "Stop command %02x channel %02x sample %08x\n", command, channel, sample);
                DataWindow->AddMessage(AnsiString(buffer), 0xb0);
                MainForm->StopMPU5(channel);
                asic.dsp_result = 0x03; // Complete
                break;
              case 0x06: // Global stop
                MainForm->StopAllMPU5();
                asic.dsp_result = 0x03; // Complete
                break;
              default:
                sprintf(buffer, "Unknown dsp command %02x %02x %02x %02x\n", command, channel,
                                m68k_read_memory_8(buff+2,cs), m68k_read_memory_8(buff+3,cs));
                DataWindow->AddMessage(AnsiString(buffer), 0xb0);
                break;
            }
          }
          if ( asic.status_led_changed ) {
            asic.status_led_changed = false;
            parent->do_status();
          sprintf(buffer, "Write (BYTE) to LED %08x %02x %02x", old_address, cs, value);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
          if ( asic.meters_changed ) {
            if ( SECFitted ) {
//              sec.enable(asic.meters&0x4);
              sec.enable(~asic.meters & 0x4);
              sec.setdata(~asic.meters & 0x1);
              sec.setclock(~asic.meters & 0x2);
              if ( sec.updated )
                parent->do_sec();
            } else
              meter.write(asic.meters);
            if ( MonitorActive )
              parent->do_io_meters();
          }
          break;
        default:
          sprintf(buffer, "Write (BYTE) to IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          break;
      }
      break;
    case 3:
      address &= 0xffff;
      ram[address] = value;
      break;
    case 4:  // Ram
      address &= 0xffff;
      ram[address] = value;
      break;
  }
}

void MPU5::m68k_write_memory_16(int address, int value, int cs)
{
//  if ( address & 1 )
//    printf("Address exception");
  if ( (address & parent->write_mask) == parent->write_bp ) {
    if ((value & parent->write_value_mask) == parent->write_value_bp ) {
      parent->write_addr = address;
      parent->write_value = value;
      if ( parent->writebp )
        parent->state = 3;
    }
  }

  switch ( cs ) {
    case 1:  // Illegal ROM access
      break;
    case 2:
      address = address - (sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
//        case 0xe0:  // Duart
//          printf("Duart access\n");
//          break;
        case 0xf0:  // ASIC
          asic.write16( address & 0xf, value);
          if ( asic.status_led_changed ) {
            asic.status_led_changed = false;
            parent->do_status();
          }
          break;
        case 0xd0: // Serial to pic
          pic.write(address, value);
          break;
        default:
          sprintf(buffer, "Write (WORD) to IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          break;
      }
      break;
    case 3:
      address &= 0xffff;
      ram[address] = value >> 8;
      ram[address+1] = value & 0xff;
      break;
    case 4:  // Ram
      address &= 0xffff;
      ram[address] = value >> 8;
      ram[address+1] = value & 0xff;
      break;
  }
}

void MPU5::m68k_write_memory_32(int address, int value, int cs)
{
//  if ( address & 3 )
//    printf("Address exception");
  if ( (address & parent->write_mask) == parent->write_bp ) {
    if ((value & parent->write_value_mask) == parent->write_value_bp ) {
      parent->write_addr = address;
      parent->write_value = value;
      if ( parent->writebp )
        parent->state = 3;
    }
  }
  switch ( cs ) {
    case 1:  // Illegal ROM access
      break;
    case 2:
      address = address - (sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
//        case 0xe0:  // Duart
//          printf("Duart access\n");
//          break;
        case 0xf0:  // ASIC
          asic.write32( address & 0xf, value);
          if ( asic.status_led_changed ) {
            asic.status_led_changed = false;
            parent->do_status();
          }
          break;
        default:
          sprintf(buffer, "Write (DWORD) to IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          break;
      }
      break;
    case 3:
      address &= 0xffff;
      ram[address] = value >> 24;
      ram[address+1] = (value >> 16) & 0xff;
      ram[address+2] = (value >> 8) & 0xff;
      ram[address+3] = value & 0xff;
      break;
    case 4:  // RAM
      address &= 0xffff;
      ram[address] = value >> 24;
      ram[address+1] = (value >> 16) & 0xff;
      ram[address+2] = (value >> 8) & 0xff;
      ram[address+3] = value & 0xff;
      break;
  }
}

int MPU5::m68k_read_memory_8(int address, int cs)
{
uint value, init_addr = address;
Byte old_pin;

  switch ( cs ) {
    case 1:
      value = rom[address & 0x7fffff];
      break;
    case 2:
      address = address - (sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
        case 0xd0:
          value = pic.read(address);
          break;
        case 0xe0: // Duart
          duart.ip = (DIP1 & ( 0x100 >> asic.lowselect)) ? 1 : 0; // OPT_SW
          if ( !SECFitted )
            duart.ip += (asic.meters > 0 /*|| !SECFitted*/ ) ? 0 : 16;    // METER_SENSE  16 For TOT
          else
            duart.ip += (sec.readdata()) ? 0 : 16;
          duart.ip += ((duart.op & 0xf) != 0xf) ? 32 : 0;                // PAYING
          duart.ip += 6;                                                 // NO AUX
          duart.ip += 0;                                                 // LAMP_SENSE 8
          value = duart.read(address & 0xf);
//          if ( m68k_cpu.pc == 0xd7a2 ) {
//            sprintf(buffer, "Read from duart ip %d @ %08X\n", value & 0x10, m68k_cpu.pc);
//            DataWindow->AddMessage(AnsiString(buffer), 0xb0);
//          }
          break;
        case 0xf0: // ASIC
          old_pin = asic.pin;
          switch ( HopperMPU5 ) {
            case 1:
              asic.pin = 1 - hoppr.optoread2(1, 0) + 2 - hoppr.optoread(2, 0);
              break;
            case 0:
              asic.pin = hoppr.optoread(1, duart.op & 2);
              break;
            case 2:
              asic.pin = hoppr.optoread(1, duart.op & 2) + hoppr2.optoread(4, duart.op & 8);
              break;
          }
//          if ( SECFitted )
//            asic.pin += ( sec.readdata() * 8 );
          if ( asic.pin != old_pin && MonitorActive )
            IOMonitor->UpdateAux2(asic.pin);
          value = asic.read(address & 0xf);
//          sprintf(buffer, "Read from asic %d @ %08X\n", address & 0xf, m68k_cpu.pc);
//          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          break;
        default:
          sprintf(buffer, "Read (BYTE) from IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          value = 0;
          break;
      }
      break;
    case 3:
      value = ram[address & 0xffff];
      break;
    case 4:
      value = ram[address & 0xffff];
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( (value & parent->read_value_mask) == parent->read_value_bp ) {
      parent->read_addr = init_addr;
      parent->read_value = value;
      if ( parent->readbp )
        parent->state = 2;
    }
  }
  return value;
}

int MPU5::m68k_read_memory_16(int address, int cs)
{
uint value, init_addr = address;

  if ( address & 1 )
    printf("Address exception");
  switch ( cs ) {
    case 1:
      address &= 0x7fffff;
      value = rom[address];
      value = rom[address+1] + (value << 8);
      break;
    case 2:
      address = address - (sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
//        case 0xe0: // Duart
//          printf("Duart access\n");
 //         break;
        case 0xf0: // ASIC
          value = asic.read16(address & 0xf);
          break;
        case 0xd0:
          value = pic.read(address);
          break;
        default:
          sprintf(buffer, "Read (WORD) from IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          value = 0;
          break;
      }
      break;
    case 3: // Protected
      address &= 0xffff;
      value = ram[address];
      value = ram[address+1] + (value << 8);
      break;
    case 4:
      address &= 0xffff;
      value = ram[address];
      value = ram[address+1] + (value << 8);
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( (value & parent->read_value_mask) == parent->read_value_bp ) {
      parent->read_addr = init_addr;
      parent->read_value = value;
      if ( parent->readbp )
        parent->state = 2;
    }
  }
  return value;
}

int MPU5::m68k_read_memory_32(int address, int cs)
{
uint value, init_addr = address;

  if ( address & 3 )
    printf("Address exception");
  switch ( cs ) {
    case 1:
      address &= 0x7fffff;
      value = (rom[address] << 24) + (rom[address+1] << 16) + (rom[address+2] << 8) + rom[address+3];
      break;
    case 2:
      address = address - ( sim40->sim40.reg.cs1ba & 0xffffff00);
      switch ( address & 0xf0 ) {
//        case 0xe0: // Duart
//          printf("Duart access\n");
//          break;
//        case 0xf0: // ASIC
//          value = asic.read32(address & 0xf);
//          break;
        default:
          sprintf(buffer, "Read (DWORD) from IO %d %d\n", address, cs);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          value = 0;
          break;
      }
      break;
    case 3:
    case 4:
      address &= 0xffff;
      value = (ram[address] << 24) + (ram[address+1] << 16) + (ram[address+2] << 8) + ram[address+3];
      break;
  }
  if ( (init_addr & parent->read_mask) == parent->read_bp ) {
    if ( (value & parent->read_value_mask) == parent->read_value_bp ) {
      parent->read_addr = init_addr;
      parent->read_value = value;
      if ( parent->readbp )
        parent->state = 2;
    }
  }
  return value;
}

//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateDisplay(void)
{
  UpdateDisplays(&board.display[0], 3);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateStatus(void)
{
  UpdateStatuss(board.asic.status_led);
}
//---------------------------------------------------------------------------
void __fastcall TMPU5::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateLamp(void)
{
  UpdateLamps(&board.lamp, NBR_LAMPS);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateReelLamp(void)
{
  if ( board.reelp.lamp_changed )
    UpdateReelLamps(&board.reelp,0);
  else
    UpdateReelLamps(&board.reel2,5);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateSEC(void)
{
  UpdateSECs(&board.sec);
}
//---------------------------------------------------------------------------

void __fastcall TMPU5::UpdateIOMeters(void)
{
  IOMonitor->UpdateMeters(board.asic.meters);
}
//---------------------------------------------------------------------------

int __fastcall TMPU5::getpc(void)
{
  return board.m68k_cpu.pc;
}
//---------------------------------------------------------------------------
int __fastcall TMPU5::getmemory(int address)
{
  uint cs = board.getcs(address,0);
  if ( cs )
    return board.m68k_read_memory_8(address,cs);
  else
    return -1;
}
//---------------------------------------------------------------------------
void __fastcall TMPU5::setmemory(int address, Byte value)
{
  uint cs = board.getcs(address,0);
  if ( cs )
    board.m68k_write_memory_8(address,value,cs);
}
//---------------------------------------------------------------------------
int __fastcall TMPU5::dasm(int pc, char *buffer)
{
  return board.dasm( pc, buffer);
}
//---------------------------------------------------------------------------
void __fastcall TMPU5::ClearRAM(void)
{
}

