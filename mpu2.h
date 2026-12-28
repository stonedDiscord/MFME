//---------------------------------------------------------------------------
//	mpu2.h
//
//	Barcrest MPU 2
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mpu2H
#define mpu2H

#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "led.h"
//---------------------------------------------------------------------------

class MPU2 : public mc6800, public debugr	// 7d0180 bytes hex
{
public:
  mc6821        pia1;			// 781030	inputs, triacs
  mc6821        pia2;			// 781054	optos, lamps
  mc6821        pia3;			// 781078	lamps
  mc6821        pia4;			// 78109c	inputs, stepper reels
  led           seg7;			// 7810c0
  reels         reel;			// 7998d8
  triacs        triac;			// 79dc60
  lamps         lamp;			// 79dcb0
  int           triac_timer;	// 7c014c
  Byte          second_half;	// 7c0150	of the time between two NMIs
  int           half_timer;		// 7c0154
  Byte          coin_sensed;	// 7c0158
  int           coin_level;		// 7c015c	falls while a coin is in the mechanism
  int           solenoid_timer;	// 7c0160
  int           direction;		// 7c0164	of the solenoid reels
  Word          triac_lines;	// 7c0168
  int           nmi_timer;		// 7c016c
  Byte          coils;			// 7c0170	of the third stepper reel
  Byte          coil_timer;		// 7c0171
  Byte          relay;			// 7c0172	switches the lamps between two banks
  Word          unk7c0174;
  Byte          opto_reel;		// 7c0176	0 = none
  Byte          memory[0x10000];	// 7c0177
  Word          old_triacs;		// 7d0178
  int           unk7d017c;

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

protected:
  void set_coin_inputs(Byte lines, Byte value);
  void check_coin(int time);
  void lamp_lines(Word data, int base, Byte nbr);
  void relay_lamps(Byte data, int base, int bank1, int bank2, Byte nbr);
  void write_lamps1(void);
  void write_lamps2(void);
  void write_lamps3(void);
  void write_triacs(void);
  void coils_changed(void);
};
//---------------------------------------------------------------------------

class TMPU2 : public TSystem	// 7d0268 bytes hex
{
public:
  MPU2 board;					// e8

  __fastcall TMPU2(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
