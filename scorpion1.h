//---------------------------------------------------------------------------
//	scorpion1.h
//
//	BFM Scorpion 1
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef scorpion1H
#define scorpion1H

#include "mc6809.h"
#include "debugr.h"
#include "systembase.h"
#include "BFMAlpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "Mc6850.h"
#include "datapak.h"
#include "serlatch.h"
#include "dotmatrix.h"
//---------------------------------------------------------------------------
class TSCORPION1;

class SCORPION1 : public mc6809, public debugr	// 7f57cc bytes hex
{
public:
  BFMalpha     display;			// 78103c
  BFMalpha     display2;		// 792a34	drives seven segments
  reels        reel;			// 7a442c
  meters       meter;			// 7a87b4
  lamps        lamp;			// 7a87d0
  led          seg7;			// 7cac6c
  triacs       triac;			// 7e3484
  ay8910       gi;				// 7e34d4	port A: payout triacs, volume override, lamp supply
  mc6850       acia;			// 7e35f0
  datapak      pak;				// 7e3620
  Byte         page;			// 7e376c
  Byte         serial_latch_out;	// 7e376d	alpha data, coin inhibits
  bool         busy;			// 7e376e	a sample was started
  int          tune;			// 7e3770
  int          watchdog;		// 7e3774	in units of 1000 instructions
  int          refresh;			// 7e3778
  int          irq_timer;		// 7e377c
  int          irq_time;		// 7e3780	how long the interrupt has been on
  int          strobe;			// 7e3784	bit 3 enables the lamps
  int          strobe2;			// 7e3788
  int          column;			// 7e378c	of the lamps and inputs
  int          column2;			// 7e3790
  int          locks;			// 7e3794	outputs that wait for their key, 'B', 'F' or 'M'
  int          page_base;		// 7e3798
  int          sense_timer;		// 7e379c	until the payout sense changes
  bool         sense_on;		// 7e37a0
  int          dim_timer;		// 7e37a4
  Byte         sense;			// 7e37a8	number of the payout triac
  bool         irq;				// 7e37a9
  bool         firq;			// 7e37aa	a meter is on
  Byte         irq_status;		// 7e37ab
  Byte         unk7e37ac;
  Byte         triac_enable;	// 7e37ad
  Byte         sound_latch;		// 7e37ae
  Byte         sound_bank;		// 7e37af
  Byte         meter_latch;		// 7e37b0	bit 7 clocks the second alpha chip
  Byte         unk7e37b1[3];
  Byte         memory[0x10000];	// 7e37b4
  Byte         ram[0x2000];		// 7f37b4
  bool         has_matrix;		// 7f57b4
  serial_latch matrix_latch;	// 7f57b8
  TSCORPION1  *parent;			// 7f57c8

  SCORPION1();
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
  void __fastcall sample_done(int channel);

protected:
  Byte triac_lines(void);
  bool update_segments(void);
};
//---------------------------------------------------------------------------

class TSCORPION1 : public TSystem	// f899ec bytes hex
{
public:
  SCORPION1 board;				// e8
  DOTMATRIX matrix;				// 7f58b4

  __fastcall TSCORPION1(TCanvasPanel *ACanvas, String AGame, String AGamePath,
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
};
//---------------------------------------------------------------------------
#endif
