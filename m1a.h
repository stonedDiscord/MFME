//---------------------------------------------------------------------------
//	m1a.h
//
//	Maygay M1A and M1B
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef m1AH
#define m1AH

#include "mc6809.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "scn68681.h"
#include "jpmhopper.h"
#include "ym2413.h"
#include "m1a6376.h"
#include "datapak.h"
#include "I8279.h"
#include "maymatrix.h"
//---------------------------------------------------------------------------

class M1A : public mc6809, public debugr	// 7f2f48 bytes hex
{
public:
  mc6821       pia;				// 78103c
  alpha        display;			// 781060
  led          seg7;			// 792a50
  reels        reel;			// 7ab268
  meters       meter;			// 7af5f0
  lamps        lamp;			// 7af60c
  triacs       triac;			// 7d1aa8
  ay8910       gi;				// 7d1af8
  scn68681     duart;			// 7d1c14
  jpmhopper    hoppr;			// 7d1d7c
  ym2413       yamaha;			// 7d1d94
  msm6376a     sample;			// 7d2d0c
  datapak      pak;				// 7d2d44
  bool         busy;			// 7d2e90
  bool         oldbusy;			// 7d2e91
  Byte         tune;			// 7d2e92
  bool         dongle_started;	// 7d2e93
  I8279        io1;				// 7d2e94	inputs and lamps 0 to 7f
  I8279        io2;				// 7d2ec4	lamps 80 to ff
  Byte         page;			// 7d2ef4
  int          refresh;			// 7d2ef8
  int          alarmen;			// 7d2efc
  Byte         enable;			// 7d2f00	of the triacs, 0 or ff
  int          watchdog;		// 7d2f04
  int          psurelay;		// 7d2f08
  int          srsel;			// 7d2f0c	upper half of the ROM
  int          ramen;			// 7d2f10
  bool         firq;			// 7d2f14	the sample chip is ready
  bool         nmi;				// 7d2f15	zero crossing
  bool         irq;				// 7d2f16	DUART
  bool         Vmm;				// 7d2f17
  Byte         reel_latch[3];	// 7d2f18
  Word         segments;		// 7d2f1c	lines of the seven segment display
  Word         old_segments;	// 7d2f1e
  int          sndcntl;			// 7d2f20
  int          vmmctr;			// 7d2f24
  int          watchdog_time;	// 7d2f28	of the last trigger
  unsigned int dongle_time;		// 7d2f2c
  int          sound_timer;		// 7d2f30
  int          unk7d2f34;
  int          hopper_timer;	// 7d2f38
  Byte         memory[0x20000];	// 7d2f3c
  MAYMATRIX   *matrix_board;	// 7f2f3c
  TDuartTransmit OnTransmit;	// 7f2f40	bytes sent by the first serial port

  M1A();
  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int space, int page);	// 44
  virtual int  getpc(void);								// 48
  virtual void setmemory(int address, Byte value, int space);	// 4c
  virtual int  getpage(void);							// 50
  virtual int  memory_size(Byte space);					// 54
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 58
  virtual void hard_reset(Byte mode);					// 5c
  virtual void ClearRAM(void);							// 60
  virtual void trace_text(const trace_t *ptr, char *text);	// 64
  Byte __fastcall read_keys(Byte column);
  void __fastcall transmitA(Byte data);
  void __fastcall transmitB(Byte data);
  void __fastcall pak_transmit(Byte data);

protected:
  void find_dongle(void);
  void write_lamps(I8279 &io, Byte offset, Byte value, Byte bank);
  void write_segments(void);
};
//---------------------------------------------------------------------------

class TM1A : public TSystem		// f878a8 bytes hex
{
public:
  M1A       board;				// e8
  MAYMATRIX matrix;				// 7f3030

  __fastcall TM1A(TCanvasPanel *ACanvas, String AGame, String AGamePath,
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
  virtual Byte __fastcall CoinCode(Byte value);
  virtual bool __fastcall Getbc(int value);
};
//---------------------------------------------------------------------------
#endif
