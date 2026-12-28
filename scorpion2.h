//---------------------------------------------------------------------------
//	scorpion2.h
//
//	BFM Scorpion 2
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef scorpion2H
#define scorpion2H

#include "mc6809.h"
#include "debugr.h"
#include "systembase.h"
#include "BFMAlpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ym2413.h"
#include "Mc6850.h"
#include "datapak.h"
#include "dotmatrix.h"
//---------------------------------------------------------------------------
class TSCORPION2;

class SCORPION2 : public mc6809, public debugr	// 7f67a8 bytes hex
{
public:
  BFMalpha     display;			// 78103c
  BFMalpha     display2;		// 792a34	drives seven segments
  led          seg7;			// 7a442c
  reels        reel;			// 7bcc44
  meters       meter;			// 7c0fcc
  lamps        lamp;			// 7c0fe8
  triacs       triac;			// 7e3484
  ym2413       yamaha;			// 7e34d4
  mc6850       acia;			// 7e444c
  mc6850       acia2;			// 7e447c
  datapak      pak;				// 7e44ac
  Byte         page;			// 7e45f8
  int          page_base;		// 7e45fc
  Byte         volume;			// 7e4600	0 .. 1f
  bool         lamps_on;		// 7e4601	supply of the lamps, switched to dim them
  int          dim_timer;		// 7e4604
  Byte         column;			// 7e4608	of the lamps and inputs
  Byte         inhibits;		// 7e4609
  Byte         irq_enable;		// 7e460a
  Byte         latch28;			// 7e460b
  Byte         latch2c;			// 7e460c
  Byte         latch2a;			// 7e460d
  bool         busy;			// 7e460e
  int          tune;			// 7e4610
  unsigned int sound_page;		// 7e4614
  int          next_tune;		// 7e4618
  int          tune_timer;		// 7e461c	until it starts
  int          refresh;			// 7e4620
  int          irq_timer;		// 7e4624
  int          watchdog;		// 7e4628
  int          alpha_timer;		// 7e462c
  Byte         meter_latch;		// 7e4630
  int          meter_timer;		// 7e4634
  bool         alpha_busy;		// 7e4638
  bool         irq;				// 7e4639
  bool         firq;			// 7e463a	a meter is on
  Byte         spcs;			// 7e463b
  Byte         unk7e463c[2];
  Byte         triac_key;		// 7e463e	'M' enables them
  Byte         paylat;			// 7e463f
  Byte         payscs;			// 7e4640	'W' before a write to paylat
  Byte         memory[0x10000];	// 7e4641
  Byte         ram[0x2000];		// 7f4641
  Byte         rtc[0x100];		// 7f6641
  int          segments[16];	// 7f6744	characters shown on the seven segments
  int          cycles2;			// 7f6784
  int          sound_timer;		// 7f6788
  bool         has_matrix;		// 7f678c
  bool         rtc_used;		// 7f678d
  // Security device on the expansion connector: 115 bytes are written, one bit
  // for each change of the clock, then 32 bits can be read
  Byte         dongle_shift;	// 7f678e
  Byte         dongle_bits;		// 7f678f
  Byte         dongle_clock;	// 7f6790
  Byte         dongle_state[4];	// 7f6791
  unsigned int dongle_reply;	// 7f6798
  Byte         dongle_index;	// 7f679c
  Byte         dongle_count;	// 7f679d	bytes received
  Byte         dongle_sum;		// 7f679e
  Byte         dongle_rotated;	// 7f679f
  Byte         dongle_sent;		// 7f67a0	bits of the reply
  Byte         dongle_out;		// 7f67a1
  TSCORPION2  *parent;			// 7f67a4

  SCORPION2();
  virtual Byte __fastcall read(int addr);				// 10
  virtual Byte __fastcall read_bank(int addr, int bank);	// 14
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int space, int page);	// 44
  virtual int  getpc(void);								// 48
  virtual void setmemory(int address, Byte value, int space);	// 4c
  virtual int  getstack(void);							// 50
  virtual int  getstacktop(void);						// 54
  virtual int  getpage(void);							// 58
  virtual int  memory_size(Byte space);					// 5c
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 60
  virtual void hard_reset(Byte mode);					// 64
  virtual void ClearRAM(void);							// 68
  virtual void trace_text(const trace_t *ptr, char *text);	// 6c
  void __fastcall acia_transmit(Byte data);
  void __fastcall pak_transmit(Byte data);

protected:
  void find_dongle(void);
  void write_dongle(Byte value);
  bool update_segments(void);
};
//---------------------------------------------------------------------------

class TSCORPION2 : public TSystem	// f8a9c8 bytes hex
{
public:
  SCORPION2 board;				// e8
  DOTMATRIX matrix;				// 7f6890

  __fastcall TSCORPION2(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                        TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual bool __fastcall HasTwoProcessors(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateDisplay(void);
  virtual void __fastcall UpdateMatrix(void);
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
