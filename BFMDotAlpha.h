//---------------------------------------------------------------------------
//	BFMDotAlpha.h
//
//	BFM alpha display with 16 characters of 5 x 7 dots
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef BFMDotAlphaH
#define BFMDotAlphaH

#include "typedefs.h"

#define DOTALPHA_QUEUE		1000
#define DOTALPHA_MESSAGE	48
//---------------------------------------------------------------------------
struct dot_char					// 6 bytes hex
{
  Byte dots[6];					// columns from the left, the last one is the point

  void clear(void) { memset(dots, 0, sizeof(dots)); }
  bool operator!=(const dot_char &other) const;		// 4125a4
};

struct dot_text					// 60 bytes hex
{
  dot_char chs[16];

  void clear(void) { memset(chs, 0, sizeof(chs)); }
  bool differs(const dot_text &other) const;		// 4125bc
};
//---------------------------------------------------------------------------
class BFMDotAlpha				// 19ce8 bytes hex
{
public:
  struct change {				// 68 bytes hex
    int      intensity;			// 00
    dot_text text;				// 04
    bool     intensity_changed;	// 64
    bool     text_changed;		// 65
  };
  Byte       clk;				// 00
  int        ch_pos;			// 04
  int        last_pos;			// 08
  Byte       ch;				// 0c
  Byte       clks;				// 0d
  bool       intensity_next;	// 0e
  bool       intensity_changed;	// 0f
  bool       message_input;		// 10	characters are for the moving message, until a 0
  int        message_length;	// 14
  int        message_pos;		// 18
  bool       block_input;		// 1c	bytes are columns
  int        block_pos;			// 20
  int        block_count;		// 24
  Byte       clearmode;			// 28
  int        custom_count;		// 2c	bytes of a character definition still to come
  unsigned int cursor;			// 30
  unsigned int window_start;	// 34
  unsigned int window_end;		// 38
  int        start_byte;		// 3c	the same as positions in the text
  int        end_byte;			// 40
  Byte       mode;				// 44
  int        block_first;		// 48
  int        block_last;		// 4c
  int        block_state;		// 50	0 = first column, 1 = last column, 2 = data
  dot_text   text;				// 54
  dot_text   last;				// b4
  dot_text   shown;				// 114	text without blank and flashing characters
  dot_char   chars[128];		// 174
  Word       blank_mask;		// 474	one bit for each character
  Word       flash_mask;		// 476
  Word       window_mask;		// 478
  Byte       custom_digit;		// 47a
  Byte       charset;			// 47b
  bool       enabled;			// 47c
  int        flashrate;			// 480
  int        flashcontrol;		// 484
  bool       flash;				// 488
  int        period;			// 48c	cycles of one flash rate unit
  Byte       skip;				// 490	bytes of a segment character still to come
  dot_char  *custom_ptr;		// 494
  char      *msg;				// 498	end of the messages for the log
  int        unk49c;
  dot_char   empty_char;		// 4a0
  dot_text   empty_text;		// 4a6
  dot_char   message[DOTALPHA_MESSAGE];	// 506
  dot_text   graphics;			// 626	columns written by the block commands
  bool       hold;				// 686	graphics are not shown before command a4
  bool       held;				// 687	there are graphics to show
  int        flashtimer;		// 688
  int        messagetimer;		// 68c
  int        speed;				// 690
  Byte       unk694;
  Byte       unk695;
  unsigned int custom;			// 698
  change     queue[DOTALPHA_QUEUE];	// 69c
  int        queue_out;			// 19cdc
  int        queue_in;			// 19ce0
  Byte       intensity;			// 19ce4

  BFMDotAlpha();
  void reset(int new_period);
  bool update(int time);
  bool enable(Byte state);
  bool write_all(int state, int clock, int data);
  bool write_clock(int clock, int data);
  bool do_char(unsigned int x, int now);
protected:
  bool command(unsigned int x);
  bool put_char(const dot_char *ptr);
  void define_char(unsigned int x);
  void scroll_left(void);
  void scroll_right(void);
  void load_chars(int set);
  bool show(void);
  void send(const dot_text &new_text);
  void set_window(void);
  void log(void);
};
//---------------------------------------------------------------------------
#endif
