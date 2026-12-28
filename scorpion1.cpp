//---------------------------------------------------------------------------
//	scorpion1.cpp
//
//	BFM Scorpion 1
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "scorpion1.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 2000 reels 3 and 4       2a01 lamps               3406 serial port
 2200 reels 1 and 2       2a02 lamps               3407 serial data
 2400 alpha, inhibits     2e00 interrupt status    3408 second lamp strobe, optos
 2600 meters              3001 AY-3-8910 data      3409 lamps
 2800 payout triacs       3201 AY-3-8910 address   340a lamps
 2a00 lamp strobe, inputs 3404 inputs              3600 page
 3800 reels 5 and 6 or the sound board             3900 reels 5 and 6
 Any write above 8000 clears the interrupt and the watchdog.
*/

#define CLOCK			1000000
#define BAUD_CLOCK		76800
#define IRQ_TIME		1024
#define REEL_TIME		5000
#define WATCHDOG		500			// in units of 1000 instructions
#define DISPLAY_PERIOD	10000

extern char buffer[];

static const Word address_lines[16] = {					// ae007e
  0x0800, 0x1000, 0x0001, 0x0004, 0x0008, 0x0020, 0x0080, 0x0200,
  0x0100, 0x0040, 0x0002, 0x0010, 0x0400, 0x2000, 0x4000, 0x8000
};

static const Byte data_lines[8] = {						// ae0162
  0x02, 0x08, 0x20, 0x40, 0x10, 0x04, 0x01, 0x80
};

