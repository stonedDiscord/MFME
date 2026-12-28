//---------------------------------------------------------------------------
//	scorpion2.cpp
//
//	BFM Scorpion 2
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "scorpion2.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 2000 status, reels 1 and 2     2320 dimming of the lamps    232e multiplexer status
 2100 reels 3 and 4             2324 supply, volume, bank    2330 payout latch
 2200 reels 5 and 6             2329 interrupt enable        2331 triac enable
 2300 inputs, lamps             232f coin inhibits           2332 watchdog
 2400 serial port               2500 serial data             2333 meters
 2600 second serial port        2800 alpha data              2336 lamp brightness
 2900 alpha reset               2a00 sample                  2337 volume override
 2b00 stop the sample           2d00 YM2413                  2338 payout chip select
 2e00 page                      2f00 second alpha            3010 YMZ280B
*/

extern char buffer[];

static const Word address_lines[16] = {					// ae0502
  0x0800, 0x1000, 0x0001, 0x0004, 0x0008, 0x0020, 0x0080, 0x0200,
  0x0100, 0x0040, 0x0002, 0x0010, 0x0400, 0x2000, 0x4000, 0x8000
};

static const Byte data_lines[8] = {						// ae06e6
  0x02, 0x08, 0x20, 0x40, 0x10, 0x04, 0x01, 0x80
};

// Characters that the second alpha chip shows on seven segments
static const int digit_segments[0x40] = {				// ae0524
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07, 0x7f, 0x6f, 0, 0, 0, 0, 0, 0
};

static const reel_profile scorpion2_profile = {			// ae0624
  { 140000, 140000, 140000 }, 4, 2,
  { { 3, { 0.25f, -0.35f, 0.0f, 0.0f, 0.0f }, { 12, 8, 0, 0, 0 } },
    { 5, { 0.3f, -0.5f, 0.3f, -0.2f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};
//---------------------------------------------------------------------------

SCORPION2::SCORPION2()
{
}
// 60475c
//---------------------------------------------------------------------------

__fastcall TSCORPION2::TSCORPION2(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                  TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL), matrix(BFM_SCORPION2)
{
  board_type = BFM_SCORPION2;
  has_debugger = BFM_SCORPION2;
  has_debugger2 = BFM_DOTMATRIX;
  SetProcess(&board, &matrix);
  board.clock = 2000000;
  board.parent = this;
  board.has_matrix = false;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&scorpion2_profile);
  board.acia.OnTransmit = board.acia_transmit;
  board.pak.OnTransmit = board.pak_transmit;
  board.acia.set_clock(board.clock, 76800);
  memset(board.memory, 0, sizeof(board.memory));
  SetCoinTimes(10, 100, 5, 0);
  board.pak.set_clock(board.clock);
}
// 604244
//---------------------------------------------------------------------------

bool __fastcall TSCORPION2::HasTwoProcessors(void)
{
  return matrix.rom_size != 0;
}
// 6044dc
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, 0x2000, NULL, 0, "ram");
  if ( board.rtc_used )
    TSystem::saveram(snapshot, board.rtc, 0x20, NULL, 0, "rtc");
}
// 6044ec
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::InitReels(bool state)
{
  SetReels(&board.reel, 6, 5, 0);
  if ( state )
    do_autolamp();
}
// 6045a4
//---------------------------------------------------------------------------

int __fastcall TSCORPION2::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, 0x10000, 0, 0);
  matrix.rom_size = LoadROMs(ROMList2, matrix.memory, true, 0x10000, 0, 0);
  board.has_matrix = matrix.rom_size != 0;
  Decode(board.memory, address_lines, 0, data_lines);
  return matrix.rom_size;
}
// 6045d0
//---------------------------------------------------------------------------

// The program contains the key of the security device it expects

void SCORPION2::find_dongle(void)
{
  Byte *ptr;
  int i, address;

  if ( !M1ADongle )
    Character[0] = 0;
  else if ( !Character[0] ) {
    ptr = memory;
    for ( i = 0; i < rom_size - 0x18; i++, ptr++ )
      if ( ptr[0] == 0x84 && ptr[1] == 0x0f && ptr[2] == 0x10 && ptr[3] == 0x8e &&
           ptr[6] == 0xa6 && ptr[7] == 0xa6 ) {
        address = (ptr[4] << 8) | ptr[5];
        DataWindow->AddMessage(0xb0, "Dongle at address %04x", address);
        memcpy(Character, memory + address, 16);
        break;
      }
  }
}
// 60464c
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::load_ram(void)
{
  LoadRAM("ram", board.ram, 0x2000, NULL, 0, true);
  LoadRAM("rtc", board.rtc, 0x20, NULL, 0, true);
}
// 604720
//---------------------------------------------------------------------------

