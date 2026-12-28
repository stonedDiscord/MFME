//---------------------------------------------------------------------------
//	mpu4.cpp
//
//	Barcrest MPU 4
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mpu4.h"
#include "diag.h"
#include "interface.h"
#include "sample.h"
#include "shared.h"

#define MPU4_CLOCK	1720000

static const Byte opto_map[8] = { 0, 4, 2, 6, 1, 5, 3, 7 };		// ac6738
static const Byte opto_map7[8] = { 3, 1, 5, 6, 4, 2, 0, 7 };	// ac6758	seven reels

static const reel_profile mpu4_profile = {				// ac6778
  { 75000, 75000, 75000 }, 7, 2,
  { { 3, { 0.15f, -0.2f, 0.0f, 0.0f, 0.0f }, { 20, 16, 0, 0, 0 } },
    { 3, { 0.2f, -0.25f, 0.0f, 0.0f, 0.0f }, { 20, 16, 0, 0, 0 } } }
};

static const Byte trackballX[4] = { 0x00, 0x40, 0x50, 0x10 };	// ac683a
static const Byte trackballY[4] = { 0x00, 0x20, 0xa0, 0x80 };	// ac683e

static const Byte opto_inputs[16] = {					// ac6842
  0x00, 0x40, 0x20, 0x60, 0x10, 0x50, 0x30, 0x70,
  0x08, 0x48, 0x28, 0x68, 0x18, 0x58, 0x38, 0x78
};

static Byte char_index[0x100];							// b6ceec	characteriser column for each square
//---------------------------------------------------------------------------

void MPU4_Plasma::receive(int nbr, Byte data)
{
  channel *ptr = &serial[nbr];

  if ( ptr->rx_count < 3 ) {
    ptr->rx_data[ptr->rx_count++] = data;
    ptr->status |= 1;
  }
}
// 64bdc8
//---------------------------------------------------------------------------

Byte MPU4_Plasma::transmit_bit(int nbr)
{
  channel *ptr = &serial[nbr];
  Byte bit = 1;

  if ( (ptr->command & 0x18) == 8 && (ptr->control & 8) && ptr->tx_bits ) {
    switch ( ptr->tx_bits ) {
      case 1:
        bit = 1;
        break;
      case 10:
        bit = 0;
        break;
      default:
        bit = ( (1 << ((9 - ptr->tx_bits) & 0x1f)) & ptr->tx_data ) ? 1 : 0;
        break;
    }
    ptr->tx_bits--;
    if ( !ptr->tx_bits )
      ptr->status |= 4;
  }
  return bit;
}
// 64bdf4
//---------------------------------------------------------------------------

__fastcall TMPU4::TMPU4(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = BARCREST_MPU4;
  has_debugger = 2;
  SetProcess(&board, NULL);
  board.reel.parent = this;
  board.hopper1.SetTimes(150, 20, 150, 1);
  board.hopper2.SetTimes(150, 20, 150, 1);
  SetCoinTimes(5, 100, 20, 150);
  board.duart.OnTransmit[0] = board.hopper1_transmit;
  board.duart.OnTransmit[1] = board.hopper2_transmit;
}
// 5c31bc
//---------------------------------------------------------------------------

void __fastcall TMPU4::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.memory, 0x800, NULL, 0, "ram");
}
// 5c3350
//---------------------------------------------------------------------------

int __fastcall TMPU4::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5c33bc
//---------------------------------------------------------------------------

void __fastcall TMPU4::InitReels(bool state)
{
  SetReels(&board.reel, 10, 0, -1);
  if ( state )
    do_autolamp();
}
// 5c33cc
//---------------------------------------------------------------------------

int __fastcall TMPU4::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, 0x80000, 0, 0);
  if ( EncryptionType == 1 || EncryptionType == 2 )
    decrypt(EncryptionType == 2);
  if ( Char_Type == 1 && !Character[0] )
    find_characteriser();
  return board.rom_size;
}
//---------------------------------------------------------------------------

// Look for the characteriser data and the lamp scrambler in the program

void TMPU4::find_characteriser(void)
{
  static const Byte calls[10] = { 0x00, 0x04, 0x04, 0x0c, 0x0c, 0x1c, 0x14, 0x2c, 0x5c, 0x2c };	// a4b9ec
  static const Byte offset_code[6] = { 0x86, 0xfc, 0xa4, 0x49, 0xa1, 0x89 };		// ac6852
  static const Byte scramble_code[3] = { 0x86, 0x40, 0xb4 };						// ac6858
  static const Byte scramble_code2[8] = { 0x27, 0x02, 0x86, 0xff, 0x2a, 0x01, 0x5c, 0xc8 };	// ac685b
  Byte *ptr = &board.memory[0x1000];
  Byte *table = NULL;
  int offset = 0;
  bool found = false, scrambler = false, found_offset = false;
  int left;

  for ( left = board.rom_size - 0x1010; left >= 0 && !(found && scrambler && found_offset); left-- ) {
    if ( !found && !memcmp(ptr, calls, sizeof(calls)) ) {
      table = ptr;
      found = true;
    }
    if ( !found_offset && !memcmp(ptr, offset_code, sizeof(offset_code)) ) {
      offset = (ptr[6] << 8) + ptr[7];
      found_offset = true;
    }
    if ( !scrambler && !memcmp(ptr, scramble_code, sizeof(scramble_code)) &&
         !memcmp(ptr + 5, scramble_code2, sizeof(scramble_code2)) ) {
      scrambler = true;
      Character[9] = ptr[13] ^ 0x64;
    }
    ptr++;
  }

  if ( table && offset ) {
    ptr = table - offset;
    if ( ptr[0] == ptr[2] && ptr[0] == ptr[4] && ptr[0] == ptr[6] && ptr[0] == ptr[7] &&
         ptr[1] == ptr[5] && ptr[3] == ptr[8] ) {
      Character[0] = ptr[0];
      Character[6] = ptr[-1];
      Character[7] = ptr[1];
      Character[8] = ptr[3];
      DataWindow->AddMessage(0xb0, "Character Found");
    } else
      DataWindow->AddMessage(0xb0, "Bad Character Data");
  }
  if ( !found )
    DataWindow->AddMessage(0xb0, "Character Not Found");
  if ( !scrambler )
    DataWindow->AddMessage(0xb0, "Scrambler Not Found");
}
// 5c33f8
//---------------------------------------------------------------------------

void __fastcall TMPU4::load_ram(void)
{
  LoadRAM("ram", board.memory, 0x800, NULL, 0, true);
}
// 5c361c
//---------------------------------------------------------------------------

MPU4::MPU4()
  : hopper1(0), hopper2(1)
{
  int i;

  clock = MPU4_CLOCK;
  gi.AY8910_set_clock(MPU4_CLOCK, 0);
  video = NULL;
  plasma = NULL;
  has_plasma = false;
  ptm.link_clock(0, 1);
  ptm.link_clock(1, 2);
  ptm.link_clock(2, 0);
  ptm2.link_clock(0, 1);
  ptm2.link_gate(2, 0);
  pak.OnTransmit = pak_transmit;
  pak.OnMessage = pak_message;
  pia1.set_irq(3, &irq_state);
  pia2.set_irq(4, &irq_state);
  pia3.set_irq(5, &irq_state);
  pia4.set_irq(6, &irq_state);
  pia4.set_cb1(1);
  pia5.set_irq(7, &irq_state);
  pia6.set_irq(8, &irq_state);
  pia7.set_irq(9, &irq_state);
  reel.set_profile(&mpu4_profile);
  memset(char_index, 0, sizeof(char_index));
  for ( i = 0; i < 8; i++ )
    char_index[i * i] = i + 0x40;
  pak.set_clock(clock);
  serial.set_bit_time(clock / 1200);
  channel = 0;
}
// 5c3638
//---------------------------------------------------------------------------

