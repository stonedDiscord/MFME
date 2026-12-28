//---------------------------------------------------------------------------
//	barbus.h
//
//	Devices on the serial bus of the MPU5 (reel boards and lamp boards)
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef barbusH
#define barbusH

#include "typedefs.h"

#define BARBUS_ESCAPE	0x7f
#define BARBUS_TIMEOUT	750

class lamps;
class led;
class alpha;
class TSystem;
//---------------------------------------------------------------------------
class Barbus					// 4c bytes hex
{
public:
  lamps    *lamp;				// 04
  led      *seg7;				// 08
  alpha    *display;			// 0c
  TSystem  *system;				// 10
  Byte      address;			// 14
  Byte      unit;				// 15
  Byte      user_flags;			// 16
  int       watchdog;			// 18
  int       watchdog_reload;	// 1c
  bool      was_reset;			// 20	the next reply reports the reset
  Byte      reply[15];			// 21
  Byte     *message;			// 30	also takes the reply
  Byte      length;				// 34
  Byte      sequence;			// 35	bit 0 of the last message
  Byte      last_length;		// 36
  int       lamps_changed;		// 38
  int       leds_changed;		// 3c
  int       displays_changed;	// 40
  Word      crc;				// 44
  Barbus   *next;				// 48

  Barbus();
  ~Barbus();

  virtual void Update(void) {}								// 4114e8
  virtual void Message(Byte command, Byte *data, int nbr, int size) = 0;
  virtual void Reset(void);
  virtual void HardReset(void);

  Byte Process(Byte *msg, int size);
  void Reply(int size);
  void add_crc(Byte *msg, int size);

// The bus
  static bool Tick(void);
  static void Send(int address, Byte *msg, int size);
  static void UpdateAll(void);
  static void ResetReceiver(void);
  static bool Receive(Byte ch);

  static int  received;			// a4a158	bytes in rx_buffer
  static Byte rx_buffer[0x200];	// b182f0
};
//---------------------------------------------------------------------------
#define REEL_PROGRAM	18

struct barbus_reel				// 44 bytes hex
{
  int   delay;					// 00
  int   pos;					// 04	next byte of the program, ff = finished
  int   lamp_state[3];			// 08
  Byte  program[REEL_PROGRAM];	// 14
  Word  position;				// 26
  Byte  last_command;			// 28
  Byte  ramp;					// 29
  Byte  old_ramp;				// 2a
  bool  repeat_step;			// 2b	a delay repeats the last step
  bool  opto;					// 2c
  bool  opto_enabled;			// 2d
  bool  opto_middle;			// 2e
  bool  changed;				// 2f
  Byte  opto_seen;				// 30
  Byte  lamps;					// 31
  bool  lamp_used[3];			// 32
  int   level[3];				// 38

  barbus_reel() { reset(); }								// 4115e8
  void reset(void);
  void step(void);
};
//---------------------------------------------------------------------------
class Barbusreel : public Barbus	// 70 bytes hex
{
public:
  Byte         last_opto;		// 4c
  Byte         opto_enabled;	// 4d
  Byte         opto;			// 4e
  int          lamp_test;		// 50
  bool         lamp_used;		// 54
  Byte         strobe;			// 55
  int          count;			// 58
  barbus_reel *reel[5];			// 5c

  Barbusreel();
  ~Barbusreel();

  virtual void Reset(void);
  virtual void HardReset(void);
  bool Run(void);
};
//---------------------------------------------------------------------------
// Base of the lamp boards

class Barbusmux : public Barbus		// 54 bytes hex
{
public:
  int  lamp_test;				// 4c
  bool lamp_used;				// 50

  virtual void Reset(void) { Barbus::Reset(); lamp_used = false; lamp_test = 0; }	// 411918
  virtual void HardReset(void) {}							// 411930
};
//---------------------------------------------------------------------------
#endif
