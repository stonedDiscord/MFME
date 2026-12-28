//---------------------------------------------------------------------------
//	acereels.h
//
//	Reel controller of the ACE Space system. The program sends it messages of
//	a few bytes, one nibble at a time, and reads the replies the same way.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef acereelsH
#define acereelsH

#include "typedefs.h"
#include "reels.h"

#define ACE_REELS 4
//---------------------------------------------------------------------------

class ace_reels					// e0 bytes hex
{
public:
  struct drive_t {				// 24 bytes hex
    int  steps;					// 00	still to do
    int  direction;				// 04
    int  timer;					// 08	until the next step
    bool unk0c;
    int  mode;					// 10
    int  phase;					// 14	index into the tables of the mode
    int  step_size;				// 18	1 = half steps
    int  offset;				// 1c
    int  symbols;				// 20	on the reel
  };
  Byte      count;				// 00	nibbles received
  Byte      msg[0x14];			// 01
  Byte      reply[0x17];		// 15
  Byte     *ptr;				// 2c
  Byte      length;				// 30	bytes still to come
  Byte     *reply_ptr;			// 34
  Byte      reply_length;		// 38	nibbles
  Byte      checksum;			// 39
  bool      ready;				// 3a	selected, waiting for a message
  int       unk3c;
  int       unk40;
  unsigned int active;			// 44	one bit for each moving reel
  drive_t   drive[ACE_REELS];	// 48
  reels    *reel_ptr;			// d8
  int       time;				// dc	of the last movement command

  ace_reels(reels *ptr);
  void write(Byte data, int now);
  void reset(void);
  void select(void);
  Byte read(void);
  bool update(int cycles);
protected:
  void find_home(void);
  void move(Byte nbr, int steps, int delay, int direction);
  void execute(int now);
};
//---------------------------------------------------------------------------
#endif