void MPU4::hard_reset(Byte)
{
  irq_state = 0;
  if ( (unsigned int)rom_size < 0x10000 )
    page_mask = 0xffff;
  else
    page_mask = rom_size - 1;
  switch ( Paging_Type ) {
    case 0:
      page = 0;
      bank = 0;
      break;
    case 1:
    case 2:
      page = 1;
      break;
  }
  reset();
  ptm.reset(MPU4_CLOCK);
  ptm2.reset(MPU4_CLOCK);
  pia1.reset();
  pia2.reset();
  pia3.reset();
  pia4.reset();
  pia4.set_cb1(1);
  pia5.reset();
  pia6.reset();
  pia7.reset();
  meter.reset();
  display.reset(0);
  decoder.reset(0x3241);
  duart.reset(1);
  duart.set_clock(clock << 2);
  serial.reset();
  pak.reset();
  hopper1.reset();
  hopper2.reset();
  sample.reset();
  unk7d325c = 16000;
  acia.reset(0);
  yamaha.reset();
  gi.AY8910_reset(1);
  latch.reset(1);
  current_sense = 0;
  charpos = 0;
  LastX = 0;
  LastY = 0;
  track_speed = 0;
  mains = 0;
  plasma_data = 0;
  unk7d3266 = 0;
  plasma_bits = 0;
  plasma_reset = false;
  pia2.ca1 = 0;
  pia6.cb2_in = 1;
  old_meterport = 0;
  track_reset = true;
  mains_timer = 0;
  prize_timer = 0;
  pia7.ca2 = 1;
  speaker = 0;
  crystal_ready = false;
  lamp_timer = 0;
  meter_timer = 0;
  yamaha_cycles = 0;
  volume = 0;
  loggedX = 0;
  loggedY = 0;
  directionX = 0;
  directionY = 0;
  keyX = 0;
  keyY = 0;
  hopper_timer = 0;
  aux2_in = 0;
  aux2_out = 0;
  aux2_last = 0;
  effect_timer = 0;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  system->do_display();
}
// 5c39e0
//---------------------------------------------------------------------------

void __fastcall TMPU4::hard_reset(void)
{
  board.hard_reset(1);
}
// 5c3cc0
//---------------------------------------------------------------------------

void MPU4::sample_status(void)
{
  pia7.set_ca1(sample.busy);
  pia7.set_cb1(sample.nar);
}
//---------------------------------------------------------------------------

int MPU4::execute(void)
{
  int time, i, data;
  Byte finished;
  int *regs;

  if ( sample_timer <= 0 ) {
    sample_timer += 250;
    finished = sample.update();
    if ( finished ) {
      sample_status();
      if ( finished & 1 )
        sample.finished(0);
      if ( finished & 2 )
        sample.finished(1);
    }
    sample_status();
  }

  if ( meter_timer <= 0 ) {
    meter_timer += 4200;
    if ( meter.active )
      if ( meter.update() )
        system->do_meter();
  }

  if ( hopper_timer >= 1720 ) {
    hopper_timer -= 1720;
    if ( hopper1.timer )
      hopper1.update();
    if ( hopper2.timer )
      hopper2.update();
  }

  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  if ( mains_timer <= 0 ) {
    mains_timer += 17200;
    if ( LVD_Type == 0 ) {
      mains ^= 4;
      pia2.set_ca1(mains);
    }
  }

  trace_ptr->pc = pc.w.l;
  trace_ptr->page = page;
  time = step();

  reel_timer -= time;
  mains_timer -= time;
  meter_timer -= time;
  sample_timer -= time;
  yamaha_cycles += time;
  hopper_timer += time;

  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }

  if ( prize_timer > 0 ) {
    prize_timer -= time;
    if ( prize_timer <= 0 )
      update_prize();
  }

  for ( i = 0; i < time; i++ ) {
    ptm.tick();
    if ( pia1.ca1 != ptm.timer[1].output )
      pia1.set_ca1(ptm.timer[1].output);
    if ( ptm.timer[2].output != speaker ) {
      speaker = ptm.timer[2].output;
      synth[0].update(sound_cycles + i, speaker ? 0x4000 : 0);
    }
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);
  }

  if ( Sound_Type == 4 )
    for ( i = 0; yamaha_cycles >= 39; i += 39 ) {
      yamaha_cycles -= 39;
      if ( yamaha.Update() )
        synth[2].update(sound_cycles + i, yamaha.sample);
    }

  if ( !(ptm2.timer[0].cr & 1) )
    ptm2.tick(time);
  if ( pak.timer )
    pak.tick(time);
  if ( duart.active )
    duart.tick(time);

  if ( decoder.timer > 0 ) {
    decoder.timer -= time;
    if ( decoder.timer <= 0 )
      decoder.enabled = false;
  }

  if ( errors && illegal_op ) {
    state = MS_EXECUTE_BP;
    illegal_op = 0;
  }

  if ( lamp_timer > 0 )
    lamp_timer -= time;

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = m09.d.b.h;
    regs[3] = m09.d.b.l;
    regs[4] = m09.x.w.l;
    regs[5] = m09.y.w.l;
    regs[6] = m09.u.w.l;
    regs[7] = m09.s.w.l;
    regs[8] = m09.cc;
    regs[9] = ptm.prescaler;
  }

  if ( metertimer > 0 ) {
    metertimer -= time;
    if ( metertimer <= 0 )
      write_meterport();
  }

  if ( effect_timer > 0 ) {
    effect_timer -= time;
    if ( effect_timer <= 0 )
      Effects->StartEffect(0x11, 0x14);
  }

  if ( serial.tx_timer > 0 || serial.rx_timer > 0 ) {
    data = serial.update(time);
    if ( data != -1 )
      pak.receive(data, debugr::cycles);
  }
  if ( Program_Type != 2 )
    pia2.set_cb1(serial.out);

  if ( sample.pause )
    sample.tick(time);
  pia7.set_cb1(sample.nar);

  if ( MPU4Type == 1 ) {
    if ( acia.status & 0x80 ) {
      if ( !acia_irq )
        acia_irq = true;
      ENTER_INTERRUPT(M6809_IRQ);
    } else if ( acia_irq ) {
      acia_irq = false;
      video->acia.set_cts(0);
    }
  }

  if ( ((ptm.sr | ptm2.sr) & 0x80) || irq_state || (duart.isr & duart.imr) )
    ENTER_INTERRUPT(MPU4Type == 0 ? M6809_IRQ : M6809_FIRQ);
  if ( execute_list.count )
    check_execute(pc.w.l, page);

  return time;
}
// 5c3cd8
//---------------------------------------------------------------------------

void __fastcall MPU4::hopper1_transmit(Byte data)
{
  DataWindow->AddMessage(0xb0, "<- TxA %02x", data);
}
// 5c4214
//---------------------------------------------------------------------------

void __fastcall MPU4::hopper2_transmit(Byte data)
{
  DataWindow->AddMessage(0xb0, "<- TxB %02x", data);
}
// 5c4238
//---------------------------------------------------------------------------

