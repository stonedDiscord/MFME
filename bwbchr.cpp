//
//
//	bwbchr.cpp
//
//	BWB characteriser
//
//  Addresses in comments refer to MFME v20.1
//

#include <stdlib.h>
#include "typedefs.h"
#include "bwbchr.h"
#include "shared.h"

static const Byte reply[10] = { 0x00, 0x04, 0x04, 0x0c, 0x0c, 0x1c, 0x14, 0x2c, 0x5c, 0x2c };	// a4b9ec
static const Byte initial[10] = { 6, 0, 7, 0, 8, 0, 7, 0, 0, 8 };	// a4b9f6, the original reads the last two past the end
//---------------------------------------------------------------------------

bwbchr::bwbchr()
{
  index = 0;
  replying = false;
  complete = false;
  zeros = 0;
  learned = 0;
}
// 418198
//---------------------------------------------------------------------------

void bwbchr::write(Byte val)
{
  value = val;
  replying = false;
  if ( val == Character[initial[index]] ) {
    replying = true;
    return;
  }
  index = 0;
  if ( !val ) {
    zeros++;
    return;
  }
  if ( zeros == 6 ) {
    // six zeros introduce the five calls, which are kept when none were loaded
    zeros = 0;
    calls[learned++] = val;
    if ( !Character[learned] )
      Character[learned] = val;
    if ( learned != 5 )
      return;
  }
  zeros = 0;
  learned = 0;
}
// 4181d4
//---------------------------------------------------------------------------

Byte bwbchr::read(void)
{
  Byte ret = random(0x100) & 0xfc;

  if ( replying ) {
    ret = reply[index++];
    if ( index == 10 ) {
      complete = true;
      index = 0;
    }
  } else if ( value == Character[1] )
    ret = ((Character[9] ^ 0xff) << 6) | 0x3c;
  else if ( value == Character[2] )
    ret = (Character[9] ^ 0xff) & 0xfc;
  else if ( value == Character[3] || value == Character[4] || value == Character[5] )
    ret = 0xfc;
  return ret;
}
// 418248
//---------------------------------------------------------------------------
