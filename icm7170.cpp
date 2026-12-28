//---------------------------------------------------------------------------
//	icm7170.cpp
//
//	Intersil ICM7170 real time clock
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "icm7170.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------

// v20.1 leaves the registers as they are
ICM7170::ICM7170()
{
}
// 4dad78
//---------------------------------------------------------------------------

Byte ICM7170::read(Word address)
{
  Word hour, minute, second, msec;
  Word year, month, day;
  Byte value = 0;
  TDateTime now = Now();

  DecodeTime(now, hour, minute, second, msec);
  DecodeDate(now, year, month, day);
  switch ( address ) {
    case 0x00 :
      value = (Byte)(msec / 10);
      break;
    case 0x01 :
      if ( command & 4 )			// 24 hours
        value = (Byte)hour;
      else {
        value = (Byte)(hour % 12);
        if ( hour > 11 )
          value |= 0x80;
      }
      break;
    case 0x02 :
      value = (Byte)minute;
      break;
    case 0x03 :
      value = (Byte)second;
      break;
    case 0x04 :
      value = (Byte)month;
      break;
    case 0x05 :
      value = (Byte)day;
      break;
    case 0x06 :
      value = (Byte)(year % 100);
      break;
    case 0x07 :
      value = (Byte)((DayOfWeek(now) + 5) & 7);
      break;
    case 0x10 :
      value = status;
      if ( second != old_second ) {
        value |= 8;
        old_second = (Byte)second;
      }
      break;
  }
  return value;
}
// 4dade8
//---------------------------------------------------------------------------

void ICM7170::write(Word address, Byte value)
{
  switch ( address ) {
    case 0x10 :
      mask = value;
      break;
    case 0x11 :
      command = value;
      break;
  }
}
// 4daf14
//---------------------------------------------------------------------------

// Only counts the cycles away in v20.1
void ICM7170::tick(int)
{
}
// 4daf3c
//---------------------------------------------------------------------------