void __fastcall MPU4::pak_transmit(Byte)
{
  if ( Program_Type == 1 && serial.tx_state == 10 )
    serial.transmit(pak.out_data);
}
// 5c425c
//---------------------------------------------------------------------------

// Messages for a sound board that is connected in place of the data pak

Byte __fastcall MPU4::pak_message(Byte *msg, Byte, Byte *reply)
{
  Byte playing;
  int i;

  switch ( msg[0] ) {
    case 'q':
      if ( msg[1] != 4 )
        return 0;
      Effects->PlaySample(SampleMap[0][msg[3]], msg[5], msg[2] == 0xff, 0, msg[4]);
      reply[0] = 0x58;
      return 1;
    case 'r':
      Effects->StopSample(msg[2]);
      reply[0] = 0x58;
      return 1;
    case 't':
      playing = 0;
      for ( i = 0; i < 4; i++ )
        if ( Effects->SamplePlaying(i + 1) )
          playing |= 1 << i;
      reply[0] = 0x58;
      reply[1] = playing;
      return 2;
    case 'u':
      reply[0] = 0x58;
      reply[1] = msg[2] ? 0 : 0xf;
      return 2;
    default:
      return 0;
  }
}
// 5c4284
//---------------------------------------------------------------------------

void __fastcall MPU4::acia_transmit(Byte data)
{
  video->acia.receive_char(data);
  if ( video->acia.status & 0x80 )
    acia.set_cts(1);
}
// 5c436c
//---------------------------------------------------------------------------

void MPU4::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[100];

  if ( strlen(text) < 44 )
    strncat(text, "                                            ", 44 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %02X %02X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
  strcat(text, line);
}
// 5c43a0
//---------------------------------------------------------------------------

Byte &MPU4::paged(Word addr)
{
  return memory[((page << 16) | addr) & page_mask];
}

int MPU4::full_pc(void)
{
  return (page << 16) | pc.w.l;
}
//---------------------------------------------------------------------------

