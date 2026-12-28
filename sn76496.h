//---------------------------------------------------------------------------
//	sn76496.h
//
//	Texas Instruments SN76489 / SN76496 sound chip
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef SN76496_H
#define SN76496_H

#include "typedefs.h"

class sn76496 {				// f0 bytes hex
public:
  int          step;		// 00	cycles of the processor for one count, 13 bit fraction
  int          vol_table[16];	// 04
  int          last_reg;	// 44	last register written
  int          vol[4];		// 48	of the three tones and the noise
  unsigned int rng;			// 58	shift register of the noise
  unsigned int feedback;	// 5c
  unsigned int tap1;		// 60
  unsigned int tap2;		// 64
  int          period[4];	// 68
  int          count[4];	// 78
  int          output[4];	// 88	1 or -1
  short        last;		// 98	last value reported by tick
  int          old_period[4];	// 9c
  int          unkac[4];
  unsigned int prescaler;	// bc
  unsigned int noise_scaler;	// c0
  int          time;		// c4	of the last write
  bool         follow;		// c8	the noise uses the third tone
  int          reg[8];		// cc
  short        value;		// ec	output

  sn76496();
  void write(int data, int now);
  bool tick(void);			// one cycle, true when the output has changed
  void set_clock(int cpu_clock, int chip_clock);
  void set_gain(int gain);
  void reset(void);
protected:
  void shift_noise(void);
};
//---------------------------------------------------------------------------
#endif
