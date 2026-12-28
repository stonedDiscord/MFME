//---------------------------------------------------------------------------
//	m1a.cpp
//
//	Maygay M1A and M1B
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "m1a.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 0000 RAM, 2800 - ffff program
 2000 reels 1 and 2             2070 DUART                   20c0 RAM enable
 2010 reels 3 and 4             2080 interrupt acknowledge   20c1 alarm enable
 2020 reels 5 and 6             2090 AY-3-8910: meters,      20c2 triac enable
 2030 8279: inputs, lamps            hopper, inhibits        20c4 supply relay
 2040 8279: lamps               20a0 PIA: alpha, segments,   20c5 watchdog
 2060 clock                          triacs                  20c6 ROM page
                                20b0 meter sense             2400 sound board
*/

#define NO_HOPPER		0x50	// values of Hoppers & 50
#define HOPPER_LEVEL	0x40	// one level switch

extern char buffer[];

static const reel_profile m1a_profile = {				// a9a2f4
  { 90000, 90000, 90000 }, 5, 1,
  { { 3, { 0.25f, -0.3f, 0.0f, 0.0f, 0.0f }, { 24, 16, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

M1A::M1A() : hoppr(1, 40, 150)
{
}
// 52b1ac
//---------------------------------------------------------------------------

__fastcall TM1A::TM1A(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                      TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL), matrix(MAYGAY_M1A)
{
  board_type = MAYGAY_M1A;
  has_debugger = MAYGAY_M1A;
  board.clock = 2000000;
  has_debugger2 = MAYGAY_MATRIX;
  SetProcess(&board, &matrix);
  matrix.parent = this;
  board.matrix_board = &matrix;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&m1a_profile);
  SetCoinTimes(0, 100, 5, 0);
  board.io1.OnKeys = board.read_keys;
  board.duart.OnTransmit[0] = board.transmitA;
  board.duart.OnTransmit[1] = board.transmitB;
  board.pak.OnTransmit = board.pak_transmit;
  board.OnTransmit = NULL;
  board.pak.set_clock(board.clock);
}
// 52add8
//---------------------------------------------------------------------------

bool __fastcall TM1A::HasTwoProcessors(void)
{
  return matrix.rom_size != 0;
}
// 52afec
//---------------------------------------------------------------------------

void __fastcall TM1A::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.memory, 0x2000, NULL, 0, "ram");
}
// 52affc
//---------------------------------------------------------------------------

void __fastcall TM1A::InitReels(bool state)
{
  SetReels(&board.reel, 10, 1, 0);
  if ( state )
    do_autolamp();
}
// 52b068
//---------------------------------------------------------------------------

int __fastcall TM1A::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, 0x20000, 0, 0x10000);
  matrix.rom_size = LoadROMs(ROMList2, matrix.memory, true, 0x10000, 0, 0);
  return matrix.rom_size;
}
// 52b094
//---------------------------------------------------------------------------

// The security device exchanges the nibbles of a byte. The program checks
// its reply with a constant.

void M1A::find_dongle(void)
{
  const Byte *ptr = memory;
  int i;

  if ( !M1ADongle )
    Character[0] = 0;
  else if ( !Character[0] ) {
    for ( i = 0; i < rom_size - 0x18; i++, ptr++ )
      if ( ptr[0] == 0x88 && ptr[2] == 0xa7 && ptr[4] == 0x44 &&
           ptr[0x17] == 0x89 && ptr[0x18] == 0x54 ) {
        DataWindow->AddMessage(0xb0, "Dongle at address %04x Byte 1 %02x Byte 2 %02x",
                               i, ptr[1], ptr[0x18]);
        Character[0] = ptr[1];
        break;
      }
  }
}
// 52b0e4
//---------------------------------------------------------------------------

void __fastcall TM1A::load_ram(void)
{
  LoadRAM("ram", board.memory, 0x2000, NULL, 0, true);
}
// 52b190
//---------------------------------------------------------------------------

void M1A::hard_reset(Byte)
{
  refresh = 0;
  reset();
  pia.reset();
  meter.reset();
  display.reset(20000);
  yamaha.reset();
  gi.AY8910_reset(1);
  hoppr.reset();
  duart.reset(1);
  duart.set_clock(2000000);
  ramen = 0;
  alarmen = 0;
  psurelay = 0;
  enable = 0;
  srsel = 0;
  watchdog = 0;
  busy = false;
  oldbusy = false;
  find_dongle();
  sndcntl = 0;
  vmmctr = 0;
  refresh = 0;
  firq = false;
  nmi = false;
  irq = false;
  page = 0;
  sound_timer = 0;
  old_segments = 0x1ff;
  segments = 0x1ff;
  io1.reset();
  io2.reset();
  dongle_started = false;
  pak.ready = false;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  system->do_display();
}
// 52b2e0
//---------------------------------------------------------------------------