Byte __fastcall MPU4::read(int addr)
{
  Word offset = addr;
  Byte value = 0;
  bool sensed;

  if ( offset < 0x800 )
    value = memory[offset];
  else if ( MPU4Type == 1 && offset >= 0x4000 && offset < 0xc000 )
    value = video_ram[offset - 0x4000];
  else if ( offset >= 0x1000 )
    value = memory[(offset + page * 0x10000) & page_mask];
  else
    switch ( offset >> 4 ) {
      case 0x80:
        if ( MPU4Type == 1 )
          value = acia.read(offset - 0x800);
        else
          switch ( Char_Type ) {
            case 0:
              switch ( offset & 3 ) {
                case 0:				// characteriser PROM
                  if ( !CharLoaded )
                    Character[charpos] = paged(m09.x.w.l);
                  value = Character[charpos];
                  break;
                case 1:
                  value = paged(m09.u.w.l);
                  break;
                case 3:
                  value = Character[char_index[char_column]] & 0xfc;
                  break;
                default:
                  DataWindow->AddMessage(0xb0, "MPU4 read chr %02x %04x @ %05x\n", 0, offset, full_pc());
                  break;
              }
              break;
            case 1:
              value = bwb_chr.read();
              break;
            case 2:
              value = Character[0];
              break;
            case 3:
              value = Character[charpos];
              break;
          }
        break;
      case 0x81:
        switch ( Char_Type ) {
          case 0:
            switch ( offset & 7 ) {
              case 3:
                value = Character[char_index[char_column]];
                break;
              case 4:
                if ( !CharLoaded )
                  Character[charpos] = paged(m09.x.w.l);
                value = Character[charpos];
                charpos = (charpos + 1) & 0x3f;
                break;
              default:
                DataWindow->AddMessage(0xb0, "MPU4 read chr %02x %04x @ %05x\n", 0, offset, full_pc());
                break;
            }
            break;
          case 1:
            value = bwb_chr.read();
            break;
          case 2:
            value = Character[0];
            break;
        }
        break;
      case 0x82:
      case 0x83:
        if ( Char_Type == 1 )
          value = bwb_chr.read();
        else if ( Char_Type == 2 )
          value = Character[0];
        break;
      case 0x85:
        value = bank;
        break;
      case 0x88:
        if ( EncryptionType == 1 || EncryptionType == 2 )
          value = ( !Effects->SamplePlaying(0) && (crystal_control & 1) ) ? 8 : 0;
        else {
          pia7.orb_in = sample.status();
          value = pia7.read(offset);
        }
        break;
      case 0x8c:
        value = ptm2.read(offset & 7);
        break;
      case 0x8e:
        if ( Hopper_Type == 1 || Hopper_Type == 3 || Hopper_Type == 10 )
          duart.write_ip(hopper1.optoread(0x10));
        else if ( Hopper_Type == 5 || Hopper_Type == 6 || Hopper_Type == 9 ) {
          value = hopper1.optoread(0x10);
          value |= hopper2.optoread(0x20);
          duart.write_ip(value);
        }
        value = duart.read(offset & 0xf);
        break;
      case 0x90:
        value = ptm.read(offset & 7);
        break;
      case 0xa0:				// IC3
        value = pia1.read(offset & 3);
        break;
      case 0xb0:				// IC4
        if ( decoder.enabled && !AutoLampTest )
          current_sense = ( pia1.ora || pia1.orb ) ? 2 : 0;
        else
          current_sense = 0;
        pia2.orb_in = opto_inputs[(~reel.opto_mask | reel.optos) & 0xf] | current_sense | mains;
        if ( Program_Type == 2 )
          pia2.orb_in |= pia3.ca2 << 7;
        else
          pia2.orb_in |= serial.out << 7;
        value = pia2.read(offset);
        break;
      case 0xc0:				// IC5
        pia3.ora_in = 0;
        pia3.orb_in = 0;
        sensed = extender_sense && decoder.enabled;
        if ( MPU4Type == 0 ) {
          pia3.ora_in |= ( Auxinvert & 2 ) ? ~matrix[4] : matrix[4];
          if ( Extender_Type == 6 )
            pia3.ora_in = (pia3.ora_in & 0xf7) | (Effects->SamplePlaying(0) ? 8 : 0);
          if ( Sound_Type == 8 )
            pia3.ora_in = (pia3.ora_in & 0xf7) | (Effects->SamplePlaying(0) ? 0 : 8);
        } else if ( (offset & 3) == 0 && (pia3.cra & 4) ) {
          pia3.ora_in = trackballX[trackX & 3] | trackballY[trackY & 3] | track_speed;
          update_trackball();
        }
        if ( Extender_Type == 2 && sensed )
          pia3.ora_in |= 0x40;
        switch ( Hopper_Type ) {
          case 4:
            pia3.ora_in |= hopper1.optoread(4);
            break;
          case 8:
            pia3.ora_in |= hopper1.optoread(8);
            break;
          case 6:
            pia3.ora_in |= hopper1.optoread(8);
            pia3.ora_in |= hopper2.optoread(4);
            break;
          case 11:
            pia3.orb_in |= aux2_in & 0x80;
            break;
        }
        if ( Hopper_Type != 11 )
          pia3.orb_in |= ( Auxinvert & 1 ) ? ~matrix[5] : matrix[5];
        if ( Hopper_Type == 2 )
          pia3.orb_in |= hopper1.optoread(8);
        value = pia3.read(offset);
        if ( (offset & 3) == 0 && Extender_Type == 2 && (pia3.cra & 4) ) {
          if ( sensed )
            value |= 0x40;
          else
            value &= ~0x40;
        }
        break;
      case 0xd0:				// IC6
        pia4.ora_in = gi.AY8910Read();
        value = pia4.read(offset);
        break;
      case 0xe0:				// IC7
        pia5.orb_in = meter.meter_on ? 0x80 : 0;
        value = pia5.read(offset);
        break;
      case 0xf0:				// IC8
        switch ( decoder.column ) {
          case 0:
          case 4:
            pia6.ora_in = matrix[0] | (STkey << ( MPU4Type == 1 ? 6 : 5 ));
            if ( Hopper_Type == 13 && hopper1.optoread(2) )
              pia6.ora_in |= 4;
            break;
          case 1:
          case 5:
            pia6.ora_in = matrix[1] | JPkey;
            if ( PCKeyLoc == 0 )
              pia6.ora_in |= PCkey << 4;
            break;
          case 2:
            pia6.ora_in = matrix[2] ^ DoorInvert;
            break;
          case 3:
            pia6.ora_in = matrix[3];
            break;
          case 6:
            pia6.ora_in = DIP1;
            break;
          case 7:
            pia6.ora_in = DIP2;
            break;
        }
        value = pia6.read(offset);
        break;
      default:
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  if ( read_list.count )
    check_read(offset, value, pc.w.l);
  return value;
}
// 5c440c
//---------------------------------------------------------------------------

void __fastcall MPU4::write_word_hw(int addr, int value)
{
  write(addr, (Word)value >> 8);
  write(addr + 1, value);
  if ( write_list.count )
    check_write16(addr & 0xffff, value, pc.w.l);
}
// 5c4d60
//---------------------------------------------------------------------------

void __fastcall MPU4::write(int addr, Byte value)
{
  Word offset = addr;

  if ( offset < 0x800 )
    memory[offset] = value;
  else if ( MPU4Type == 1 && offset >= 0x4000 && offset < 0xc000 )
    video_ram[offset - 0x4000] = value;
  else if ( offset >= 0x1000 ) {
    if ( errors )
      state = MS_EXECUTE_BP;
  } else
    switch ( offset >> 4 ) {
      case 0x80:
      case 0x81:
      case 0x82:
      case 0x83:
        write_characteriser(offset, value);
        break;
      case 0x85:
        if ( !(Paging_Type & 1) && (offset == 0x850 || offset == 0x858) ) {
          bank = value;
          page = (page & 4) | (value & 3);
        }
        break;
      case 0x87:
        if ( !(Paging_Type & 1) && offset == 0x878 )
          page = (page & 3) | ((value & 1) << 2);
        break;
      case 0x88:
        switch ( Sound_Type ) {
          case 4:
            if ( offset & 1 )
              yamaha.write_data(value);
            else
              yamaha.write_reg(value);
            break;
          case 5:
            write_crystal(offset, value);
            break;
          case 6:
          case 7:
            break;
          default:
            write_sample(offset, value);
            break;
        }
        break;
      case 0x8c:
        ptm2.write(offset & 7, value);
        if ( (offset & 3) == 3 )
          sample.frequency = ptm2.tone_frequency();
        break;
      case 0x8e:
        write_duart(offset, value);
        break;
      case 0x90:				// IC2
        ptm.write(offset & 7, value);
        break;
      case 0xa0:				// IC3
        write_pia1(offset, value);
        break;
      case 0xb0:				// IC4
        write_pia2(offset, value);
        break;
      case 0xc0:				// IC5
        write_pia3(offset, value);
        break;
      case 0xd0:				// IC6
        write_pia4(offset, value);
        break;
      case 0xe0:				// IC7
        write_pia5(offset, value);
        break;
      case 0xf0:				// IC8
        write_pia6(offset, value);
        break;
      default:
        if ( errors )
          state = MS_EXECUTE_BP;
        break;
    }
  if ( write_list.count )
    check_write(offset, value, pc.w.l);
}
// 5c4da8
//---------------------------------------------------------------------------

void MPU4::write_duart(Word addr, Byte value)
{
  duart.write(addr & 0xf, value);
  if ( Hopper_Type == 1 || Hopper_Type == 3 || Hopper_Type == 6 )
    if ( duart.op_changed & 8 ) {
      hopper1.optodrive(~duart.op & 8);
      hopper2.optodrive(~duart.op & 8);
    }
}
//---------------------------------------------------------------------------

void MPU4::write_characteriser(Word addr, Byte value)
{
  int port = addr >> 4;

  if ( port == 0x80 && MPU4Type == 1 ) {
    if ( !acia.write(addr & 1, value) && errors )
      state = MS_EXECUTE_BP;
    if ( !(addr & 1) && (value & 3) == 3 )
      DataWindow->AddMessage(0xb0, "MPU4 ACIA reset @ %04x", pc.w.l);
    video->acia.set_dcd(acia.rts);
    return;
  }
  if ( Char_Type == 1 ) {
    bwb_chr.write(value);
    return;
  }
  if ( Char_Type == 2 ) {
    charpos = (charpos + 1) & 0x3f;
    return;
  }
  if ( port == 0x80 ) {
    if ( Char_Type == 3 ) {
      if ( value >= 0x28 && value < 0x30 )
        charpos = value - 0x28;
      else
        charpos = 8;
    } else if ( (addr & 7) == 0 ) {
      if ( value )
        charpos = (charpos + 1) & 0x3f;
      else
        charpos = 0;
    } else if ( (addr & 7) == 2 )
      char_column = value;
  } else if ( port == 0x81 )
    if ( (addr & 3) == 2 && !value )
      charpos = 0;
}
//---------------------------------------------------------------------------

void MPU4::write_crystal(Word addr, Byte value)
{
  if ( addr == 0x880 ) {
    phrase = SampleMap[((value & 0x60) >> 5) & Effects->bank_mask][value & 0x1f];
    crystal_ready = true;
  } else if ( addr == 0x881 ) {
    if ( !(value & 8) )
      Effects->PlaySample(0, 0, false, 0, 0);
    else if ( crystal_ready && !(crystal_control & 1) && (value & 1) ) {
      Effects->PlaySample(phrase, 0, false, 0, 0);
      crystal_ready = false;
    }
    crystal_control = value;
  } else
    DataWindow->AddMessage(0xb0, "Crystal Sound write %02x(%04x) @ %04x\n", value, addr, full_pc());
}
//---------------------------------------------------------------------------

void MPU4::change_volume(void)
{
  if ( pia7.orb & 0x10 ) {
    if ( volume >= 0x1f )
      return;
    volume++;
  } else {
    if ( !volume )
      return;
    volume--;
  }
  Effects->SetSampleVolume(volume * 0xff / 0x1f);
}
//---------------------------------------------------------------------------

void MPU4::write_sample(Word addr, Byte value)
{
  if ( (addr & 0xf) >= 4 ) {
    DataWindow->AddMessage(0xb0, "Write ?? %04x @ %05x", addr, full_pc());
    return;
  }
  pia7.write(addr & 3, value);
  if ( pia7.cb2_updated && Paging_Type == 1 )
    page = pia7.cb2;
  if ( pia7.ora_changed )
    sample.write_latch(pia7.ora);
  if ( pia7.orb_changed ) {
    if ( pia7.orb_changed & 4 )
      ptm2.set_gate(&ptm2.timer[2], ( pia7.orb & 4 ) != 0);
    if ( VolumeControl == 0 && (~pia7.orb & pia7.orb_changed & 0x20) )
      change_volume();
    if ( !pia7.ca2 )
      sample.set_control(pia7.orb);
    else if ( pia7.orb_changed & 3 ) {
      sample.write_control(pia7.orb);
      sample_status();
      sample_time = debugr::cycles;
    }
  }
  if ( pia7.ca2_changed && pia7.ca2 ) {
    sample.reset();
    sample_status();
  }
}
//---------------------------------------------------------------------------

void MPU4::write_strobe(int nbr, Byte data)
{
  if ( seg7.strobe[nbr].write(decoder.column, data, debugr::cycles, decoder.enabled) )
    system->do_led_display();
}
//---------------------------------------------------------------------------

void MPU4::write_reels(Byte data, Byte nbr)
{
  if ( reel.write_pair(data, nbr) )
    system->do_reel();
}
//---------------------------------------------------------------------------

void MPU4::write_lamps(int nbr, Byte data)
{
  if ( decoder.enabled && data )
    lamp_timer = 1000;
  if ( lamp.strobe8[nbr].write(decoder.column, data, debugr::cycles, decoder.enabled) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

void MPU4::write_pia1(Word addr, Byte value)
{
  pia1.write(addr & 3, value);
  if ( !(pia1.cra & 0x20) ) {
    if ( has_plasma && !plasma_reset ) {
      plasma->state = MS_RESET;
      DataWindow->AddMessage(0xb0, "Plasma Reset @ %05x", full_pc());
      plasma_reset = true;
    }
  } else if ( (pia1.cra & 0x30) == 0x30 )
    plasma_reset = false;
  if ( pia1.ora_updated )
    write_lamps(0, pia1.ora);
  else if ( pia1.orb_updated )
    write_lamps(1, pia1.orb);
  if ( pia1.cb2_changed && !has_plasma ) {
    if ( MPU4Alpha == 0 ) {
      if ( display.set_enable(pia1.cb2, pia6.cb2) )
        system->do_display();
    } else {
      if ( display.write_clock(pia1.cb2, pia1.ca2, debugr::cycles) )
        system->do_display();
    }
  }
}
//---------------------------------------------------------------------------

void MPU4::write_pia2(Word addr, Byte value)
{
  pia2.write(addr & 3, value);
  if ( pia2.ca2_changed ) {
    decoder.write_A1(pia2.ca2);
    column_changed();
  }
  if ( pia2.cb2_changed )
    pia2_cb2 = pia2.cb2 != 0;
  if ( pia2.ora_updated && Extender_Type != 3 )
    if ( (MPU4Type == 1 && Char_Type == 1) || LED_Type == 0 || LED_Type == 5 )
      write_strobe(0, pia2.ora);
  if ( pia2.orb_updated && Reel_Type != 0 ) {
    if ( Reel_Type == 5 )
      opto = opto_map7[(pia2.orb >> 4) & 7];
    else
      opto = opto_map[(pia2.orb >> 4) & 7];
    reel.check_opto(opto);
  }
}
//---------------------------------------------------------------------------

void MPU4::write_pia3(Word addr, Byte value)
{
  Byte changed, port;

  pia3.write(addr & 3, value);
  if ( pia3.ora_changed )
    write_aux1();
  if ( pia3.ora_updated )
    switch ( Extender_Type ) {
      case 0:
        if ( LED_Type == 2 ) {
          if ( seg7.write_pwm(pia3.ora & 0x1f, ~pia2.ora, debugr::cycles, decoder.column) )
            system->do_led_display();
        } else if ( LED_Type != 1 && LED_Type != 5 )
          write_strobe(1, pia3.ora);
        break;
      case 1:
        if ( decoder.enabled )
          write_extender1(pia3.ora, decoder.reserved8, false);
        break;
      case 2:
        write_extender2(pia3.ora, decoder.column, decoder.enabled);
        break;
      case 3:
        if ( write_extender3(pia3.ora, decoder.enabled) )
          write_strobe(last_extender >> 7, ~pia2.ora);
        break;
      case 4:
        write_extender3(pia3.ora, decoder.enabled);
        break;
      case 5:
        if ( decoder.enabled )
          write_extender1(pia3.ora, decoder.reserved8, true);
        break;
    }
  if ( pia3.orb_changed )
    write_aux2();
  if ( pia3.orb_updated )
    switch ( LED_Type ) {
      case 1:
        if ( seg7.write_pwm(pia3.orb & 7, ~pia2.ora, debugr::cycles, decoder.column) )
          system->do_led_display();
        break;
      case 4:
        if ( seg7.write_pwm(pia3.orb & 7, pia2.ora, debugr::cycles, decoder.column) )
          system->do_led_display();
        break;
      case 7:					// two latches
        changed = pia3.orb_changed & 0x88;
        port = pia3.orb & 0x88;
        if ( (changed == 0x80 && port == 0x88) || (changed == 0x88 && port == 0) )
          write_strobe(0, ~pia2.ora);
        else if ( (changed == 8 || changed == 0x88) && port == 0x88 )
          write_strobe(1, ~pia2.ora);
        break;
    }
  if ( pia3.ca2_changed ) {			// data pak
    if ( serial.write(pia3.ca2) )
      serial_time = debugr::cycles;
    if ( Program_Type == 2 )
      pia2.set_cb1(pia3.ca2);
  }
  if ( MODType == 0 && Sound_Type != 9 && pia3.cb2_changed && !pia3.cb2 )
    gi.write_data(pia4.ora, pia3.cb2, pia4.cb2, pia4.ca2);
}
//---------------------------------------------------------------------------

void MPU4::write_aux1(void)
{
  if ( Hopper_Type == 2 )
    hopper1.optodrive(pia3.ora & 0x10);
  if ( Reel_Type == 5 )
    write_reels(pia3.ora, 1);
  else if ( Reel_Type == 6 )
    write_reels(pia3.ora, 4);

  if ( Extender_Type == 6 ) {		// sound board with a serial input
    latch.write(~pia3.ora & 2, pia3.ora & 1);
    if ( latch.ready )
      latch.ready = false;
    if ( pia3.ora_changed & pia3.ora & 4 ) {
      phrase = SampleMap[(latch.data >> 5) & 1][latch.data & 0x1f];
      if ( !(latch.data & 0x80) )
        Effects->PlaySample(0, 0, false, 0, 0);
      else if ( !(latch.data & 0x40) )
        Effects->PlaySample(phrase, 0, false, 0, 0);
    }
  } else if ( Sound_Type == 8 && (pia3.ora_changed & pia3.ora & 1) ) {
    if ( !(pia3.ora & 4) )
      serial_shift = (serial_shift >> 1) | ((pia3.ora & 2) << 29);
    else {
      serial_shift >>= 20;
      phrase = SampleMap[(serial_shift & 0x40) >> 6][serial_shift & 0x3f];
      if ( !(serial_shift & 0x100) )
        Effects->PlaySample(0, 0, false, 0, 0);
      else if ( (serial_shift & 0xf00) == 0x100 )
        Effects->PlaySample(phrase, 0, false, 0, 0);
    }
  }
}
//---------------------------------------------------------------------------

void MPU4::write_aux2(void)
{
  lamp.write_lines(~pia3.orb & pia3.Ddb, 0x108, 8);
  system->do_lamp();
  if ( Hopper_Type == 11 )
    write_aux2_serial();
  else if ( Hopper_Type == 4 ) {
    hopper1.motordrive(pia3.orb & 1);
    hopper1.optodrive(pia3.orb & 8);
  }
}
//---------------------------------------------------------------------------

// Board with a serial output and input register for the hopper

void MPU4::write_aux2_serial(void)
{
  if ( pia3.orb_changed & 3 ) {
    if ( pia3.orb & 3 )
      effect_timer = 0;
    else if ( EffectEnabled(HopperSounds, 0x10) )
      effect_timer = 100;
  }
  if ( ~pia3.orb & pia3.orb_changed & 0x40 ) {
    aux2_out = (aux2_out << 1) | ((pia3.orb & 0x10) >> 4);
    aux2_in <<= 1;
  }
  if ( pia3.orb_changed & 0x20 ) {
    if ( !(pia3.orb & 0x40) ) {
      if ( (aux2_out ^ aux2_last) & 0x7f ) {
        DataWindow->AddMessage(0xb0, "Aux2 Serial Out %02x", aux2_out);
        aux2_last = aux2_out;
        lamp.write_lines(aux2_out, 0x118, 8);
        system->do_lamp();
      }
      hopper1.motordrive(( (aux2_out & 0x80) && !(pia3.orb & 1) ) ? 1 : 0);
    } else
      aux2_in = hopper1.optoread(0x80) | (matrix[5] & 4) | ((matrix[5] & 0x10) >> 4)
              | ((matrix[5] & 8) >> 2) | ((matrix[5] & 2) << 2) | ((matrix[5] & 1) << 4);
  }
}
//---------------------------------------------------------------------------

void MPU4::write_pia4(Word addr, Byte value)
{
  pia4.write(addr & 3, value);
  if ( pia4.orb_changed )
    write_reels(pia4.orb, Reel_Type == 5 ? 3 : 0);
  if ( Sound_Type != 9 && (pia4.cb2_changed || pia4.ca2_changed) ) {
    if ( MODType == 0 )
      gi.write_data(pia4.ora, pia3.cb2, pia4.cb2, pia4.ca2);
    else
      gi.write_bus(pia4.ora, 1, pia4.cb2, pia4.ca2);
  }
}
//---------------------------------------------------------------------------

void MPU4::write_pia5(Word addr, Byte value)
{
  pia5.write(addr & 3, value);
  if ( pia5.ca2_changed ) {
    decoder.write_A0(pia5.ca2);
    column_changed();
  }
  if ( pia5.ora_updated && MPU4Type == 1 && LED_Type == 6 )
    write_strobe(1, (pia5.ora >> 4) | (pia5.ora << 4));
  if ( pia5.ora_changed && MPU4Type == 0 )
    write_reels(pia5.ora, Reel_Type == 5 ? 5 : 2);
  if ( pia5.orb_updated && LED_Type == 5 )
    write_strobe(1, pia5.orb & 0x7f);
  if ( (pia5.orb_changed & 0x7f) || pia5.cb2_changed ) {
    meterport = (pia5.orb & 0x7f) | (pia5.cb2 << 7);
    metertimer = 50;
  }
}
//---------------------------------------------------------------------------

void MPU4::write_pia6(Word addr, Byte value)
{
  pia6.write(addr & 3, value);
  if ( pia6.ca2_changed ) {
    decoder.write_A2(pia6.ca2);
    column_changed();
  }
  if ( pia6.orb_changed ) {
    switch ( Hopper_Type ) {
      case 3:
        hopper1.motordrive(pia6.orb & 1);
        hopper1.optodrive(~pia6.orb & 4);
        break;
      case 5:
        hopper1.motordrive(~pia6.orb & 0x10);
        hopper2.motordrive(~pia6.orb & 0x20);
        hopper1.optodrive(~pia6.orb & 4);
        hopper2.optodrive(~pia6.orb & 4);
        break;
      case 7:
      case 12:
        write_prize();
        break;
      case 8:
        hopper1.motordrive(pia6.orb & 4);
        break;
      case 9:
        hopper1.motordrive(pia6.orb & 1);
        hopper2.motordrive(pia6.orb & 2);
        hopper1.optodrive(~pia6.orb & 4);
        hopper2.optodrive(~pia6.orb & 4);
        break;
      case 10:
        hopper1.motordrive(pia6.orb & 1);
        break;
    }
    if ( lamp.write_lines(pia6.orb, 0x100, 8) )
      system->do_lamp();
    if ( triac.write(pia6.orb, true) )
      system->do_triac();
  }
  if ( pia6.cb2_changed ) {
    if ( has_plasma )
      write_plasma();
    else if ( MPU4Alpha == 0 ) {
      if ( display.write_clock(pia6.cb2, pia1.ca2, debugr::cycles) )
        system->do_display();
    } else
      display.set_enable(pia6.cb2, pia1.cb2);
  }
}
//---------------------------------------------------------------------------

// Prize dispenser

void MPU4::write_prize(void)
{
  if ( !(pia6.orb_changed & 0x10) )
    return;
  if ( !(pia6.orb & 0x10) ) {
    if ( EffectEnabled(EffectsEnabled, 4) )
      Effects->StopEffect(0x16);
  } else {
    prize = meterport >> 4;
    DataWindow->AddMessage(0xb0, "Prize %d @ %05x", prize, full_pc());
    prize_timer = 100;
    prize_state = 0;
    if ( EffectEnabled(EffectsEnabled, 4) )
      Effects->StartEffect(0x27, 0x16);
  }
}
//---------------------------------------------------------------------------

// The alpha display signals are a serial line to the plasma display

void MPU4::write_plasma(void)
{
  if ( !pia6.cb2 ) {
    pia1.set_cb2(plasma->transmit_bit(0));
    return;
  }
  switch ( plasma_bits ) {
    case 0:
      plasma_bits++;
      break;
    case 1:						// start bit
      if ( !pia1.ca2 )
        plasma_bits++;
      break;
    case 10:					// stop bit
      plasma_bits = 1;
      plasma->receive(0, plasma_data);
      break;
    default:
      plasma_bits++;
      plasma_data >>= 1;
      if ( pia1.ca2 )
        plasma_data |= 0x80;
      break;
  }
}
//---------------------------------------------------------------------------

void MPU4::write_meterport(void)
{
  Byte changed = meterport ^ old_meterport;
  Byte coils = ((meterport & 0x80) >> 4) + ((meterport & 0x20) >> 3)
             + ((meterport & 8) >> 2) + (meterport & 1);

  switch ( Hopper_Type ) {
    case 1:
    case 2:
      hopper1.motordrive(meterport & 0x10);
      break;
    case 6:
      hopper1.motordrive(meterport & 0x10);
      hopper2.motordrive(meterport & 0x20);
      break;
    case 13:
      hopper1.motordrive(meterport & 0x80);
      break;
  }

  switch ( Reel_Type ) {
    case 0:
      switch ( Hopper_Type ) {
        case 0:
        case 3:
        case 5:
        case 8:
        case 9:
        case 11:
          meter.write(meterport);
          break;
        default:
          if ( LED_Type != 5 )
            meter.write(meterport & 0xf);
          break;
      }
      break;
    case 1:
      if ( reel.write_nibble(coils, 4) )
        system->do_reel();
      break;
    case 2:
      write_reels(meterport, 4);
      break;
    case 3:
      if ( reel.write_nibble(meterport >> 4, 4) )
        system->do_reel();
      if ( changed & 0xf )
        meter.write(meterport & 0xf);
      break;
    case 4:
      if ( reel.write_nibble((meterport >> 2) & 0xf, 4) )
        system->do_reel();
      if ( changed & 3 )
        meter.write(meterport & 3);
      break;
    case 5:
      if ( reel.write_nibble(coils, 0) )
        system->do_reel();
      break;
    case 6:
      if ( changed & 0xf )
        meter.write(meterport & 0xf);
      break;
    case 7:
      if ( reel.write_nibble(meterport, 4) )
        system->do_reel();
      if ( changed & 0xf0 )
        meter.write(meterport & 0xf0);
      break;
  }
  old_meterport = meterport;
}
// 5c66e8
//---------------------------------------------------------------------------

void MPU4::write_extender1(Byte data, Byte, bool)
{
  if ( lamp.strobe8[2].write(data & 7, (data >> 3) ^ 0x1f, debugr::cycles, decoder.enabled) )
    system->do_lamp();
}
// 5c69f0
//---------------------------------------------------------------------------

void MPU4::write_extender2(Byte data, Byte column, bool enabled)
{
  extender_sense = false;
  if ( (data & 0x80) != last_extender ) {
    if ( data & 0x3f )
      extender_sense = true;
    if ( lamp.strobe8[( data & 0x80 ) ? 2 : 3].write(decoder.column, data & 0x3f, debugr::cycles, decoder.enabled) )
      system->do_lamp();
    last_extender = data & 0x80;
  }
}
// 5c6a40
//---------------------------------------------------------------------------

bool MPU4::write_extender3(Byte data, bool enabled)
{
  bool strobed = false;

  extender_sense = false;
  if ( (data & 0x80) != last_extender ) {
    strobed = true;
    if ( data & 0x3f )
      extender_sense = true;
    if ( decoder.enabled )
      if ( lamp.strobe8[( data & 0x80 ) ? 2 : 3].write(decoder.column, data & 0x3f, debugr::cycles, decoder.enabled) )
        system->do_lamp();
    last_extender = data & 0x80;
  }
  return strobed;
}
// 5c6ac8
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 5c6b5c
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5c6b74
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5c6b80
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5c6b8c
//---------------------------------------------------------------------------

bool __fastcall TMPU4::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr / 8 < 3 && (nbr & 7) < 7 ) {
    reel = nbr & 7;
    symbol = (unsigned int)nbr / 8;
    return true;
  }
  return false;
}
// 5c6b98
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 5c6bd4
//---------------------------------------------------------------------------

void __fastcall TMPU4::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5c6be0
//---------------------------------------------------------------------------

int MPU4::getpc(void)
{
  return pc.w.l;
}
// 5c6bec
//---------------------------------------------------------------------------

int MPU4::getpage(void)
{
  return page;
}
// 5c6bf4
//---------------------------------------------------------------------------

Byte __fastcall MPU4::read_bank(int addr, int bank)
{
  unsigned int address = addr;

  if ( address < 0x800 )
    return memory[address];
  if ( MPU4Type == 1 && address >= 0x4000 && address < 0xc000 )
    return video_ram[address - 0x4000];
  if ( address >= 0x1000 )
    return memory[(address + bank * 0x10000) & page_mask];
  return 0;
}
// 5c6bfc
//---------------------------------------------------------------------------

int MPU4::getmemory(unsigned int address, int, int page)
{
  if ( MPU4Type == 1 && address >= 0x4000 && address < 0xc000 )
    return video_ram[address - 0x4000];
  if ( address >= 0x1000 )
    return memory[(address + page * 0x10000) & page_mask];
  if ( address < 0x800 )
    return memory[address];
  return -1;
}
// 5c6c50
//---------------------------------------------------------------------------

int MPU4::getstack(void)
{
  return m09.s.w.l;
}
// 5c6cb4
//---------------------------------------------------------------------------

int MPU4::getstacktop(void)
{
  return 0x2000;
}
// 5c6cbc
//---------------------------------------------------------------------------

int MPU4::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
    case 1:
      return 0x10000;
    case 2:
      return 0x800;
    default:
      return 0;
  }
}
// 5c6cc4
//---------------------------------------------------------------------------