void SCORPION2::hard_reset(Byte)
{
  refresh = 0;
  reset();
  meter.reset();
  display.reset(10000);
  display2.reset(10000);
  system->do_display();
  system->do_led_display();
  yamaha.reset();
  acia.reset(0);
  acia.set_cts(0);
  acia2.reset(0);
  triac.reset();
  irq = false;
  Effects->ResetYMZ();
  find_dongle();
  watchdog = 0;
  spcs = 1;
  volume = 31;
  Effects->SetSampleVolume(volume * 0xff / 31);
  lamps_on = true;
  dim_timer = 0;
  column = 0;
  inhibits = 0;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  irq_enable = 0;
  latch28 = 0;
  latch2c = 0;
  latch2a = 0;
  cycles2 = 0;
  meter_timer = 0;
  alpha_timer = 0;
  meter_latch = 0;
  paylat = 0;
  payscs = 0;
  sound_timer = 0;
  triac_key = 0;
  alpha_busy = false;
  rtc_used = false;
  next_tune = 0;
  tune_timer = 0;
  dongle_shift = 0;
  dongle_bits = 0;
  dongle_clock = 1;
  dongle_index = 0;
  dongle_count = 0;
  dongle_state[3] = 0;
  dongle_state[2] = 0;
  dongle_state[1] = 0;
  dongle_state[0] = 0;
  lamp.set_show_brightness(0x100, false);
  memset(segments, 0, sizeof(segments));
  system->do_lamp();
}
// 604854
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::hard_reset(void)
{
  board.hard_reset(1);
  matrix.hard_reset(1);
}
// 604a70
//---------------------------------------------------------------------------

int SCORPION2::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 1000) == 0 )
    if ( meter.update() && meter.meter_on )
      system->do_meter();
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  trace_ptr->pc = pc.w.l;
  trace_ptr->page = page;
  time = step();

  if ( display.update(time) )
    system->do_display();
  if ( display2.update(time) )
    if ( update_segments() )
      system->do_led_display();
  if ( pak.timer )
    pak.tick(time);
  if ( acia.tx_bits || !acia.tx_empty )
    acia.tick(time);
  if ( acia2.tx_bits || !acia2.tx_empty )
    acia2.tick(time);
  if ( watchdog > 0 ) {
    watchdog -= time;
    if ( watchdog <= 0 )
      state = MS_RESET;
  }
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
  irq_timer += time;
  cycles2 += time;
  reel_timer -= time;
  if ( tune_timer ) {
    tune_timer -= time;
    if ( tune_timer <= 0 ) {
      tune_timer = 0;
      if ( next_tune )
        Effects->PlaySample(next_tune, 0, false, 0, 0);
    }
  }
  sound_timer += time;
  for ( i = 0; sound_timer >= 45; i += 45 ) {
    sound_timer -= 45;
    if ( yamaha.Update() )
      synth[0].update(sound_cycles + i, yamaha.sample);
  }
  if ( alpha_timer ) {
    alpha_timer -= time;
    if ( alpha_timer <= 0 ) {
      alpha_timer = 0;
      alpha_busy = false;
    }
  }
  if ( meter_timer ) {
    meter_timer -= time;
    if ( meter_timer <= 0 ) {
      meter_timer = 0;
      firq = false;
    }
  }
  if ( dim_timer ) {
    dim_timer -= time;
    if ( dim_timer <= 0 ) {
      dim_timer = 0;
      lamp.set_show_brightness(0x100, false);
      system->do_lamp();
    }
  }
  if ( irq_timer >= 0x800 ) {
    irq_timer -= 0x800;
    column = (column + 1) & 0x0f;
    irq = true;
  }
  if ( firq && !(m09.cc & 0x40) )
    ENTER_INTERRUPT(M6809_FIRQ);
  else if ( irq && irq_enable )
    ENTER_INTERRUPT(M6809_IRQ);
  if ( execute_list.count )
    check_execute(pc.w.l, pc.w.l < 0x6000 || pc.w.l > 0x7fff ? 0 : page);
  return time;
}
// 604a9c
//---------------------------------------------------------------------------

void __fastcall SCORPION2::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    acia.receive_char(data);
}
// 604de8
//---------------------------------------------------------------------------

