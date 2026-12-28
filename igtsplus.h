//---------------------------------------------------------------------------
//	igtsplus.h
//
//	IGT S Plus
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef igtsplusH
#define igtsplusH

#include "mcs51.h"
#include "debugr.h"
#include "systembase.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "hopper.h"
#include "ay8910.h"
#include "ym2413.h"
#include "scn68681.h"
#include "led.h"
#include "e24c04.h"
//---------------------------------------------------------------------------

class IGTSPLUS : public i8052, public debugr	// 7dbd68 bytes hex
{
public:
  reels        reel;			// 781808
  meters       meter;			// 785b90
  lamps        lamp;			// 785bac
  triacs       triac;			// 7a8048
  hopper       coins;			// 7a8098
  ay8910       gi;				// 7a80d8	reads DIP1
  ym2413       fm;				// 7a81f4	not used
  scn68681     duart;			// 7a916c
  led          seg7;			// 7a92d4
  int          meter_timer;		// 7c1aec
  Byte         memory[0x10000];	// 7c1af0
  Byte         ram[0x2000];		// 7d1af0
  Byte         memory2[0x8000];	// 7d3af0	second ROM, only seen as data
  e24c04       eeprom;			// 7dbaf0
  Byte         unk7dbd30;
  Byte         meter_lines;		// 7dbd31
  int          scan_prescaler;	// 7dbd34	shift registers for lamps and inputs
  int          scan_timer;		// 7dbd38
  int          hopper_timer;	// 7dbd3c
  bool         unk7dbd40;		// port 3 bit 2
  bool         scan_ready;		// 7dbd41	port 3 bit 3, off when the next byte is wanted
  Byte         column;			// 7dbd42	of the inputs
  unsigned int outputs;			// 7dbd44	shifted in, 8 bits each time
  unsigned int old_outputs;		// 7dbd48
  Byte         port1;			// 7dbd4c	reel data, digit strobes
  Byte         unk7dbd4d;
  Byte         latch;			// 7dbd4e	next byte for outputs
  Byte         coin_step;		// 7dbd50	position of a coin in the optos
  int          coin_timer;		// 7dbd54	reads until the next step
  unsigned int toggled;			// 7dbd58	lamps that differ from the scan before
  unsigned int old_toggled;		// 7dbd5c
  unsigned int alarm;			// 7dbd60	outputs when bit 12 changed
  Byte         digit;			// 7dbd64
  Byte         digit_strobes;	// 7dbd65
  Byte         digit_value;		// 7dbd66
  bool         irq;				// 7dbd67

  IGTSPLUS();
  virtual Byte read_code(unsigned int address);			// 00
  virtual Byte read_port(int port);						// 04
  virtual void write_port(int port, Byte value);		// 08
  virtual Byte read_data(unsigned int address);			// 0c
  virtual void write_data(unsigned int address, Byte value);	// 10
  virtual void ram_read(int address, Byte value);		// 14
  virtual void ram_write(int address, Byte value);		// 18
  virtual int  execute(void);							// 28
  virtual int  getmemory(unsigned int address, int space, int page);	// 2c
  virtual int  getpc(void);								// 30
  virtual void setmemory(int address, Byte value, int space);	// 34
  virtual int  memory_size(Byte space);					// 38
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 3c
  virtual void hard_reset(Byte mode);					// 40
  virtual void ClearRAM(void);							// 44
  virtual void trace_text(const trace_t *ptr, char *text);	// 48

protected:
  void write_outputs(void);
};
//---------------------------------------------------------------------------

class TIGTSPlus : public TSystem	// 7dbe54 bytes hex
{
public:
  IGTSPLUS board;				// e8

  __fastcall TIGTSPlus(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                       TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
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