void MPU4::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address >= 0x1000 )
    address += page * 0x10000;
  else if ( address >= 0x800 )
    return;
  memory[address] = value;
}
// 5c6cdc
//---------------------------------------------------------------------------

int MPU4::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, page);
}
// 5c6d0c
//---------------------------------------------------------------------------

void __fastcall TMPU4::samplefinished(int channel)
{
  board.sample.finished(channel);
}
// 5c6d20
//---------------------------------------------------------------------------

void MPU4::ClearRAM(void)
{
  memset(memory, 0, 0x800);
}
// 5c6d2c
//---------------------------------------------------------------------------

void __fastcall TMPU4::ClearRAM(void)
{
  board.ClearRAM();
}
// 5c6d44
//---------------------------------------------------------------------------

void __fastcall TMPU4::SetState(char state)
{
  board.state = state;
}
// 5c6d5c
//---------------------------------------------------------------------------

char __fastcall TMPU4::GetState(void)
{
  return board.state;
}
// 5c6d64
//---------------------------------------------------------------------------

// Move the cursor with the keys, returns false when neither or both are pressed

bool MPU4::trackball_keys(bool less, bool more, int &cursor, int &last, int &direction, int &key)
{
  int sign = more ? 1 : -1;

  if ( less == more ) {
    if ( key ) {
      last = cursor;
      key = 0;
    }
    return false;
  }
  if ( key == -sign ) {
    direction = sign;
    last = cursor;
  } else
    cursor += sign * TrackballStep;
  key = sign;
  return true;
}
//---------------------------------------------------------------------------

