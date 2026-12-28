//---------------------------------------------------------------------------
//	sys80.h
//
//	JPM System 80
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef sys80H
#define sys80H

#include "tms99xx.h"
#include "debugr.h"
#include "systembase.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "led.h"
#include "triac.h"
#include "ay8910.h"
#include "tms9902.h"
#include "jpmhopper.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class SYS80 : public tms99xx, public debugr		// 7d1300 bytes hex
{
public:
  reels       reel;				// 780ee0
  meters      meter;			// 785268
  lamps       lamp;				// 785284
  led         seg7;				// 7a7720
  triacs      triac;			// 7bff38
  ay8910      gi;				// 7bff88
  TMS9902     duart1;			// 7c00a4
  jpmhopper   hopper;			// 7c013c
  datapak     pak;				// 7c0154
  Word        reelport;			// 7c02a0
  Byte        soundport;		// 7c02a2
  Byte        segments;			// 7c02a3
  Byte        bcd;				// 7c02a4
  int         timer1;			// 7c02a8	cycles until the next interrupt
  int         timer2;			// 7c02ac
  Byte        lev1_int;			// 7c02b0	enabled
  Byte        lev2_int;			// 7c02b1
  Byte        int_pending;		// 7c02b2	1 = timer1, 2 = timer2, 4 = duart
  Byte        io_enable;		// 7c02b3
  Word        tones[2];			// 7c02b4
  Byte        hopper_motor;		// 7c02b8
  int         unk7c02bc;
  int         unk7c02c0;
  Byte        rom[0x10000];		// 7c02c4
  Byte        ram[0x1000];		// 7d02c4	3000 - 3fff, the program only sees 3800 - 3fff
  Word        old_reelport;		// 7d12c4
  Byte        sound_bc1;		// 7d12c6
  Byte        sound_bc2;		// 7d12c7
  Byte        sound_bdir;		// 7d12c8
  Byte        page;				// 7d12c9	of a 16K program
  Byte        watchdog;			// 7d12ca
  Word        meter_port;		// 7d12cc
  Word        old_meter_port;	// 7d12ce
  Byte        triac_port;		// 7d12d0
  Byte        old_triac_port;	// 7d12d1
  int         unk7d12d4;
  int         unk7d12d8;
  int         hopper_timer;		// 7d12dc
  Byte        disp_data[0x10];	// 7d12e0	80 = low, two lines for each display
  Byte        disp_shift[0x10];	// 7d12f0

  SYS80();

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
  virtual int  getpage(void);								// 30
  virtual int  memory_size(Byte space);						// 34
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 38
  virtual void hard_reset(Byte mode);						// 3c
  virtual void ClearRAM(void);								// 40
  virtual void trace_text(const trace_t *ptr, char *text);	// 44

  void __fastcall transmit(Byte data);

protected:
  int  rom_address(Word address, Byte page);
  void write_output(Word address, Byte value);
  void write_lamp(Word address, Byte value);
  void write_tone(int nbr, int synth_nbr, int level, Byte value);
};
//---------------------------------------------------------------------------

class TSYS80 : public TSystem		// 7d13ec bytes hex
{
public:
  SYS80 board;					// e8

  __fastcall TSYS80(TCanvasPanel *ACanvas, String AGame, String AGamePath,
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
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
