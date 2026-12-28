//---------------------------------------------------------------------------
//	mps2.h
//
//	JPM MPS2
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mps2H
#define mps2H

#include "tms99xx.h"
#include "debugr.h"
#include "systembase.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "led.h"
#include "triac.h"
#include "sn76496.h"
#include "tms9902.h"
#include "ppi8255.h"
#include "jpmhopper.h"
#include "datapak.h"
//---------------------------------------------------------------------------

// One of the two controllers that turn four reels each

struct reel_unit				// 38 bytes hex
{
  int        count;				// 00	bytes of the command still to come
  Byte       cmd;				// 04	first byte: half the number of data bytes
  Byte       data[0x1f];		// 05
  Byte      *ptr;				// 24
  Byte       address;			// 28	bit that selects this unit
  Byte       first;				// 29	number of its first reel
  const int *ramp;				// 2c	cycles of a step at each speed
  int        length;			// 30	data bytes received
  int        steps;				// 34	left for all its reels
};
//---------------------------------------------------------------------------

class MPS2 : public tms99xx, public debugr
{
public:
  reels       reel;				// 780ee0
  meters      meter;			// 785268
  lamps       lamp;				// 785284
  led         seg7;				// 7a7720
  triacs      triac;			// 7bff38
  sn76496     sn;				// 7bff88
  TMS9902     duart1;			// 7c0078	reels
  TMS9902     duart2;			// 7c0110	datapak
  PPI8255     ppi21;			// 7c01a8	switches
  PPI8255     ppi22;			// 7c01bf	switches, sound
  PPI8255     ppi25;			// 7c01d6	lamps, column
  PPI8255     ppi26;			// 7c01ed	outputs
  jpmhopper   hopper;			// 7c0204
  datapak     pak;				// 7c021c
  reel_unit   unit[2];			// 7c0368
  int         refresh;			// 7c03d8	until the meters are updated
  int         motor_count;		// 7c03dc	until reel 5 is moved
  int         watchdog;			// 7c03e0
  Byte        unk7c03e4;
  Byte        watchdog_strobe;	// 7c03e5
  Byte        ram_enable;		// 7c03e6
  Byte        alarm;			// 7c03e7
  Byte        nmi_enable;		// 7c03e8
  Byte        reel_enable;		// 7c03e9
  Byte        io_enable;		// 7c03ea
  Byte        bb_ptr;			// 7c03eb
  Byte        diag_led;			// 7c03ec
  Byte        outputs;			// 7c03ed	payout triacs
  Byte        unk7c03ee[2];
  Byte        rom[0x10000];		// 7c03f0
  Byte        ram[0x800];		// 7d03f0
  Byte        inhibits;			// 7d0bf0
  Byte        column;			// 7d0bf1	of the lamps and digits
  bool        lamps_pending;	// 7d0bf2	not written since the last strobe
  bool        digit_pending;	// 7d0bf3
  bool        porta_seen;		// 7d0bf4
  bool        portb_seen;		// 7d0bf5
  bool        motor_on;			// 7d0bf6	of reel 5
  bool        nmi_active;		// 7d0bf7
  int         alarm_timer;		// 7d0bf8	length of the click
  Byte        reply[0x32];		// 7d0bfc	of the reel units
  Byte        reply_length;		// 7d0c2e
  Byte        history[4][0x10];	// 7d0c2f	last two values of each lamp port
  Byte       *history_ptr[4];	// 7d0c70
  Byte        dim[2];			// 7d0c80	lamps that are on every other time
  Byte        unk7d0c82;
  Byte        status;			// 7d0c83	bit 0 power fail, 1 watchdog, 2 access, 3 clear down
  int         hopper_timer;		// 7d0c84
  int         unk7d0c88;

  MPS2();

  virtual Byte read(Word address);							// 04
  virtual Byte read_immediate(Word address, Byte page);		// 08
  virtual void write(Word address, Byte value);				// 0c
  virtual Word read16(Word address);						// 10
  virtual void write16(Word address, Word value);			// 14
  virtual Byte readport(Word address);						// 18
  virtual void writeport(Word address, Byte value);			// 1c
  virtual int  execute(void);								// 20
  virtual int  getmemory(unsigned int address, int space, int page);	// 24
  virtual int  getpc(void);									// 28
  virtual void setmemory(int address, Byte value, int space);	// 2c
  virtual int  memory_size(Byte space);						// 30
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 34
  virtual void hard_reset(Byte mode);						// 38
  virtual void ClearRAM(void);								// 3c
  virtual void trace_text(const trace_t *ptr, char *text);	// 40

  void __fastcall duart1_transmit(Byte data);
  void __fastcall duart2_transmit(Byte data);

protected:
  void update_irq(void);
  void access_error(void);
  void write_enable(Byte &flag, Byte value, const char *text);
  void write_outputs(void);
  void write_meters(void);
  void write_lamps(void);
  bool reel_byte(Byte data);
  void reel_command(reel_unit *ptr);
  bool step_reels(reel_unit *ptr, int time);
};
//---------------------------------------------------------------------------

class TMPS2 : public TSystem
{
friend class MPS2;
public:
  MPS2 board;					// e8

  __fastcall TMPS2(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                   TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
  virtual bool __fastcall Getbc(int value);
};
//---------------------------------------------------------------------------
#endif
