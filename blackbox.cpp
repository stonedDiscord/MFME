//---------------------------------------------------------------------------
//	blackbox.cpp
//
//	Black Box, a 6800 with solenoid or stepper reels
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "blackbox.h"
#include "diag.h"
#include "effects.h"
#include "shared.h"

#define CC_IRQ_MASK		0x10
#define CLOCK			1000000
#define IRQ_TIME		2000
#define NMI_TIME		10000
#define REEL_TIME		6000
#define TONE_LEVEL		0x4000
#define LAMP_TIME		12000		// period of the pulsed lamps
#define EFFECT_TIME		20100
#define RUN_TIME		2000000
#define NBR_REELS_BB	5

enum bb_sound_types { SOUND_NE566, SOUND_NE555, SOUND_NE555_2 };	// BBSoundType

// Half of these are the cycles between two changes of the output
static const int ne555_periods[16] = {					// a4ae58
  0, 400, 430, 460, 490, 520, 550, 650, 770, 890, 1020, 1160, 1300, 2800, 4500, 7000
};

static const int ne566_periods[9] = {					// a4ae98
  5000, 1333, 1136, 791, 666, 500, 357, 270, 67
};
//---------------------------------------------------------------------------

__fastcall TBLACKBOX::TBLACKBOX(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = BLACK_BOX;
  has_debugger = BLACK_BOX;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.acia.OnTransmit = board.transmit;
  SetCoinTimes(0, 100, 5, 0);
}
// 4154ac
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::InitReels(bool)
{
  SetReels(&board.reel, NBR_REELS_BB, 0, 0);
}
// 415674
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.nvram, sizeof(board.nvram), NULL, 0, "ram");
}
// 41568c
//---------------------------------------------------------------------------

int __fastcall TBLACKBOX::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  return board.rom_size;
}
// 4156f8
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::load_ram(void)
{
  LoadRAM("ram", board.nvram, sizeof(board.nvram), NULL, 0, true);
}
// 415724
//---------------------------------------------------------------------------

void BLACKBOX::hard_reset(Byte)
{
  refresh = 0;
  reset();
  pia.reset();
  acia.reset(1);
  meter.reset();
  Effects->TriacEffect(0, triac.value);
  triac.reset();
  tone_level = 0;
  triacs1 = 0;
  triacs2 = 0;
  lamps3 = 0;
  lamps1 = 0;
  lamps2 = 0;
  select = 0;
  memset(digits, 0, sizeof(digits));
  effect_timer = 0;
  effect_triacs = 0;
  triac_lines = 0;
  run_timer = 0;
  seg7.reset(true);
  lamp.reset(true);
  system->do_led_display();
  system->do_lamp();
}
// 415740
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::hard_reset(void)
{
  board.hard_reset(1);
}
// 415818
//---------------------------------------------------------------------------

int BLACKBOX::execute(void)
{
  int time, late, reverse;
  int *regs;

  refresh++;
  if ( (refresh % 1000) == 0 )
    if ( meter.update() )
      system->do_meter();

  trace_ptr->pc = pc.w.l;
  time = step();
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = d.w.l;
    regs[5] = x.w.l;
    regs[6] = s.w.l;
    regs[7] = cc;
  }

  if ( tone_timer > 0 ) {
    tone_timer -= time;
    if ( tone_timer <= 0 ) {
      late = tone_timer;
      tone_level = (short)(tone_level ? 0 : TONE_LEVEL);
      tone_timer += tone_period;
      if ( tone_period == 0 )
        tone_level = 0;
      synth[0].update(sound_cycles + late + time - 1, tone_level);
    }
  }
  if ( lamp.pwm.count )
    if ( lamp.settle(debugr::cycles) )
      system->do_lamp();

  if ( BBReelType == 0 ) {
    motor_timer += time;
    if ( motor_timer > REEL_TIME ) {
      motor_timer -= REEL_TIME;
      if ( triacs2 & (0x10 << BBMotorType) ) {
        reverse = BBRelayType ? lamps3 & 0x80 : 0;
        if ( reel.run(triacs2 & 0x0f, reverse) )
          system->do_reel();
      }
    }
  }

  irq_timer += time;
  nmi_timer += time;
  if ( (select & 0x30) == 0x30 ) {	// the program has to change the inputs
    if ( run_timer > 0 ) {
      run_timer -= time;
      if ( run_timer <= 0 )
        state = 5;
    }
  }
  else
    run_timer = RUN_TIME;
  if ( effect_timer ) {
    effect_timer -= time;
    if ( effect_timer <= 0 ) {
      Effects->TriacEffect((Word)effect_triacs, 0);
      effect_timer = 0;
      effect_triacs = 0;
    }
  }

  if ( nmi_timer > NMI_TIME ) {
    nmi_timer -= NMI_TIME;
    ENTER_INTERRUPT(0xfffc);
  }
  else if ( irq_timer > IRQ_TIME ) {
    irq_timer -= IRQ_TIME;
    if ( !(cc & CC_IRQ_MASK) )
      ENTER_INTERRUPT(0xfff8);
  }
  check_execute(pc.w.l, 0);
  return time;
}
// 415830
//---------------------------------------------------------------------------

