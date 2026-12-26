//
//
//	ay8910.cpp
//
//	AY-3-8910 sound chip
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "ay8910.h"

//---------------------------------------------------------------------------

ay8910::ay8910()
{
  build_mixer_table();
  AY8910_set_clock(1, 1);
  AY8910_reset(1);
}
// 40f794
//---------------------------------------------------------------------------

void ay8910::write_data(Byte d, Byte bc2, Byte bdir, Byte bc1)
{
  Byte function = (bdir ? 4 : 0) | (bc2 ? 2 : 0) | (bc1 ? 1 : 0);

  porta_changed = portb_changed = 0;
  switch ( function ) {
    case 4:
      AYWriteReg(address, d);
      break;
    case 5:
    case 7:
      address = d & 0xf;
      break;
  }
}
// 40f7dc
//---------------------------------------------------------------------------

// The same with the functions of the data sheet, where writing needs BC2 high
void ay8910::write_bus(Byte d, Byte bc2, Byte bdir, Byte bc1)
{
  Byte function = (bdir ? 4 : 0) | (bc2 ? 2 : 0) | (bc1 ? 1 : 0);

  porta_changed = portb_changed = 0;
  switch ( function ) {
    case 1:
    case 4:
    case 7:
      address = d & 0xf;
      break;
    case 6:
      AYWriteReg(address, d);
      break;
  }
}
// 40f83c
//---------------------------------------------------------------------------

void ay8910::_AYWriteReg(int r, int v)
{
  switch ( r ) {
    case AY_ENABLE:
      // a port that becomes an output drives what was written to it before
      if ( ~Regs[AY_ENABLE] & v & 0x40 ) {
        porta_changed = Regs[AY_PORTA] ^ porta;
        porta = Regs[AY_PORTA];
      }
      if ( ~Regs[AY_ENABLE] & v & 0x80 ) {
        portb_changed = Regs[AY_PORTB] ^ portb;
        portb = Regs[AY_PORTB];
      }
      if ( (direction ^ v) & 0xc0 )
        direction = v & 0xc0;
      break;
    case AY_PORTA:
      if ( Regs[AY_ENABLE] & 0x40 )
        porta_changed = v ^ Regs[AY_PORTA];
      break;
    case AY_PORTB:
      if ( Regs[AY_ENABLE] & 0x80 )
        portb_changed = v ^ Regs[AY_PORTB];
      break;
  }

  Regs[r] = v;

  switch ( r ) {
    case AY_AFINE:
    case AY_ACOARSE:
    case AY_BFINE:
    case AY_BCOARSE:
    case AY_CFINE:
    case AY_CCOARSE:
    {
      tone *chan = &channel[r / 2];
      chan->period = (((Regs[r | 1] & 0xf) << 8) | Regs[r & ~1]) * UpdateStep;
      if ( !chan->period )
        chan->period = UpdateStep;
      break;
    }
    case AY_NOISEPER:
      PeriodN = (v & 0x1f) * UpdateStep;
      if ( !PeriodN )
        PeriodN = UpdateStep;
      break;
    case AY_ENABLE:
      for ( int i = 0; i < 3; i++ ) {
        channel[i].tone_off = v & 1;
        channel[i].noise_off = (v & 8) >> 3;
        v >>= 1;
      }
      break;
    case AY_EFINE:
    case AY_ECOARSE:
      PeriodE = (Regs[AY_EFINE] | (Regs[AY_ECOARSE] << 8)) * UpdateStep * 2;
      if ( !PeriodE )
        PeriodE = UpdateStep * 2;
      break;
    case AY_ESHAPE:
      /* envelope shapes:
      C AtAlH
      0 0 x x  \___
      0 1 x x  /___
      1 0 0 0  \\\\
      1 0 0 1  \___
      1 0 1 0  \/\/
                ___
      1 0 1 1  \
      1 1 0 0  ////
                ___
      1 1 0 1  /
      1 1 1 0  /\/\
      1 1 1 1  /___
      */
      unk100 = (v & 0xe0) == 0xa0;
      unk101 = (v & 0x10) >> 4;
      Attack = (v & 4) ? EnvMask : 0;
      if ( v & 8 ) {
        Hold = v & 1;
        Alternate = v & 2;
      } else {
        Hold = 1;
        Alternate = Attack;
      }
      if ( PeriodE )
        CountEnv = EnvMask;
      Holding = 0;
      break;
    case AY_PORTA:
      if ( Regs[AY_ENABLE] & 0x40 )
        porta = v;
      break;
    case AY_PORTB:
      if ( Regs[AY_ENABLE] & 0x80 )
        portb = v;
      break;
  }
}
// 40f8b8
//---------------------------------------------------------------------------

