//---------------------------------------------------------------------------
//	reels.h
//
//	(C) C.J.Wren 2000
//
//	Offsets and addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#ifndef reelsH
#define reelsH

#include "typedefs.h"

#define NBR_REELS		10
#define REEL_QUEUE		1000

class TSystem;
//---------------------------------------------------------------------------
// How a reel bounces after it stops
struct reel_bounce				// 2c bytes hex
{
  int   count;					// 00
  float amount[5];				// 04
  int   time[5];				// 18
};
//---------------------------------------------------------------------------
struct reel_profile
{
  int         settle[3];		// 00	cycles without a step before each type stops
  int         min_steps;		// 0c
  int         nbr;				// 10
  reel_bounce bounce[2];		// 14
};
//---------------------------------------------------------------------------
struct reel_t					// 7c bytes hex
{
  int          nbr;				// 00
  unsigned int mask;			// 04
  int          unk08;
  unsigned int steps;			// 0c	half steps in a turn
  unsigned int stops;			// 10
  int          unk14;
  unsigned int pos;				// 18
  unsigned int reelpos;			// 1c	position shown
  float        bounce;			// 20
  unsigned int opto_start;		// 24
  unsigned int opto_end;		// 28
  int          phase;			// 2c
  int          step_timer;		// 30	until the next step, used by the MPS2
  int          steps_left;		// 34
  int          speed;			// 38	index into the ramp
  Byte         accelerate;		// 3c
  int          direction;		// 40
  int          offset;			// 44
  bool         opto_invert;		// 48
  Byte         enabled;			// 49
  Byte         unk4a;
  bool         stopped;			// 4b
  bool         locked;			// 4c
  Byte         old;				// 4d	last coil pattern
  Byte         unk4e;
  int          time;			// 50	time of the last step
  bool         moving;			// 54
  int          bounce_type;		// 58
  int          step_count;		// 5c
  int          last_direction;	// 60
  int          bounce_pos;		// 64
  int          unk68;
  int          bounce_timer;	// 6c
  int          parity;			// 70	of the positions that are shown, -1 = all
  const reel_bounce *bounce_ptr;	// 74
  int          type;			// 78
};
//---------------------------------------------------------------------------
class reels						// 4388 bytes hex
{
public:
  struct change {
    int   nbr;					// 00
    int   pos;					// 04
    bool  is_bounce;			// 08
    float bounce;				// 0c
  };
  unsigned int optos;			// 00
  unsigned int not_optos;		// 04
  unsigned int opto_mask;		// 08
  reel_t       reel[NBR_REELS];	// 0c
  Byte         mux;				// 4e4
  int          started;			// 4e8	reels whose sound has to start
  int          finished;		// 4ec	and stop
  int          unk4f0;
  int          active;			// 4f4	two bits for each reel: moving, bouncing
  TSystem     *parent;			// 4f8
  change       queue[REEL_QUEUE];	// 4fc
  int          queue_out;		// 437c
  int          queue_in;		// 4380
  const reel_profile *profile;	// 4384

  reels();
  void reset(void);
  void set_profile(const reel_profile *ptr);
  bool update(void);
  bool write(Byte x);
  bool write_nibble(Byte x, Byte nbr);
  bool write_swapped(Byte x, Byte nbr);
  bool write_reversed(Byte x, Byte nbr);
  bool write_swapped2(Byte x, Byte nbr);
  bool write_pair(Byte x, Byte nbr);
  bool write_reversed2(Byte x, Byte nbr);
  bool write_pair_high(Byte x, Byte nbr);
  bool write_swapped2_high(Byte x, Byte nbr);
  bool write_swapped4(Word x);
  bool write_swapped8(unsigned int x);
  bool write_reversed4(Word x);
  bool write_2bit(Byte x);					// MPU 3
  bool write_2bit_pair(Byte x, Byte nbr);
  bool write_2bit4(Word x, Byte nbr);
  void check_opto(Byte nbr);
  void set_position(int nbr, int pos);
  bool step(Byte x, Byte nbr);
  bool step_mask(Byte x, int size);
  bool write_tabs(Byte x, reel_t *ptr);
  bool run(unsigned int start, int reverse);
  bool step_one(Byte x, Byte lines);
  bool advance(reel_t *ptr);
  void show_position(Byte nbr, int pos);
  bool run_mask(int start, int direction);
  void post(reel_t *ptr);

protected:
  bool coils(Byte x, reel_t *ptr);
  bool state(Byte x, reel_t *ptr);
  bool state_type3(Byte x, reel_t *ptr);
  void update_opto(reel_t *ptr, Byte bit);
};
//---------------------------------------------------------------------------
#endif