void BLACKBOX::trace_text(const trace_t *ptr, char *text)
{
  char line[100];
  const int *regs = (const int *)ptr;
  int length = strlen(text);

  while ( length < 0x2c )
    text[length++] = ' ';
  text[length] = 0;
  sprintf(line, "   %02x %02x %04x %04x %04x %02X", regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]);
  strcat(text, line);
}
// 415aa8
//---------------------------------------------------------------------------

void __fastcall BLACKBOX::transmit(Byte data)
{
  DataWindow->AddMessage(0xb0, "<- ACIA %02x(%c)", data, data);
}
// 415b08
//---------------------------------------------------------------------------

Byte __fastcall BLACKBOX::read(int addr)
{
  Word address = (Word)addr;
  int input = address & 7;
  Byte value = 0;

  switch ( address & 0x7800 ) {
    case 0x0000 :
      if ( address < 0x80 )
        value = memory[address];
      break;
    case 0x0800 :
      value = acia.read(address & 1);
      break;
    case 0x1000 :
      pia.orb_in = (Byte)((pia.ora & 0x40) && BBNVRam ? nvram[nvram_address] : 0x0f);
      value = pia.read(address);
      break;
    case 0x1800 :
      if ( select & 1 )
        value |= (Byte)(matrix[2] >> input << 7);
      if ( select & 2 )
        value |= (Byte)(matrix[4] >> input << 7);
      if ( select & 4 )
        value |= (Byte)(reel.optos >> input << 7);
      if ( select & (8 << BBTestRunType) )
        if ( input < 2 )
          value |= (Byte)(matrix[5] >> input << 7);
      break;
    case 0x2000 :
      value = (Byte)(matrix[0] >> input << 7);
      if ( select & 1 )
        value |= (Byte)(matrix[1] >> input << 7);
      if ( select & 2 )
        value |= (Byte)(matrix[3] >> input << 7);
      break;
    case 0x6000 :
    case 0x6800 :
    case 0x7000 :
    case 0x7800 :
      value = memory[0x8000 | address];
      break;
    default :
      sprintf(buffer, "Read %02x from %04x @ %04x", value, address, pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
  }
  check_read(address, value, pc.w.l);
  return value;
}
// 415b2c
//---------------------------------------------------------------------------

void BLACKBOX::lamp_lines(Word data, int base, Byte nbr)
{
  if ( lamp.write_lines(data, base, nbr) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

void BLACKBOX::digit(int position, int number)
{
  digits[number] = nibble;
  if ( seg7.write_bcd(nibble, (Byte)position, true, false) )
    system->do_led_display();
}
//---------------------------------------------------------------------------

// Changes the addressed output of a latch
bool BLACKBOX::latch(Byte &port)
{
  Byte value = (Byte)((port & ~line_mask) | line_set);

  if ( value == port )
    return false;
  port = value;
  return true;
}
//---------------------------------------------------------------------------

// Latches selected by the address, their input comes from the PIA
void BLACKBOX::write_line(Word address)
{
  Byte value;
  int index;

  switch ( address & 0x780 ) {
    case 0x100 :
      if ( BBReelType )
        if ( reel.step_one(nibble, reel_lines) )
          system->do_reel();
      break;
    case 0x180 :
      if ( BBReelType )
        latch(reel_lines);
      break;
    case 0x200 :
      if ( seg7.write_bcd(nibble, 2, true, false) )
        system->do_led_display();
      lamp_lines(line_data, line + 0x48, 1);
      break;
    case 0x280 :
      lamp_lines(line_data, line + 0x40, 1);
      break;
    case 0x300 :
      lamp_lines(line_data, line + 0x38, 1);
      break;
    case 0x380 :
      value = (Byte)(line << 1 | line_data);
      if ( value != tone ) {
        if ( BBSoundType == SOUND_NE555_2 ) {
          index = ~value & 0x0f;
          if ( index != 0x0f ) {
            // v20.1 reads behind the table for the last six
            tone_period = index < 9 ? ne566_periods[index] >> 1 : 0;
            sprintf(buffer, "Sound %02x %02x", value, (index + 1) & 0x0f);
            DataWindow->AddMessage(buffer, 0xb0);
            if ( tone_timer <= 0 )
              tone_timer = tone_period;
          }
          else
            tone_period = 0;
        }
        tone = value;
      }
      lamp_lines(line_data, line + 0x30, 1);
      break;
    case 0x400 :
      if ( lamp.write_pwm((Word)(line + 0x28), line_data, debugr::cycles, LAMP_TIME) )
        system->do_lamp();
      break;
    case 0x480 :
      digit(3, 3);
      if ( lamp.write_pwm((Word)(line + 0x20), line_data, debugr::cycles, LAMP_TIME) )
        system->do_lamp();
      break;
    case 0x500 :
      digit(4, 4);
      if ( BBSoundType == SOUND_NE566 )
        tone_period = nibble < 8 ? 0 : ne566_periods[nibble - 8] >> 1;
      else if ( BBSoundType == SOUND_NE555 )
        tone_period = ne555_periods[nibble] >> 1;
      if ( tone_timer <= 0 )
        tone_timer = tone_period;
      break;
    case 0x580 :
      digit(1, 1);
      break;
    case 0x600 :
      digit(0, 0);
      break;
    default :
      sprintf(buffer, "Write to %04x @ %04x", address, pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
  }
}
//---------------------------------------------------------------------------

void BLACKBOX::write_pia(Word address, Byte value)
{
  pia.write(address, value);
  if ( pia.ca2_changed || pia.cb2_changed ) {
    sprintf(buffer, "pia1 ca2 %d cb2 %d @ %04x", pia.ca2, pia.cb2, pc.w.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( pia.orb_changed & 0xf0 ) {
    line = (Byte)(pia.orb >> 5);
    nibble = (Byte)(pia.orb >> 4);
    line_mask = (Byte)(1 << line);
    line_data = (Byte)(nibble & 1);
    line_set = (Byte)(line_data ? line_mask : 0);
  }
  if ( pia.ora_changed & pia.ora & 0x40 )
    nvram_address = (Byte)(pia.ora & 0x3f);
  if ( (pia.ora_changed & 0x80) && (pia.ora & 0xc0) == 0x40 && BBNVRam )
    nvram[nvram_address] = (Byte)(pia.orb & 0x0f);
}
//---------------------------------------------------------------------------

void BLACKBOX::write_triacs1(void)
{
  Byte old = triacs1;
  int i;

  if ( !latch(triacs1) )
    return;
  triac_lines = (Word)((triac_lines & 0xff00) | triacs1);
  triac.write(triac_lines, false);
  for ( i = 0; i < 8; i++ )
    if ( (triacs1 ^ old) & (1 << i) ) {
      sprintf(buffer, triacs1 & (1 << i) ? "Triac1 %d Lamp %d On" : "Triac1 %d Lamp %d Off", i + 1, i + 0x10);
      DataWindow->AddMessage(buffer, 0xb0);
    }
  Effects->TriacEffect(triac.on, triac.off);
  lamp_lines(triacs1, 0x10, 8);
}
//---------------------------------------------------------------------------

void BLACKBOX::write_triacs2(void)
{
  Byte old = triacs2;
  int i;

  if ( !latch(triacs2) )
    return;
  triac_lines = (Word)(triacs2 << 8 | (triac_lines & 0xff));
  triac.write(triac_lines, false);
  for ( i = 0; i < 7; i++ )
    if ( (triacs2 ^ old) & (1 << i) ) {
      sprintf(buffer, triacs2 & (1 << i) ? "Triac2 %d Lamp %d On @ %04x" : "Triac2 %d Lamp %d Off @ %04x",
              i + 9, i + 0x18, pc.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
      // these sounds only start when the triac stays on
      if ( TriacEffects[i + 8][0] == 0x14 || TriacEffects[i + 8][0] == 2 )
        if ( triacs2 & (1 << i) ) {
          effect_timer = EFFECT_TIME;
          effect_triacs |= 0x100 << i;
        }
        else
          effect_triacs &= ~(0x100 << i);
    }
  Effects->TriacEffect((Word)(~effect_triacs & triac.on), triac.off);
  lamp_lines(triacs2, 0x18, 8);
}
//---------------------------------------------------------------------------

void __fastcall BLACKBOX::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address < 0x80 )
    memory[address] = value;
  else
    switch ( address & 0x7800 ) {
      case 0x0000 :
        write_line(address);
        break;
      case 0x0800 :
        acia.write(address & 1, value);
        break;
      case 0x1000 :
        write_pia(address, value);
        break;
      case 0x1800 :
      case 0x2000 :
        break;
      case 0x2800 :
        write_triacs1();
        break;
      case 0x3000 :
        write_triacs2();
        break;
      case 0x3800 :
        if ( latch(lamps3) ) {
          lamp_lines(lamps3, 0x50, 8);
          meter.write(lamps3);
        }
        break;
      case 0x4000 :
        if ( latch(lamps1) )
          lamp_lines(lamps1, 0, 8);
        break;
      case 0x4800 :
        if ( latch(lamps2) )
          lamp_lines(lamps2, 8, 8);
        break;
      case 0x5000 :
        if ( latch(select) ) {
          lamp_lines((Word)((select & 0x80) != 0), 0x58, 1);
          lamp_lines((Word)((select & 0x40) != 0), 0x59, 1);
        }
        break;
      default :
        sprintf(buffer, "Write %02x to %04x @ %04x", value, address, pc.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
    }
  check_write(address, value, 0);
}
// 415d44
//---------------------------------------------------------------------------

int __fastcall TBLACKBOX::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 416870
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 416880
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 41688c
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 416898
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 4168a4
//---------------------------------------------------------------------------

int BLACKBOX::getpc(void)
{
  return pc.w.l;
}
// 4168b0
//---------------------------------------------------------------------------

int BLACKBOX::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x40;
    case 3 :
      return 0x7d;
  }
  return 0;
}
// 4168b8
//---------------------------------------------------------------------------

int BLACKBOX::getmemory(unsigned int address, int space, int)
{
  Byte value = 0xff;

  switch ( (Byte)space ) {
    case 0 :
    case 1 :
      value = memory[address < 0x6000 ? address : 0x8000 | (address & 0x7fff)];
      break;
    case 2 :
      if ( address < sizeof(nvram) )
        value = nvram[address];
      break;
    case 3 :
      if ( address < 0x7e )
        value = memory[address];
      break;
  }
  return value;
}
// 4168dc
//---------------------------------------------------------------------------

void BLACKBOX::setmemory(int address, Byte value, int)
{
  memory[address] = value;
}
// 41693c
//---------------------------------------------------------------------------

int BLACKBOX::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 0);
}
// 41694c
//---------------------------------------------------------------------------

void BLACKBOX::ClearRAM(void)
{
  memset(memory, 0, 0x7d);
  memset(nvram, 0, sizeof(nvram));
}
// 41695c
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::ClearRAM(void)
{
  board.ClearRAM();
}
// 416988
//---------------------------------------------------------------------------

void __fastcall TBLACKBOX::SetState(char state)
{
  board.state = state;
}
// 4169a0
//---------------------------------------------------------------------------

char __fastcall TBLACKBOX::GetState(void)
{
  return board.state;
}
// 4169a8
//---------------------------------------------------------------------------