static const reel_profile scorpion1_profile = {			// ae00a0
  { 75000, 75000, 75000 }, 4, 2,
  { { 4, { 0.2f, -0.35f, 0.1f, 0.0f, 0.0f }, { 12, 8, 4, 0, 0 } },
    { 5, { 0.3f, -0.4f, 0.25f, -0.15f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};
//---------------------------------------------------------------------------

SCORPION1::SCORPION1()
{
}
// 6028b0
//---------------------------------------------------------------------------

__fastcall TSCORPION1::TSCORPION1(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                  TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL), matrix(BFM_SCORPION1)
{
  board_type = BFM_SCORPION1;
  has_debugger = BFM_SCORPION1;
  has_debugger2 = BFM_DOTMATRIX;
  SetProcess(&board, &matrix);
  board.clock = CLOCK;
  board.parent = this;
  board.has_matrix = false;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&scorpion1_profile);
  board.acia.OnTransmit = board.acia_transmit;
  board.acia.set_clock(board.clock, BAUD_CLOCK);
  board.pak.OnTransmit = board.pak_transmit;
  board.gi.AY8910_set_clock(board.clock, 0);
  memset(board.memory, 0, sizeof(board.memory));
  SetCoinTimes(0, 100, 5, 0);
  Effects->SetDone(board.sample_done);
  board.pak.set_clock(board.clock);
}
// 602498
//---------------------------------------------------------------------------

bool __fastcall TSCORPION1::HasTwoProcessors(void)
{
  return matrix.rom_size != 0;
}
// 602768
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 602778
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::InitReels(bool state)
{
  SetReels(&board.reel, 6, 7, 0);
  if ( state )
    do_autolamp();
}
// 6027e4
//---------------------------------------------------------------------------

int __fastcall TSCORPION1::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  matrix.rom_size = LoadROMs(ROMList2, matrix.memory, true, sizeof(matrix.memory), 0, 0);
  board.has_matrix = matrix.rom_size != 0;
  if ( !EncryptionType )
    Decode(board.memory, address_lines, 0, data_lines);
  return matrix.rom_size;
}
// 602810
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 602894
//---------------------------------------------------------------------------

void SCORPION1::hard_reset(Byte)
{
  refresh = 0;
  reset();
  meter.reset();
  display.reset(DISPLAY_PERIOD);
  display2.reset(DISPLAY_PERIOD);
  gi.AY8910_reset(1);
  acia.reset(0);
  acia.set_cts(0);
  irq = false;
  page = 3;
  page_base = page << 13;
  busy = false;
  locks = 7;
  triac_enable = 0;
  serial_latch_out = 0;
  sense_timer = 0;
  dim_timer = 0;
  lamp.set_show_brightness(0x100, false);
}
// 6029a8
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::hard_reset(void)
{
  board.hard_reset(1);
}
// 602a70
//---------------------------------------------------------------------------

int SCORPION1::execute(void)
{
  int time, i, input;
  int *regs;
  Byte mask;

  refresh++;
  if ( (refresh % 1000) == 0 ) {
    if ( watchdog ) {
      watchdog--;
      if ( !watchdog ) {
        state = MS_RESET;
        sprintf(buffer, "Watchdog Reset");
        DataWindow->AddMessage(buffer, 0xb0);
      }
    }
    if ( meter.update() )
      system->do_meter();
  }
  if ( reel_timer <= 0 ) {
    if ( triac.update(true) )
      system->do_triac();
    reel_timer += REEL_TIME;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( UPDType == 1 && !(sound_latch & 1) )		// the sample is repeated
    if ( !Effects->SamplePlaying(0) )
      Effects->PlaySample(tune, 0, false, 0, 0);

  trace_ptr->pc = pc.w.l;
  trace_ptr->page = page;
  time = step();

  irq_timer += time;
  reel_timer -= time;
  if ( display.update(time) )
    system->do_display();
  if ( display2.update(time) )
    if ( update_segments() )
      system->do_led_display();
  if ( dim_timer ) {
    dim_timer -= time;
    if ( dim_timer <= 0 ) {
      dim_timer = 0;
      lamp.set_show_brightness(0x100, false);
      system->do_lamp();
    }
  }
  if ( sense_timer > 0 ) {
    sense_timer -= time;
    if ( sense_timer <= 0 ) {
      input = TriacSenses[sense];
      mask = 1 << (input % 8);
      if ( !sense_on ) {
        matrix[input / 8] |= mask;
        sprintf(buffer, "Sense %d On", sense);
        DataWindow->AddMessage(buffer, 0xb0);
        sense_timer = 500;
      } else {
        matrix[input / 8] &= ~mask;
        sprintf(buffer, "Sense %d Off", sense);
        DataWindow->AddMessage(buffer, 0xb0);
        sense_timer = 0;
      }
      sense_on = !sense_on;
    }
  }
  if ( acia.tx_bits || !acia.tx_empty )
    acia.tick(time);
  if ( pak.timer )
    pak.tick(time);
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
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[0].update(sound_cycles + i, gi.output);
  if ( irq_timer >= IRQ_TIME ) {
    irq_timer -= IRQ_TIME;
    irq_time = 0;
    irq_status |= 1;
    irq = true;
  }
  if ( firq && !(m09.cc & 0x40) ) {
    ENTER_INTERRUPT(M6809_FIRQ);
    firq = false;
  } else if ( irq || (acia.status & 0x80) ) {
    ENTER_INTERRUPT(M6809_IRQ);
    if ( irq_status & 1 ) {
      irq_time += time;
      if ( irq_time >= 10 ) {
        irq_time = 0;
        irq = false;
      }
    }
  }
  if ( execute_list.count )
    check_execute(pc.w.l, pc.w.l < 0x6000 || pc.w.l > 0x7fff ? 0 : page);
  return time;
}
// 602a88
//---------------------------------------------------------------------------

void __fastcall SCORPION1::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    acia.receive_char(data);
}
// 602e9c
//---------------------------------------------------------------------------

void __fastcall SCORPION1::acia_transmit(Byte data)
{
  pak.receive(data, debugr::cycles);
}
// 602eb0
//---------------------------------------------------------------------------

void SCORPION1::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 40 )
    strncat(text, "                                             ", 40 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %02X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8]);
  strcat(text, line);
}
// 602ec4
//---------------------------------------------------------------------------