// Which way the mouse goes. A movement back starts from where it turned.

void MPU4::trackball_direction(int cursor, int &last, int &direction, const char *text)
{
  int sign;

  if ( cursor - last >= TrackballStep )
    sign = 1;
  else if ( last - cursor >= TrackballStep )
    sign = -1;
  else
    sign = 0;
  if ( sign && direction == -sign ) {
    direction = 0;
    last = cursor;
    if ( MainForm->log_trackball )
      DataWindow->AddMessage(0xb0, text);
  } else
    direction = sign;
}
//---------------------------------------------------------------------------

// The trackball is turned by 45 degrees: both counters change when it is
// moved in one direction and only one when it is moved diagonally.

void MPU4::update_trackball(void)
{
  int step = TrackballStep;
  int stepX = step, stepY = step;
  int speed = 1;
  int moves, moved;
  bool fastX, fastY;
  bool keysX, keysY;
  const char *text;

  moves = system->ReadMouse();
  track_speed = 0;
  if ( track_reset || moves == -1 ) {
    LastX = CursorX;
    LastY = CursorY;
    loggedX = CursorX;
    loggedY = CursorY;
    track_reset = false;
    directionX = 0;
    directionY = 0;
    keyX = 0;
    keyY = 0;
    return;
  }

  keysX = trackball_keys(CursorLeft, CursorRight, CursorX, LastX, directionX, keyX);
  keysY = trackball_keys(CursorUp, CursorDown, CursorY, LastY, directionY, keyY);
  if ( !keysX )
    trackball_direction(CursorX, LastX, directionX, "ResetX");
  if ( !keysY )
    trackball_direction(CursorY, LastY, directionY, "ResetY");

  moved = 0;
  if ( CursorX - LastX >= TrackballStep )
    moved = 2;
  else if ( LastX - CursorX >= TrackballStep )
    moved = 1;
  if ( CursorY - LastY >= TrackballStep )
    moved |= 8;
  else if ( LastY - CursorY >= TrackballStep )
    moved |= 4;

  if ( MainForm->log_trackball && moves > 0 && (loggedX != CursorX || loggedY != CursorY) ) {
    DataWindow->AddMessage(0xb0, "Cursor %d %d Old %d %d Last %d %d Diff %d %d Dir %d",
                           CursorX, CursorY, loggedX, loggedY, LastX, LastY,
                           CursorX - loggedX, CursorY - loggedY, moved);
    loggedX = CursorX;
    loggedY = CursorY;
  }

  // a change of direction is delayed until the next time
  if ( moved != last_direction && last_direction ) {
    moved = 0;
    if ( MainForm->log_trackball )
      DataWindow->AddMessage(0xb0, "deferred");
  }

  fastX = ( (moved & 1) && LastX - CursorX > TrackballFast ) ||
          ( (moved & 2) && CursorX - LastX > TrackballFast );
  fastY = ( (moved & 4) && LastY - CursorY > TrackballFast ) ||
          ( (moved & 8) && CursorY - LastY > TrackballFast );
  if ( fastX )
    stepX = step << 1;
  if ( fastY )
    stepY = step << 1;

  text = NULL;
  switch ( moved ) {
    case 1:
      if ( fastX ) {
        speed = 2;
        track_speed = 0xc;
      }
      trackX -= speed;
      trackY -= speed;
      LastX -= stepX;
      text = "Left speed %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 2:
      if ( fastX ) {
        speed = 2;
        track_speed = 0xc;
      }
      trackX += speed;
      trackY += speed;
      LastX += stepX;
      text = "Right speed %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 4:
      if ( fastY ) {
        speed = 2;
        track_speed = 0xc;
      }
      trackX -= speed;
      trackY += speed;
      LastY -= stepY;
      text = "Up speed %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 5:
      if ( fastX ) {
        speed = 2;
        track_speed = 4;
      }
      if ( fastY )
        track_speed = 8;
      trackX -= speed;
      LastX -= stepX;
      LastY -= stepY;
      text = "Up Left %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 6:
      if ( fastY ) {
        speed = 2;
        track_speed = 8;
      }
      if ( fastX )
        track_speed = 4;
      trackY += speed;
      LastX += stepX;
      LastY -= stepY;
      text = "Up Right %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 8:
      if ( fastY ) {
        speed = 2;
        track_speed = 0xc;
      }
      trackX += speed;
      trackY -= speed;
      LastY += stepY;
      text = "Down speed %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 9:
      if ( fastY ) {
        speed = 2;
        track_speed = 8;
      }
      if ( fastX )
        track_speed = 4;
      trackY -= speed;
      LastX -= stepX;
      LastY += stepY;
      text = "Down Left %d %d %d %d %d TrackX %d TrackY %d";
      break;
    case 10:
      if ( fastX ) {
        speed = 2;
        track_speed = 4;
      }
      if ( fastY )
        track_speed = 8;
      trackX += speed;
      LastX += stepX;
      LastY += stepY;
      text = "Down Right %d %d %d %d %d TrackX %d TrackY %d";
      break;
  }
  if ( text && MainForm->log_trackball )
    DataWindow->AddMessage(0xb0, text, speed, LastX, LastY, CursorX, CursorY, trackX, trackY);
  last_direction = moved;
}
// 5c6d6c
//---------------------------------------------------------------------------

