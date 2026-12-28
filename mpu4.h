//---------------------------------------------------------------------------
//	mpu4.h
//
//	Barcrest MPU 4
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mpu4H
#define mpu4H

#include "mc6809.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "mc6840.h"
#include "mc6850.h"
#include "alpha.h"
#include "serlatch.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ls138.h"
#include "ay8910.h"
#include "rs232.h"
#include "m6376.h"
#include "scn68681.h"
#include "hopper.h"
#include "ym2413.h"
#include "bwbchr.h"
#include "datapak.h"
//---------------------------------------------------------------------------

// V20TODO The video board and the plasma display are machines of their own
// that are not translated yet. These are the parts of them that we use.

struct MPU4_Video
{
  Byte   unk000000[0x9013cc];
  mc6850 acia;					// 9013cc
};

struct MPU4_Plasma
{
  struct channel {				// 30 bytes hex
    Byte unk00[5];
    Byte control;				// 05
    Byte unk06[5];
    Byte command;				// 0b
    Byte unk0c[4];
    Byte status;				// 10
    Byte unk11[0xf];
    Byte rx_data[3];			// 20
    Byte rx_count;				// 23
    Byte unk24[4];
    Byte tx_bits;				// 28	left to send, 10 = start bit, 1 = stop bit
    Byte tx_data;				// 29
    Byte unk2a[6];
  };
  Byte    unk000000[0x8c02b4];
  char    state;				// 8c02b4
  Byte    unk8c02b5[0x40d1f];
  channel serial[2];			// 900fd4

  void receive(int nbr, Byte data);
  Byte transmit_bit(int nbr);
};
//---------------------------------------------------------------------------

class MPU4 : public mc6809, public debugr
{
public:
  mc6821        pia1;			// 78103c	IC3	lamps
  mc6821        pia2;			// 781060	IC4	leds and optos
  mc6821        pia3;			// 781084	IC5	AUX 1 and 2
  mc6821        pia4;			// 7810a8	IC6	sound and reels
  mc6821        pia5;			// 7810cc	IC7	reels and meters
  mc6821        pia6;			// 7810f0	IC8	inputs and triacs
  mc6821        pia7;			// 781114	sample board
  mc6840        ptm;			// 781138	IC2
  mc6840        ptm2;			// 781218	sample board
  alpha         display;		// 7812f8
  serial_latch  latch;			// 792ce8
  led           seg7;			// 792cf8
  reels         reel;			// 7ab510
  meters        meter;			// 7af898
  lamps         lamp;			// 7af8b4
  triacs        triac;			// 7d1d50
  ls138         decoder;		// 7d1da0	matrix column
  ay8910        gi;				// 7d1db4
  rs232         serial;			// 7d1ed0
  msm6376       sample;			// 7d1ef0
  scn68681      duart;			// 7d1f20
  hopper        hopper1;		// 7d2088
  hopper        hopper2;		// 7d20c8
  ym2413        yamaha;			// 7d2108
  mc6850        acia;			// 7d3080	to the video board
  bwbchr        bwb_chr;		// 7d30b0
  datapak       pak;			// 7d30c4
  Byte          page;			// 7d3210
  int           mains;			// 7d3214
  int           current_sense;	// 7d3218
  int           char_column;	// 7d321c
  int           charpos;		// 7d3220
  Byte          meterport;		// 7d3224
  Byte          old_meterport;	// 7d3225
  int           metertimer;		// 7d3228	until the meter port is stable
  Byte          trackX;			// 7d322c
  Byte          trackY;			// 7d322d
  Byte          track_speed;	// 7d322e	inputs for fast movement
  int           LastX;			// 7d3230
  int           LastY;			// 7d3234
  bool          track_reset;	// 7d3238
  int           directionX;		// 7d323c
  int           directionY;		// 7d3240
  int           keyX;			// 7d3244	-1, 0 or 1
  int           keyY;			// 7d3248
  int           loggedX;		// 7d324c
  int           loggedY;		// 7d3250
  Byte          last_extender;	// 7d3254	strobe bit of the lamp extender
  Byte          opto;			// 7d3255
  bool          extender_sense;	// 7d3256
  bool          acia_irq;		// 7d3257
  bool          pia2_cb2;		// 7d3258
  int           unk7d325c;
  unsigned int  serial_time;	// 7d3260
  bool          has_plasma;		// 7d3264
  Byte          plasma_data;	// 7d3265
  Byte          unk7d3266;
  Byte          plasma_bits;	// 7d3267
  Byte          phrase;			// 7d3268
  Byte          crystal_control;	// 7d3269
  Byte          volume;			// 7d326a	0-1f
  Byte          prize;			// 7d326b
  Byte          prize_state;	// 7d326c
  Byte          unk7d326d;
  Byte          aux2_out;		// 7d326e	serial output board
  Byte          aux2_in;		// 7d326f
  Byte          aux2_last;		// 7d3270
  Byte          bank;			// 7d3271
  int           effect_timer;	// 7d3274
  bool          crystal_ready;	// 7d3278	a phrase has been latched
  int           mains_timer;	// 7d327c
  unsigned int  page_mask;		// 7d3280
  unsigned int  speaker;		// 7d3284
  int           unk7d3288;
  unsigned int  sample_time;	// 7d328c
  int           lamp_timer;		// 7d3290
  int           meter_timer;	// 7d3294
  int           hopper_timer;	// 7d3298
  int           sample_timer;	// 7d329c
  int           unk7d32a0;
  int           prize_timer;	// 7d32a4
  int           last_direction;	// 7d32a8
  int           yamaha_cycles;	// 7d32ac
  int           serial_shift;	// 7d32b0
  bool          plasma_reset;	// 7d32b4
  unsigned int  irq_state;		// 7d32b8	two bits for each PIA
  MPU4_Video   *video;			// 7d32bc
  MPU4_Plasma  *plasma;			// 7d32c0
  Byte          memory[0x80000];	// 7d32c4
  Byte          video_ram[0x8000];	// 8532c4	4000-bfff with the video board
  Byte          unk85b2c4[4];

