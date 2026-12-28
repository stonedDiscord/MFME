//---------------------------------------------------------------------------
//	sys85.h
//
//	Bellfruit System 85, a 6809 with an 8279 for keys and lamps
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef sys85H
#define sys85H

#include "mc6809.h"
#include "debugr.h"
#include "systembase.h"
#include "BFMAlpha.h"
#include "alpha.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "mc6850.h"
#include "I8279.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class SYS85 : public mc6809, public debugr	// 7dcf94 bytes hex
{
public:
  BFMalpha      bfm_display;	// 78103c
  alpha         display;		// 792a34	on the same lines
  reels         reel;			// 7a4424
  meters        meter;			// 7a87ac
  lamps         lamp;			// 7a87c8
  triacs        triac;			// 7cac64
  ay8910        gi;				// 7cacb4
  mc6850        acia;			// 7cadd0
  I8279         keys;			// 7cae00
  datapak       pak;			// 7cae30
  int           refresh;		// 7caf7c
  int           irq_timer;		// 7caf80
  int           run_timer;		// 7caf84
  bool          irq;			// 7caf88	from the timer
  bool          firq;			// 7caf89	a meter has been pulsed
  Byte          triacs_on;		// 7caf8a
  Byte          output;			// 7caf8b	displays and coin inhibits
  Byte          inhibits;		// 7caf8c
  Byte          irq_seen;		// 7caf8d
  Byte          unk7caf8e[2];
  Byte          memory[0x10000];	// 7caf90
  Byte          ram[0x2000];	// 7daf90
  int           unk7dcf90;

  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int space, int page);	// 44
  virtual int  getpc(void);								// 48
  virtual void setmemory(int address, Byte value, int space);	// 4c
  virtual int  memory_size(Byte space);					// 50
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 54
  virtual void hard_reset(Byte mode);					// 58
  virtual void ClearRAM(void);							// 5c
  virtual void trace_text(const trace_t *ptr, char *text);	// 60

  void __fastcall transmit(Byte data);
  Byte __fastcall read_keys(Byte column);

protected:
  Byte read_io(Word address);
  void write_io(Word address, Byte value);
  void write_output(Byte value);
  void write_reels(Byte value, Byte nbr);
  void write_triacs(void);
};
//---------------------------------------------------------------------------

class TSYS85 : public TSystem	// 7dd07c bytes hex
{
public:
  SYS85 board;					// e8

  __fastcall TSYS85(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual void __fastcall InitReels(bool state);
  virtual bool __fastcall Getbc(int value);
};
//---------------------------------------------------------------------------
#endif
