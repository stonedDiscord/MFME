//---------------------------------------------------------------------------
//	mpu3.h
//
//	Barcrest MPU 3
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mpu3H
#define mpu3H

#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "mc6840.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ls138.h"
//---------------------------------------------------------------------------

class MPU3 : public mc6800, public debugr
{
public:
  mc6821        pia1;			// 781030
  mc6821        pia2;			// 781054
  mc6821        pia3;			// 781078
  mc6821        pia4;			// 78109c
  mc6840        ptm;			// 7810c0
  alpha         display;		// 7811a0
  led           seg7;			// 792b90
  reels         reel;			// 7ab3a8
  meters        meter;			// 7af730
  lamps         lamp;			// 7af74c
  triacs        triac;			// 7d1be8
  ls138         decoder;		// 7d1c38	matrix column
  int           unk7d1c48;
  int           refresh;		// 7d1c4c
  Byte          dongle_count;	// 7d1c50	security device on the AUX 2 connector
  Byte          dongle_out;		// 7d1c51
  Byte          dongle_data;	// 7d1c52
  Byte          segment_map[0x100];		// 7d1c53	wiring of the seven segments
  Byte          segment_map2[0x100];	// 7d1d53	when they are on the AUX 1 connector
  Byte          dip_map[0x40];	// 7d1e53
  Word          speaker;		// 7d1e94
  int           mains_timer;	// 7d1e98	until the next zero crossing change
  Byte          mains;			// 7d1e9c
  int           pulse_timer;	// 7d1ea0	pulse for the interrupt timer
  bool          pulse;			// 7d1ea4
  Byte          pia3_high;		// 7d1ea5
  Byte          unk7d1ea6[2];
  Byte          memory[0x10000];	// 7d1ea8
  Byte          unk7e1ea8[4];

  MPU3();
  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int page, int space);	// 44
  virtual int  getpc(void);								// 48
  virtual void setmemory(int address, Byte value, int space);	// 4c
  virtual int  memory_size(Byte space);					// 50
  virtual int  disasm(int pc, char *buff, int page, char **labels);	// 54
  virtual void hard_reset(Byte mode);					// 58
  virtual void ClearRAM(void);							// 5c
protected:
  void write_triacs(void);
  void column_changed(void);
};
//---------------------------------------------------------------------------

class TMPU3 : public TSystem
{
public:
  MPU3 board;					// e8

  __fastcall TMPU3(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