// The program of the "crystal" boards is encrypted. The data lines are swapped
// and inverted depending on address lines 3, 4 and 6.

void TMPU4::decrypt(bool invert)
{
  static const struct {
    Byte key;
    Byte lines[8];			// where each data line goes
  } codes[8] = {
    { 0xaa, { 0x10, 0x20, 0x40, 0x80, 0x04, 0x01, 0x02, 0x08 } },
    { 0xaa, { 0x10, 0x20, 0x40, 0x80, 0x04, 0x01, 0x02, 0x08 } },
    { 0x24, { 0x40, 0x08, 0x01, 0x80, 0x20, 0x04, 0x10, 0x02 } },
    { 0x0d, { 0x04, 0x40, 0x20, 0x01, 0x80, 0x10, 0x02, 0x08 } },
    { 0x28, { 0x02, 0x40, 0x08, 0x10, 0x20, 0x04, 0x80, 0x01 } },
    { 0x01, { 0x40, 0x80, 0x10, 0x20, 0x04, 0x08, 0x01, 0x02 } },
    { 0xbc, { 0x10, 0x20, 0x40, 0x80, 0x01, 0x02, 0x04, 0x08 } },
    { 0x22, { 0x10, 0x04, 0x80, 0x40, 0x01, 0x08, 0x20, 0x02 } }
  };
  int addr, code, line;
  Byte value;

  for ( addr = 0; addr < 0x10000; addr++ ) {
    code = ((addr & 0x18) >> 3) | ((addr & 0x40) >> 4);
    value = codes[code].key ^ ( invert ? 0xff : 0 );
    for ( line = 0; line < 8; line++ )
      if ( board.memory[addr] & (1 << line) )
        value ^= codes[code].lines[line];
    board.memory[addr] = value;
  }
}
// 5c7880
//---------------------------------------------------------------------------

