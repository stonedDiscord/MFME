//
//
//	hopper.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include "typedefs.h"
#include "hopper.h"
#include "sample.h"
#include "shared.h"

// Effects
#define COIN_EFFECT 0x15        // + 0x0d for the second hopper
#define MOTOR_EFFECT 0x16       // + 0x0d for the second hopper
#define HOPPER_EFFECT 0x10      // type in EffectMask
#define MOTOR_SLOT 0x28         // + hopper number

//---------------------------------------------------------------------------

hopper::hopper(int Aid)
{
  id = Aid;
  start_delay = 120;
  coin_on_period = 20;
  coin_off_period = 120;
  opto_delay = 5;
  unk04 = 350;
  unk08 = 1000;
  reset();
}
// 4d54e0
//---------------------------------------------------------------------------

void hopper::SetTimes(int Astart_delay, int Acoin_on_period, int Acoin_off_period, int Aopto_delay)
{
  start_delay = Astart_delay;
  coin_on_period = Acoin_on_period;
  coin_off_period = Acoin_off_period;
  opto_delay = Aopto_delay;
}
// 4d553c
//---------------------------------------------------------------------------

void hopper::reset(void)
{
  opto = 0;
  timer = 0;
  motor = false;
  on_time = coin_on_period;
  off_time = coin_off_period;
  start_time = start_delay;
  edge_time = opto_delay;
  inverted = false;
  state = 0;
  sound_timer = 0;
  if ( sounding && EffectEnabled(HopperSounds, HOPPER_EFFECT) )
    Effects->StopEffect(MOTOR_SLOT + id);
  sounding = false;
}
// 4d5558
//---------------------------------------------------------------------------

void hopper::set_unk04(int value)
{
  unk08 = value;
  unk04 = value;
}
// 4d55bc
//---------------------------------------------------------------------------

// Called every millisecond of machine time
void hopper::update(void)
{
  if ( !timer )
    return;
  timer--;
  if ( sound_timer && --sound_timer == 0 && EffectEnabled(HopperSounds, HOPPER_EFFECT) ) {
    sounding = true;
    Effects->StartEffect(id ? MOTOR_EFFECT + 0x0d : MOTOR_EFFECT, MOTOR_SLOT + id);
  }
  if ( timer )
    return;
  switch ( state ) {
    case 0:
      if ( motor ) {
        if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
          Effects->PlayEffect(id ? COIN_EFFECT + 0x0d : COIN_EFFECT);
        HopperCoin(id, true);
        opto = 0xff;
        timer = edge_time;
        state = 1;
      }
      break;
    case 1:
      opto2 = 0xff;
      timer = on_time;
      state = 2;
      break;
    case 2:
      HopperCoin(id, false);
      opto = 0;
      timer = edge_time;
      state = 3;
      break;
    case 3:
      opto2 = 0;
      if ( motor )
        timer = RandomDelay(off_time);
      state = 0;
      break;
  }
}
// 4d55c4
//---------------------------------------------------------------------------

void hopper::motordrive(Byte x)
{
  if ( x ) {
    if ( !motor ) {
      timer = RandomDelay(start_time);
      motor = true;
      state = 0;
      sound_timer = 5;
    }
  } else if ( motor ) {
    motor = false;
    sound_timer = 0;
    if ( sounding ) {
      if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
        Effects->StopEffect(MOTOR_SLOT + id);
      sounding = false;
    }
  }
}
// 4d56e8
//---------------------------------------------------------------------------

void hopper::optodrive(Byte x)
{
  inverted = x != 0;
}
// 4d5754
//---------------------------------------------------------------------------

Byte hopper::optoread(Byte x)
{
  Byte ret = opto & x;

  if ( inverted )
    ret ^= x;
  return ret;
}
// 4d5760
//---------------------------------------------------------------------------

Byte hopper::optoread(Byte x, Byte invert)
{
  Byte ret = opto & x;

  if ( invert )
    ret ^= x;
  return ret;
}
// 4d5770
//---------------------------------------------------------------------------
Byte hopper::optoread2(Byte x, Byte invert)
{
  Byte ret = opto2 & x;

  if ( invert )
    ret ^= x;
  return ret;
}
// 4d577c
//---------------------------------------------------------------------------
