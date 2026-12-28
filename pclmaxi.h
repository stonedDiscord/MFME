//---------------------------------------------------------------------------
//	pclmaxi.h
//
//	PCL Maxi
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef pclmaxiH
#define pclmaxiH

#include "scmp.h"
#include "debugr.h"
#include "systembase.h"
#include "led.h"
#include "reels.h"
#include "lamp.h"
#include "triac.h"
#include "meter.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class PCLMAXI : public scmp, public debugr	// 7d05d8 bytes hex
{
public:
  led          seg7;			// 781048
  reels        reel;			// 799860
  lamps        lamp;			// 79dbe8
  triacs       triac;			// 7c0084
  meters       meter;			// 7c00d4
  datapak      pak;				// 7c00f0
  Byte         column;			// 7c023c
  Byte         memory[0x10000];	// 7c023d	the program is in the first 4K
  Byte         ram[0x100];		// 7d023d
  Byte         nvram[0x40];		// 7d033d
  Byte         strobes[0x40];	// 7d037d	input column for each strobe pattern
  Byte         optos[0xf0];		// 7d03bd	code read from each half step of a reel
  Byte         outputs[11];		// 7d04ad	6 latches, then 5 more for lamps
  float        periods[0x40];	// 7d04b8	of the sound for each pattern of the resistors
  int          mains_timer;		// 7d05b8
  int          irq_timer;		// 7d05bc
  bool         button;			// 7d05c0	one of the first six inputs is on
  bool         irq;				// 7d05c1
  Byte         sound_latch;		// 7d05c2
  Byte         sound_latch2;	// 7d05c3
  Byte         mains;			// 7d05c4	bit 6 of the inputs
  Byte         unk7d05c5;		// also added to the inputs
  int          sound_timer;		// 7d05c8
  int          sound_period;	// 7d05cc
  Byte         level;			// 7d05d0
  Word         triac_lines;		// 7d05d2
  Word         meter_lines;		// 7d05d4

  PCLMAXI();
  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual void __fastcall serial_out(Byte level);		// 40
  virtual bool __fastcall serial_in(void);				// 44
  virtual void __fastcall halt(Byte level);				// 48
  virtual bool __fastcall sense_a(void);				// 4c
  virtual bool __fastcall sense_b(void);				// 50
  virtual void __fastcall flags_out(Byte flags);		// 54
  virtual int  execute(void);							// 58
  virtual int  getmemory(unsigned int address, int space, int page);	// 5c
  virtual int  getpc(void);								// 60
  virtual void setmemory(int address, Byte value, int space);	// 64
  virtual int  memory_size(Byte space);					// 68
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 6c
  virtual void hard_reset(Byte mode);					// 70
  virtual void ClearRAM(void);							// 74
  virtual void trace_text(const trace_t *ptr, char *text);	// 78
};
//---------------------------------------------------------------------------

class TPCLMAXI : public TSystem	// 7d06c4 bytes hex
{
public:
  PCLMAXI board;				// e8

  __fastcall TPCLMAXI(TCanvasPanel *ACanvas, String AGame, String AGamePath,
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
};
//---------------------------------------------------------------------------
#endif
