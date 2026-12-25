//---------------------------------------------------------------------------
//	led.h
//
//	(C) C.J.Wren 2000
//
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef ledH
#define ledH

#include "typedefs.h"

#define NBR_LEDS		0x200
#define NBR_DIGITS		0x40
#define NBR_LED_FLASH	6
#define LED_QUEUE		0x400
#define NBR_LED_STROBES	5

class led;
struct LampLink;
//---------------------------------------------------------------------------
struct led_t					// 18 bytes hex
{
  int  nbr;						// 00
  int  lit;						// 04	state before flashing is applied
  int  brightness;				// 08	0-ff
  int  unk0c;
  bool on;						// 10
  Byte flash;					// 11	flash rate, 0 = steady
  bool dim;						// 12
  Byte phase;					// 13
  Byte unk14;
  Byte raw;						// 15
  Byte timer;					// 16
};
//---------------------------------------------------------------------------
// Doubly linked list. nodes[0] is the head, so led n uses nodes[n+1].
// There is no node for led 1ff: v20.1 writes past the end of the list for it.
class led_list					// 2004 bytes hex
{
public:
  struct node {
    node  *next;
    node  *prev;
    led_t *led;
    bool   used;
  };
  int  count;					// 0000
  node nodes[NBR_LEDS];			// 0004

  led_list();
  void add(led_t *led);
  void remove(led_t *led);
  void clear(void);
  node *first(void) { return nodes[0].next; }
  node *end(void) { return nodes; }
};
//---------------------------------------------------------------------------
struct led_flash				// 2014 bytes hex
{
  int      period[2];			// 0000
  int      count;				// 0008
  led_list list;				// 000c
  Byte     phase;				// 2010
};
//---------------------------------------------------------------------------
// Works out the brightness of a digit from the writes made during a strobe
class led_strobe				// 9c bytes hex
{
public:
  struct write_t {
    unsigned int data;
    int          time;
  };
  write_t  writes[8];			// 00
  int      count;				// 40
  write_t *ptr;					// 44
  int      column;				// 48
  int      duration;			// 4c
  int      time;				// 50
  int      times[16];			// 54
  int      id;					// 94
  led     *parent;				// 98

  void reset(void);
  void select(Byte col, int now);
  bool write(Byte col, Byte data, int now, bool enabled);
  bool decode(void);
};
//---------------------------------------------------------------------------
struct led_pwm					// 2c bytes hex
{
  int  count;					// 00
  int  times[8];				// 04
  Byte data[8];					// 24
};
//---------------------------------------------------------------------------
class led						// 18818 bytes hex
{
public:
  struct change {				// 14 bytes hex
    led_t *led;					// 00
    int    digit;				// 04
    Word   segments;			// 08
    Byte   levels[8];			// 0a
    bool   is_led;				// 12
    bool   is_digit;			// 13
  };
  Byte       unk0000[4];
  led_t      leds[NBR_LEDS];	// 0004
  Word       digits[NBR_DIGITS];		// 3004
  Byte       levels[NBR_DIGITS][8];		// 3084	brightness of each segment
  change     queue[LED_QUEUE];	// 3284
  int        queue_out;			// 8284
  int        queue_in;			// 8288
  int        nbr_lit;			// 828c
  Word       latch[16];			// 8290
  Byte       latch_low;			// 82b0
  Byte       dim_level;			// 82b1
  led_flash  flash[NBR_LED_FLASH];	// 82b4
  led_list   pending;			// 1432c
  led_list   dimmed;			// 16330
  Byte       bank_level[16];	// 18334
  Byte       bank_lit[0x20];	// 18344
  Byte       bank_dimmable[0x20];	// 18364
  Byte       unk18384[0x90];
  led_strobe strobe[NBR_LED_STROBES];	// 18414
  led_pwm    pwm[NBR_LED_STROBES];		// 18720
  unsigned int pwm_column;		// 187fc
  int        unk18800;
  int        pwm_time;			// 18804
  bool       flashing;			// 18808
  LampLink **led_links;			// 1880c	layout leds showing each led
  LampLink **digit_links;		// 18810	seven segments showing each digit
  void      *display;			// 18814

  led();
  bool reset(bool redraw);
  bool write_pwm(Byte select, Byte data, int now, Byte column);
  bool decode_pwm(Byte column, int now);
  bool write_digit(Byte data, Byte position);
  bool write_segments(Byte column, Byte bank, Byte data, int mode);
  bool write_latch(Byte data, Byte reg, Byte bank);
  bool write_bcd(Byte value, Byte position, bool full, bool point);
  bool write_bcd2(unsigned int value, Byte position);
  bool write_column(Byte data, Byte column, Byte bank);
  bool write_rows(Byte data, Byte mask, Byte column);
  bool write_level(Byte data, Byte column, Byte bank, Byte level);
  bool write_digit_level(Byte data, Byte position, Byte level);
  bool update(void);
  bool write16(Word data, Byte position);
  bool write_lines(Byte data, int base, Byte nbr);
  bool set_level(int level, int nbr);
  bool flash_group(led_list *list, Byte phase);
  bool dim_group(led_list *list, Byte level);
  bool set_dim_level(Byte level);
  void set_flash_rate(Byte rate, Word periods);
  bool write_serial(unsigned int nbr, Byte data);
  bool write_bank(int column, int bank, Byte data);
  bool set_dimmable(int bank, Byte mask, int unused);
  bool set_brightness(int bank, Byte level);
  bool write_fade(Byte bank, Byte column, Byte data, Byte previous, Byte level);
  bool show(led_t *ptr);
  bool show_digit(int digit, const Byte *segment_levels);

protected:
  void set_segment(led_t *ptr, unsigned int nbr, bool on);
};
//---------------------------------------------------------------------------
#endif
