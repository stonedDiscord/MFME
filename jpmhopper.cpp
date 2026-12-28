//
//
//	jpmhopper.cpp
//
//	(C) C.J.Wren 2002
//
//	Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include "jpmhopper.h"
#include "effects.h"
#include "shared.h"

#define HOPPER_EFFECT	0x10		// bit of EffectMask
#define MOTOR_SLOT		0x28		// + number
#define COIN_EFFECT		(number ? 0x22 : 0x15)
#define MOTOR_EFFECT	(number ? 0x23 : 0x16)
//---------------------------------------------------------------------------

jpmhopper::jpmhopper(int Anumber, int on, int off)
{
  number = Anumber;
  coin_on = on;
  coin_off = off;
  motor = 0;				// v20.1 relied on cleared memory for these two
  last = 0;
  reset();
}
// 51e6f0
//---------------------------------------------------------------------------

void jpmhopper::reset(void)
{
  coin = 0;
  timer = 0;
  if ( motor && EffectEnabled(HopperSounds, HOPPER_EFFECT) )
    Effects->StopEffect(MOTOR_SLOT + number);
  motor = 0;
  opto_test = false;
}
// 51e730
//---------------------------------------------------------------------------

void jpmhopper::update(void)
{
  if ( !timer )
    return;
  timer--;
  if ( timer )
    return;
  if ( !coin ) {
    if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->PlayEffect(COIN_EFFECT);
    HopperCoin(number - 1, true);
    coin = 1;
    timer = coin_on;
  } else {
    HopperCoin(number - 1, false);
    coin = 0;
    if ( motor )
      timer = RandomDelay(coin_off);
  }
}
// 51e76c
//---------------------------------------------------------------------------

void jpmhopper::enable(Byte enable, Byte test)
{
  opto_test = test != 0;
  if ( enable ) {
    if ( !motor ) {
      timer = RandomDelay(coin_off);
      if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
        Effects->StartEffect(MOTOR_EFFECT, MOTOR_SLOT + number);
      motor = 1;
    }
  } else {
    HopperCoin(number - 1, false);
    if ( motor && EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->StopEffect(MOTOR_SLOT + number);
    if ( !coin )				// a coin that has started still drops
      timer = 0;
    motor = 0;
  }
}
// 51e7fc
//---------------------------------------------------------------------------

Byte jpmhopper::opto(Byte shift, bool inverted)
{
  if ( !opto_test && !motor )
    last = 1 << shift;
  else if ( inverted )
    last = (1 - coin) << shift;
  else
    last = coin << shift;
  return last;
}
// 51e8ac
//---------------------------------------------------------------------------

bool jpmhopper::clear(void)
{
  return coin ^ 1;
}
// 51e8e4
//---------------------------------------------------------------------------

void jpmhopper::drive(Byte on, Byte test)
{
  if ( test ) {
    if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->StopEffect(MOTOR_SLOT + number);
    motor = 0;
    timer = 0;
    coin = 0;
    opto_test = on != 0;
  } else if ( on ) {
    if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->StartEffect(MOTOR_EFFECT, MOTOR_SLOT + number);
    motor = 1;
    timer = 80;
    opto_test = false;
  }
}
// 51e8f0
//---------------------------------------------------------------------------

Byte jpmhopper::sense(void)
{
  if ( opto_test || !motor )
    return 0;
  return coin;
}
// 51e978
//---------------------------------------------------------------------------
