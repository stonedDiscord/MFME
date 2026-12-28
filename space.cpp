//---------------------------------------------------------------------------
//	space.cpp
//
//	ACE Space system
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "space.h"
#include "Diag.h"
#include "sample.h"
#include "shared.h"

#define SERIAL_COLUMN 20000			// cycles for half a bit of the dongle
#define CC_IRQ_MASK   0x10

static const reel_profile space_profile = {				// ae44d8
  { 150000, 150000, 150000 }, 6, 2,
  { { 3, { 0.15f, -0.25f, 0.0f, 0.0f, 0.0f }, { 20, 16, 0, 0, 0 } },
    { 3, { 0.2f, -0.35f, 0.0f, 0.0f, 0.0f }, { 20, 16, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

SPACE::SPACE() : drives(&reel), hopper1(0), hopper2(1)
{
}
// 61719c
//---------------------------------------------------------------------------

__fastcall TSPACE::TSPACE(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = ACE_SPACE;
  has_debugger = ACE_SPACE;
  SetProcess(&board, NULL);
  board.clock = 2000000;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&space_profile);
  board.gi1.AY8910_set_clock(board.clock, 0);
  board.gi2.AY8910_set_clock(board.clock, 0);
  board.pak.set_clock(board.clock);
  Effects->SetDone(board.sample_done);
  SetCoinTimes(-1, 100, 5, 0);
  board.hopper1.SetTimes(100, 50, 250, 1);
  board.hopper2.SetTimes(100, 50, 250, 1);
}
// 616ec4
//---------------------------------------------------------------------------

int __fastcall TSPACE::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 6170ac
//---------------------------------------------------------------------------

void __fastcall TSPACE::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, 0x2000, NULL, 0, "ram");
}
// 6170bc
//---------------------------------------------------------------------------

void __fastcall TSPACE::InitReels(bool state)
{
  SetReels(&board.reel, 6, 0, 0);
  if ( state )
    do_autolamp();
}
// 617128
//---------------------------------------------------------------------------

int __fastcall TSPACE::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, 0x10000, 0x8000, 0);
  return board.rom_size;
}
// 617154
//---------------------------------------------------------------------------

void __fastcall TSPACE::load_ram(void)
{
  LoadRAM("ram", board.ram, 0x2000, NULL, 0, true);
}
// 617180
//---------------------------------------------------------------------------

void SPACE::hard_reset(Byte)
{
  refresh = 0;
  reset();
  pia.reset();
  display.reset(0);
  seg7.reset(true);
  display.set_enable(1, 0);
  gi1.AY8910_reset(1);
  gi2.AY8910_reset(2);
  meter.reset();
  drives.reset();
  nmi_timer = 0;
  slow_timer = 0;
  out1 = 0;
  out2 = 0;
  old_out1 = 0;
  hopper1.reset();
  hopper2.reset();
  old_out2 = 0;
  in1 = 0;
  in2 = 0;
  in3 = 0;
  last_tune = 0;
  tune[0] = 0;
  tune[1] = 0;
  sample_ready = 0x80;
  ready_timer = 0;
  nmi_enable = false;
  nmi = false;
  nmi_flag = false;
  has_command = false;
  ram_enable = false;
  pia.set_cb1(1);
  irq2 = false;
  shifts = 0;
  watchdog = 0;
  lamp_config = 0;
  column = 0;
  first_lamps = false;
  second_lamps = false;
  starting[0] = false;
  starting[1] = false;
  start_timer[0] = 0;
  start_timer[1] = 0;
  unk7d2178 = 0;
  unk7d217c = 1;
  unk7d2180 = 1;
  dongle_state = 0;
  dongle_out = 0x80;
  dongle_data = 0;
  dongle_sum = 0;
  dongle_pos = 0;
  hopper_timer = 0;
  frame_in = 0;
  frame_out = 0;
  test_switch = 0x40;
  frame_timer = 0;
  memset(digits, 0, sizeof(digits));
}
// 6172b8
//---------------------------------------------------------------------------

void __fastcall TSPACE::hard_reset(void)
{
  board.hard_reset(1);
}
// 6174b8
//---------------------------------------------------------------------------

