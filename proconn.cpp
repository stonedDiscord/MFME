//---------------------------------------------------------------------------
//	proconn.cpp
//
//	Project's PC90, PC92 and PC Plus boards
//	Addresses in comments refer to MFME v20.1.
//
//	The low byte of the port selects the chip and is inverted, port bit 9
//	and 8 are its B/A and C/D lines:
//	 80 PIO 1: switches, reels 1 and 2
//	 40 PIO 2: display, reels 3 and 4, hopper 2
//	 20 PIO 3: strobe, optos, coin mechanism
//	 10 PIO 4: triacs, seven segments, hopper 1
//	 08 PIO 5: lamps
//	 00 SIO, 01 CTC, 02-04 AY-3-8910, 05 speech and switches, 06 display
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "proconn.h"
#include "Diag.h"
#include "effects.h"
#include "shared.h"

#define CLOCK           3686400
#define UPDATE_CYCLES   5000
#define HOPPER_CYCLES   3680
#define REEL_CYCLES     1000		// both ports of the reels are written
#define PHRASE_CYCLES   3612
#define RAM_START       0xf000
#define RAM_END         0xf800

#define HOPPER1_ABSENT  0x40		// bits of Hoppers
#define HOPPER2_ABSENT  0x10

#define NOTE_COLUMN     11			// matrix column of the note buttons
#define NOTE_BUTTONS    0x07

enum { PC92, PC90, PC_PLUS };		// ProconnType

