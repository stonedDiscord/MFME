//---------------------------------------------------------------------------
//	icm7170.h
//
//	Intersil ICM7170 real time clock. It always shows the time of the PC.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef icm7170H
#define icm7170H
#include "typedefs.h"
//---------------------------------------------------------------------------

class ICM7170						// 4 bytes hex
{
public:
  Byte old_second;					// 00	last second the program knows of
  Byte command;						// 01	register 11
  Byte mask;						// 02	register 10 write
  Byte status;						// 03	register 10 read

  ICM7170();
  Byte read(Word address);
  void write(Word address, Byte value);
  void tick(int cycles);
};
//---------------------------------------------------------------------------
#endif
