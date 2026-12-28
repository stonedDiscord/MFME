//---------------------------------------------------------------------------
//	mmm.h
//
//	Maygay MMM, a Z80 with all of its hardware on the ports
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mmmH
#define mmmH

#include "z80.h"
#include "z80support.h"
#include "debugr.h"
#include "systembase.h"
#include "led.h"
#include "reels.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class MMM : public z80cpu, public debugr	// 7d08d8 bytes hex
{
public:
  led           seg7;			// 7813e4
  reels         reel;			// 799bfc
  lamps         lamp;			// 79df84
  triacs        triac;			// 7c0420
  ay8910        gi;				// 7c0470
  Z80CTC        ctc;			// 7c058c
  datapak       pak;			// 7c0610
  Byte          strobe;			// 7c075c	1 - 8, 0 = none
  int           in_service;		// 7c0760	interrupts without a RETI yet
  Word          triac_lines;	// 7c0764
  Word          old_triacs;		// 7c0766
  Byte          strobe_writes;	// 7c0768	writes that still belong to the strobe
  Word          ram_start;		// 7c076a	depends on the size of the ROMs
  Byte          serial_bits;	// 7c076c	still to come
  Byte          serial_data;	// 7c076d
  Byte          serial_line;	// 7c076e
  Byte          serial_ones;	// 7c076f	for the parity
  Byte          memory[0x10000];	// 7c0770
  Byte          strobe_number[0x100];	// 7d0770
  Byte          tabs[0x60];		// 7d0870	optos of a reel for each position
  Byte          output;			// 7d08d0	bit 6 of port 11

  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual void __fastcall Z80_Reti(void);					// 14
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
  void write_triacs(void);
  void write_serial(Byte line);
};
//---------------------------------------------------------------------------

class TMMM : public TSystem		// 7d09c0 bytes hex
{
public:
  MMM board;					// e8

  __fastcall TMMM(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
