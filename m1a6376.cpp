//---------------------------------------------------------------------------
//  MSM6376 of the Maygay M1A
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "m1a6376.h"
#include "sample.h"
#include "shared.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

msm6376a::msm6376a()
{
  reset();
}
// 52ce78

void msm6376a::reset(void)
{
  nar        = 1;
  busy       = 1;
  st         = 1;
  latch      = 0;
  playing[1] = false;
  playing[0] = false;
  pause      = 0;
  repeat2    = false;
  next1      = -1;
  next2      = -1;
  again      = false;
}
// 52cea4

// Returns true when the chip gets ready for the next phrase

bool msm6376a::update(void)
{
  int old_nar = nar;

  if (pause > 0)
    if (--pause == 0)
      nar = 1;
  for (int i = 0; i < 2; i++) {
    if (playing[i] && !Effects->SamplePlaying(i)) {
      playing[i] = false;
      finished((Byte)i);
      if (again) {
        replay(i);
        again = false;
      }
    }
  }
  return old_nar == 0 && nar == 1;
}
// 52cee4

void msm6376a::replay(int channel)
{
  if (channel == 0 && HasSampledSound) {
    busy = 0;
    if (next1 >= 0) {
      tune  = next1;
      next1 = -1;
    }
    else
      tune = latch;
    playing[0] = true;
    nar   = 0;
    pause = 45;
    Effects->PlaySample(tune, 0, false, 0, 0);
  }
  if (channel == 1 && repeat2 && next1 >= 0 && HasSampledSound) {
    tune = next1;
    playing[1] = true;
    Effects->PlaySample(tune, 1, false, 0, atten);
  }
}
// 52cf58

void msm6376a::finished(Byte channel)
{
  if (channel == 0 && (next1 >= 0 || (lastval & 3) == 2))
    again = true;
  if (channel == 1 && repeat2)
    again = true;
  playing[channel] = false;
  if (!playing[0]) {
    nar   = 1;
    pause = 0;
    if (!playing[1])
      busy = 1;
  }
}
// 52cff0

void msm6376a::write_latch(Byte val)
{
  latch = val & 0x7f;
}
// 52d040

// bit 0 = start, bit 1 = channel 2. A phrase for the first channel starts with
// the start line, one for the second channel with its select line. Pulses of
// the start line in between set the attenuation of the second channel.

void msm6376a::write_control(Byte val)
{
  bool st_changed  = ((val ^ lastval) & 1) != 0;
  bool ch2_changed = ((val ^ lastval) & 2) != 0;

  if (st_changed)
    st = (Byte)(val & 1);
  if (ch2_changed)
    ch2 = (Byte)((val & 2) >> 1);

  if (ch2 && !ch2_changed && st_changed && !st) {
    next1 = latch;
    if (HasSampledSound) {
      if (Effects->SampleLength(next1) == 0 && next1 != 0) {
        next1   = -1;
        next2   = -1;
        repeat2 = false;
      }
      else {
        if (next1 == 0) {				// silence
          next2   = -1;
          busy    = 1;
          repeat2 = false;
          again   = false;
        }
        else
          busy = 0;
        if (!playing[0] || next1 == 0) {
          nar = 0;
          if (next1 < 0x70 || next1 > 0x78)
            pause = 50;
          tune       = next1;
          next1      = -1;
          playing[0] = true;
          Effects->PlaySample(tune, 0, false, 0, 0);
        }
        else if (nar) {
          next1 = latch;
          nar   = 0;
          pause = 0;
        }
      }
    }
  }

  if (!ch2) {
    if (ch2_changed)
      pulses = 0;
    if (st_changed) {
      if (!st) {
        if (pulses == 0)
          next2 = latch;
      }
      else {
        if (pulses < 3) {
          pulses++;
          atten++;
        }
        else {
          pulses = 0;
          atten  = 0;
        }
        if (pulses == 1)
          atten = 0;
      }
    }
  }

  if (ch2 && ch2_changed) {
    if (pulses == 0) {
      if (next2 < 0) {					// repeat the phrase of the first channel
        tune = next1;
        if (next1 >= 0) {
          repeat2 = true;
          atten   = 1;
        }
      }
      else
        tune = next2;
    }
    else
      tune = next2;
    if (tune >= 0 && HasSampledSound && Effects->SampleLength(tune) != 0) {
      busy = 0;
      if (next2 == 0)
        busy = 1;
      if (!playing[1] && next2 > 0) {
        playing[1] = true;
        Effects->PlaySample(tune, 1, false, 0, atten);
      }
    }
  }
  lastval = val;
}
// 52d050