void ay8910::AYWriteReg(int r, int v)
{
  if ( r < 16 )
    _AYWriteReg(r, v);
}
// 40fb4c
//---------------------------------------------------------------------------

Byte ay8910::AYReadReg(int r)
{
  if ( r > 15 )
    return 0;
  if ( r == AY_PORTA && !(Regs[AY_ENABLE] & 0x40) )
    return porta_in;
  if ( r == AY_PORTB && !(Regs[AY_ENABLE] & 0x80) )
    return portb_in;
  return Regs[r];
}
// 40fb58
//---------------------------------------------------------------------------

void ay8910::AY8910Write(int a, Byte data)
{
  porta_changed = portb_changed = 0;
  if ( a & 1 )
    AYWriteReg(address, data);
  else
    address = data & 0xf;
}
// 40fb98
//---------------------------------------------------------------------------

Byte ay8910::AY8910Read(void)
{
  return AYReadReg(address);
}
// 40fbc8
//---------------------------------------------------------------------------

// Advances the chip by one step and returns true when the output has changed
bool ay8910::tick(void)
{
  bool noise = false;
  int old, vol;

  CountN += STEP;
  if ( CountN >= PeriodN ) {
    prescaleN ^= 1;
    noise = prescaleN != 0;
    if ( noise ) {
      RNG ^= ((RNG ^ (RNG >> 3)) & 1) << 17;
      RNG >>= 1;
    }
    CountN -= PeriodN;
  }

  if ( !Holding ) {
    CountE += STEP;
    if ( CountE >= PeriodE ) {
      CountE = 0;
      CountEnv--;
      if ( CountEnv < 0 ) {
        if ( Hold ) {
          if ( Alternate )
            Attack ^= EnvMask;
          Holding = 1;
          CountEnv = 0;
        } else {
          if ( Alternate && (CountEnv & ((Byte)EnvMask + 1)) )
            Attack ^= EnvMask;
          CountEnv &= EnvMask;
        }
      }
    }
    VolE = (CountEnv ^ Attack) * 2;
  }

  old = output;
  output = 0;
  for ( int i = 0; i < 3; i++ ) {
    tone *chan = &channel[i];
    chan->count += STEP;
    if ( chan->count >= chan->period ) {
      chan->level ^= 1;
      chan->count -= chan->period;
      chan->output = (chan->level | chan->tone_off) & ((RNG & 1) | chan->noise_off);
    } else if ( noise )
      chan->output = (chan->level | chan->tone_off) & ((RNG & 1) | chan->noise_off);
    if ( chan->output )
      vol = 0;
    else if ( Regs[AY_AVOL + i] & 0x10 )
      vol = VolE;
    else
      vol = (Regs[AY_AVOL + i] & 0xf) * 2;
    output += VolTable[vol];
  }
  return old != output;
}
// 40fbe4
//---------------------------------------------------------------------------

// rate is how often tick is called, 0 = once for each clock
void ay8910::AY8910_set_clock(int clock, int rate)
{
  if ( !rate )
    rate = clock;
  UpdateStep = clock * 8192.0 * 8.0 / rate;
}
// 40fdb4
//---------------------------------------------------------------------------

void ay8910::build_mixer_table(void)
{
  double out = 10922.0;

  for ( int i = 31; i > 0; i-- ) {
    VolTable[i] = out + 0.5;
    out /= 1.188502227;		/* = 10 ^ (1.5/20) = 1.5dB */
  }
  VolTable[0] = 0;
}
// 40fdf8
//---------------------------------------------------------------------------

void ay8910::AY8910_reset(int unk)
{
  unkfc = unk;
  address = 0;
  RNG = 1;
  unk100 = false;
  unk101 = false;
  for ( int i = 0; i < 3; i++ ) {
    channel[i].count = 0;
    channel[i].period = UpdateStep;
    channel[i].level = 1;
    channel[i].tone_off = 1;
    channel[i].noise_off = 1;
  }
  PeriodN = UpdateStep;
  CountN = 0;
  CountE = 0;
  prescaleN = 0;
  EnvMask = 0xf;
  porta = portb = 0;
  direction = 0;
  for ( int i = 0; i < 16; i++ )
    _AYWriteReg(i, 0);
  porta_changed = portb_changed = 0;
}
// 40fe54
//---------------------------------------------------------------------------