Byte __fastcall SCORPION1::read(int addr)
{
  Word offset = addr;
  Byte value = 0;

  if ( offset >= 0x4000 ) {
    if ( offset >= 0x6000 && offset < 0x8000 )
      value = memory[page_base | (offset & 0x1fff)];
    else
      value = memory[offset];
  } else if ( offset < 0x2000 )
    value = ram[offset];
  else
    switch ( offset >> 8 ) {
      case 0x26:
        value = (Byte)meter.state;
        break;
      case 0x2a:
        switch ( column ) {
          case 5:
            value = matrix[5] | PCkey;
            break;
          case 6:
            value = DIP2 >> 1;
            break;
          case 7:
            value = DIP1 >> 1;
            break;
          default:
            value = matrix[column];
            break;
        }
        value &= 0x7f;
        break;
      case 0x2e:
        value = irq_status | 2;
        break;
      case 0x34:
        switch ( offset & 0xff ) {
          case 4:
            value = matrix[8];
            break;
          case 6:
          case 7:
            value = acia.read(offset & 1);
            break;
          case 8:
            value = reel.not_optos & 0x7f;
            break;
        }
        break;
      case 0x38:
        switch ( offset & 0xff ) {
          case 1:
            if ( UPDType == 0 ) {
              value = tune ? !Effects->SamplePlaying(0) : 1;
              if ( value == 1 )
                busy = false;
              if ( HasSampledSound )
                value |= 2;
            } else if ( UPDType == 1 ) {
              value = !Effects->SamplePlaying(0) && !Effects->SamplePlaying(1);
              value |= 2;
            }
            break;
          case 0x19:
            if ( UPDType == 2 )
              value = !busy;
            break;
        }
        break;
      case 0x3f:
        switch ( offset & 0xff ) {
          case 0xfa:
          case 0xfd:
          case 0xfe:
            break;
          default:
            sprintf(buffer, "Read from %04x @ %04x", offset, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
            break;
        }
        break;
      default:
        if ( offset < 0x3c00 || offset > 0x3c1f ) {
          sprintf(buffer, "Read from %04x @ %04x", offset, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
          if ( errors )
            state = MS_EXECUTE_BP;
        }
        break;
    }
  if ( read_list.count )
    check_read(offset, value, pc.w.l);
  return value;
}
// 602f30
//---------------------------------------------------------------------------

// Payout triacs, port A is active low

Byte SCORPION1::triac_lines(void)
{
  return (~gi.porta & 0x0f) | ((~gi.porta & 0xc0) >> 2);
}
//---------------------------------------------------------------------------

void __fastcall SCORPION1::write(int addr, Byte value)
{
  Word offset = addr;
  Byte changed, lines;

  if ( offset < 0x2000 )
    ram[offset] = value;
  else if ( offset < 0x4000 )
    switch ( offset >> 8 ) {
      case 0x20:
        if ( locks & 2 ) {
          if ( value == 'B' )
            locks &= ~2;
        } else if ( reel.write_swapped2_high(value, 2) )
          system->do_reel();
        break;
      case 0x22:
        if ( locks & 1 ) {
          if ( value == 'F' )
            locks &= ~1;
        } else if ( reel.write_swapped2_high(value, 0) )
          system->do_reel();
        break;
      case 0x24:
        changed = serial_latch_out ^ value;
        if ( changed & 0xe0 ) {
          matrix_latch.write(value & 0x20, value & 0x80, value & 0x40);
          if ( has_matrix ) {
            if ( matrix_latch.unk0c ) {
              parent->matrix.state = MS_RESET;
              matrix_latch.unk0c = false;
            } else if ( matrix_latch.ready ) {
              matrix_latch.ready = false;
              parent->matrix.receive(matrix_latch.data);
            }
          } else {
            if ( changed & 0x20 )
              if ( display2.write_all(~value & 0x20, meter_latch & 0x80, value & 0x40) )
                if ( update_segments() )
                  system->do_led_display();
            if ( display.write_all(UPDType == 2 ? value & 0x20 : ~value & 0x20,
                                   value & 0x80, value & 0x40) )
              system->do_display();
          }
        }
        if ( changed & 0x1f ) {
          if ( lamp.write_lines(value, 0x100, 5) )
            system->do_lamp();
          sprintf(buffer, "Inhibits %x @ %04x", value & 0x1f, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        serial_latch_out = value;
        break;
      case 0x26:
        if ( locks & 4 ) {
          if ( value == 'M' )
            locks &= ~4;
        } else {
          if ( (meter_latch ^ value) & 0x80 )
            if ( display2.write_all(~serial_latch_out & 0x20, value & 0x80, serial_latch_out & 0x40) )
              if ( update_segments() )
                system->do_led_display();
          if ( value )
            firq = true;
          meter.write(value);
          meter_latch = value;
        }
        break;
      case 0x28:
        if ( value != triac_enable ) {
          triac_enable = value;
          lines = 0;
          if ( value ) {
            lines = triac_lines();
            if ( lines )
              for ( sense = 0; !(lines & (1 << sense)); sense++ );
          } else if ( TriacSenses[sense] != 0xff ) {
            sense_timer = 5000;
            sense_on = false;
            sprintf(buffer, "Start Sense Timer for %d", sense);
            DataWindow->AddMessage(buffer, 0xb0);
          }
          if ( triac.write(lines, false) )
            system->do_triac();
        }
        break;
      case 0x2a:
        switch ( offset & 0xff ) {
          case 0:
            strobe = value;
            column = value & 7;
            break;
          case 1:
            if ( strobe & 8 )
              if ( lamp.write_history(value, column * 2, 0) )
                system->do_lamp();
            break;
          case 2:
            if ( strobe & 8 )
              if ( lamp.write_history(value, column2 * 2, 0x80) )
                system->do_lamp();
            break;
        }
        break;
      case 0x2e:
      case 0x3c:
        break;
      case 0x30:
      case 0x31:
        if ( offset & 1 ) {
          gi.write_bus(value, 1, 1, 0);
          if ( gi.porta & 0x20 )
            dim_timer = 2000;
          else {
            lamp.set_show_brightness(0x100, true);
            system->do_lamp();
            dim_timer = 0;
          }
          if ( gi.porta_changed & 0x10 ) {
            sprintf(buffer, "Volume Override %d", (gi.porta & 0x10) != 0);
            DataWindow->AddMessage(buffer, 0xb0);
          }
          if ( gi.porta_changed & 0xcf ) {
            if ( triac_enable )
              if ( triac.write(triac_lines(), false) )
                system->do_triac();
            gi.porta_changed = 0;
          }
        } else {
          sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x32:
      case 0x33:
        if ( offset & 1 )
          gi.write_bus(value, 1, 1, 1);
        else {
          sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x34:
        switch ( offset & 0xff ) {
          case 6:
          case 7:
            acia.write(offset & 1, value);
            break;
          case 8:
            strobe2 = value;
            column2 = value & 7;
            break;
          case 9:
            if ( strobe2 & 8 )
              if ( lamp.write_history(value, column * 2, 8) )
                system->do_lamp();
            break;
          case 10:
            if ( strobe2 & 8 )
              if ( lamp.write_history(value, column2 * 2, 0x88) )
                system->do_lamp();
            break;
          default:
            sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
            break;
        }
        break;
      case 0x36:
        page = value & 3;
        page_base = page << 13;
        break;
      case 0x38:
        switch ( offset & 0xff ) {
          case 0:
            if ( UPDType == 0 ) {
              if ( reel.write_swapped2_high(value, 4) )
                system->do_reel();
            } else if ( UPDType == 1 )
              tune = value;
            break;
          case 1:
            if ( UPDType == 0 ) {
              if ( !(value & 0x80) ) {
                tune = 0;
                Effects->StopSample(0);
                busy = false;
              } else if ( !(value & 0x40) ) {
                tune = SampleMap[0][value & 0x3f];
                if ( tune ) {
                  busy = true;
                  Effects->PlaySample(tune, 0, false, 0, 0);
                }
              }
            } else if ( UPDType == 1 ) {
              if ( !(value & 1) && (sound_latch & 1) ) {
                if ( value & 8 )
                  Effects->PlaySample(tune, 0, false, 0, 0);
                else if ( !Effects->SamplePlaying(1) )
                  Effects->PlaySample(tune, 1, false, 0, 0);
              }
              sound_latch = value;
            }
            break;
          case 5:
            if ( UPDType == 2 )
              sound_bank = value & 3;
            break;
          case 0x19:
            if ( UPDType == 2 ) {
              if ( !(value & 0x80) ) {
                tune = 0;
                Effects->StopSample(0);
                busy = false;
              } else if ( !(value & 0x40) && !busy ) {
                tune = SampleMap[sound_bank][value & 0x3f];
                if ( tune ) {
                  busy = true;
                  Effects->PlaySample(tune, 0, false, 0, 0);
                }
              }
            }
            break;
        }
        break;
      case 0x39:
        if ( reel.write_swapped2_high(value, 4) )
          system->do_reel();
        break;
      case 0x3f:
        if ( (offset & 0xff) != 0xf8 ) {
          sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      default:
        sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  else if ( offset >= 0x8000 ) {
    irq = false;
    irq_status &= ~1;
    watchdog = WATCHDOG;
  }
  if ( write_list.count )
    check_write(offset, value, pc.w.l);
}
// 60322c
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 0);
}
// 603d30
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 603d40
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 603d4c
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 603d58
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateMatrix(void)
{
  while ( matrix.frame_out != matrix.frame_in ) {
    UpdateMatrixs(0x0d, matrix.frames[matrix.frame_out++], MATRIX_BYTES);
    if ( matrix.frame_out >= MATRIX_FRAMES )
      matrix.frame_out = 0;
  }
}
// 603d64
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 603db0
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 603dbc
//---------------------------------------------------------------------------

bool __fastcall TSCORPION1::AutoLamp(int nbr, int &reel, int &symbol)
{
  int column = (unsigned int)nbr >> 4;
  int row = nbr & 0x0f;

  if ( column < 2 || column > 4 || row > 5 )
    return false;
  reel = (column - 2) * 2 + row / 3;
  symbol = 2 - row % 3;
  return true;
}
// 603dc8
//---------------------------------------------------------------------------

int __fastcall TSCORPION1::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 603e38
//---------------------------------------------------------------------------

int SCORPION1::getpc(void)
{
  return pc.w.l;
}
// 603e48
//---------------------------------------------------------------------------

int SCORPION1::getstack(void)
{
  return m09.s.w.l;
}
// 603e50
//---------------------------------------------------------------------------

int SCORPION1::getstacktop(void)
{
  return 0x2000;
}
// 603e58
//---------------------------------------------------------------------------

int SCORPION1::memory_size(Byte space)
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
// 603e60
//---------------------------------------------------------------------------

int SCORPION1::getpage(void)
{
  return page;
}
// 603e78
//---------------------------------------------------------------------------

Byte __fastcall SCORPION1::read_bank(int addr, int bank)
{
  unsigned int address = addr;

  if ( address < 0x2000 )
    return ram[address];
  if ( address >= 0x6000 && address < 0x8000 )
    return memory[(bank << 13) | (address & 0x1fff)];
  return memory[address];
}
// 603e80
//---------------------------------------------------------------------------

int SCORPION1::getmemory(unsigned int address, int, int bank)
{
  if ( address < 0x2000 )
    return ram[address];
  if ( address >= 0x6000 && address < 0x8000 )
    return memory[(bank << 13) | (address & 0x1fff)];
  if ( address >= 0x4000 )
    return memory[address];
  return -1;
}
// 603ebc
//---------------------------------------------------------------------------

void SCORPION1::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < 0x2000 )
    ram[address] = value;
}
// 603f14
//---------------------------------------------------------------------------

int SCORPION1::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, page);
}
// 603f2c
//---------------------------------------------------------------------------

void SCORPION1::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 603f40
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::ClearRAM(void)
{
  board.ClearRAM();
}
// 603f58
//---------------------------------------------------------------------------

void __fastcall TSCORPION1::SetState(char state)
{
  board.state = state;
}
// 603f70
//---------------------------------------------------------------------------

char __fastcall TSCORPION1::GetState(void)
{
  return board.state;
}
// 603f78
//---------------------------------------------------------------------------

// Shows the second alpha chip on the seven segments. Returns true if one of
// them has changed.

bool SCORPION1::update_segments(void)
{
  bool changed = false;
  int i, chr;
  Byte data;

  for ( i = 0; i < 16; i++ ) {
    chr = display2.text.chs[i];
    if ( chr & (BFM_BLANK | BFM_FLASH_OFF) )
      data = 0;
    else if ( chr & BFM_CUSTOM )		// v20.1 looks this up in the table at b73038
      data = ((chr & 0x0001) << 5) | (chr & 0x0002) | ((chr & 0x0004) >> 2)
           | ((chr & 0x0020) >> 3) | ((chr & 0x0200) >> 6) | ((chr & 0x2000) >> 9)
           | ((chr & 0x8000) >> 9) | ((chr & 0x1000) >> 5);
    else {
      data = digit_segments[chr & 0x3f];
      if ( chr & 0xff00 )
        data |= 0x80;
    }
    if ( seg7.write16(data, i) )
      changed = true;
  }
  return changed;
}
// 603f80
//---------------------------------------------------------------------------

void __fastcall SCORPION1::sample_done(int)
{
  busy = false;
}
// 604000
//---------------------------------------------------------------------------
