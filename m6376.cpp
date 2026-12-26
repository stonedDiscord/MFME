//
//
//	m6376.cpp
//
//	(C) C.J.Wren 1998, 1999, 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "typedefs.h"
#include "m6376.h"
#include "sample.h"
#include "shared.h"
#include "diag.h"

#define NEXT_DELAY 500          // before the next phrase can be loaded

//---------------------------------------------------------------------------

msm6376::msm6376()
{
  reset();
}
// 52f1a4
//---------------------------------------------------------------------------

void msm6376::reset(void)
{
  nar = 1;
  busy = 1;
  st = 1;
  latch = 0;
  next1 = -1;
  next2 = -1;
  queued2 = -1;
  playing[1] = false;
  playing[0] = false;
  pause = 0;
  again = false;
  unk1d = false;
  lastval = 3;
  ch2 = 1;
  st = 1;
}
// 52f1d0
//---------------------------------------------------------------------------

// Returns true when the chip has become ready for the next phrase
bool msm6376::tick(int cycles)
{
  if ( pause > 0 ) {
    pause -= cycles;
    if ( pause <= 0 ) {
      pause = 0;
      nar = 1;
      if ( !(lastval & 1) ) {
        next1 = latch;
        nar = 0;
      }
      return true;
    }
  }
  return false;
}
// 52f218
//---------------------------------------------------------------------------

// Returns a bit for each channel that has stopped
Byte msm6376::update(void)
{
  Byte ret = 0;

  if ( !playing[0] && !playing[1] )
    busy = 1;
  else {
    for ( int i = 0; i < 2; i++ )
      if ( playing[i] && !Effects->SamplePlaying(i) ) {
        ret |= 1 << i;
        playing[i] = false;
      }
    if ( !playing[0] && !playing[1] )
      busy = 1;
  }
  return ret;
}
// 52f248
//---------------------------------------------------------------------------

void msm6376::finished(Byte Channel)
{
  if ( !playing[0] && !playing[1] ) {
    busy = 1;
    again = false;
    unk1d = false;
  }
  switch ( Channel ) {
    case 0:
      if ( next1 > 0 ) {
        busy = 0;
        tune = next1;
        if ( lastval & 1 )
          next1 = -1;
        pause = NEXT_DELAY;
        playing[0] = true;
        Effects->PlaySample(tune, 0, false, frequency, 0);
      } else {
        nar = 1;
        pause = 0;
      }
      break;
    case 1:
      if ( queued2 > 0 ) {
        busy = 0;
        tune = queued2;
        queued2 = -1;
        playing[1] = true;
        Effects->PlaySample(tune, 1, false, frequency, atten2);
      }
      break;
  }
}
// 52f2a4
//---------------------------------------------------------------------------

void msm6376::write_latch(Byte val)
{
  if ( SampleBanks < 2 )
    latch = val & 0x7f;
  else if ( val <= 0x80 )
    latch = SampleMap[0][val & 0x7f];
  else
    latch = SampleMap[1][val & 0x7f];
}
// 52f34c
//---------------------------------------------------------------------------

void msm6376::set_control(Byte val)
{
  lastval = val;
  st = val & 1;
  ch2 = (val & 2) >> 1;
}
// 52f384
//---------------------------------------------------------------------------

void msm6376::write_control(Byte val)
{
  unk04 = false;
  unk05 = false;
  st_changed = false;
  if ( (lastval ^ val) & 1 ) {
    st = val & 1;
    st_changed = true;
  }
  ch2_changed = false;
  if ( (lastval ^ val) & 2 ) {
    ch2 = (val & 2) >> 1;
    ch2_changed = true;
  }

  // a start pulse with the channel select high starts channel 1
  if ( ch2 && !ch2_changed && st_changed && !st && (nar || !latch) ) {
    next1 = latch;
    if ( HasSampledSound && Effects->SampleLength(next1) ) {
      nar = 0;
      if ( !playing[0] || !next1 ) {
        tune = next1;
        busy = 0;
        if ( !next1 ) {
          queued2 = -1;
          pause = NEXT_DELAY;
        } else if ( tune % 0x78 < 0x70 )
          pause = NEXT_DELAY;
        next1 = -1;
        playing[0] = true;
        Effects->PlaySample(tune, 0, false, frequency, 0);
      } else
        pause = 0;
    } else {
      sprintf(buffer, "No sample %d chan 0", next1);
      DataWindow->AddMessage(buffer, 0xb0);
    }
  }

  // with the channel select low the start pulses load channel 2: the first
  // latches the phrase and the others count its attenuation
  if ( !ch2 && ch2_changed )
    pulses = 0;
  if ( !ch2 && st_changed ) {
    if ( !st ) {
      again = false;
      if ( !pulses ) {
        next2 = latch;
        unk1d = true;
      }
    } else {
      pulses++;
      atten++;
      if ( pulses == 1 )
        atten = 0;
    }
  }
  if ( ch2 && ch2_changed ) {
    tune = next2;
    if ( !unk1d )
      again = true;
    if ( HasSampledSound && Effects->SampleLength(tune) ) {
      busy = 0;
      atten2 = atten;
      if ( !playing[1] || !next2 ) {
        next2 = -1;
        playing[1] = true;
        Effects->PlaySample(tune, 1, false, frequency, atten);
      } else
        queued2 = next2;
    } else {
      sprintf(buffer, "No sample %d chan 1", tune);
      DataWindow->AddMessage(buffer, 0xb0);
    }
  }
  lastval = val;
}
// 52f3a0
//---------------------------------------------------------------------------

Byte msm6376::status(void)
{
  return (nar << 7) + (busy << 6);
}
// 52f5f0
//---------------------------------------------------------------------------
