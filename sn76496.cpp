//---------------------------------------------------------------------------
//	sn76496.cpp
//
//	Texas Instruments SN76489 / SN76496 sound chip
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include "sn76496.h"

#define SN_MAX_OUTPUT	0xfff
#define SN_PRESCALER	16
#define SN_COUNT		0x2000		// 1.0 in the units of period and count
#define SN_FB_WHITE		4			// bit of the noise register
//---------------------------------------------------------------------------

sn76496::sn76496()
{
  reset();
  set_gain(0);
}
// 6163c8, 6163f4
//---------------------------------------------------------------------------

void sn76496::write(int data, int now)
{
  int r, c;

  if ( data & 0x80 ) {
    r = (data & 0x70) >> 4;
    last_reg = r;
    reg[r] = (reg[r] & 0x3f0) | (data & 0x0f);
  } else
    r = last_reg;
  c = r >> 1;
  switch ( r ) {
    case 0:		// tone: frequency
    case 2:
    case 4:
      if ( !(data & 0x80) )
        reg[r] = (reg[r] & 0x0f) | ((data & 0x3f) << 4);
      period[c] = reg[r];
      old_period[c] = period[c];
      period[c] *= step;
      break;
    case 1:		// volume
    case 3:
    case 5:
    case 7:
      if ( !(data & 0x80) )
        reg[r] = (reg[r] & 0x3f0) | (data & 0x0f);
      vol[c] = vol_table[data & 0x0f];
      break;
    case 6:		// noise: frequency, mode
      if ( !(data & 0x80) )
        reg[6] = (reg[6] & 0x3f0) | (data & 0x0f);
      follow = (reg[6] & 3) == 3;
      period[3] = (2 << (reg[6] & 3)) * step;
      rng = feedback;
      output[3] = (feedback & 1) ? -1 : 1;
      break;
  }
  time = now;
}
// 61640c
//---------------------------------------------------------------------------

// Part of 616564

void sn76496::shift_noise(void)
{
  bool white = (rng & tap2) && (reg[6] & SN_FB_WHITE);

  if ( white == ((rng & tap1) != 0) )
    rng >>= 1;
  else
    rng = (rng >> 1) | feedback;
  output[3] = (rng & 1) ? -1 : 1;
}
//---------------------------------------------------------------------------

bool sn76496::tick(void)
{
  int i;

  if ( ++prescaler >= SN_PRESCALER ) {
    prescaler = 0;
    for ( i = 0; i < 3; i++ ) {
      if ( count[i] <= 0 ) {
        count[i] = period[i];
        output[i] = 1;
      } else {
        count[i] -= SN_COUNT;
        if ( count[i] <= 0 ) {
          count[i] += period[i];
          output[i] = -output[i];
          if ( i == 2 && output[2] < 0 && follow )
            shift_noise();
        }
      }
    }
    if ( ++noise_scaler >= SN_PRESCALER ) {
      noise_scaler = 0;
      if ( period[3] <= 0 ) {
        count[3] = 0;
        if ( !follow )
          output[3] = 1;
      } else {
        count[3] += SN_COUNT;
        if ( count[3] >= period[3] ) {
          count[3] -= period[3];
          if ( !follow )
            shift_noise();
        }
      }
    }
  }
  value = 0;
  for ( i = 0; i < 4; i++ )
    if ( output[i] > 0 )
      value += (short)vol[i];
    else
      value -= (short)vol[i];
  if ( value == last )
    return false;
  last = value;
  return true;
}
// 616564
//---------------------------------------------------------------------------

void sn76496::set_clock(int cpu_clock, int chip_clock)
{
  step = (int)(cpu_clock * 8192.0 / chip_clock);
}
// 61675c
//---------------------------------------------------------------------------

void sn76496::set_gain(int gain)
{
  double out = SN_MAX_OUTPUT;
  int i;

  gain &= 0xff;
  while ( gain-- > 0 )
    out *= 1.023292992;			// 0.2 dB
  for ( i = 0; i < 15; i++ ) {
    if ( out > SN_MAX_OUTPUT )
      vol_table[i] = SN_MAX_OUTPUT;
    else
      vol_table[i] = (int)out;
    out /= 1.258925412;			// 2 dB
  }
  vol_table[15] = 0;
}
// 616790
//---------------------------------------------------------------------------

void sn76496::reset(void)
{
  int i;

  for ( i = 0; i < 4; i++ ) {
    vol[i] = 0;
    output[i] = 1;
    period[i] = 0;
    old_period[i] = 0;
    count[i] = 0;
  }
  last_reg = 0;
  for ( i = 0; i < 8; i += 2 ) {
    reg[i] = 0;
    reg[i + 1] = 0x0f;			// silent
  }
  feedback = 0x4000;
  tap1 = 1;
  tap2 = 2;
  rng = feedback;
  output[3] = feedback & 1;
  prescaler = 0;
  noise_scaler = 0;
  follow = false;
}
// 616824
//---------------------------------------------------------------------------