void __fastcall SCORPION2::acia_transmit(Byte data)
{
  pak.receive(data, debugr::cycles);
}
// 604dfc
//---------------------------------------------------------------------------

void SCORPION2::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 46 )
    strncat(text, "                                                        ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %02X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8]);
  strcat(text, line);
}
// 604e10
//---------------------------------------------------------------------------

Byte __fastcall SCORPION2::read(int addr)
{
  Word offset = addr;
  Byte value = 0;
  bool playing;

  if ( offset >= 0x4000 ) {
    if ( (offset & 0xe000) == 0x6000 )
      value = memory[page_base | (offset & 0x1fff)];
    else
      value = memory[offset];
  } else if ( offset < 0x2000 )
    value = ram[offset];
  else
    switch ( offset >> 8 ) {
      case 0x20:
        if ( tune_timer ) {
          busy = true;
          playing = true;
        } else if ( !next_tune || !HasSampledSound ) {
          busy = false;
          playing = false;
        } else {
          playing = Effects->SamplePlaying(0);
          if ( !playing ) {
            tune = 0;
            busy = false;
          }
        }
        value = (reel.optos & 0x3f) + (playing ? 0x80 : 0);
        if ( alpha_busy || parent->matrix.latch )
          value += 0x40;
        break;
      case 0x23:
        switch ( (offset & 0xf0) >> 4 ) {
          case 0:				// inputs, the DIP switches are on spare lines
            value = matrix[offset & 0x0f] & 0x1f;
            switch ( offset & 0x0f ) {
              case 0:
                value |= matrix[8] << 5;
                break;
              case 1:
                value |= ((matrix[9] & 0x01) << 5) + ((DIP1 & 0x06) << 5);
                break;
              case 2:
                value |= DIP1 & 0xe0;
                break;
              case 3:
                value |= (DIP2 & 0x38) << 2;
                break;
              case 4:
                value |= (matrix[8] & 0x18) << 2;
                break;
              case 5:
                value |= (DIP1 & 0x18) << 2;
                break;
              case 6:
                value |= ((DIP2 & 0x06) << 4) | PCkey;
                break;
              case 7:
                value |= ((DIP2 & 0xc0) >> 1) | PCkey;
                break;
              default:
                sprintf(buffer, "Read %04x @ %04x", offset, pc.w.l);
                DataWindow->AddMessage(buffer, 0xb0);
                if ( errors )
                  state = MS_EXECUTE_BP;
                break;
            }
            break;
          case 2:
            switch ( offset & 0x0f ) {
              case 0x04:
                value = spcs;
                break;
              case 0x09:
                value = irq_enable;
                break;
              case 0x0e:
                value = (irq != 0) | (column << 3) | (lamps_on ? 0x80 : 0);
                break;
            }
            break;
          case 3:
            break;
          default:
            sprintf(buffer, "Read %04x @ %04x", offset, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
            if ( errors )
              state = MS_EXECUTE_BP;
            break;
        }
        break;
      case 0x24:
        value = acia.read(0);
        break;
      case 0x25:
        value = acia.read(1);
        break;
      case 0x29:
        break;
      case 0x30:
        if ( offset & 0xf0 ) {
          if ( (offset & 0x0f) == 0 )
            value = Effects->ReadYMZ();
          else
            value = Effects->channel_busy ? Effects->StatusYMZ() : 0;
        }
        break;
      case 0x3c:
        if ( offset == 0x3c40 && M1ADongle )
          value = dongle_out;
        else {
          value = rtc[offset & 0x1f];
          sprintf(buffer, "Read %04x %02x @ %04x", offset, value, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x3d:
        sprintf(buffer, "Read ?? %04x value %02x @ %d:%04x", offset, 0, page, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 0x3f:
        if ( (offset & 0xff) == 0xfe )
          value = matrix[11];
        else if ( (offset & 0xff) == 0xff )
          value = matrix[10];
        else {
          sprintf(buffer, "Read %04x @ %04x", offset, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
          if ( errors )
            state = MS_EXECUTE_BP;
        }
        break;
      default:
        sprintf(buffer, "Read %04x @ %d:%04x", offset, page, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  if ( read_list.count )
    check_read(offset, value, 0);
  return value;
}
// 604e74
//---------------------------------------------------------------------------

void __fastcall SCORPION2::write(int addr, Byte value)
{
  Word offset = addr;

  if ( offset < 0x2000 )
    ram[offset] = value;
  else if ( offset >= 0x8000 )
    irq = false;
  else if ( offset < 0x4000 )
    switch ( offset >> 8 ) {
      case 0x20:
        if ( reel.write_swapped2(value, 0) )
          system->do_reel();
        break;
      case 0x21:
        if ( reel.write_swapped2(value, 2) )
          system->do_reel();
        break;
      case 0x22:
        if ( reel.write_swapped2(value, 4) )
          system->do_reel();
        break;
      case 0x23:
        switch ( (offset >> 4) & 0x0f ) {
          case 0:
            if ( lamp.write_bank(offset & 0x0f, 0, value) )
              system->do_lamp();
            break;
          case 1:
            if ( lamp.write_bank(offset & 0x0f, 1, value) )
              system->do_lamp();
            break;
          case 2:
            switch ( offset & 0x0f ) {
              case 0x00:
              case 0x01:		// lamps that follow the brightness
                if ( !(column & 1) )
                  lamp.dimmable[column * 2 + (offset & 1)] = value;
                break;
              case 0x02:
              case 0x03:
                if ( column & 1 )
                  lamp.dimmable[column * 2 + (offset & 1)] = value;
                else
                  lamp.dimmable[column * 2 + 2 + (offset & 1)] = value;
                break;
              case 0x04:
                if ( ((spcs ^ value) & 4) && !(value & 4) ) {	// digital volume control
                  if ( value & 8 ) {
                    if ( volume < 31 )
                      volume++;
                  } else if ( volume )
                    volume--;
                  Effects->SetSampleVolume(volume * 0xff / 31);
                }
                if ( (spcs ^ value) & 1 ) {
                  lamps_on = value & 1;
                  if ( value & 1 )
                    dim_timer = 100;
                  else {
                    if ( !dim_timer ) {
                      lamp.set_show_brightness(0x100, true);
                      system->do_lamp();
                    }
                    dim_timer = 0;
                  }
                }
                spcs = value;
                sound_page = value & 2;
                break;
              case 0x08:
                latch28 = value;
                break;
              case 0x09:
                irq_enable = value;
                break;
              case 0x0a:
                latch2a = value;
                break;
              case 0x0c:
                latch2c = value;
                break;
              case 0x0f:
                if ( value != inhibits ) {
                  inhibits = value;
                  lamp.write_lines(value, 0x100, 8);
                  system->do_lamp();
                  sprintf(buffer, "Inhibits %02x", inhibits);
                  DataWindow->AddMessage(buffer, 0xb0);
                }
                break;
              default:
                sprintf(buffer, "Write %04x value %02x @ %04x", offset, value, pc.w.l);
                DataWindow->AddMessage(buffer, 0xb0);
                if ( errors )
                  state = MS_EXECUTE_BP;
                break;
            }
            break;
          case 3:
            switch ( offset & 0x0f ) {
              case 0x00:
                if ( payscs == 'W' ) {
                  paylat = value;
                  if ( triac_key == 'M' )
                    if ( triac.write(value, true) )
                      system->do_triac();
                  payscs = 0;
                }
                break;
              case 0x01:
                triac_key = value;
                if ( triac.write(value == 'M' ? paylat : 0, true) )
                  system->do_triac();
                break;
              case 0x02:
                watchdog = 250000;
                break;
              case 0x03:
                if ( (meter_latch & 0x3f) != value ) {
                  meter_latch = (meter_latch & 0xc0) | (value & 0x3f);
                  if ( meter_latch )
                    firq = true;
                  else
                    meter_timer = 100;
                  meter.write(meter_latch);
                }
                break;
              case 0x06:
                if ( lamp.set_brightness(column, value) )
                  system->do_lamp();
                break;
              case 0x07:
                Effects->SetSampleVolume(value ? 0xff : volume * 0xff / 31);
                break;
              case 0x08:
                payscs = value;
                break;
              case 0x09:
                break;
              default:
                sprintf(buffer, "write addr %04x value %02x @ %04x", offset, value, pc.w.l);
                DataWindow->AddMessage(buffer, 0xb0);
                if ( errors )
                  state = MS_EXECUTE_BP;
                break;
            }
            break;
        }
        break;
      case 0x24:
        acia.write(0, value);
        break;
      case 0x25:
        acia.write(1, value);
        break;
      case 0x26:
        acia2.write(0, value);
        break;
      case 0x27:
        acia2.write(1, value);
        break;
      case 0x28:
        if ( has_matrix )
          parent->matrix.receive(value);
        else if ( display.do_char(value) )
          system->do_display();
        alpha_timer = 2000;
        alpha_busy = true;
        break;
      case 0x29:
        if ( display.enable(value & 1, 0) )
          system->do_display();
        if ( display2.enable(value & 1, 0) )
          if ( update_segments() )
            system->do_led_display();
        if ( !value && parent->matrix.state == MS_RUNNING )
          parent->matrix.state = MS_RESET;
        break;
      case 0x2a:
        if ( !tune )
          busy = false;
        else if ( !Effects->SamplePlaying(0) ) {
          tune = 0;
          busy = false;
        }
        if ( !busy ) {
          sound_page = (sound_page & ~1) | (value >> 7);
          tune = SampleMap[sound_page][value & 0x3f];
          busy = true;
          next_tune = tune;
          tune_timer = 4000;
        }
        break;
      case 0x2b:
        if ( !value ) {
          tune_timer = 0;
          tune = 0;
          Effects->StopSample(0);
        }
        break;
      case 0x2c:
        break;
      case 0x2d:
        if ( offset & 1 )
          yamaha.write_data(value);
        else
          yamaha.write_reg(value);
        break;
      case 0x2e:
        page = value & 3;
        page_base = page << 13;
        break;
      case 0x2f:
        if ( display2.do_char(value) )
          if ( update_segments() )
            system->do_led_display();
        break;
      case 0x30:
        if ( offset & 0xf0 ) {
          if ( offset & 0x0f )
            Effects->WriteYMZ(value);
          else
            Effects->SelectYMZ(value);
        }
        break;
      case 0x3c:
        if ( offset == 0x3cc0 && M1ADongle )
          write_dongle(value);
        if ( offset < 0x3c20 ) {
          rtc[offset & 0x1f] = value;
          rtc_used = true;
        }
        break;
      default:
        sprintf(buffer, "Write %04x value %02x @ %d:%04x", offset, value, page, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  if ( write_list.count )
    check_write(offset, value, 0);
}
// 605420
//---------------------------------------------------------------------------

void SCORPION2::write_dongle(Byte value)
{
  int i, count;

  if ( !((dongle_clock ^ value) & 1) )
    return;
  dongle_clock = value & 1;
  if ( dongle_count < 0x73 ) {
    dongle_shift = (dongle_shift >> 1) | ((value & 2) << 6);
    dongle_bits++;
    if ( dongle_bits == 8 ) {
      dongle_bits = 0;
      count = 1;
      if ( dongle_count == 15 ) {
        count = 100;
        dongle_sent = 0;
      }
      for ( i = 0; i < count; i++ ) {
        dongle_state[dongle_index] ^= dongle_shift;
        dongle_rotated = (dongle_state[dongle_index] >> 1) | (dongle_state[dongle_index] << 7);
        dongle_sum = Character[dongle_rotated & 0x0f];
        dongle_sum += Character[dongle_rotated >> 4];
        dongle_sum += (dongle_shift >> 4) | (dongle_shift << 4);
        dongle_index = (dongle_index + 1) & 3;
        dongle_state[dongle_index] ^= dongle_sum;
        dongle_count++;
      }
      if ( count == 100 ) {
        dongle_reply = (dongle_state[3] << 24) | (dongle_state[2] << 16) |
                       (dongle_state[1] << 8) | dongle_state[0];
        dongle_sent = 0;
      }
    }
  } else if ( dongle_bits == 0 )
    dongle_bits++;
  else if ( dongle_bits <= 8 ) {
    dongle_out = (dongle_reply & 1) * 2;
    dongle_reply >>= 1;
    dongle_sent++;
    dongle_bits++;
  } else if ( dongle_bits == 9 ) {
    dongle_bits = 0;
    if ( dongle_sent == 32 ) {
      dongle_count = 0;
      dongle_sent = 0;
      dongle_index = 0;
      memset(dongle_state, 0, sizeof(dongle_state));
    }
  }
}
//---------------------------------------------------------------------------

int SCORPION2::getpc(void)
{
  return pc.w.l;
}
// 6060dc
//---------------------------------------------------------------------------

int SCORPION2::getstack(void)
{
  return m09.s.w.l;
}
// 6060e4
//---------------------------------------------------------------------------

int SCORPION2::getstacktop(void)
{
  return 0x2000;
}
// 6060ec
//---------------------------------------------------------------------------

int SCORPION2::getpage(void)
{
  return page;
}
// 6060f4
//---------------------------------------------------------------------------

Byte __fastcall SCORPION2::read_bank(int addr, int bank)
{
  unsigned int address = addr;

  if ( address < 0x2000 )
    return ram[address];
  if ( address >= 0x6000 && address < 0x8000 )
    return memory[(bank << 13) | (address & 0x1fff)];
  if ( address >= 0x4000 )
    return memory[address];
  return 0xff;
}
// 6060fc
//---------------------------------------------------------------------------

int SCORPION2::getmemory(unsigned int address, int space, int bank)
{
  switch ( space ) {
    case 0:
      if ( address < 0x2000 )
        return ram[address];
      if ( address >= 0x6000 && address < 0x8000 )
        return memory[(bank << 13) | (address & 0x1fff)];
      if ( address >= 0x4000 )
        return memory[address];
      if ( address >= 0x3c00 && address < 0x3c20 )
        return rtc[address - 0x3c00];
      break;
    case 1:
      if ( address >= 0x6000 && address < 0x8000 )
        return memory[(bank << 13) | (address & 0x1fff)];
      if ( address >= 0x4000 )
        return memory[address];
      break;
    case 2:
      if ( address < 0x2000 )
        return ram[address];
      break;
  }
  return -1;
}
// 606144
//---------------------------------------------------------------------------

void SCORPION2::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < 0x2000 )
    ram[address] = value;
}
// 606234
//---------------------------------------------------------------------------

int SCORPION2::disasm(int pc, char *buff, char **, int page)
{
  if ( (unsigned int)pc < 0x6000 || (unsigned int)pc >= 0x8000 )
    page = 0;
  return dasm(pc, buff, page);
}
// 60624c
//---------------------------------------------------------------------------

void SCORPION2::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 606274
//---------------------------------------------------------------------------

int SCORPION2::memory_size(Byte space)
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
// 606310
//---------------------------------------------------------------------------

// Shows the second alpha chip on the seven segments. Returns true if one of
// them has changed.

bool SCORPION2::update_segments(void)
{
  bool changed = false;
  int i, chr;
  Byte data;

  for ( i = 0; i < 16; i++ ) {
    chr = display2.text.chs[i];
    if ( chr == segments[i] )
      continue;
    segments[i] = chr;
    if ( chr & (BFM_BLANK | BFM_FLASH_OFF) )
      data = 0;
    else if ( chr & BFM_CUSTOM )
      data = ((chr & 0x0001) << 5) | (chr & 0x0002) | ((chr & 0x0004) >> 2)
           | ((chr & 0x0020) >> 3) | ((chr & 0x0200) >> 6) | ((chr & 0x2000) >> 9)
           | ((chr & 0x8000) >> 9) | ((chr & 0x1000) >> 5);
    else {
      data = digit_segments[chr & 0x3f];
      if ( chr & BFM_POINT )
        data |= 0x80;
    }
    if ( seg7.write16(data, i) )
      changed = true;
  }
  return changed;
}
// 606328
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 0);
}
// 606020
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 606030
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateMatrix(void)
{
  while ( matrix.frame_out != matrix.frame_in ) {
    UpdateMatrixs(0x0d, matrix.frames[matrix.frame_out++], MATRIX_BYTES);
    if ( matrix.frame_out >= MATRIX_FRAMES )
      matrix.frame_out = 0;
  }
}
// 60603c
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 606088
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
  UpdateLedDisplays(&board.seg7);
}
// 606094
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 6060b4
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 6060c0
//---------------------------------------------------------------------------

int __fastcall TSCORPION2::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 6060cc
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::ClearRAM(void)
{
  board.ClearRAM();
  matrix.ClearRAM();
}
// 60628c
//---------------------------------------------------------------------------

// Lamps of the reels: three for each one, in columns 0 to 5 of three groups

bool __fastcall TSCORPION2::AutoLamp(int nbr, int &reel, int &symbol)
{
  int group = nbr >> 4;
  int pos = nbr & 0x0f;

  if ( group < 3 || group > 5 || pos > 5 )
    return false;
  reel = pos / 3 + ((nbr >> 3) - 6);
  symbol = pos % 3;
  return true;
}
// 6062b4
//---------------------------------------------------------------------------

void __fastcall TSCORPION2::SetState(char state)
{
  board.state = state;
  matrix.state = state;
}
// 6063b4
//---------------------------------------------------------------------------

char __fastcall TSCORPION2::GetState(void)
{
  return board.state;
}
// 6063c4
//---------------------------------------------------------------------------

bool __fastcall TSCORPION2::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 6063cc
//---------------------------------------------------------------------------