void __fastcall TM1A::hard_reset(void)
{
  board.hard_reset(1);
  matrix.hard_reset(1);
}
// 52b458
//---------------------------------------------------------------------------

int M1A::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 50) == 0 ) {
    if ( M1SampleType == 0 ) {
      if ( sample.update() )
        firq = true;
    }
    else if ( tune ) {
      if ( !Effects->SamplePlaying(0) ) {
        tune = 0;
        busy = false;
        firq = true;
      }
    }
    else
      busy = false;
    if ( (refresh % 1000) == 0 )
      if ( meter.update() )
        system->do_meter();
  }
  if ( hopper_timer >= 2000 ) {
    hopper_timer -= 2000;
    hoppr.update();
  }
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  trace_ptr->page = srsel;
  if ( pc.w.l < 0x2000 )
    trace_ptr->pc = pc.w.l;
  else if ( pc.w.l >= 0x2800 ) {
    if ( srsel && pc.w.l < 0xd100 )
      trace_ptr->pc = pc.w.l + 0x10000;
    else
      trace_ptr->pc = pc.w.l;
  }
  time = step();

  reel_timer -= time;
  sound_timer += time;
  hopper_timer += time;
  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }
  if ( watchdog > 0 ) {
    watchdog -= time;
    if ( watchdog <= 0 ) {
      state = MS_RESET;
      sprintf(buffer, "Watchdog reset @ %04x", pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
    }
  }
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[0].update(sound_cycles + i, gi.output);
  for ( i = 0; sound_timer >= 45; i += 45 ) {
    sound_timer -= 45;
    if ( yamaha.Update() )
      synth[1].update(sound_cycles + i, yamaha.sample);
  }
  vmmctr += time;
  if ( Vmm ) {
    if ( vmmctr >= 1800 ) {
      vmmctr -= 1800;
      Vmm = false;
    }
  }
  else if ( vmmctr >= 18000 ) {
    vmmctr -= 18000;
    Vmm = true;
    if ( enable )
      nmi = true;
  }
  if ( duart.active )
    duart.tick(time);
  pak.tick(time);
  irq = (duart.isr & duart.imr) != 0;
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
  if ( nmi ) {
    ENTER_INTERRUPT(M6809_NMI);
    nmi = false;
  }
  if ( firq )
    ENTER_INTERRUPT(M6809_FIRQ);
  if ( irq )
    ENTER_INTERRUPT(M6809_IRQ);
  if ( execute_list.count )
    check_execute(pc.w.l, 0);
  return time;
}
// 52b484
//---------------------------------------------------------------------------

void __fastcall M1A::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    duart.QueueA(data);
}
// 52b82c
//---------------------------------------------------------------------------

void __fastcall M1A::transmitA(Byte data)
{
  Byte carry = 0;
  Byte bit;
  int i;

  if ( OnTransmit )
    OnTransmit(data);
  if ( M1ADongle ) {
    if ( data == 0xff && !dongle_started ) {
      dongle_started = true;
      dongle_time = debugr::cycles;
    }
    else if ( dongle_started && debugr::cycles - dongle_time < 50000 ) {
      dongle_started = false;
      data ^= Character[0];
      data = (Byte)((data >> 4) | (data << 4));
      for ( i = 0; i < 3; i++ ) {			// rotate through carry
        bit = data & 1;
        data = (Byte)((data >> 1) | (carry << 7));
        carry = bit;
      }
      data += (Byte)(carry + 0x54);
      duart.QueueA(data);
    }
    else
      dongle_started = false;
  }
  pak.receive(data, debugr::cycles);
}
// 52b840
//---------------------------------------------------------------------------

void __fastcall M1A::transmitB(Byte data)
{
  if ( DataWindow->Filter & 1 ) {
    sprintf(buffer, "Serial Tx2 %02x %c", duart.tx_data[1], duart.tx_data[1]);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( matrix_board )
    matrix_board->receive(data, false);
}
// 52b924
//---------------------------------------------------------------------------

void M1A::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 45 )
    strncat(text, "                                             ", 45 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04x %04x %02x",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8]);
  strcat(text, line);
}
// 52b98c
//---------------------------------------------------------------------------