void SPACE::dongle_bit(Byte bit)
{
  if ( bit & 1 )
    dongle_out = (Byte)((dongle_out & 0xdf) | 0x10);
  else
    dongle_out = (Byte)((dongle_out | 0x20) & 0xef);
}
//---------------------------------------------------------------------------

// The dongle sends the characters for ever, with a clock on bit 6 and the
// data and its inverse on bits 4 and 5. Each of the 23 packets has six bits
// for the position, eight for the character and one for the parity. The last
// character is the checksum.

void SPACE::clock_dongle(void)
{
  switch ( dongle_state ) {
    case 2 :
      dongle_out &= 0x7f;
      break;
    case 3 :
      dongle_out |= 0x80;
      break;
    case 4 :
      dongle_out |= 0x40;
      dongle_pos = 0;
      dongle_sum = 0;
      break;
    case 5 :
      dongle_parity = 0;
      dongle_data = (Byte)(dongle_pos < 22 ? dongle_pos : 0x3f);
      break;
    case 12 :
      if ( dongle_pos < 22 ) {
        dongle_data = Character[dongle_pos];
        dongle_sum += dongle_data;
      }
      else
        dongle_data = (Byte)-dongle_sum;
      break;
    case 6 :
    case 7 :
    case 8 :
    case 9 :
    case 10 :
    case 11 :
    case 13 :
    case 14 :
    case 15 :
    case 16 :
    case 17 :
    case 18 :
    case 19 :
    case 20 :
      dongle_out ^= 0x40;
      dongle_bit(dongle_data);
      if ( dongle_data & 1 )
        dongle_parity++;
      dongle_data >>= 1;
      break;
    case 21 :
      dongle_out ^= 0x40;
      dongle_bit((Byte)(dongle_parity ^ 1));
      break;
    case 22 :
      dongle_out ^= 0x40;
      dongle_bit(1);
      break;
    case 23 :
      dongle_pos++;
      dongle_state = dongle_pos < 23 ? 4 : 0;
      break;
  }
  dongle_state++;
}
//---------------------------------------------------------------------------

int SPACE::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 2000) == 0 )
    if ( meter.update() )
      system->do_meter();

  trace_ptr->pc = pc.w.l;
  time = step();

  hopper_timer += time;
  reel_timer -= time;
  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }
  if ( frame_timer > 0 ) {
    frame_timer -= time;
    if ( frame_timer <= 0 ) {
      memcpy(frames[frame_in++], &ram[0x1f00], 0x100);
      if ( frame_in >= SPACE_FRAMES )
        frame_in = 0;
      system->do_matrix();
    }
  }
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = x.w.l;
    regs[5] = cc;
    regs[7] = s.w.l;
  }
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( hopper_timer >= 2000 ) {
    hopper_timer -= 2000;
    hopper1.update();
    hopper2.update();
  }
  if ( !(matrix[5] & 1) )
    test_switch = 0x40;
  else if ( test_switch ) {
    test_switch = 0;
    nmi = true;
  }
  for ( i = 0; i < 2; i++ )
    if ( start_timer[i] > 0 ) {
      start_timer[i] -= time;
      if ( start_timer[i] <= 0 ) {
        starting[i] = false;
        Effects->PlaySample(tune[i], i, false, 0, 0);
      }
    }
  if ( ready_timer > 0 ) {
    ready_timer -= time;
    if ( ready_timer <= 0 ) {
      ready_timer = 0;
      sample_ready = 0x80;
    }
  }
  for ( i = 0; i < time; i++ ) {
    if ( gi1.tick() )
      synth[0].update(sound_cycles + i, gi1.output);
    if ( gi2.tick() )
      synth[1].update(sound_cycles + i, gi2.output);
  }
  if ( drives.active )
    if ( drives.update(time) )
      system->do_reel();
  if ( nmi_enable ) {
    nmi_timer += time;
    if ( nmi_timer > 3000 ) {
      nmi_timer -= 3000;
      if ( port2 & 4 ) {
        nmi_flag = true;
        nmi = true;
        pia.set_cb1(0);
      }
    }
  }
  slow_timer += time;
  if ( slow_timer > SERIAL_COLUMN ) {
    slow_timer -= SERIAL_COLUMN;
    clock_dongle();
    if ( pia.orb & 0x40 )
      irq2 = true;
  }

  if ( nmi ) {
    ENTER_INTERRUPT(0xfffc);
    nmi = false;
  }
  else if ( !(cc & CC_IRQ_MASK) ) {
    if ( (rp5cr & 1) && pia.irq )
      ENTER_INTERRUPT(0xfff8);
    else if ( (tcsr1 & 0x48) == 0x48 || (tcsr1 & 0x24) == 0x24 || (tcsr2 & 0x28) == 0x28 )
      ENTER_INTERRUPT(0xfff4);
    else if ( (tcsr3 & 0xc0) == 0xc0 )
      ENTER_INTERRUPT(0xffec);
    else if ( irq2 && (rp5cr & 2) )
      ENTER_INTERRUPT(0xffea);
    else if ( (trcsr1 & 0x24) == 0x24 || (trcsr1 & 0xd0) > 0x10 )
      ENTER_INTERRUPT(0xfff0);
  }

  if ( tx_done ) {
    pak.receive(tx_data, debugr::cycles);
    tx_done = 0;
    if ( DatapakPort == 1 )
      receive(tx_data);
  }
  if ( watchdog ) {
    watchdog -= time;
    if ( watchdog <= 0 ) {
      watchdog = 0;
      sprintf(buffer, "Watchdog Timeout");
      DataWindow->AddMessage(buffer, 0xb0);
    }
  }
  if ( execute_list.count )
    check_execute(pc.w.l, 0);
  return time;
}
// 6174d0
//---------------------------------------------------------------------------