  MPU4();
  virtual void __fastcall write_word_hw(int addr, int value);	// 0c
  virtual Byte __fastcall read(int addr);				// 10
  virtual Byte __fastcall read_bank(int addr, int bank);	// 14
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int space, int page);	// 44
  virtual int  getpc(void);								// 48
  virtual int  getpage(void);							// 4c
  virtual void setmemory(int address, Byte value, int space);	// 50
  virtual int  getstack(void);							// 54
  virtual int  getstacktop(void);						// 58
  virtual int  memory_size(Byte space);					// 5c
  virtual void hard_reset(Byte mode);					// 60
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 64
  virtual void ClearRAM(void);							// 68
  virtual void trace_text(const trace_t *ptr, char *text);	// 6c

  void __fastcall hopper1_transmit(Byte data);
  void __fastcall hopper2_transmit(Byte data);
  void __fastcall pak_transmit(Byte data);
  Byte __fastcall pak_message(Byte *msg, Byte length, Byte *reply);
  void __fastcall acia_transmit(Byte data);
protected:
  Byte &paged(Word addr);
  int  full_pc(void);
  void write_duart(Word addr, Byte value);
  void write_characteriser(Word addr, Byte value);
  void write_crystal(Word addr, Byte value);
  void write_sample(Word addr, Byte value);
  void write_pia1(Word addr, Byte value);
  void write_pia2(Word addr, Byte value);
  void write_pia3(Word addr, Byte value);
  void write_pia4(Word addr, Byte value);
  void write_pia5(Word addr, Byte value);
  void write_pia6(Word addr, Byte value);
  void write_aux1(void);
  void write_aux2(void);
  void write_aux2_serial(void);
  void write_prize(void);
  void write_plasma(void);
  void write_strobe(int nbr, Byte data);
  void write_reels(Byte data, Byte nbr);
  void write_lamps(int nbr, Byte data);
  void change_volume(void);
  void sample_status(void);
  void write_meterport(void);
  void write_extender1(Byte data, Byte unused1, bool unused2);
  void write_extender2(Byte data, Byte column, bool enabled);
  bool write_extender3(Byte data, bool enabled);
  void column_changed(void);
  void update_prize(void);
  void update_trackball(void);
  bool trackball_keys(bool less, bool more, int &cursor, int &last, int &direction, int &key);
  void trackball_direction(int cursor, int &last, int &direction, const char *text);
};
//---------------------------------------------------------------------------

class TMPU4 : public TSystem
{
public:
  MPU4 board;					// e8

  __fastcall TMPU4(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateDisplay(void);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall samplefinished(int channel);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
  virtual bool __fastcall Getbc(int value);
protected:
  void find_characteriser(void);
  void decrypt(bool invert);
};
//---------------------------------------------------------------------------
#endif
