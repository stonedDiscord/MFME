//---------------------------------------------------------------------------
//	sys83.h
//
//	Bellfruit System 83, a 6800 with addressable latches
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef sys83H
#define sys83H

#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "alpha.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "led.h"
#include "triac.h"
#include "ay8910.h"
#include "mc6840.h"
#include "mc6850.h"
#include "datapak.h"
//---------------------------------------------------------------------------

class SYS83 : public mc6800, public debugr	// 7e267c bytes hex
{
public:
  alpha         display;		// 781030
  reels         reel;			// 792a20
  meters        meter;			// 796da8
  lamps         lamp;			// 796dc4
  led           seg7;			// 7b9260
  triacs        triac;			// 7d1a78
  ay8910        gi;				// 7d1ac8
  mc6840        ptm;			// 7d1be4
  mc6850        acia;			// 7d1cc4
  datapak       pak;			// 7d1cf4
  Byte          lamp_rows[13];	// 7d1e40	the last 8 are pairs of 16 lamps
  int           refresh;		// 7d1e50
  int           nmi_timer;		// 7d1e54
  Word          triac_lines;	// 7d1e58
  Byte          triacs1;		// 7d1e5a	bits 6 and 7
  Byte          triacs2;		// 7d1e5b
  int           meter_lines;	// 7d1e5c
  Byte          lamps_meters;	// 7d1e60	6 lamps and two meters
  Byte          lamps2;			// 7d1e61
  Byte          unk7d1e62[2];
  Byte          data;			// 7d1e64	for the displays, reels and latches
  Byte          line;			// 7d1e65	addressed output of the latches
  Byte          line_mask;		// 7d1e66	all others
  Byte          line_set;		// 7d1e67	its bit if it is turned on
  Byte          outputs;		// 7d1e68	0 = reset, 1 - 2 lamps, 3 = input, 6 - 7 triacs
  Byte          line2;			// 7d1e69	the same for the upper nibble
  Byte          line2_mask;		// 7d1e6a
  Byte          line2_set;		// 7d1e6b
  Word          tone;			// 7d1e6c	outputs of the first and third timer
  int           run_timer;		// 7d1e70
  int           display_busy;	// 7d1e74
  Byte          memory[0x10000];	// 7d1e78
  Byte          ram[0x800];		// 7e1e78
  int           unk7e2678;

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

protected:
  Byte read_io(Word address);
  void write_io(Word address, Byte value);
  void write_latch(Byte number, Word address, Byte value);
  void write_digits(Byte position);
  void write_reels(Byte nbr);
  void write_lamps(Word lines, int base, Byte nbr);
  void write_row(Byte row);
  void write_pair(Byte row, int base);
  void write_triacs(void);
  void write_meters(Byte lines);
  void bad_address(void);
  Byte latched(Byte value)  { return (Byte)((value & line_mask) | line_set); }
};
//---------------------------------------------------------------------------

class TSYS83 : public TSystem	// 7e2764 bytes hex
{
public:
  SYS83 board;					// e8

  __fastcall TSYS83(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
