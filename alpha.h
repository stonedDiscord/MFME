//---------------------------------------------------------------------------
//	alpha.h
//
//	(C) C.J.Wren 2000
//
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef alphaH
#define alphaH

#include "typedefs.h"

#define ALPHA_QUEUE		1000
//---------------------------------------------------------------------------
// The 16 characters of a display, with '.' or ',' in the second byte
struct alpha_text				// 40 bytes hex
{
  int chs[16];

  alpha_text() { clear(); }						// 409020
  void clear(void);								// 40904c
  bool differs(const alpha_text &other) const;	// 409060
};
//---------------------------------------------------------------------------
class alpha						// 119f0 bytes hex
{
public:
  struct change {
    int        intensity;		// 00
    alpha_text text;			// 04
    bool       intensity_changed;	// 44
    bool       text_changed;	// 45
  };
  Byte       ch_pos;			// 00
  Byte       ch;				// 01
  Byte       clks;				// 02
  Byte       nbr_digits;		// 03
  int       *ptr;				// 04	character at ch_pos
  int        shown;				// 08	time of the last update
  int        time;				// 0c
  int        delay;				// 10	cycles to wait before showing single characters
  bool       intensity_changed;	// 14
  Byte       clk;				// 15
  alpha_text text;				// 18
  alpha_text last;				// 58
  bool       enabled;			// 98
  change     queue[ALPHA_QUEUE];	// 9c
  int        queue_out;			// 119dc
  int        queue_in;			// 119e0
  Byte       intensity;			// 119e4
  int        countdown;			// 119e8
  Byte       char_mask;			// 119ec

  alpha();
  void reset(int new_delay);
  bool write(Byte data, int now);
  bool write_all(Byte enable, Byte clock, Byte data, int now);
  bool write_clock(Byte clock, Byte data, int now);
  bool writejpm(Byte data, int now);
  bool set_enable(Byte enable, Byte clock);
  bool writebuf(Byte *data, int length);
  bool update(bool now);
};
//---------------------------------------------------------------------------
#endif
