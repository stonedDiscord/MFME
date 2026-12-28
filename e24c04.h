//---------------------------------------------------------------------------
//	e24c04.h
//
//	Serial EEPROM 24C04, 512 bytes on a two wire bus
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef e24c04H
#define e24c04H

#include "typedefs.h"

#define E24C04_SIZE		0x200
#define E24C04_PAGE		0x20
//---------------------------------------------------------------------------

class e24c04					// 240 bytes hex
{
public:
  Byte  sda;					// 00	lines at the last write
  Byte  scl;					// 01
  Byte  out;					// 02	data to the processor, 0 = acknowledge
  Byte  control;				// 03	device address and direction
  int   address;				// 04
  Byte  state;					// 08
  Byte  next_state;				// 09	after the acknowledge
  int   bits;					// 0c
  Byte  shift;					// 10
  Byte  data[E24C04_SIZE];		// 11
  Byte  page[E24C04_PAGE];		// 211	bytes that wait for the stop condition
  int   page_address;			// 234
  Byte  page_count;				// 238
  bool  busy;					// 239	while it programs the bytes
  int   write_time;				// 23c

  e24c04();
  void reset(void);
  void tick(int cycles);
  void write(Byte clock, Byte line);
  Byte read(Byte bit) { return out << bit; }		// 45be7c
  Byte *memory(void) { return data; }				// 45be84

protected:
  void program(void);
};
//---------------------------------------------------------------------------
#endif
