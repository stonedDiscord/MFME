//---------------------------------------------------------------------------
//	BFMAlpha.h
//
//	BFM alpha display
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef BFMAlphaH
#define BFMAlphaH

#include "alpha.h"

// Flags in the characters of alpha_text
#define BFM_POINT		0x0ff00		// '.' or ',' shown with the character
#define BFM_CUSTOM		0x10000		// the low 16 bits are the segments
#define BFM_BLANK		0x20000
#define BFM_FLASH_OFF	0x40000		// in the dark half of the flash
#define BFM_FLASH		0x80000
//---------------------------------------------------------------------------
class BFMalpha					// 119f8 bytes hex
{
public:
  Byte       clk;				// 00
  Byte       ch_pos;			// 01
  Byte       last_pos;			// 02
  Byte       ch;				// 03
  Byte       clks;				// 04
  Byte       nbr_digits;		// 05
  bool       intensity_next;	// 06
  bool       has_last;			// 07	the character at last_pos has just been written
  Byte       clearmode;			// 08
  Byte       skip;				// 09	bytes of a custom character still to come
  int        custom;			// 0c
  bool       scroll_left;		// 10	the window is full
  bool       scroll_right;		// 11
  int        period;			// 14	cycles of one flash rate unit
  alpha::change queue[ALPHA_QUEUE];	// 18
  int        queue_out;			// 11958
  int        queue_in;			// 1195c
  alpha_text text;				// 11960
  alpha_text last;				// 119a0
  Byte       window_start;		// 119e0
  Byte       window_end;		// 119e1
  Byte       mode;				// 119e2
  bool       enabled;			// 119e3
  Byte       intensity;			// 119e4
  Byte       old_intensity;		// 119e5
  int        flashrate;			// 119e8
  int        flashcontrol;		// 119ec
  int        flashtimer;		// 119f0
  bool       flash;				// 119f4

  BFMalpha();
  void reset(int new_period);
  bool update(int time);
  bool enable(Byte state, Byte clock);
  bool write_all(int Reset, int Clock, int Data);
  bool write_clock(int c, int data);
  bool do_char(int x);
protected:
  bool command(int x);
  bool show(bool intensity_changed);
};
//---------------------------------------------------------------------------
#endif
