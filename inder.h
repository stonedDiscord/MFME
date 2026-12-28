//---------------------------------------------------------------------------
//	inder.h
//
//	Inder, a Z80 with an SN76489 and two hoppers
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef inderH
#define inderH

#include "z80.h"
#include "debugr.h"
#include "systembase.h"
#include "led.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "sn76496.h"
#include "hopper.h"
//---------------------------------------------------------------------------

class INDER : public z80cpu, public debugr	// 7cc288 bytes hex
{
public:
  led           seg7;			// 7813e4
  meters        meter;			// 799bfc
  lamps         lamp;			// 799c18
  triacs        triac;			// 7bc0b4	not connected
  sn76496       sn;				// 7bc104
  hopper        hopper1;		// 7bc1f4
  hopper        hopper2;		// 7bc234
  int           irq_timer;		// 7bc274
  int           update_timer;	// 7bc278
  bool          irq;			// 7bc27c
  int           column;			// 7bc280	of the inputs
  Byte          memory[0x10000];	// 7bc284	RAM from 4000 to 44ff
  int           unk7cc284;

  INDER();
  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual int  __fastcall Z80_Interrupt(void);				// 1c
  virtual int  execute(void);								// 20
  virtual int  getmemory(unsigned int address, int space, int page);	// 24
  virtual int  getpc(void);									// 28
  virtual void setmemory(int address, Byte value, int space);	// 2c
  virtual int  memory_size(Byte space);						// 30
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 34
  virtual void hard_reset(Byte mode);						// 38
  virtual void ClearRAM(void);								// 3c
  virtual void trace_text(const trace_t *ptr, char *text);	// 40

protected:
  void write_output(Byte number, Byte value);
};
//---------------------------------------------------------------------------

class TInder : public TSystem	// 7cc370 bytes hex
{
public:
  INDER board;					// e8

  __fastcall TInder(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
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
