//---------------------------------------------------------------------------
//	mpu3.cpp
//
//	Barcrest MPU 3
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mpu3.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

static const reel_profile mpu3_profile = {				// ac6404
  { 50000, 50000, 50000 }, 1, 1,
  { { 3, { 0.1f, -0.15f, 0.0f, 0.0f, 0.0f }, { 8, 6, 0, 0, 0 } },
    { 5, { 0.4f, -0.6f, 0.3f, -0.15f, 0.05f }, { 4, 4, 4, 4, 0 } } }
};
//---------------------------------------------------------------------------

MPU3::MPU3()
{
}

__fastcall TMPU3::TMPU3(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  int i;

  board_type = BARCREST_MPU3;
  has_debugger = true;
  SetProcess(&board, NULL);
  board.clock = 1000000;
  board.reel.parent = this;
  board.channel = 0;

  // the segments are not connected in order
  for ( i = 0; i < 0x100; i++ ) {
    board.segment_map[i] = ((i & 0x01) << 2) + (i & 0x02) + ((i & 0x04) >> 2) + (i & 0x08)
                         + ((i & 0x10) << 2) + (i & 0x20) + ((i & 0x40) >> 2);
    board.segment_map2[i] = ((i & 0x01) << 2) + ((i & 0x02) >> 1) + ((i & 0x04) << 3) + (i & 0x08)
                          + ((i & 0x10) >> 3) + ((i & 0x20) >> 1) + (i & 0x40);
  }
  for ( i = 0; i < 0x40; i++ )
    board.dip_map[i] = ((i & 0x01) << 7) | ((i & 0x02) << 5) | ((i & 0x04) << 3)
                     | ((i & 0x08) << 1) | ((i & 0x10) >> 1) | ((i & 0x20) >> 3);

  board.reel.set_profile(&mpu3_profile);
  board.pia1.set_irq(1, NULL);
  board.pia2.set_irq(2, NULL);
  board.pia3.set_irq(3, NULL);
  board.pia4.set_irq(4, NULL);
  SetCoinTimes(-1, 100, 50, 0);
}
// 5c1f50
//---------------------------------------------------------------------------

void __fastcall TMPU3::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.memory, 0x400, NULL, 0, "ram");
}
// 5c2268
//---------------------------------------------------------------------------

void __fastcall TMPU3::InitReels(bool)
{
  SetReels(&board.reel, 5, 7, 0);
}
// 5c22d4
//---------------------------------------------------------------------------

int __fastcall TMPU3::load_roms(void)
{
  return LoadROMs(ROMList, board.memory, true, 0x10000, 0, 0);
}
// 5c22ec
//---------------------------------------------------------------------------

void __fastcall TMPU3::load_ram(void)
{
  LoadRAM("ram", board.memory, 0x400, NULL, 0, true);
}
// 5c230c
//---------------------------------------------------------------------------

void MPU3::hard_reset(Byte)
{
  refresh = 0;
  reset();
  ptm.reset(1720000);
  pia1.reset();
  pia2.reset();
  pia3.reset();
  pia4.reset();
  meter.reset();
  display.reset(0);
  seg7.reset(true);
  system->do_led_display();
  decoder.reset(8000);
  dongle_out = 0;
  mains = 0;
  pulse = false;
  mains_timer = 3000;
  pulse_timer = 600;
  reel_timer = 0;
  if ( triac.write(0, true) ) {
    Effects->TriacEffect(triac.on, triac.off);
    system->do_triac();
    lamp.write_lines(triac.value, 0x40, 10);
    system->do_lamp();
  }
}
// 5c2328
//---------------------------------------------------------------------------

void __fastcall TMPU3::hard_reset(void)
{
  board.hard_reset(1);
}
// 5c2444
//---------------------------------------------------------------------------

