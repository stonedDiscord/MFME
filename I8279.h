//---------------------------------------------------------------------------
#ifndef I8279H
#define I8279H

#include "typedefs.h"

// Intel 8279 keyboard and display interface. The display RAM drives lamps.
// Offsets and addresses in comments refer to MFME v20.1.

typedef Byte __fastcall (__closure *TKeysEvent)(Byte column);

class I8279 {					// 30 bytes hex
public:
  Byte  sense_auto_inc;			// 00
  Byte  display_auto_inc;		// 01
  Byte  unk02[2];
  Byte  mode;					// 04
  Byte  clock;					// 05
  Byte  sense_address;			// 06
  Byte  display_address;		// 07
  bool  read_sensor;			// 08
  Byte  scan;					// 09
  Byte  display_ram[16];		// 0a
  Byte  sensor_ram[8];			// 1a
  bool  lamps_changed;			// 22
  Byte  changed;				// 23	column that has changed
  Byte  column;					// 24	written last, 10 = all have been cleared
  TKeysEvent OnKeys;			// 28

  I8279();
  void write(Byte offset, Byte value);
  Byte read(Byte offset, bool keys);
  void reset(void);
};
#endif
