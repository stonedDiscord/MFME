//---------------------------------------------------------------------------
//	blackbox.h
//
//	Black Box, a 6800 with solenoid or stepper reels
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef blackboxH
#define blackboxH

#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "mc6850.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "led.h"
//---------------------------------------------------------------------------

class BLACKBOX : public mc6800, public debugr	// 7d01b0 bytes hex
{
public:
  mc6821        pia;			// 781030
  mc6850        acia;			// 781054
  led           seg7;			// 781084
  reels         reel;			// 79989c
  meters        meter;			// 79dc24
  lamps         lamp;			// 79dc40
  triacs        triac;			// 7c00dc
  int           refresh;		// 7c012c
  int           irq_timer;		// 7c0130
  int           nmi_timer;		// 7c0134
  int           motor_timer;		// 7c0138
  int           tone_timer;		// 7c013c	until the output changes
  int           tone_period;	// 7c0140	half a period, 0 = silent
  Byte          line;			// 7c0144	addressed output of the latches
  Byte          line_set;		// 7c0145	its bit if it is turned on
  Byte          line_mask;		// 7c0146	its bit
  Byte          line_data;		// 7c0147	0 or 1
  Byte          nibble;			// 7c0148	for the digits
  Byte          unk7c0149;
  Byte          triacs1;		// 7c014a
  Byte          triacs2;		// 7c014b	solenoid reels in the low nibble
  Byte          lamps3;			// 7c014c	and meters
  Byte          lamps1;			// 7c014d
  Byte          lamps2;			// 7c014e
  Byte          select;			// 7c014f	input multiplexer and two lamps
  Byte          reel_lines;		// 7c0150
  short         tone_level;		// 7c0152
  Byte          memory[0x10000];	// 7c0154	RAM at the start
  Byte          nvram[0x40];	// 7d0154	four bits wide
  Byte          digits[5];		// 7d0194
  Byte          tone;			// 7d0199
  Byte          nvram_address;	// 7d019a
  int           effect_timer;	// 7d019c
  int           effect_triacs;	// 7d01a0	turned on lately with a short sound
  int           run_timer;		// 7d01a4
  Word          triac_lines;	// 7d01a8
  int           unk7d01ac;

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
  bool latch(Byte &port);
  void write_line(Word address);
  void write_pia(Word address, Byte value);
  void write_triacs1(void);
  void write_triacs2(void);
  void lamp_lines(Word data, int base, Byte nbr);
  void digit(int position, int number);
};
//---------------------------------------------------------------------------

class TBLACKBOX : public TSystem	// 7d0298 bytes hex
{
public:
  BLACKBOX board;				// e8

  __fastcall TBLACKBOX(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
