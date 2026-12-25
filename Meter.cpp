//
//
//	meter.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include <string.h>
#include "meter.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"
#include "systembase.h"

//---------------------------------------------------------------------------
void meters::reset()                                                // 5bdae0
{
  meter_on = 0;
  state = 0;
  on = 0;
  off = 0;
  memset(delay, 0, sizeof(delay));
  active = 0;
  pulsed = 0;
}
//---------------------------------------------------------------------------
bool meters::write(Word x)                                          // 5bdb18
{
Word changed;
Word mask;
Word turned_on, turned_off;
Byte *ptr;

  changed = state ^ x;
  if ( !changed )
    return false;

  on = changed & x;
  off = ~x & changed;
  turned_on = on;
  turned_off = off;
  ptr = delay;
  for ( mask = 1; turned_on || turned_off; mask <<= 1 ) {
    if ( turned_on & 1 ) {
      *ptr = 5;
      active |= mask;
    } else if ( turned_off & 1 ) {
      if ( *ptr )
        DataWindow->AddMessage(0xb0, "Short Meter pulse ignored %02x", mask);
      else if ( EffectsEnabled )
        Effects->MeterEffect(0, mask);
      *ptr = 0;
      active &= ~mask;
    }
    turned_on >>= 1;
    turned_off >>= 1;
    ptr++;
  }
  state = x;
  meter_on = x ? 1 : 0;
  if ( DataWindow->Filter & 1 )
    DataWindow->AddMessage(0xb0, "Meter %s", BitsToText(changed, x));
  return true;
}
//---------------------------------------------------------------------------
bool meters::update(void)                                           // 5bdc3c
{
bool changed = false;
Word bits = active;
Word mask = 1;

  for ( int i = 0; bits; i++ ) {
    if ( (bits & 1) && delay[i] ) {
      delay[i]--;
      if ( !delay[i] ) {
        active &= ~mask;
        pulsed |= mask;
        changed = true;
        if ( MeterHoppers[i].drive )
          DriveMeterHopper(i, true);
        if ( EffectEnabled(EffectsEnabled, 2) )
          Effects->MeterEffect(mask, 0);
      }
    }
    bits >>= 1;
    mask <<= 1;
  }
  return changed;
}
//---------------------------------------------------------------------------