void MPU4::column_changed(void)
{
  Byte column = decoder.column;

  lamp.strobe8[0].select(column, debugr::cycles);
  lamp.strobe8[1].select(column, debugr::cycles);
  lamp.strobe8[3].select(column, debugr::cycles);
  if ( Extender_Type != 1 && Extender_Type != 5 )
    lamp.strobe8[2].select(column, debugr::cycles);
  if ( Extender_Type == 3 ) {
    seg7.strobe[0].select(column, debugr::cycles);
    seg7.strobe[1].select(column, debugr::cycles);
  }
}
// 5c7b80
//---------------------------------------------------------------------------

// The switches of the prize dispenser follow each other after a prize

void MPU4::update_prize(void)
{
  Byte *port;
  Byte mask, mask2;

  if ( Hopper_Type == 7 ) {
    port = &matrix[2];
    mask = 1;
    mask2 = 2;
  } else if ( Hopper_Type == 12 ) {
    port = &matrix[4];
    mask = 0x40;
    mask2 = 0x80;
  } else {
    prize_state++;
    return;
  }
  switch ( prize_state ) {
    case 0:
      *port |= mask;
      prize_timer = 344000;
      break;
    case 1:
      *port &= ~mask;
      prize_timer = 1032000;
      break;
    case 2:
      matrix[1] |= prize;
      prize_timer = 344000;
      if ( EffectEnabled(EffectsEnabled, 4) )
        Effects->StartEffect(0x28, 0x17);
      break;
    case 3:
      matrix[1] &= ~prize;
      prize_timer = 1032000;
      break;
    case 4:
      *port |= mask2;
      prize_timer = 344000;
      break;
    case 5:
      *port &= ~mask2;
      break;
  }
  prize_state++;
}
// 5c7c20
//---------------------------------------------------------------------------

bool __fastcall TMPU4::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 5c7dec
//---------------------------------------------------------------------------
