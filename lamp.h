//---------------------------------------------------------------------------
//	lamp.h
//
//	(C) C.J.Wren 2000
//
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef lampH
#define lampH

#include "typedefs.h"

#define NBR_LAMPS		0x270
#define NBR_FLASH		6
#define LAMP_QUEUE		0x4b0

class lamps;
struct LampLink;
//---------------------------------------------------------------------------
struct lamp_t					// 30 bytes hex
{
  int   nbr;					// 00
  int   expires;				// 04	time a PWM lamp settles
  int   changed;				// 08	time of the last write
  int   on_time;				// 0c
  int   off_time;				// 10
  int   lit;					// 14	state before flashing is applied
  int   brightness;				// 18	0-ff, 1ff = super bright
  int   unk1c;
  unsigned int history;			// 20	one bit for each strobe
  int   timer;					// 24
  bool  on;						// 28
  Byte  hopper;					// 29	last state sent to a hopper
  bool  target;					// 2a
  Byte  flash;					// 2b	flash rate, 0 = steady
  Byte  dim;					// 2c
  Byte  phase;					// 2d
  Byte  raw;					// 2e
  Byte  pulse;					// 2f
};
//---------------------------------------------------------------------------
// Doubly linked list with one node for each lamp
class lamp_list
{
public:
  struct node {
    node   *next;
    node   *prev;
    lamp_t *lamp;
    bool    used;
  };
  int   count;					// 00
  node *first;					// 04
  node *last;					// 08
  int   unk0c[2];
  node  nodes[NBR_LAMPS];		// 14

  lamp_list();
  void add(lamp_t *lamp);
  void remove(lamp_t *lamp);
  void to_end(lamp_t *lamp);
  void clear(void);
  node *end(void) { return (node *)&first; }
};
//---------------------------------------------------------------------------
struct lamp_flash				// 2724 bytes hex
{
  int       period[2];			// 00
  int       count;				// 08
  lamp_list list;				// 0c
  Byte      phase;				// 2720
};
//---------------------------------------------------------------------------
struct lamp_write
{
  unsigned int data;
  unsigned int time;
};
//---------------------------------------------------------------------------
// Works out the brightness of 8 lamps from the writes made during a strobe
class lamp_strobe8				// a4 bytes hex
{
public:
  lamp_write   writes[8];		// 00
  unsigned int count;			// 40
  lamp_write  *ptr;				// 44
  int          column;			// 48
  int          duration;		// 4c
  int          time;			// 50
  int          base;			// 54
  int          times[16];		// 58
  lamps       *parent;			// 98
  int          id;				// 9c
  int          unka0;

  void reset(void);
  void select(int col, int now);
  bool write(int col, Byte data, int now, bool enabled);
  bool write_overscan(int col, Byte data, int now, int unused);
  bool decode(void);
};
//---------------------------------------------------------------------------
// The same for 16 lamps
class lamp_strobe16				// b4 bytes hex
{
public:
  lamp_write   writes[8];		// 00
  Byte         halves;			// 40	bit 0 low byte written, bit 1 high byte
  unsigned int count;			// 44
  lamp_write  *ptr;				// 48
  int          column;			// 4c
  int          duration;		// 50
  int          unk54;
  int          base;			// 58
  int          times[16];		// 5c
  int          last;			// 9c
  int          unka0;
  lamps       *parent;			// a4
  int          id;				// a8
  bool         super;			// ac
  const Byte  *levels;			// b0

  void reset(void);
  bool write_low(int col, int data, int now);
  bool write_high(int col, int data, int now);
  bool write(int col, int data, int now, int level);
  bool stop(int col, int now);
  bool super_bright(void);
  bool decode(int level);
};
//---------------------------------------------------------------------------
class lamps						// 2249c bytes hex
{
public:
  struct change {
    lamp_t *lamp;
    int     nbr;
    int     on;
    int     brightness;
  };
  lamp_t        lamp[NBR_LAMPS];	// 0
  Byte          unk7500;
  Byte          dim_level;			// 7501
  lamp_flash    flash[NBR_FLASH];	// 7504
  lamp_list     dimmed;				// 15fdc
  lamp_list     pending;			// 186f0
  lamp_list     pwm;				// 1ae04
  change        queue[LAMP_QUEUE];	// 1d518
  int           queue_out;			// 22018
  int           queue_in;			// 2201c
  int           time;				// 22020
  bool          flashing;			// 22024
  bool          show_brightness;	// 22025
  Byte          brightness[16];		// 22026
  Byte          lit[0x40];			// 22036
  Byte          dimmable[0x20];		// 22076
  lamp_strobe8  strobe8[4];			// 22098
  lamp_strobe16 strobe16[2];		// 22328
  int           unk22490;
  int           level_table;		// 22494
  LampLink    **links;				// 22498	layout lamps showing each lamp

  lamps();
  bool reset(bool redraw);
  bool settle(int now);
  bool update(void);
  bool flash_group(lamp_flash *group);
  bool dim_group(lamp_list *list, Byte level);
  bool set_dim_level(Byte level);
  void set_flash_rate(Byte rate, Word periods);
  bool write_history(Byte data, Byte column, Byte bank);
  bool write16(Word data, Byte column, Byte persistance);
  bool write16_dim(Word data, Byte column, Word dim);
  bool write_pwm(Word nbr, int state, int now, unsigned int period);
  bool write_serial(int nbr, Byte data, int now);
  bool write_lines(Word data, int base, Byte nbr);
  bool write_bank(int column, int bank, Byte data);
  bool set_brightness(int bank, int level);
  bool write_fade(Byte bank, Byte column, Byte data, Byte previous, Byte level);
  void clear(int base, int nbr);
  bool pulsed(Byte mask, Byte column);
  bool write_triple(Byte data, int column);
  bool show(lamp_t *lamp);
  void set_show_brightness(int nbr, bool state);
};
//---------------------------------------------------------------------------
#endif