int MPU3::execute(void)
{
  int time, i;
  Byte irq = 0;
  Word level, enable;

  refresh++;
  if ( (refresh & 0x3ff) == 0 )
    if ( meter.update() )
      system->do_meter();

  trace_ptr->pc = pc.w.l;
  time = step();

  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }

  if ( decoder.timer > 0 ) {
    decoder.timer -= time;
    if ( decoder.timer <= 0 )
      decoder.enabled = false;
  }

  mains_timer -= time;
  if ( mains_timer <= 0 ) {
    mains ^= 2;
    if ( !mains ) {
      ptm.clock(0);
      pia1.set_cb1(0);
      mains_timer += 0x2008;
    } else {
      pia1.set_cb1(1);
      mains_timer += 0x708;
    }
  }

  pulse_timer -= time;
  if ( pulse_timer <= 0 ) {
    pulse ^= 1;
    if ( pulse ) {
      pia2.set_ca1(1);
      pulse_timer += 0x500;
    } else {
      ptm.clock(1);
      pia2.set_ca1(0);
      pulse_timer += 0x21c;
    }
  }

  reel_timer -= time;
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  enable = pia1.cb2;
  for ( i = 0; i < time; i++ ) {
    ptm.tick();
    level = ptm.output ^ enable;
    if ( level != speaker ) {
      speaker = level;
      synth[0].update(sound_cycles + i, level ? 0x4000 : 0);
    }
  }

  if ( !(cc & 0x10) ) {
    if ( ptm.sr & 0x80 )
      irq |= 1;
    if ( pia2.irqa || pia1.irqb )
      irq |= 2;
    if ( pia4.irq )
      irq |= 4;
  }
  if ( irq )
    ENTER_INTERRUPT(0xfff8);
  if ( execute_list.count )
    check_execute(pc.w.l, 0);

  return time;
}
// 5c245c
//---------------------------------------------------------------------------

Byte __fastcall MPU3::read(int addr)
{
  Word offset = addr;
  Byte value;

  switch ( offset >> 11 ) {
    case 0x00:
    case 0x10:					// 0000, 8000
      value = memory[offset & 0x7ff];
      break;
    case 0x06:
    case 0x18:					// 3000, c000	characteriser
      if ( offset == CharAddr )
        value = memory[0x8001 + (x.w.l & 0x7fff)];
      else
        value = memory[0x8000 + (offset & 0x7fff)];
      break;
    case 0x11:					// 8800
      value = ptm.read(offset >> 2);
      break;
    case 0x12:					// 9000
      switch ( decoder.column ) {
        case 0:
        case 1:
        case 2:
        case 3:
          pia1.ora_in = matrix[decoder.column] << 2;
          break;
        case 4:
          pia1.ora_in = dip_map[DIP1 & 0x3f];
          break;
        case 5:
          pia1.ora_in = ((DIP1 & 0x80) >> 1) | ((DIP1 & 0x40) << 1);
          break;
        case 6:
          pia1.ora_in = dip_map[DIP2 & 0x3f];
          break;
        case 7:
          pia1.ora_in = ((DIP2 & 0x80) >> 1) | ((DIP2 & 0x40) << 1);
          break;
      }
      pia1.ora_in |= mains;
      value = pia1.read(offset);
      break;
    case 0x13:					// 9800
      pia2.ora_in = decoder.enabled ? 0x80 : 0;
      value = pia2.read(offset);
      break;
    case 0x14:					// a000
      pia3.orb_in = ( pia3.orb & 0x80 ) ? reel.optos : 0;
      value = pia3.read(offset);
      break;
    case 0x15:					// a800
      pia4.ora_in = matrix[4];
      pia4.orb_in = matrix[5] | dongle_out;
      value = pia4.read(offset);
      break;
    default:
      value = memory[0x8000 + (offset & 0x7fff)];
      break;
  }
  if ( read_list.count )
    check_read(offset, value, 0);
  return value;
}
// 5c26c0
//---------------------------------------------------------------------------

void MPU3::write_triacs(void)
{
  if ( triac.write((pia2.cb2 << 8) + pia1.orb + (pia3.cb2 << 9), true) ) {
    system->do_triac();
    lamp.write_lines(triac.value, 0x40, 10);
    system->do_lamp();
  }
}
//---------------------------------------------------------------------------

