//---------------------------------------------------------------------------
//	ace1.h
//
//	ACE System 1
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef ace1H
#define ace1H

#include "z80.h"
#include "debugr.h"
#include "systembase.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "ppi8255.h"
#include "alpha.h"
#include "BFMAlpha.h"
#include "rs232.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class ACE_SYS1 : public z80cpu, public debugr	// 7ec36c bytes hex
{
public:
  led           seg7;			// 7813e4
  reels         reel;			// 799bfc
  meters        meter;			// 79df84
  lamps         lamp;			// 79dfa0
  triacs        triac;			// 7c043c
  ay8910        gi;				// 7c048c
  PPI8255       ppi24;			// 7c05a8	display and lamps
  PPI8255       ppi25;			// 7c05bf	reels, meters and alpha display
  PPI8255       ppi37;			// 7c05d6	inputs
  alpha         display;		// 7c05f0
  BFMalpha      bfm_display;	// 7d1fe0	on the same lines
  rs232         serial;			// 7e39d8
  datapak       pak;			// 7e39f8
  int           refresh;		// 7e3b44
  int           strobe;			// 7e3b48
  bool          nmi;			// 7e3b4c
  bool          irq;			// 7e3b4d
  int           nmicnt;			// 7e3b50
  int           irqcnt;			// 7e3b54
  int           update_count;	// 7e3b58
  Byte          new_strobe;		// 7e3b5c	no digit written yet
  Byte          old_triacs;		// 7e3b5d
  Byte          old_meters;		// 7e3b5e
  Byte          next_digit;		// 7e3b5f	written while no strobe is active
  Byte          has_digit;		// 7e3b60
  Byte          next_lamps;		// 7e3b61
  Byte          has_lamps;		// 7e3b62
  Byte          serial_line;	// 7e3b63
  int           serial_time;	// 7e3b64	last change
  int           strobe_time;	// 7e3b68
  Byte          memory[0x8000];	// 7e3b6c
  Byte          ram[0x800];		// 7ebb6c

  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual int  __fastcall Z80_Interrupt(void);				// 1c
  virtual int  execute(void);								// 20
  virtual int  getmemory(unsigned int address, int space, int page);	// 24
  virtual int  getpc(void);									// 28
  virtual void setmemory(int address, Byte value, int space);	// 2c
  virtual int  getstack(void);								// 30
  virtual int  getstacktop(void);							// 34
  virtual int  memory_size(Byte space);						// 38
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 3c
  virtual void hard_reset(Byte mode);						// 40
  virtual void ClearRAM(void);								// 44
  virtual void trace_text(const trace_t *ptr, char *text);	// 48

protected:
  Byte read_reels(void);
  void write_display(Word address, Byte value);
  void write_outputs(Word address, Byte value);
  void write_extender(void);
};
//---------------------------------------------------------------------------

class TACE_SYS1 : public TSystem	// 7ec458 bytes hex
{
public:
  ACE_SYS1 board;				// e8

  __fastcall TACE_SYS1(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
  virtual void __fastcall ClearRAM(void);
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
