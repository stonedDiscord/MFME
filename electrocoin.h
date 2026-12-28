//---------------------------------------------------------------------------
//	electrocoin.h
//
//	Electrocoin
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef electrocoinH
#define electrocoinH

#include "z80.h"
#include "debugr.h"
#include "systembase.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "i8251.h"
#include "datapak.h"
#include "jpmhopper.h"
#include "ecoinsnd.h"
//---------------------------------------------------------------------------

class ECOIN : public z80cpu, public debugr	// 7d27a0 bytes hex
{
public:
  led           seg7;			// 7813e4
  lamps         lamp;			// 799bfc
  meters        meter;			// 7bc098
  triacs        triac;			// 7bc0b4
  reels         reel;			// 7bc104
  i8251         serial;			// 7c048c	security chip and data logger
  datapak       pak;			// 7c04d0
  jpmhopper     hopper1;		// 7c061c
  jpmhopper     hopper2;		// 7c0634
  bool          irq;			// 7c064c
  bool          nmi;			// 7c064d
  bool          innmi;			// 7c064e
  bool          inirq;			// 7c064f
  int           irq_phase;		// 7c0650	selects one of two vectors
  int           irqcnt;			// 7c0654
  int           triac_delay;	// 7c0658	until old_triacs is used
  Byte          old_meters;		// 7c065c
  Byte          old_triacs;		// 7c065d
  Byte          segments2;		// 7c065e	of the digits from 4 on
  Byte          segments1;		// 7c065f
  Byte          replies;		// 7c0660	to the security command be
  Byte          unk7c0661;
  Byte          digit;			// 7c0662	1 to 4, 0 = none
  Byte          security_state;	// 7c0663
  Byte          security;		// 7c0664	code sent by the security chip
  int           watchdog;		// 7c0668
  int           hopper_timer;	// 7c066c
  int           security_time;	// 7c0670	until the code is saved
  int           meter_count;	// 7c0674
  Byte          segment_map[0x100];	// 7c0678
  Byte          latch[0x20];	// 7c0778	last value of each output port
  Byte          memory[0x10000];	// 7c0798
  Byte          ram[0x2000];	// 7d0798
  TSystem      *parent;			// 7d2798
  ECOINSND     *sound;			// 7d279c

  ECOIN();
  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual void __fastcall Z80_Reti(void);					// 14
  virtual void __fastcall Z80_Retn(void);					// 18
  virtual int  __fastcall Z80_Interrupt(void);				// 1c
  virtual int  execute(void);								// 20
  virtual void hard_reset(Byte mode);						// 24
  virtual int  getstack(void);								// 28
  virtual int  getstacktop(void);							// 2c
  virtual int  getmemory(unsigned int address, int space, int page);	// 30
  virtual int  getpc(void);									// 34
  virtual int  memory_size(Byte space);						// 38
  virtual void setmemory(int address, Byte value, int space);	// 3c
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 40
  virtual void trace_text(const trace_t *ptr, char *text);	// 44
  virtual void ClearRAM(void);								// 48

  void __fastcall pak_transmit(Byte data);

protected:
  void update_hoppers(void);
  void security_command(Byte data);
  void security_sequence(Byte data);
};
//---------------------------------------------------------------------------

class TElectrocoin : public TSystem	// f58264 bytes hex
{
public:
  ECOIN    board;				// e8
  ECOINSND sound;				// 7d2888

  __fastcall TElectrocoin(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                          TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual bool __fastcall HasTwoProcessors(void);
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