void __fastcall MPU3::write(int addr, Byte value)
{
  Word offset = addr;
  Byte data;

  switch ( offset >> 11 ) {
    case 0x00:
    case 0x10:					// 0000, 8000
      memory[offset & 0x7ff] = value;
      break;
    case 0x06:
    case 0x18:					// 3000, c000	characteriser
      if ( offset != CharAddr && errors )
        state = MS_EXECUTE_BP;
      break;
    case 0x11:					// 8800
      ptm.write(offset >> 2, value);
      break;
    case 0x12:					// 9000
      pia1.write(offset, value);
      if ( pia1.orb_changed )
        write_triacs();
      if ( pia1.ca2_changed ) {
        decoder.write_A0(pia1.ca2);
        column_changed();
      }
      break;
    case 0x13:					// 9800
      pia2.write(offset, value);
      if ( pia2.ora_updated )
        switch ( MPU3_AUX ) {
          case 0:
            if ( seg7.strobe[0].write(decoder.column, segment_map[pia2.ora], debugr::cycles, decoder.enabled) )
              system->do_led_display();
            break;
          case 1:				// meters
            if ( pia2.ora_changed ) {
              data = (pia2.ora ^ 0xff) & 0x7f;
              if ( data & 0x40 )
                data = 0;
              meter.write(data & 0x3f);
              system->MeterSensed(&meter);
              lamp.write_lines(meter.state, 0x50, 6);
              system->do_lamp();
            }
            break;
          case 2:
            if ( seg7.strobe[0].write(decoder.column, segment_map2[pia2.ora], debugr::cycles, decoder.enabled) )
              system->do_led_display();
            break;
        }
      if ( pia2.orb_updated )
        if ( lamp.strobe8[0].write(decoder.column, pia2.orb, debugr::cycles, decoder.enabled) )
          system->do_lamp();
      if ( pia2.ca2_changed ) {
        decoder.write_A1(pia2.ca2);
        column_changed();
      }
      if ( pia2.cb2_changed )
        write_triacs();
      break;
    case 0x14:					// a000
      pia3.write(offset, value);
      if ( pia3.ora_changed )
        if ( reel.write_2bit(pia3.ora) )
          system->do_reel();
      if ( pia3.ca2_changed ) {
        decoder.write_A2(pia3.ca2);
        column_changed();
      }
      if ( pia3.cb2_changed )
        write_triacs();
      if ( pia3.orb_changed & 0x60 )
        pia3_high = (pia3.orb >> 5) & 3;
      break;
    case 0x15:					// a800
      pia4.write(offset, value);
      if ( pia4.ora_changed )
        if ( display.write(pia4.ora, debugr::cycles) )
          system->do_display();
      if ( pia4.cb2_updated ) {
        if ( pia4.cb2 )
          dongle_out &= 0x7f;
        else
          dongle_out |= 0x80;
      }
      if ( pia4.orb_changed ) {
        lamp.write_lines(~pia4.orb, 0x58, 8);
        system->do_lamp();
        if ( pia4.orb_changed & pia4.orb & 0x20 ) {
          dongle_count++;
          dongle_data >>= 1;
          dongle_out = (dongle_out & 0x80) | ((dongle_data & 1) << 6);
          sprintf(buffer, "AUX2 Dongle clock");
          DataWindow->AddMessage(buffer, 0xb0);
        }
        if ( pia4.orb_changed & pia4.orb & 0x10 ) {
          dongle_count = 0;
          dongle_data = 0x50;
          dongle_out &= 0x80;
          sprintf(buffer, "AUX2 Dongle clock Reset");
          DataWindow->AddMessage(buffer, 0xb0);
        }
      }
      break;
    default:
      if ( errors )
        state = MS_EXECUTE_BP;
      break;
  }
  if ( write_list.count )
    check_write(offset, value, 0);
}
// 5c290c
//---------------------------------------------------------------------------

void MPU3::column_changed(void)
{
  lamp.strobe8[0].select(decoder.column, debugr::cycles);
}
// 5c2eb0
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 5c2ecc
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5c2ee4
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5c2ef0
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5c2efc
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 5c2f08
//---------------------------------------------------------------------------

void __fastcall TMPU3::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5c2f14
//---------------------------------------------------------------------------

int __fastcall TMPU3::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5c2f20
//---------------------------------------------------------------------------

int MPU3::getpc(void)
{
  return pc.w.l;
}
// 5c2f30
//---------------------------------------------------------------------------

int MPU3::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
    case 1:
      return 0x10000;
    case 2:
      return 0x100;
    default:
      return 0;
  }
}
// 5c2f38
//---------------------------------------------------------------------------

int MPU3::getmemory(unsigned int address, int, int)
{
  if ( address >= 0x10000 )
    return -1;
  if ( address >= 0x800 )
    address = (address & 0x7fff) + 0x8000;
  return memory[address];
}
// 5c2f50
//---------------------------------------------------------------------------

void MPU3::setmemory(int address, Byte value, int)
{
  memory[address] = value;
}
// 5c2f84
//---------------------------------------------------------------------------

int MPU3::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 0);
}
// 5c2f94
//---------------------------------------------------------------------------

void MPU3::ClearRAM(void)
{
  memset(memory, 0, 0x100);
}
// 5c2fa4
//---------------------------------------------------------------------------

void __fastcall TMPU3::ClearRAM(void)
{
  board.ClearRAM();
}
// 5c2fbc
//---------------------------------------------------------------------------

void __fastcall TMPU3::SetState(char state)
{
  board.state = state;
}
// 5c2fd4
//---------------------------------------------------------------------------

char __fastcall TMPU3::GetState(void)
{
  return board.state;
}
// 5c2fdc
//---------------------------------------------------------------------------
