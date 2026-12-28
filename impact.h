//---------------------------------------------------------------------------
//	impact.h
//
//	JPM Impact
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef impactH
#define impactH

#include "m68kcpu.h"
#include "debugr.h"
#include "systembase.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "scn68681.h"
#include "ppi8255.h"
#include "jpmhopper.h"
#include "datapak.h"
#include "ssp.h"
#include "sec.h"
//---------------------------------------------------------------------------

class IMPACT : public mc68000, public debugr
{
public:
  alpha         display;		// 900ee8
  led           seg7;			// 9128d8
  reels         reel;			// 92b0f0
  meters        meter;			// 92f478
  lamps         lamp;			// 92f494
  triacs        triac;			// 951930
  scn68681      duart;			// 951980
  scn68681      duart2;			// 951ae8
  jpmhopper     hopper1;		// 951c50
  jpmhopper     hopper2;		// 951c68
  PPI8255       ppi;			// 951c80
  datapak       pak;			// 951c98
  ssp           notes;			// 951de4
  SEC           sec;			// 951f64
  int           column;			// 952004	of the lamps and segments
  int           refresh;		// 952008	until the inhibits are shown
  int           meter_count;	// 95200c	until the meters are updated
  int           hopper_timer;	// 952010
  int           unk952014;
  Byte          sound_latch;	// 952018
  int           sound_wait;		// 95201c	cycles until the sample starts
  int           volume;			// 952020
  int           volume_steps;	// 952024	between both ends of the volume control
  bool          volume_known;	// 952028	volume_steps is final
  int           volume_dir;		// 95202c	of the last step
  Word          status;			// 952030
  Word          pay_latch;		// 952032	payout slides, enable, meters or SEC
  bool          busy;			// 952034
  Byte          tune;			// 952035
  Byte          page;			// 952036
  Byte          payen;			// 952037
  Byte          payslide;		// 952038
  Byte          level;			// 952039	of the lamps
  Byte          levels[16];		// 95203a	brightness of each column
  Byte          inhibits;		// 95204a
  Word          lamp_data;		// 95204c
  Byte          unk95204e[2];
  Byte          rom[0x100000];	// 952050
  Byte          ram[0x10000];	// a52050
  Byte          segments;		// a62050
  int           unka62054;

  IMPACT();

  virtual uint8  m68k_read_immediate_8(uint address);		// 04
  virtual uint16 m68k_read_immediate_16(uint address);		// 08
  virtual uint   m68k_read_immediate_32(uint address);		// 0c
  virtual uint16 m68k_read_instruction(uint address);		// 10
  virtual void m68k_write_memory_8(uint address, uint8 value);		// 14
  virtual void m68k_write_memory_16(uint address, uint16 value);	// 18
  virtual void m68k_write_memory_32(uint address, uint value);		// 1c
  virtual uint8  m68k_read_memory_8(uint address);			// 20
  virtual uint16 m68k_read_memory_16(uint address);			// 24
  virtual uint   m68k_read_memory_32(uint address);			// 28
  virtual void reset_peripherals(void);						// a8
  virtual int  execute(void);								// b4
  virtual int  getmemory(unsigned int address, int space, int page);	// b8
  virtual int  getpc(void);									// bc
  virtual void setmemory(int address, Byte value, int space);	// c0
  virtual int  memory_size(Byte space);						// c4
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// c8
  virtual void hard_reset(Byte mode);						// cc
  virtual void ClearRAM(void);								// d0
  virtual void trace_text(const trace_t *ptr, char *text);	// d4

  void __fastcall duart_transmitA(Byte data);
  void __fastcall duart_transmitB(Byte data);
  void __fastcall duart2_transmitA(Byte data);
  void __fastcall duart2_transmitB(Byte data);
  void __fastcall pak_transmit(Byte data);
  void __fastcall notes_transmit(const Byte *data, Byte length);

protected:
  void reset_duarts(void);
  bool playing(void);
  void write_sound(Byte value);
  void write_volume(Byte value);
  void write_lamps(uint address, Byte value);
  void write_payout(Word value);
  void enable_hoppers(Byte mask1, Byte mask2, Byte test);
  Byte read_inputs(uint offset);
  void show_byte(const char *text, uint address, uint value);
};
//---------------------------------------------------------------------------

class TIMPACT : public TSystem
{
friend class IMPACT;
public:
  IMPACT board;					// e8

  __fastcall TIMPACT(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                     TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateStatus(void);
  virtual void __fastcall UpdateDisplay(void);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall UpdateSEC(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
  virtual void __fastcall InsertNote(int value);
  virtual bool __fastcall Get9c(int value);
  virtual Byte __fastcall Geta4(void);
  virtual void __fastcall Seta8(int channel);
  virtual bool __fastcall Getbc(int value);
};
//---------------------------------------------------------------------------
#endif
