//---------------------------------------------------------------------------
//	mpu2.cpp
//
//	Barcrest MPU 2
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mpu2.h"
#include "diag.h"
#include "shared.h"

#define CC_IRQ_MASK		0x10
#define CLOCK			1000000
#define NMI_TIME		10000
#define HALF_TIME		9000
#define TRIAC_TIME		10000
#define REEL_TIME		5000
#define SOLENOID_TIME	6000
#define COIL_TIME		30			// the four coils are not written at once
#define COIN_LEVEL		15000
#define SPEAKER_LEVEL	0x4000
#define RAM_SIZE		0x80
#define NBR_REELS_MPU2	3

enum mpu2_reels { REELS_SOLENOID, REELS_STEPPER };		// BBReelType

static const reel_profile mpu2_profile = {				// ac60a4
  { 70000, 70000, 70000 }, 3, 1,
  { { 3, { 0.1f, -0.15f, 0.0f, 0.0f, 0.0f }, { 8, 6, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

__fastcall TMPU2::TMPU2(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = BARCREST_MPU2;
  has_debugger = BARCREST_MPU2;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&mpu2_profile);
  SetCoinTimes(2, 100, 50, 0);
}
// 5c0c90
//---------------------------------------------------------------------------

void __fastcall TMPU2::InitReels(bool)
{
  SetReels(&board.reel, NBR_REELS_MPU2, 7, 0);
}
// 5c0e58
//---------------------------------------------------------------------------

int __fastcall TMPU2::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5c0e70
//---------------------------------------------------------------------------

void __fastcall TMPU2::saveram(int)
{
}
// 5c0e80
//---------------------------------------------------------------------------

int __fastcall TMPU2::load_roms(void)
{
  if ( ROMList->Count == 3 )
    board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  else if ( ROMList->Count == 2 ) {
    board.rom_size += LoadBytes(ROMList->Strings[0], &board.memory[0xe800]);
    board.rom_size += LoadBytes(ROMList->Strings[1], &board.memory[0xf000]);
    board.rom_size += LoadBytes(ROMList->Strings[1], &board.memory[0xf800]);
  }
  return board.rom_size;			// v20.1 returns no value
}
// 5c0e84
//---------------------------------------------------------------------------

void __fastcall TMPU2::load_ram(void)
{
}
// 5c0fd8
//---------------------------------------------------------------------------

void MPU2::hard_reset(Byte)
{
  triac_timer = 0;
  reset();
  pia1.reset();
  pia2.reset();
  pia3.reset();
  pia3.set_ca1(1);
  pia3.set_cb1(0);
  pia4.reset();
  pia4.set_ca1(0);
  pia4.set_cb1(0);
  triac.reset();
  relay = 0;
  unk7c0174 = 0;
  old_triacs = 0;
  second_half = 0;
  half_timer = 0;
  coin_level = 0;
  coin_sensed = 0;
  opto_reel = 0;
  reel_timer = 0;
  coil_timer = 0;
  write_lamps1();
  write_lamps2();
  write_lamps3();
  lamp_lines(0, 0x48, 16);
}
// 5c0fdc
//---------------------------------------------------------------------------

void __fastcall TMPU2::hard_reset(void)
{
  board.hard_reset(1);
}
// 5c10d8
//---------------------------------------------------------------------------

void MPU2::set_coin_inputs(Byte lines, Byte value)
{
  if ( lines & 1 )
    pia1.set_ca1(value);
  if ( lines & 2 )
    pia1.set_cb1(value);
  if ( lines & 4 )
    pia2.set_ca1(value);
  if ( lines & 8 )
    pia2.set_cb1(value);
}
//---------------------------------------------------------------------------

void MPU2::check_coin(int time)
{
  if ( matrix[2] & 0x0f ) {
    if ( second_half )
      coin_level += time;
    else {
      coin_level -= time * 3;
      if ( coin_level <= 0 ) {
        coin_level = 0;
        if ( !coin_sensed ) {
          coin_sensed = 1;
          set_coin_inputs(matrix[2], 1);
        }
      }
    }
  }
  else if ( coin_level < COIN_LEVEL ) {
    coin_level += time;
    if ( coin_level >= COIN_LEVEL ) {
      coin_level = COIN_LEVEL;
      coin_sensed = 0;
      set_coin_inputs(0x0f, 0);
    }
  }
}
//---------------------------------------------------------------------------

int MPU2::execute(void)
{
  int time;

  trace_ptr->pc = pc.w.l;
  time = step();
  reel_timer -= time;

  triac_timer += time;
  if ( triac_timer >= TRIAC_TIME ) {
    triac_timer -= TRIAC_TIME;
    if ( triac.update(true) ) {
      lamp_lines(triac.value, 0x48, 16);
      system->do_triac();
    }
  }
  check_coin(time);

  if ( coil_timer ) {
    coil_timer = (Byte)(coil_timer - time);
    if ( coil_timer == 0 ) {		// as in v20.1, it may have to wrap around first
      if ( BBReelType == REELS_STEPPER ) {
        if ( reel.write_reversed(coils, 0) )
          system->do_reel();
      }
      else
        lamp_lines(coils, 0x68, 4);
    }
  }
  if ( BBReelType == REELS_SOLENOID ) {
    solenoid_timer += time;
    if ( solenoid_timer > SOLENOID_TIME ) {
      solenoid_timer -= SOLENOID_TIME;
      if ( reel.run_mask(triac_lines, direction) )
        system->do_reel();
    }
  }
  if ( half_timer > 0 ) {
    half_timer -= time;
    if ( half_timer <= 0 ) {
      second_half = 1;
      half_timer = 0;
    }
  }
  if ( reel_timer <= 0 ) {
    reel_timer += REEL_TIME;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  nmi_timer -= time;
  if ( nmi_timer <= 0 ) {
    ENTER_INTERRUPT(0xfffc);
    nmi_timer += NMI_TIME;
    second_half = 0;
    half_timer = HALF_TIME;
  }
  if ( !(cc & CC_IRQ_MASK) )
    if ( pia1.irqa || pia1.irqb || pia2.irqa || pia2.irqb )
      ENTER_INTERRUPT(0xfff8);
  check_execute(pc.w.l, 0);
  return time;
}
// 5c10f0
//---------------------------------------------------------------------------

Byte __fastcall MPU2::read(int addr)
{
  Word address = (Word)addr;
  Byte value = 0;
  reel_t *ptr;

  switch ( address & 0x7800 ) {
    case 0x0000 :
      value = memory[address];
      break;
    case 0x0800 :
    case 0x2800 :
    case 0x4800 :
      value = memory[0xe800 + (address & 0x7ff)];
      break;
    case 0x1000 :
    case 0x3000 :
    case 0x7000 :
      value = memory[0xf000 + (address & 0x7ff)];
      break;
    case 0x1800 :
    case 0x3800 :
    case 0x7800 :
      value = memory[0xf800 + (address & 0x7ff)];
      break;
    case 0x2000 :
      if ( !(address & 4) ) {
        pia1.ora_in = matrix[1];
        value = pia1.read(address);
      }
      else {
        if ( BBReelType == REELS_SOLENOID && !(address & 3) )
          if ( opto_reel ) {		// the program reads the number of the symbol
            ptr = &reel.reel[opto_reel - 1];
            reel.optos = (ptr->steps - ptr->pos) % ptr->steps / (ptr->steps / ptr->stops) + 1;
          }
          else
            reel.optos = 0;
        pia2.ora_in = (Byte)((reel.optos & 0x1f) | (coin_sensed ? 0 : 0x80));
        value = pia2.read(address);
      }
      break;
    case 0x4000 :
      if ( !(address & 8) ) {
        pia3.ora_in = (Byte)(matrix[3] << 6);
        value = pia3.read(address);
      }
      else {
        pia4.ora_in = matrix[0];
        value = pia4.read(address);
      }
      break;
  }
  check_read(address, value, pc.w.l);
  return value;
}
// 5c1428
//---------------------------------------------------------------------------

void MPU2::write_triacs(void)
{
  Word changed;
  Word mask;

  if ( pia1.orb_changed & 0x80 )
    DataWindow->AddMessage(0xb0, "Triac Select %s", pia1.orb & 0x80 ? "On" : "Off");
  if ( pia1.orb & 0x80 )
    triac_lines = (Word)((pia1.orb & 0x7f) << 7);
  else
    triac_lines = (Word)(pia1.orb & 0x7f);
  changed = (Word)(triac_lines ^ old_triacs);
  if ( changed ) {
    if ( triac_lines & changed & 1 )
      direction = -1;
    else if ( triac_lines & changed & 0x20 )
      direction = 1;
    triac.write(triac_lines, false);
    if ( MPU2Triac ) {
      mask = (Word)(1 << (MPU2Triac - 1));
      if ( changed & mask ) {
        relay = (Byte)(triac_lines & mask ? 1 : 0);
        DataWindow->AddMessage(0xb0, "Relay %s", relay ? "On" : "Off");
        write_lamps1();
        write_lamps2();
        write_lamps3();
      }
    }
  }
  old_triacs = triac_lines;
}
//---------------------------------------------------------------------------

void MPU2::coils_changed(void)
{
  coils = (Byte)(pia3.ca2 + pia3.cb2 * 2 + pia4.ca2 * 4 + pia4.cb2 * 8);
  coil_timer = COIL_TIME;
}
//---------------------------------------------------------------------------

void __fastcall MPU2::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address < RAM_SIZE )
    memory[address] = value;
  else if ( (address & 0xe000) == 0x2000 ) {
    if ( !(address & 4) ) {
      pia1.write(address, value);
      if ( pia1.orb_changed )
        write_triacs();
      if ( pia1.ca2_changed )
        synth[0].update(sound_cycles, pia1.ca2 ? SPEAKER_LEVEL : 0);
      if ( pia1.ca2_changed || pia1.cb2_changed )
        write_lamps2();
    }
    else {
      pia2.write(address, value);
      if ( pia2.ora_changed & 0x60 )
        opto_reel = (Byte)((pia2.ora & 0x60) >> 5);
      if ( pia2.orb_changed )
        write_lamps1();
      if ( pia2.ca2_changed || pia2.cb2_changed )
        write_lamps2();
    }
  }
  else if ( (address & 0xe000) == 0x4000 ) {
    if ( !(address & 8) ) {
      pia3.write(address, value);
      if ( pia3.ora_changed )
        lamp_lines(pia3.ora, 0x58, 8);
      if ( pia3.orb_changed )
        write_lamps3();
      if ( pia3.ca2_changed || pia3.cb2_changed )
        coils_changed();
    }
    else {
      pia4.write(address, value);
      if ( pia4.orb_changed )
        if ( BBReelType == REELS_STEPPER ) {
          if ( reel.write_reversed2(pia4.orb, 1) )
            system->do_reel();
        }
        else
          lamp_lines(pia4.orb, 0x60, 8);
      if ( pia4.ca2_changed || pia4.cb2_changed )
        coils_changed();
    }
  }
  check_write(address, value, pc.w.l);
}
// 5c162c
//---------------------------------------------------------------------------

void MPU2::lamp_lines(Word data, int base, Byte nbr)
{
  if ( lamp.write_lines(data, base, nbr) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

// Shows the lamps, and once more in the bank that the relay selects
void MPU2::relay_lamps(Byte data, int base, int bank1, int bank2, Byte nbr)
{
  bool changed;

  changed = lamp.write_lines(data, base, nbr);
  changed |= lamp.write_lines((Word)(relay ? 0 : data), bank1, nbr);
  changed |= lamp.write_lines((Word)(relay ? data : 0), bank2, nbr);
  if ( changed )
    system->do_lamp();
}
//---------------------------------------------------------------------------

void MPU2::write_lamps1(void)
{
  relay_lamps(pia2.orb, 0, 0x18, 0x30, 8);
}
// 5c1a24
//---------------------------------------------------------------------------

void MPU2::write_lamps2(void)
{
  relay_lamps((Byte)(pia1.cb2 * 2 | pia1.ca2 | pia2.ca2 << 2 | pia2.cb2 << 3), 8, 0x20, 0x38, 4);
}
// 5c1ab8
//---------------------------------------------------------------------------

void MPU2::write_lamps3(void)
{
  relay_lamps(pia3.orb, 0x10, 0x28, 0x40, 8);
}
// 5c1b6c
//---------------------------------------------------------------------------

void __fastcall TMPU2::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5c1c04
//---------------------------------------------------------------------------

void __fastcall TMPU2::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5c1c10
//---------------------------------------------------------------------------

void __fastcall TMPU2::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5c1c1c
//---------------------------------------------------------------------------

void __fastcall TMPU2::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5c1c28
//---------------------------------------------------------------------------

int MPU2::getpc(void)
{
  return pc.w.l;
}
// 5c1c34
//---------------------------------------------------------------------------

int MPU2::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return RAM_SIZE;
  }
  return 0;
}
// 5c1c3c
//---------------------------------------------------------------------------

int MPU2::getmemory(unsigned int address, int space, int)
{
  switch ( address & 0x7800 ) {
    case 0x0000 :
      if ( (Byte)space == 0 )
        return memory[address];
      return memory[0xe800 + (address & 0x7ff)];
    case 0x0800 :
    case 0x2800 :
    case 0x4800 :
      return memory[0xe800 + (address & 0x7ff)];
    case 0x1000 :
    case 0x3000 :
    case 0x7000 :
      return memory[0xf000 + (address & 0x7ff)];
    case 0x1800 :
    case 0x3800 :
    case 0x7800 :
      return memory[0xf800 + (address & 0x7ff)];
  }
  return 0;
}
// 5c1c54
//---------------------------------------------------------------------------

void MPU2::setmemory(int address, Byte value, int)
{
  write(address, value);
}
// 5c1d0c
//---------------------------------------------------------------------------

int MPU2::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 0);
}
// 5c1d1c
//---------------------------------------------------------------------------

void MPU2::ClearRAM(void)
{
  memset(memory, 0, RAM_SIZE);
}
// 5c1d2c
//---------------------------------------------------------------------------

void __fastcall TMPU2::ClearRAM(void)
{
  board.ClearRAM();
}
// 5c1d44
//---------------------------------------------------------------------------

void __fastcall TMPU2::SetState(char state)
{
  board.state = state;
}
// 5c1d5c
//---------------------------------------------------------------------------

char __fastcall TMPU2::GetState(void)
{
  return board.state;
}
// 5c1d64
//---------------------------------------------------------------------------
