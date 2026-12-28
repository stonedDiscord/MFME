//---------------------------------------------------------------------------
#ifndef m1a6376H
#define m1a6376H

#include "typedefs.h"

// Speech chip of the Maygay M1A, an MSM6376 with two channels
// Offsets and addresses in comments refer to MFME v20.1.

class msm6376a {				// 38 bytes hex
public:
  bool  playing[2];				// 00
  Byte  st;						// 02	start line
  Byte  ch2;					// 03	selects the second channel
  int   unk04;					// 04
  int   latch;					// 08
  int   next1;					// 0c	phrases that follow, -1 = none
  int   next2;					// 10
  int   lastval;				// 14	control lines
  int   atten;					// 18	of the second channel
  int   pulses;					// 1c	of the start line while ch2 is low
  bool  repeat2;				// 20	the second channel repeats
  int   nar;					// 24	ready for the next phrase
  int   busy;					// 28	0 = playing
  int   pause;					// 2c
  int   tune;					// 30
  bool  again;					// 34

  msm6376a();
  void reset(void);
  bool update(void);
  void write_latch(Byte val);
  void write_control(Byte val);
private:
  void replay(int channel);
  void finished(Byte channel);
};
#endif
