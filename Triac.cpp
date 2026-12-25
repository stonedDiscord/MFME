//
//
//	Triac.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include <string.h>
#include "triac.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"
#include "systembase.h"

//---------------------------------------------------------------------------
void triacs::reset()                                                // 62c47c
{
  value = 0;
  on = 0;
  off = 0;
  delay = 0;
  reserved4c = 0;
  active = false;
  memset(timer, 0, sizeof(timer));
}
//---------------------------------------------------------------------------
bool triacs::write(Word x, bool effects)                            // 62c4ac
{
Word mask;
int i;

  changed = x ^ value;
  if ( !changed )
    return false;

  value = x;
  on = changed & x;
  off = ~x & changed;
  if ( x ) {
    active = true;
    delay = 5;
  } else {
    active = false;
    delay = 1;
  }
  for ( i = 0, mask = 1; i < 16; i++, mask <<= 1 ) {
    if ( on & mask ) {
      timer[i] = timer[i] ? 0 : 6;
      DriveTriacHopper(i, true);
    } else if ( off & mask ) {
      timer[i] = timer[i] ? 0 : 6;
      DriveTriacHopper(i, false);
    }
  }
  if ( effects ) {
    if ( EffectEnabled(EffectsEnabled, 4) )
      Effects->TriacEffect(on, off);
    DataWindow->AddMessage(0xb0, "Triac %s", BitsToText(changed, x));
  }
  return true;
}
//---------------------------------------------------------------------------
bool triacs::update(bool effects)                                   // 62c5c4
{
bool updated = false;
Word bits = 0;
Word turned_on = 0;
Word mask;
int i;

  for ( i = 0, mask = 1; i < 16; i++, mask <<= 1 ) {
    if ( timer[i] ) {
      timer[i]--;
      if ( !timer[i] && effects ) {
        if ( value & mask ) {
          if ( EffectEnabled(EffectsEnabled, 4) )
            Effects->TriacEffect(mask, 0);
          turned_on |= mask;
        } else {
          if ( EffectEnabled(EffectsEnabled, 4) )
            Effects->TriacEffect(0, mask);
        }
        bits |= mask;
        updated = true;
      }
    }
  }
  if ( bits )
    DataWindow->AddMessage(0xb0, "Triac %s", BitsToText(bits, turned_on));
  if ( delay ) {
    delay--;
    if ( !delay && !effects )
      updated = true;
  }
  return updated;
}
//---------------------------------------------------------------------------