void SPACE::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 40 )
    strncat(text, "                                        ", 40 - strlen(text));
  sprintf(line, "   %02x %02x %04X %04X %02X",
          regs[2], regs[3], regs[4], regs[7], regs[5]);
  strcat(text, line);
}
// 617b90
//---------------------------------------------------------------------------

void __fastcall SPACE::sample_done(int)
{
}
// 617bf0
//---------------------------------------------------------------------------

Byte __fastcall SPACE::read(int addr)
{
  Word offset = addr;
  Byte value = 0;

  if ( offset >= 0x2000 )
    value = memory[offset];
  else if ( offset < 0x30 || offset > 0x3b ) {
    if ( !ram_enable )
      return 0;
    value = ram[offset];
  }
  else
    switch ( offset & 0x0f ) {
      case 0x00 :
        value = drives.read();
        break;
      case 0x06 :
        value = command_reply;
        has_command = false;
        switch ( command ) {
          case 0x00 :
            value = (Byte)(~(reel.optos & 0x10) << 3);
            break;
          case 0x88 :
            value = display_data;
            break;
          case 0x8a :
            value = phrase;
            break;
          case 0x8b :
            sample_quiet = 0x40;
            if ( (tune[0] && Effects->SamplePlaying(0)) || starting[0] )
              sample_quiet = 0;
            else if ( (tune[1] && Effects->SamplePlaying(1)) || starting[1] )
              sample_quiet = 0;
            value = (Byte)(sample_ready | sample_quiet);
            if ( AceExtender == 2 )
              value |= (Byte)(~reel.optos & 0x10);
            break;
          case 0x8c :
            value = extender_data;
            break;
          default :
            sprintf(buffer, "sercommand %02x ?? @ %04x", command, pc.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
        }
        break;
      case 0x07 :
        watchdog = 100000;
        break;
      case 0x08 :
      case 0x09 :
      case 0x0a :
      case 0x0b :
        pia.ora_in = (Byte)((watchdog ? 0x80 : 0) | test_switch);
        pia.orb_in = (Byte)(reel.not_optos & 0x0f);
        if ( in1 & 1 )
          pia.orb_in |= 0x10;
        if ( in2 & 1 )
          pia.orb_in |= 0x20;
        if ( in3 & 1 )
          pia.orb_in |= 0x80;
        value = pia.read(offset & 3);
        break;
    }
  if ( read_list.count )
    check_read(offset, value, pc.w.l);
  return value;
}
// 617bf4
//---------------------------------------------------------------------------

// The outputs have been shifted out: use them, and latch the inputs

void SPACE::latch_ports(void)
{
  Word changed;

  shifts = 0;
  meter.write(out2 & 0xff);
  triac.write((out2 & 0xf00) >> 8, true);
  in1 = (Word)((Byte)~((hopper1.optoread(1) ? 4 : 0) | matrix[2]
                     | (hopper2.optoread(1) ? 8 : 0)) | (matrix[4] << 8));
  if ( SpaceDongleType )
    in1 |= dongle_out;
  in2 = (Word)((Byte)~matrix[1] | (~matrix[0] << 8));
  in3 = matrix[3];
  if ( meter.meter_on )
    in2 |= 0x100;
  else
    in2 &= 0xfeff;
  changed = (Word)(old_out1 ^ out1);
  if ( changed ) {
    if ( changed & 0xff ) {
      lamp.write_lines(out1 & 0xff, 0x100, 8);
      system->do_lamp();
      sprintf(buffer, "Inhibits %02x @ %04x", out1 & 0xff, pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    old_out1 = out1;
  }
  changed = (Word)(old_out2 ^ out2);
  if ( changed ) {
    if ( changed & 0x2000 )
      hopper1.motordrive((Byte)((out2 >> 13) & 1));
    if ( changed & 0x1000 )
      hopper2.motordrive((Byte)((out2 >> 12) & 1));
    old_out2 = out2;
  }
}
//---------------------------------------------------------------------------

// Shows the digits of the alpha display on seven segment displays as well

void SPACE::show_digits(void)
{
  int i;
  Byte segments;
  unsigned int ch;

  for ( i = 0; i < 16; i++ ) {
    ch = display.text.chs[i];
    segments = (Byte)digit_segments[ch & 0x3f];
    if ( (ch >> 8) == '.' )
      segments |= 0x80;
    if ( segments != digits[i] ) {
      digits[i] = segments;
      seg7.write16(segments, (Byte)(i + 0x20));
      system->do_led_display();
    }
  }
}
//---------------------------------------------------------------------------

// Auxiliary board: sound, display and reel extender. The first byte is a
// command, the second one its data. A few commands have no data.

void SPACE::write_serial(Byte value)
{
  if ( !has_command ) {
    if ( AceExtender == 1 ) {
      if ( reel.write_pair_high(value, 4) )
        system->do_reel();
      if ( (value & 0xf0) && ((old_reels ^ value) & 0xf0) )
        old_reels = value;
      return;
    }
    command = value;
    if ( (value & 0x9f) != 0x80 ) {
      has_command = true;
      return;
    }
    switch ( (value & 0x60) >> 5 ) {
      case 0 :
        unk7d217c = 1;
        unk7d2180 = 1;
        break;
      case 1 :								// start the first channel
        unk7d217c = 0;
        sample_ready = 0;
        sample_quiet = 0;
        ready_timer = 200;
        if ( !phrase || !Effects->SamplePlaying(0) ) {
          tune[0] = phrase;
          last_tune = phrase;
          starting[0] = true;
          start_timer[0] = 700;
        }
        break;
      case 2 :								// and the second one
        unk7d2180 = 0;
        unk7d2178 = 0;
        unk7d2184 = 1;
        if ( !phrase || !Effects->SamplePlaying(1) ) {
          tune[1] = phrase;
          last_tune = phrase;
          starting[1] = true;
          start_timer[1] = 700;
        }
        break;
      case 3 :
        unk7d217c = 0;
        unk7d2180 = 0;
        break;
    }
    return;
  }

  if ( (command & 0x90) == 0x90 )
    command_reply = value;
  switch ( command ) {
    case 0x00 :
    case 0x88 :
    case 0x89 :
    case 0x8a :
    case 0x8b :
    case 0x8c :
      break;
    case 0x98 :
      display_data = value;
      // the time is the length of the instruction, as in v20.1
      if ( display.write_all(value & 4, value & 1, value & 2, mc6800::cycles) ) {
        show_digits();
        system->do_display();
      }
      break;
    case 0x99 :
      sprintf(buffer, "ext ?? %02x", value);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
    case 0x9a :
      phrase = value;
      break;
    case 0x9b :
      lamp_config = value;
      break;
    case 0x9c :
      extender_data = value;
      if ( AceExtender == 2 )
        if ( reel.write_pair_high((Byte)(value << 4), 4) )
          system->do_reel();
      break;
    default :
      sprintf(buffer, "sercommand %02x serdata %02x ??", command, value);
      DataWindow->AddMessage(buffer, 0xb0);
  }
  has_command = false;
}
//---------------------------------------------------------------------------

// CA2 blanks the lamps. The configuration decides which of the two banks are
// lit in columns 5 and 6.

void SPACE::write_lamps(void)
{
  int data = (lamp_high << 8) + lamp_low;
  bool changed1, changed2;

  if ( !pia.ca2 ) {
    second_lamps = false;
    first_lamps = true;
    if ( lamp_config & 0x0f ) {
      if ( column == 5 ) {
        second_lamps = (lamp_config & 2) != 0;
        first_lamps = (lamp_config & 1) != 0;
      }
      else if ( column == 6 ) {
        second_lamps = (lamp_config & 8) != 0;
        first_lamps = (lamp_config & 4) != 0;
      }
    }
    changed1 = lamp.strobe16[0].write(column, first_lamps ? data : 0, debugr::cycles, -1);
    changed2 = lamp.strobe16[1].write((column - 5) & 7, second_lamps ? data : 0, debugr::cycles, -1);
    if ( changed1 || changed2 )
      system->do_lamp();
  }
  else {
    lamp.strobe16[0].write(column, 0, debugr::cycles, -1);
    lamp.strobe16[1].write((column - 5) & 7, 0, debugr::cycles, -1);
    blank_time = debugr::cycles;
  }
}
//---------------------------------------------------------------------------

void __fastcall SPACE::write(int addr, Byte value)
{
  Word offset = addr;

  if ( offset < 0x30 || offset > 0x3b ) {
    if ( offset < 0x2000 ) {
      ram[offset] = value;
      if ( offset >= 0x1f00 && offset < 0x1fc0 )
        frame_timer = 9400;
      else if ( offset >= 0x1fc0 && offset < 0x1fe0 )
        if ( seg7.write16(value, (Byte)(offset + 0x40)) )
          system->do_led_display();
    }
  }
  else
    switch ( offset & 0x0f ) {
      case 0x00 :
        if ( drives.ready )
          drives.write(value, debugr::cycles);
        break;
      case 0x01 :
        lamp_high = value;
        if ( !pia.ca2 ) {
          lamp.strobe16[0].write_high(column, first_lamps ? value : 0, debugr::cycles);
          lamp.strobe16[1].write_high((column - 5) & 7, second_lamps ? value : 0, debugr::cycles);
        }
        break;
      case 0x02 :
        lamp_low = value;
        if ( !pia.ca2 ) {
          lamp.strobe16[0].write_low(column, first_lamps ? value : 0, debugr::cycles);
          lamp.strobe16[1].write_low((column - 5) & 7, second_lamps ? value : 0, debugr::cycles);
        }
        break;
      case 0x03 :
        column_time = debugr::cycles;
        column = (Byte)(value & 7);
        break;
      case 0x04 :
        latch_ports();
        break;
      case 0x05 :							// shift clock
        shifts++;
        in1 >>= 1;
        in2 >>= 1;
        in3 >>= 1;
        in2 |= (Word)(~out2 & 0x8000);
        in1 |= (Word)(~out1 & 0x8000);
        out1 <<= 1;
        out2 <<= 1;
        out1 |= (Word)(port2 & 1);
        if ( port2 & 2 )
          out2 |= 1;
        else
          in3 |= 0x80;
        break;
      case 0x06 :
        write_serial(value);
        break;
      case 0x07 :
        watchdog = 100000;
        break;
      case 0x08 :
      case 0x09 :
      case 0x0a :
      case 0x0b :
        pia.write(offset & 3, value);
        if ( !(pia.orb & 0x40) )
          irq2 = false;
        if ( pia.ca2_changed )
          write_lamps();
        if ( pia.cb2_changed )
          nmi_enable = !pia.cb2;
        break;
    }
  if ( write_list.count )
    check_write(offset, value, pc.w.l);
}
// 617e70
//---------------------------------------------------------------------------

// Port 2 has the serial data, port 5 selects the chips on port 6

void __fastcall SPACE::writeport(int port, Byte value, Byte changed)
{
  switch ( (Byte)port ) {
    case 2 :
      if ( changed & 0x20 ) {
        if ( value & 0x20 )
          ram_enable = false;
        else {
          ram_enable = true;
          has_command = false;
        }
      }
      if ( !(value & 4) ) {
        nmi_flag = false;
        pia.set_cb1(1);
      }
      break;
    case 5 :
      if ( changed & 0xf0 ) {
        value &= 0xf0;						// v20.1 forgets the lower bits
        if ( value == 0x70 || value == 0x50 )
          gi1.write_bus(psg_data, value & 0x40, value & 0x10, value & 0x20);
        else if ( value == 0xb0 || value == 0x90 )
          gi2.write_bus(psg_data, value & 0x80, value & 0x10, value & 0x20);
      }
      if ( (changed & 4) && !(value & 4) )
        drives.select();
      break;
    case 6 :
      psg_data = value;
      break;
    default :
      sprintf(buffer, "port %02x data %02x ", (Byte)port, value);
      DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 618850
//---------------------------------------------------------------------------

void __fastcall SPACE::writeinternal(int addr, Byte value)
{
  if ( (Word)addr < 0x140 )
    check_write((Word)addr, value, pc.w.l);
}
// 618978
//---------------------------------------------------------------------------

Byte __fastcall SPACE::readinternal(int addr, Byte value)
{
  check_read((Word)addr, value, pc.w.l);
  return value;
}
// 6189e0
//---------------------------------------------------------------------------

Byte __fastcall SPACE::readport(int port)
{
  switch ( (Byte)port ) {
    case 2 :
      return port2;
    case 5 :
      return port5;
    case 6 :
      if ( (port5 & 0xf0) == 0x60 )
        return (Byte)~DIP2;
      if ( (port5 & 0xf0) == 0xa0 )
        return (Byte)~DIP1;
      break;
  }
  return 0;
}
// 618a20
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 618a74
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 618a80
//---------------------------------------------------------------------------

bool __fastcall TSPACE::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr >= 0x30 || (nbr & 0x0f) >= 3 )
    return false;
  reel = nbr >> 4;
  symbol = nbr & 0x0f;
  return true;
}
// 618a8c
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 618abc
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 618ac8
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateMatrix(void)
{
  while ( board.frame_out != board.frame_in ) {
    UpdateMatrixs(0x10, board.frames[board.frame_out++], 0);
    if ( board.frame_out >= SPACE_FRAMES )
      board.frame_out = 0;
  }
}
// 618ae0
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 618b28
//---------------------------------------------------------------------------

void __fastcall TSPACE::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 618b34
//---------------------------------------------------------------------------

int SPACE::getpc(void)
{
  return pc.w.l;
}
// 618b40
//---------------------------------------------------------------------------

int SPACE::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x2000;
  }
  return 0;
}
// 618b48
//---------------------------------------------------------------------------

int SPACE::getstack(void)
{
  return s.w.l + 1;
}
// 618b60
//---------------------------------------------------------------------------

int SPACE::getstacktop(void)
{
  return 0x1d97;
}
// 618b68
//---------------------------------------------------------------------------

int SPACE::getmemory(unsigned int address, int, int)
{
  if ( address == 0 || address == 2 || (address >= 4 && address <= 7) || address == 0x18 )
    return ram[address];
  if ( address >= 0x40 && address < 0x2000 )
    return ram[address];
  if ( address >= 0x2000 && address < 0x10000 )
    return memory[address];
  return -1;
}
// 618b70
//---------------------------------------------------------------------------

void SPACE::setmemory(int address, Byte value, int)
{
  if ( address >= 0x40 && address < 0x2000 )
    ram[address] = value;
  else if ( address >= 0x2000 && address < 0x10000 )
    memory[address] = value;
}
// 618bdc
//---------------------------------------------------------------------------

int SPACE::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, 1);
}
// 618c10
//---------------------------------------------------------------------------

void SPACE::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 618c20
//---------------------------------------------------------------------------

void __fastcall TSPACE::ClearRAM(void)
{
  board.ClearRAM();
}
// 618c38
//---------------------------------------------------------------------------

void __fastcall TSPACE::SetState(char state)
{
  board.state = state;
}
// 618c50
//---------------------------------------------------------------------------

char __fastcall TSPACE::GetState(void)
{
  return board.state;
}
// 618c58
//---------------------------------------------------------------------------
