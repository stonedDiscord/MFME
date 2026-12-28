//
//
//	bfmhopper.cpp
//
//	(C) C.J.Wren 2003
//
//	Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include "bfmhopper.h"
#include "effects.h"
#include "shared.h"

#define HOPPER_EFFECT	0x10		// bit of EffectMask
#define MOTOR_SLOT		0x14		// and 15 for the second hopper
//---------------------------------------------------------------------------

bfmhopper::bfmhopper(void)
{
  start_delay = 30;
  coin_on_period = 20;
  coin_off_period = 150;
  motor1 = 0;
  motor2 = 0;
  p03 = 0;
  reset();
}
// 413a04
//---------------------------------------------------------------------------

void bfmhopper::reset(void)
{
  coin1 = 0;
  timer1 = 0;
  if ( motor1 && EffectEnabled(HopperSounds, HOPPER_EFFECT) )
    Effects->StopEffect(MOTOR_SLOT);
  motor1 = 0;
  state1 = 0;
  coin2 = 0;
  timer2 = 0;
  if ( motor2 && EffectEnabled(HopperSounds, HOPPER_EFFECT) )
    Effects->StopEffect(MOTOR_SLOT + 1);
  motor2 = 0;
  state2 = 0;
  coin_on_period = 20;
  coin_off_period = 150;
  start_delay = 30;
  SW24 = false;
  TREN = false;
  coins2 = 1;
  coins1 = 1;
}
// 413a44
//---------------------------------------------------------------------------

// Called once every 1ms

void bfmhopper::update(void)
{
  if ( timer1 && --timer1 == 0 ) {
    switch ( state1 ) {
      case 0: // Coin On
        if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
          Effects->PlayEffect(0x15);
        HopperCoin(0, true);
        if ( coins1 > 0 ) {
          coin1 = 1;
          timer1 = coin_on_period;
          state1 = 1;
        }
        break;
      case 1: // Coin Off
        HopperCoin(0, false);
        coin1 = 0;
        timer1 += (Word)RandomDelay(coin_off_period);
        state1 = 0;
        break;
    }
  }
  if ( timer2 && --timer2 == 0 ) {
    switch ( state2 ) {
      case 0:  // Coin On
        if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
          Effects->PlayEffect(0x22);
        HopperCoin(1, true);
        if ( coins2 > 0 ) {
          coin2 = 1;
          timer2 = coin_on_period;
          state2 = 1;
        }
        break;
      case 1: // Coin Off
        HopperCoin(1, false);
        coin2 = 0;
        timer2 += (Word)RandomDelay(coin_off_period);
        state2 = 0;
        break;
    }
  }
}
// 413ae0
//---------------------------------------------------------------------------

void bfmhopper::writeP03(Byte x)
{
  p03 = x;
  statechange();
}
// 413c14
//---------------------------------------------------------------------------

void bfmhopper::writepayen1(Byte x)
{
  if ( x == 0x4d )
    TREN = true;
  else
    TREN = false;
  statechange();
}
// 413c20
//---------------------------------------------------------------------------

void bfmhopper::writepayen2(Byte x)
{
  if ( x == 0x4d )
    SW24 = true;
  else
    SW24 = false;
  statechange();
}
// 413c3c
//---------------------------------------------------------------------------

void bfmhopper::statechange(void)
{
  if ( TREN && ((p03 & 9) == 9) )
    opto1 = 1;
  else
    opto1 = 0;

  if ( TREN && ((p03 & 10) == 10) )
    opto2 = 1;
  else
    opto2 = 0;

  if ( TREN && (p03 & 5) && SW24 ) {
    if ( !motor1 ) {
      if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
        Effects->StartEffect(0x16, MOTOR_SLOT);
      timer1 = RandomDelay(start_delay);
      motor1 = 1;
      coin1 = 0;
    }
  } else {
    if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->StopEffect(MOTOR_SLOT);
    motor1 = 0;
    timer1 = 0;
    coin1 = 0;
    state1 = 0;
  }

  if ( TREN && (p03 & 2) && SW24 ) {
    if ( !motor2 ) {
      if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
        Effects->StartEffect(0x23, MOTOR_SLOT + 1);
      timer2 = RandomDelay(start_delay);
      motor2 = 1;
      coin2 = 0;
    }
  } else {
    if ( EffectEnabled(HopperSounds, HOPPER_EFFECT) )
      Effects->StopEffect(MOTOR_SLOT + 1);
    motor2 = 0;
    timer2 = 0;
    coin2 = 0;
    state2 = 0;
  }
}
// 413c58
//---------------------------------------------------------------------------

Byte bfmhopper::readpay(void)
{
  Byte value = 0;

  switch ( Hoppers & 0x50 ) {
    case 0x10:					// one hopper, its number is on the drive outputs
      value = ((coin1 ^ opto1) * (p03 & 5)) | ((coin2 ^ opto2) << 1);
      break;
    case 0:
      value = (coin1 ^ opto1) | ((coin2 ^ opto2) << 1);
      if ( SW24 )
        value ^= 3;
      break;
    default:
      value = ((coin1 ^ opto1) << 1) | (coin2 ^ opto2 ^ motor2);
      break;
  }
  return value;
}
// 413d98
//---------------------------------------------------------------------------