static const reel_profile proconn_profile = {				// acbbfc
  { 255000, 255000, 255000 }, 5, 2,
  { { 3, { 0.2f, -0.25f, 0.0f, 0.0f, 0.0f }, { 25, 20, 0, 0, 0 } },
    { 3, { 0.3f, -0.4f, 0.0f, 0.0f, 0.0f }, { 25, 20, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

__fastcall TProconn::TProconn(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = PROJECT_PROCONN;
  has_debugger = PROJECT_PROCONN;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.gi.AY8910_set_clock(board.clock, board.clock / 2);
  board.sio.set_clock(0, board.clock, board.clock / 48);
  board.sio.set_clock(1, board.clock, board.clock / 48);
  SetCoinTimes(6, 100, 5, 0);
  board.pak.set_clock(board.clock);
  board.hopper1.SetTimes(200, 30, 170, 1);
  board.hopper2.SetTimes(200, 30, 170, 1);
}
// 5d894c
//---------------------------------------------------------------------------

void Proconn::hard_reset(Byte)
{
  meter_count1 = 0;
  meter_count2 = 0;
  meter_count3 = 0;
  Z80_Reset();
  gi.AY8910_reset(1);
  ctc.reset();
  pio1.reset();
  pio2.reset();
  pio3.reset();
  pio4.reset();
  pio5.reset();
  sio.reset();
  meter.reset();
  display.reset(0);
  phrase = 0;
  speech_busy = false;
  hopper1.reset();
  hopper2.reset();
  reel_timer = 0;
  speech_delay = 0;
  hopper_timer = 0;
  note_state = 0;
  note_timer = 0;
  note_enable = false;
  note_pressed = false;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
}
// 5d8b98
//---------------------------------------------------------------------------

void __fastcall TProconn::hard_reset(void)
{
  board.hard_reset(1);
}
// 5d8cc4
//---------------------------------------------------------------------------

void __fastcall TProconn::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 5d8cdc
//---------------------------------------------------------------------------

void __fastcall TProconn::InitReels(bool state)
{
  SetReels(&board.reel, 5, 0, 1);
  if ( state )
    do_autolamp();
}
// 5d8d48
//---------------------------------------------------------------------------

int __fastcall TProconn::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, 0x10000, 0, 0);
  return board.rom_size;
}
// 5d8d74
//---------------------------------------------------------------------------

void __fastcall TProconn::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 5d8da0
//---------------------------------------------------------------------------

Proconn::Proconn() : hopper1(0), hopper2(1)
{
  reel.set_profile(&proconn_profile);
}
// 5d8dbc
//---------------------------------------------------------------------------

// Lamps beside the note buttons
void Proconn::show_note(Word lamps, Byte nbr)
{
  if ( lamp.write_lines(lamps, 0x91, nbr) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

// Takes a note in when one of the buttons is pressed. The states drive the
// sensors of the acceptor, the last one waits until the button is released.
void Proconn::update_note(int time)
{
  Byte button = (Byte)(matrix[NOTE_COLUMN] & NOTE_BUTTONS);
  int step;

  if ( button == 0 ) {
    if ( note_pressed ) {
      note_pressed = false;
      if ( note_state == 5 ) {
        matrix[8] |= 1;
        note_state = 0;
        show_note(0, 7);
      }
    }
  }
  else if ( !note_pressed ) {
    note_pressed = true;
    if ( note_state == 0 && note_timer <= 0 && note_enable ) {
      note_timer = 1000;
      if ( button == 1 )
        note_time = 2000000;
      else if ( button <= 3 )
        note_time = 500000;
      else
        note_time = 100000;
    }
  }

  if ( note_timer <= 0 )
    return;
  note_timer -= time;
  if ( note_timer > 0 )
    return;
  switch ( note_state ) {
    case 0 :
      note_state = 1;
      note_timer = note_time;
      matrix[8] &= ~1;
      break;
    case 1 :
      note_state = 2;
      note_timer = note_time;
      matrix[10] |= 0x80;
      break;
    case 2 :
      note_state = 3;
      note_timer = note_time;
      matrix[10] &= ~0x80;
      break;
    case 3 :
      note_state = 4;
      note_timer = note_time;
      matrix[8] |= 1;
      break;
    case 4 :
      if ( matrix[NOTE_COLUMN] & NOTE_BUTTONS ) {
        note_state = 5;
        matrix[8] &= ~1;
      }
      else {
        note_state = 0;
        show_note(0, 7);
      }
      break;
  }
  step = note_state > 4 ? 4 : note_state;
  if ( step )
    show_note((Word)(1 << (step - 1)), 4);
}
//---------------------------------------------------------------------------

// Two lines of each port for one reel
void Proconn::update_reels(void)
{
  unsigned int lines = (pio2.out[0] << 8) | pio1.out[1];
  unsigned int coils;
  bool changed = false;

  for ( int i = 3; i >= 0; i--, lines >>= 2 ) {
    coils = lines & 0x303;
    coils = (coils & 3) | (coils >> 6);
    if ( coils && coils != old_reels[i] ) {
      changed |= reel.write_nibble((Byte)coils, (Byte)i);
      old_reels[i] = (Byte)coils;
    }
  }
  if ( changed )
    system->do_reel();
}
//---------------------------------------------------------------------------

int Proconn::execute(void)
{
  int time, i;
  int *regs;

  if ( ++meter_count1 >= 50 ) {
    meter_count1 = 0;
    if ( ++meter_count2 >= 20 ) {
      meter_count2 = 0;
      if ( ++meter_count3 >= 2 ) {
        meter_count3 = 0;
        if ( meter.update() )
          system->do_meter();
      }
    }
  }
  if ( hopper_timer >= HOPPER_CYCLES ) {
    hopper_timer -= HOPPER_CYCLES;
    hopper1.update();
    hopper2.update();
  }
  if ( reel_timer <= 0 ) {
    reel_timer += UPDATE_CYCLES;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  reel_timer -= time;
  hopper_timer += time;
  if ( time == 0 ) {
    sprintf(buffer, "cycles = 0 @ %04x", R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }

  update_note(time);
  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }
  if ( speech_delay > 0 ) {
    speech_delay -= time;
    if ( speech_delay <= 0 )
      Effects->PlaySample(phrase, 0, false, 0, 0);
  }
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);
  if ( reel_delay > 0 ) {
    reel_delay -= time;
    if ( reel_delay <= 0 ) {
      reel_delay = 0;
      update_reels();
    }
  }

  ctc.tick(time);
  sio.tick(time);
  if ( pak.timer )
    pak.tick(time);
  if ( sio.ch[0].sent ) {
    pak.receive(sio.ch[0].tx_data, debugr::cycles);
    sio.ch[0].sent = false;
  }
  if ( sio.ch[1].sent ) {
    if ( lcd.write(sio.ch[1].tx_data) )
      system->do_matrix();
    sio.ch[1].sent = false;
  }
  if ( pak.ready ) {
    if ( DatapakPort == 1 )
      sio.receive(pak.out_data);
    pak.ready = false;
  }

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.B.h;
    regs[3] = R.AF.B.l;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.IX.W.l;
    regs[8] = R.IY.W.l;
    regs[9] = R.SP.W.l;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 5d8ecc
//---------------------------------------------------------------------------

// Each column of the switches is a bit of all six rows. The program polls
// them all the time, so the speech is checked here as well.
void Proconn::read_switches(void)
{
  int mask = 1 << strobe;
  int value = 0;

  for ( int i = 0; i < 6; i++ ) {
    value <<= 1;
    if ( (i == 5 ? DIP1 : matrix[i]) & mask )
      value |= 1;
  }
  pio1.in[0] = ~value & 0x3f;

  if ( phrase && !Effects->SamplePlaying(0) && speech_delay <= 0 ) {
    if ( speech_port & 0x40 ) {
      speech_busy = false;
      phrase = 0;
    }
    else {
      speech_busy = true;
      Effects->PlaySample(phrase, 0, false, 0, 0);
    }
  }
  if ( ProconnType == PC92 && (strobe & 1) )
    pio1.in[0] |= 0x80;
  pio1.in[1] = matrix[9];
}
//---------------------------------------------------------------------------

byte __fastcall Proconn::Z80_In(word Port)
{
  byte value = 0xff;		// v20.1 returns the last value of a register if nothing answers
  int offset = ((Port & 0x200) >> 9) | ((Port & 0x100) >> 7);
  int nbr;

  Port ^= 0xff;
  switch ( Port & 0xf8 ) {
    case 0x80 :
      read_switches();
      return (byte)pio1.read(offset);
    case 0x40 :
      if ( Hoppers & HOPPER2_ABSENT )
        pio2.in[1] = (reel.not_optos & 0x10) >> 4;
      else
        pio2.in[1] = hopper2.optoread(1, 0);
      pio2.in[1] |= matrix[8];
      return (byte)pio2.read(offset);
    case 0x20 :
      pio3.in[1] = ~(int)matrix[6];
      if ( ProconnType == PC92 )
        pio3.in[0] = (speech_busy ? 0 : 8) | ((reel.not_optos & 0x0f) << 4);
      else
        pio3.in[0] = (reel.not_optos & 0x0f) << 3;
      pio3.in[0] ^= matrix[10];
      return (byte)pio3.read(offset);
    case 0x10 :
      if ( Hoppers & HOPPER1_ABSENT )
        pio4.in[0] = matrix[7];
      else
        pio4.in[0] = hopper1.optoread(2, 0);
      return (byte)pio4.read(offset);
    case 0x08 :
      return (byte)pio5.read(offset);
    case 0x00 :
      switch ( Port & 7 ) {
        case 0 :
          return sio.read(offset);
        case 1 :
          return (byte)ctc.read(offset);
        case 4 :
          return gi.AY8910Read();
        case 5 :
          nbr = Port >> 12;
          value = 0;
          if ( nbr < 8 )
            value = (byte)((Character[nbr >> 1] >> ((nbr & 1) ? 4 : 0)) & 7);
          return (byte)(value ^ 0xff);
        case 6 :
          return 0xfb;
      }
      break;
  }
  sprintf(buffer, "Read from Address %02x Port %04x @ %04x", offset, Port, R.PC.W.l);
  DataWindow->AddMessage(buffer, 0xb0);
  return value;
}
// 5d9478
//---------------------------------------------------------------------------

void Proconn::write_speech(Byte value)
{
  Byte changed = (Byte)(speech_port ^ value);

  speech_time = debugr::cycles;
  if ( changed & value & 0x80 )
    phrase_latch = (Byte)(value & 0x3f);
  if ( (changed & 0x20) && (value & 0x80) && !(value & 0x20) ) {
    speech_delay = 0;
    phrase = 0;
    Effects->PlaySample(0, 0, false, 0, 0);
    speech_busy = false;
  }
  if ( (changed & 0x40) && !(value & 0x40) && (value & 0x20) && !speech_busy ) {
    speech_delay = PHRASE_CYCLES;
    phrase = SampleMap[(value & 3) | ((value & 0x10) >> 2)][phrase_latch];
    if ( phrase )
      speech_busy = true;
  }
  speech_port = value;
}
//---------------------------------------------------------------------------

// The ports of the sound chip drive the meters, the hoppers and reel 5
void Proconn::write_ports(void)
{
  if ( gi.porta_changed )
    meter.write((Word)gi.porta);
  if ( (gi.portb_changed & 4) && !(Hoppers & HOPPER1_ABSENT) ) {
    sprintf(buffer, "Hopper1 %d", (gi.portb & 4) ? 1 : 0);
    DataWindow->AddMessage(buffer, 0xb0);
    hopper1.motordrive((Byte)(gi.portb & 4));
  }
  if ( (gi.portb_changed & 8) && !(Hoppers & HOPPER2_ABSENT) ) {
    sprintf(buffer, "Hopper2 %d", (gi.portb & 8) ? 1 : 0);
    DataWindow->AddMessage(buffer, 0xb0);
    hopper2.motordrive((Byte)(gi.portb & 8));
  }
  if ( gi.portb_changed & 0xf0 )
    if ( reel.write_swapped((Byte)(gi.portb >> 4), 4) )
      system->do_reel();
}
//---------------------------------------------------------------------------

void __fastcall Proconn::Z80_Out(word Port, byte Value)
{
  int offset = ((Port & 0x200) >> 9) | ((Port & 0x100) >> 7);

  Port ^= 0xff;
  switch ( Port & 0xf8 ) {
    case 0x80 :
      pio1.write(offset, Value);
      if ( ProconnType == PC90 ) {
        if ( reel.write((Byte)pio1.out[1]) )
          system->do_reel();
      }
      else if ( pio1.changed[1] )
        reel_delay = REEL_CYCLES;
      if ( pio1.changed[1] & 1 ) {
        note_enable = (pio1.out[1] & 1) != 0;
        if ( lamp.write_lines(note_enable, 0x90, 1) )
          system->do_lamp();
      }
      return;
    case 0x40 :
      pio2.write(offset, Value);
      if ( offset == 1 )
        if ( display.write_all(1, (Byte)(~pio2.out[1] & 8), (Byte)(~pio2.out[1] & 4), debugr::cycles) )
          system->do_display();
      if ( pio2.changed[0] && ProconnType == PC92 )
        reel_delay = REEL_CYCLES;
      return;
    case 0x20 :
      pio3.write(offset, Value);
      if ( pio3.written[0] ) {
        strobe = pio3.out[0] & 7;
        lamp.strobe16[0].stop(strobe, debugr::cycles);
      }
      if ( pio3.changed[1] ) {
        sprintf(buffer, "Inhibits %02x", pio3.out[1]);
        DataWindow->AddMessage(buffer, 0xb0);
        if ( lamp.write_lines((Word)pio3.out[1], 0x88, 8) )
          system->do_lamp();
      }
      return;
    case 0x10 :
      pio4.write(offset, Value);
      if ( pio4.changed[0] & 0x7f ) {
        if ( lamp.write_lines((Word)pio4.out[0], 0x80, 8) )
          system->do_lamp();
        if ( triac.write((Word)(pio4.out[0] & 0x7f), true) )
          system->do_triac();
      }
      if ( pio4.changed[0] & 0x80 ) {
        sprintf(buffer, "write8 %02x to S/Comm @ %04x", pio4.out[0] & 0x80, R.PC.W.l);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      if ( pio4.written[1] )
        if ( seg7.strobe[0].write((Byte)strobe, (Byte)pio4.out[1], debugr::cycles, true) )
          system->do_led_display();
      return;
    case 0x08 :
      pio5.write(offset, Value);
      if ( !(offset & 2) )
        if ( lamp.strobe16[0].write(strobe, (pio5.out[1] << 8) | pio5.out[0], debugr::cycles, -1) )
          system->do_lamp();
      return;
    case 0x00 :
      switch ( Port & 7 ) {
        case 0 :
          sio.set_lines(matrix[12]);
          sio.write(offset, Value);
          return;
        case 1 :
          ctc.write(offset, Value);
          return;
        case 2 :
          gi.AY8910Write(0, Value);
          return;
        case 3 :
          gi.AY8910Write(1, Value);
          write_ports();
          return;
        case 5 :
          write_speech(Value);
          return;
        case 6 :
          if ( ProconnDisplay == 1 ) {
            sprintf(buffer, "Write address %d %02x or %04x to VFD @ %04x", offset, Value, Port, R.PC.W.l);
            DataWindow->AddMessage(buffer, 0xb0);
          }
          else if ( display.set_enable((Byte)((Port & 0x400) >> 10), 0) )
            system->do_display();
          return;
      }
      break;
  }
  sprintf(buffer, "Write %02x to Address %02x Port %04x @ %04x", Value, offset, Port, R.PC.W.l);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 5d989c
//---------------------------------------------------------------------------

byte __fastcall Proconn::Z80_RDMEM(word A)
{
  byte value = 0xff;		// v20.1 returns the last value of a register above the RAM

  if ( A < RAM_START )
    value = memory[A];
  else if ( A < RAM_END )
    value = ram[A - RAM_START];
  else {
    sprintf(buffer, "Read from %04x @ %04x", A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  return value;
}
// 5d9fc0
//---------------------------------------------------------------------------

void __fastcall Proconn::Z80_WRMEM(word A, byte V)
{
  if ( A >= RAM_START && A < RAM_END )
    ram[A - RAM_START] = V;
  if ( write_list.count )
    check_write(A, V, R.PC.W.l);
}
// 5da03c
//---------------------------------------------------------------------------

void __fastcall Proconn::Z80_Reti(void)
{
  ctc.reti();
}
// 5da078
//---------------------------------------------------------------------------

int __fastcall Proconn::Z80_Interrupt(void)
{
  if ( R.IFF1 == 1 && ctc.interrupt_check() )
    return ctc.interrupt(debugr::cycles);
  return Z80_IGNORE_INT;
}
// 5da084
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 5da0b8
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5da0d0
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5da0dc
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
  UpdateLedDisplays(&board.seg7);
}
// 5da0e8
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 5da108
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5da114
//---------------------------------------------------------------------------

void __fastcall TProconn::UpdateMatrix(void)
{
  UpdateMatrixs(0x11, board.lcd.text, sizeof(board.lcd.text));
}
// 5da120
//---------------------------------------------------------------------------

bool __fastcall TProconn::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr >= 9 )
    return false;
  reel = nbr / 3;
  symbol = nbr % 3;
  return true;
}
// 5da130
//---------------------------------------------------------------------------

int __fastcall TProconn::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5da168
//---------------------------------------------------------------------------

// V20TODO start of the layout class of the lamps and buttons
struct layout_button
{
  Byte unk00[0xe8];
  int  button;					// e8	matrix column * 8 + row
};

// The note buttons only work while the acceptor is ready
bool __fastcall TProconn::Geta0(TObject *item, int value)
{
  int button = ((layout_button *)item)->button;

  if ( button < NOTE_COLUMN * 8 || button > NOTE_COLUMN * 8 + 2 )
    return false;
  if ( (Byte)value )
    return board.note_enable && board.note_state == 0;
  return board.note_state == 5 || board.note_state == 0;
}
// 5da178
//---------------------------------------------------------------------------

int Proconn::getpc(void)
{
  return R.PC.W.l;
}
// 5da1cc
//---------------------------------------------------------------------------

int Proconn::memory_size(Byte space)
{
  if ( space < 2 )
    return 0x10000;
  if ( space == 2 )
    return 0x800;
  return 0;
}
// 5da1d4
//---------------------------------------------------------------------------

int Proconn::getmemory(unsigned int address, int, int)
{
  if ( address >= RAM_START && address < RAM_END )
    return ram[address - RAM_START];
  if ( address < 0x10000 )
    return memory[address];
  return -1;
}
// 5da1ec
//---------------------------------------------------------------------------

void Proconn::setmemory(int address, Byte value, int)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_START] = value;
  else if ( (unsigned int)address < 0x10000 )	// not checked in v20.1
    memory[address] = value;
}
// 5da224
//---------------------------------------------------------------------------

int Proconn::disasm(int pc, char *buff, char **labels, int)
{
  if ( (unsigned int)pc >= 0xfffe )
    return 0;
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 5da24c
//---------------------------------------------------------------------------

void Proconn::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 5da278
//---------------------------------------------------------------------------

void __fastcall TProconn::ClearRAM(void)
{
  board.ClearRAM();
}
// 5da290
//---------------------------------------------------------------------------

void Proconn::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[160];

  if ( strlen(text) < 46 )
    strncat(text, "                                             ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
  strcat(text, line);
}
// 5da2a8
//---------------------------------------------------------------------------

void __fastcall TProconn::SetState(char state)
{
  board.state = state;
}
// 5da318
//---------------------------------------------------------------------------

char __fastcall TProconn::GetState(void)
{
  return board.state;
}
// 5da320
//---------------------------------------------------------------------------

proconn_lcd::proconn_lcd()
{
  reset();
}
// 5da518
//---------------------------------------------------------------------------

void proconn_lcd::reset(void)
{
  position = 0;
  command = 0;
  escape = false;
  arguments = 0;
  memset(text, ' ', sizeof(text));
  unk58 = 0;
}
// 5da544
//---------------------------------------------------------------------------

// Returns true if the text has changed
bool proconn_lcd::write(Byte data)
{
  bool changed = false;

  if ( arguments ) {
    arguments--;
    if ( arguments == 0 && command == 'H' ) {
      position = data;
      if ( position >= (int)sizeof(text) )	// v20.1 writes behind the text
        position = sizeof(text) - 1;
    }
    return false;
  }
  if ( escape ) {
    escape = false;
    command = data;
    if ( data == 'H' )
      arguments = 1;
    else if ( data == 'I' )
      reset();
    return false;
  }

  switch ( data ) {
    case 0x08 :
      position--;
      if ( position < 0 )
        position = sizeof(text) - 1;
      break;
    case 0x09 :
      DataWindow->AddMessage("**** Horizontal TAB ****", 0xb0);
      break;
    case 0x0a :
      DataWindow->AddMessage("**** Line Feed ****", 0xb0);
      break;
    case 0x0c :
      position = 0;
      break;
    case 0x0d :
      DataWindow->AddMessage("**** Carriage Return ****", 0xb0);
      break;
    case 0x0e :
      memset(text, ' ', sizeof(text));
      changed = true;
      break;
    case 0x11 :
      DataWindow->AddMessage("**** Increment Write Mode ****", 0xb0);
      break;
    case 0x12 :
      DataWindow->AddMessage("**** Vertical Scroll Mode ****", 0xb0);
      break;
    case 0x15 :
    case 0x16 :
      break;
    case 0x18 :
      DataWindow->AddMessage("**** International ****", 0xb0);
      break;
    case 0x19 :
      DataWindow->AddMessage("**** Katakana ****", 0xb0);
      break;
    case 0x1b :
      escape = true;
      break;
    default :
      changed = text[position] != data;
      text[position++] = data;
      if ( position == sizeof(text) )
        position = 0;
  }
  return changed;
}
// 5da570
//---------------------------------------------------------------------------