Byte __fastcall M1A::read(int addr)
{
  Word offset = addr;
  Byte value = 0;
  Byte mask;

  if ( offset < 0x2000 )
    value = memory[offset];
  else if ( offset >= 0x2800 ) {
    if ( srsel && offset < 0xe000 )
      value = memory[0x10000 + offset];
    else
      value = memory[offset];
  }
  else {
    switch ( offset & 0xfff0 ) {
      case 0x2000 :
      case 0x2010 :
      case 0x2020 :
      case 0x2050 :
      case 0x2080 :
      case 0x2090 :
        break;
      case 0x2030 :
        if ( (Hoppers & 0x50) != NO_HOPPER ) {
          mask = (Hoppers & 0x50) == HOPPER_LEVEL ? 0x80 : 0x14;
          if ( hoppr.clear() )
            ::matrix[3] &= ~mask;
          else
            ::matrix[3] |= mask;
        }
        value = io1.read(offset & 1, true);
        break;
      case 0x2040 :
        value = io2.read(offset & 1, false);
        break;
      case 0x2060 :
        sprintf(buffer, "RTC Read");
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 0x2070 :
        duart.write_ip(reel.not_optos & reel.opto_mask);
        value = duart.read(offset & 0x0f);
        break;
      case 0x20a0 :
        value = pia.read(offset);
        break;
      case 0x20b0 :
        value = ~gi.porta;
        break;
      case 0x2400 :
        switch ( offset & 0x0f ) {
          case 0x00 :
          case 0x0a :
            break;
          case 0x04 :
            sndcntl &= ~1;
            sample.write_control(sndcntl);
            break;
          case 0x06 :
            sndcntl |= 1;
            sample.write_control(sndcntl);
            break;
          case 0x08 :
            if ( M1SampleType == 1 ) {
              tune = 0;
              busy = false;
              Effects->PlaySample(tune, 0, false, 0, 0);
            }
            break;
          case 0x0c :
            if ( M1SampleType == 1 )
              firq = false;
            break;
          case 0x0e :
            if ( M1SampleType == 1 && !busy )
              firq = true;
            break;
          default :
            sprintf(buffer, "Read %x addr %04x @ %x", value, offset, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x2410 :
        switch ( offset & 0x0f ) {
          case 0x00 :
            firq = false;
            break;
          case 0x02 :
            if ( sample.nar )
              firq = true;
            break;
          default :
            sprintf(buffer, "Read %x addr %04x @ %x", value, offset, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      default :
        sprintf(buffer, "Read %x addr %04x @ %x", value, offset, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        if ( errors )
          state = MS_EXECUTE_BP;
    }
  }
  if ( read_list.count )
    check_read(offset, value, pc.w.l);
  return value;
}
// 52b9f0
//---------------------------------------------------------------------------

void M1A::write_lamps(I8279 &io, Byte offset, Byte value, Byte bank)
{
  Byte data;
  int i;

  io.write(offset, value);
  if ( offset == 0 ) {
    data = io.display_ram[io.column];
    if ( lamp.write_history((data << 4) | (data >> 4), io.column, bank) )
      system->do_lamp();
  }
  else if ( io.column == 0x10 ) {
    for ( i = 0; i < 0x10; i++ )
      lamp.write_history(0, i, bank);
    system->do_lamp();
  }
}
//---------------------------------------------------------------------------

// A digit is latched while one of the two enable lines is low

void M1A::write_segments(void)
{
  bool changed = false;

  segments = (segments & 0xfe00) | pia.ora | ((pia.orb & 0x40) << 2);
  if ( !(segments & 0x080) )
    changed |= seg7.write_bcd(segments & 0x0f, 0, true, false);
  if ( !(segments & 0x100) )
    changed |= seg7.write_bcd(segments & 0x0f, 1, true, false);
  if ( changed )
    system->do_led_display();
  old_segments = segments;
}
//---------------------------------------------------------------------------

void __fastcall M1A::write(int addr, Byte value)
{
  Word offset = addr;

  if ( offset < 0x2000 )
    memory[offset] = value;
  else {
    switch ( offset & 0xfff0 ) {
      case 0x2000 :
      case 0x2010 :
      case 0x2020 :
        if ( reel.write_swapped2(value, (offset >> 3) & 6) )
          system->do_reel();
        reel_latch[(offset >> 4) & 3] = value;
        break;
      case 0x2030 :
        write_lamps(io1, offset & 1, value, 0);
        break;
      case 0x2040 :
        write_lamps(io2, offset & 1, value, 0x80);
        break;
      case 0x2060 :
        sprintf(buffer, "RTC Write %02x @ %04x", value, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 0x2070 :
        duart.write(offset & 0x0f, value);
        if ( duart.op_changed & 0xc0 ) {
          segments = (segments & 0xf9ff) | ((duart.op & 0xc0) << 3);
          sprintf(buffer, "UDI 9-10 %04x @ %04x", segments, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
          old_segments = segments;
        }
        if ( duart.op_changed & 0x3f )
          if ( lamp.write_lines(duart.op, 0x200, 6) )
            system->do_lamp();
        break;
      case 0x2080 :
        sprintf(buffer, "IntAck @ %04x", value, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 0x2090 :
        gi.write_bus(value, 1, 1, offset & 1);
        if ( gi.porta_changed ) {
          if ( (Hoppers & 0x50) == NO_HOPPER )
            meter.write(gi.porta & 0x7f);
          else {
            if ( gi.porta_changed & 0x40 ) {
              sprintf(buffer, "Hopper Enable %02x @ %04x", gi.porta & 0x40, pc.w.l);
              DataWindow->AddMessage(buffer, 0xb0);
              hoppr.enable(gi.porta & 0x40, 0);
            }
            meter.write(gi.porta & 0x3b);
          }
        }
        if ( gi.portb_changed & 0x3f ) {
          if ( lamp.write_lines(gi.portb, 0x100, 7) )
            system->do_lamp();
          sprintf(buffer, "Inhibits %02x", gi.portb & 0x3f);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        if ( gi.portb_changed & 0xc0 ) {
          segments = (segments & 0xe7ff) | ((~gi.portb & 0xc0) << 5);
          sprintf(buffer, "UDI 11-12 %04x @ %04x", segments, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
          old_segments = segments;
        }
        break;
      case 0x20a0 :
        pia.write(offset & 3, value);
        if ( (pia.ora_changed & 0x8f) || (pia.orb_changed & 0x40) )
          write_segments();
        if ( pia.ora_changed & 0x60 )
          if ( display.write_all(pia.ora & 0x40, pia.ora & 0x20, pia.ora & 0x10, debugr::cycles) )
            system->do_display();
        if ( pia.ora_changed & 0x8f ) {
          sprintf(buffer, "pia.ora %02x @ %04x", pia.ora & 0x8f, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        if ( pia.orb_changed & 0x3f )
          if ( triac.write(pia.orb & enable, true) )
            system->do_triac();
        if ( pia.orb_changed & 0xc0 ) {
          sprintf(buffer, "pia.orb %02x @ %04x", pia.orb & 0xc0, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x20c0 :
        switch ( offset & 7 ) {
          case 0 :
            ramen = value & 1;
            break;
          case 1 :
            alarmen = value & 1;
            break;
          case 2 :
            if ( !enable && (value & 1) && Vmm )
              nmi = true;
            enable = (value & 1) ? 0xff : 0;
            if ( (pia.orb & 0x3f) && enable )
              if ( triac.write(pia.orb & 0x3f, true) )
                system->do_triac();
            break;
          case 3 :
            break;
          case 4 :
            if ( (value & 1) != psurelay ) {
              if ( lamp.write_lines(value, 0x206, 1) )
                system->do_lamp();
              psurelay = value & 1;
            }
            sprintf(buffer, "psu relay %d @ %x", psurelay, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
            break;
          case 5 :
            if ( !(value & 1) ) {
              watchdog_time = debugr::cycles;
              watchdog = 50000;
            }
            break;
          case 6 :
            srsel = value & 1;
            break;
          default :
            sprintf(buffer, "Write %x @ %x", value, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x2400 :
        switch ( offset & 0x0f ) {
          case 0x00 :
            yamaha.write_reg(value);
            break;
          case 0x01 :
            yamaha.write_data(value);
            break;
          case 0x04 :
          case 0x06 :
            if ( M1SampleType == 1 ) {
              tune = SampleMap[offset == 0x2404 ? 0 : 1][value];
              busy = true;
              Effects->PlaySample(tune, 0, false, 0, 0);
            }
            break;
          default :
            sprintf(buffer, "Write %x @ %x", value, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x2410 :
        sprintf(buffer, "Write %x @ %x", value, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 0x2420 :
        if ( (offset & 0x0f) == 0 ) {
          sample.write_latch(value);
          sndcntl = (sndcntl & 1) | ((value & 0x80) >> 6);
          sample.write_control(sndcntl);
        }
        else {
          sprintf(buffer, "Write %x @ %x", value, pc.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      default :
        if ( errors )
          state = MS_EXECUTE_BP;
        sprintf(buffer, "Write %x to %x @ %x", value, offset, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
    }
  }
  if ( write_list.count )
    check_write(offset, value, pc.w.l);
}
// 52be10
//---------------------------------------------------------------------------

Byte __fastcall M1A::read_keys(Byte column)
{
  Byte value;

  switch ( column ) {
    case 0 :
      value = DIP1;
      break;
    case 1 :
      value = ::matrix[3];
      break;
    case 2 :
      value = ::matrix[5];
      break;
    case 3 :
      value = ::matrix[1] | (JPkey << 1) | (((BitReverse[STkey] >> 4) & 0x0c) << 3);
      break;
    case 4 :
      value = DIP2;
      break;
    case 5 :
      value = ::matrix[2] | (PCkey & 3) | ((PCkey & 0x0c) << 4);
      break;
    case 6 :
      value = ::matrix[4];
      break;
    case 7 :
      value = ::matrix[0];
      break;
    default :
      return 0xff;
  }
  return ~value;
}
// 52c8b8
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateMatrix(void)
{
  while ( matrix.frame_out != matrix.frame_in ) {
    UpdateMatrixs(0x2e, matrix.frames[matrix.frame_out++], MAYMATRIX_BYTES);
    if ( matrix.frame_out >= MAYMATRIX_FRAMES )
      matrix.frame_out = 0;
  }
}
// 52c95c
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 52c9b4
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 52c9cc
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 52c9d8
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 52c9e4
//---------------------------------------------------------------------------

// Lamps 10 to 21 and 24 to 29 light the symbols of six reels

bool __fastcall TM1A::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( nbr < 10 || nbr >= 30 )
    return false;
  if ( nbr < 22 ) {
    reel = (nbr - 10) / 3;
    symbol = (nbr - 10) % 3;
  }
  else if ( nbr < 24 ) {
    reel = 0;
    symbol = 4;
  }
  else {
    reel = (nbr - 12) / 3;
    symbol = (nbr - 24) % 3;
  }
  return symbol < 3;
}
// 52c9f0
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 52ca7c
//---------------------------------------------------------------------------

void __fastcall TM1A::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 52ca88
//---------------------------------------------------------------------------

int __fastcall TM1A::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 52ca94
//---------------------------------------------------------------------------

int M1A::getpc(void)
{
  return pc.w.l;
}
// 52caa4
//---------------------------------------------------------------------------

int M1A::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x20000;
    case 2 :
      return 0x800;
  }
  return 0;
}
// 52caac
//---------------------------------------------------------------------------

int M1A::getpage(void)
{
  return srsel;
}
// 52cac4
//---------------------------------------------------------------------------

int M1A::getmemory(unsigned int address, int, int)
{
  if ( address < sizeof(memory) )
    return memory[address];
  return -1;
}
// 52cacc
//---------------------------------------------------------------------------

void M1A::setmemory(int address, Byte value, int)
{
  if ( address > 0x800 )
    address += page << 16;
  memory[address] = value;
}
// 52cae8
//---------------------------------------------------------------------------

int M1A::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, page);
}
// 52cb10
//---------------------------------------------------------------------------

void M1A::ClearRAM(void)
{
  memset(memory, 0, 0x2000);
}
// 52cb24
//---------------------------------------------------------------------------

void __fastcall TM1A::ClearRAM(void)
{
  board.ClearRAM();
}
// 52cb3c
//---------------------------------------------------------------------------

void __fastcall TM1A::SetState(char state)
{
  board.state = state;
  matrix.state = state;
}
// 52cb54
//---------------------------------------------------------------------------

char __fastcall TM1A::GetState(void)
{
  return board.state;
}
// 52cb64
//---------------------------------------------------------------------------

// Order of the coin switches

Byte __fastcall TM1A::CoinCode(Byte value)
{
  Byte code = MechType == 1 ? 0x40 : 0;

  if ( value & 0x08 )
    code |= 0x01;
  if ( value & 0x02 )
    code |= 0x04;
  if ( value & 0x04 )
    code |= 0x02;
  if ( value & 0x01 )
    code |= 0x08;
  return code | (value & 0x10);
}
// 52cb6c
//---------------------------------------------------------------------------

bool __fastcall TM1A::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 52cbac
//---------------------------------------------------------------------------
