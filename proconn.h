//---------------------------------------------------------------------------
//	proconn.h
//
//	Project's PC90, PC92 and PC Plus boards
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef ProconnH
#define ProconnH

#include "z80.h"
#include "z80support.h"
#include "debugr.h"
#include "systembase.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ay8910.h"
#include "hopper.h"
#include "datapak.h"
//---------------------------------------------------------------------------

// Text display with two lines of 40 characters on a serial line
class proconn_lcd				// 5c bytes hex
{
public:
  int   position;				// 00
  bool  escape;					// 04	a command follows
  Byte  command;				// 05
  Byte  arguments;				// 06	still to come
  Byte  text[80];				// 07
  Byte  unk57;
  Byte  unk58;

  proconn_lcd();
  void reset(void);
  bool write(Byte data);
};
//---------------------------------------------------------------------------

class Proconn : public z80cpu, public debugr	// 7e2d10 bytes hex
{
public:
  int           unk7813e4;		// 7813e4	not used
  led           seg7;			// 7813e8
  alpha         display;		// 799c00
  proconn_lcd   lcd;			// 7ab5f0
  reels         reel;			// 7ab64c
  meters        meter;			// 7af9d4
  lamps         lamp;			// 7af9f0
  triacs        triac;			// 7d1e8c
  ay8910        gi;				// 7d1edc	the ports drive meters, hoppers and reel 5
  Z80PIO        pio1;			// 7d1ff8	switches, reels 1 and 2
  Z80PIO        pio2;			// 7d2060	display, reels 3 and 4
  Z80PIO        pio3;			// 7d20c8	strobe, optos
  Z80PIO        pio4;			// 7d2130	triacs, seven segments
  Z80PIO        pio5;			// 7d2198	lamps
  Z80CTC        ctc;			// 7d2200
  Z80SIO        sio;			// 7d2284	datapak and LCD
  hopper        hopper1;		// 7d2304
  hopper        hopper2;		// 7d2344
  datapak       pak;			// 7d2384
  int           meter_count1;	// 7d24d0
  int           meter_count2;	// 7d24d4
  int           meter_count3;	// 7d24d8
  int           strobe;			// 7d24dc
  bool          speech_busy;	// 7d24e0
  int           speech_port;	// 7d24e4
  Byte          phrase;			// 7d24e8
  Byte          phrase_latch;	// 7d24e9
  Byte          old_reels[4];	// 7d24ea
  int           reel_delay;		// 7d24f0
  int           hopper_timer;	// 7d24f4
  int           speech_time;	// 7d24f8
  int           speech_delay;	// 7d24fc
  int           note_state;		// 7d2500	note being taken in
  int           note_timer;		// 7d2504
  bool          note_enable;	// 7d2508
  bool          note_pressed;	// 7d2509
  int           note_time;		// 7d250c	depends on the value of the note
  Byte          memory[0x10000];	// 7d2510
  Byte          ram[0x800];		// 7e2510

  Proconn();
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
  void show_note(Word lamps, Byte nbr);
  void update_note(int time);
  void update_reels(void);
  void read_switches(void);
  void write_speech(Byte value);
  void write_ports(void);
};
//---------------------------------------------------------------------------

class TProconn : public TSystem	// 7e2dfc bytes hex
{
public:
  Proconn board;				// e8

  __fastcall TProconn(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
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
  virtual bool __fastcall Geta0(TObject *item, int value);
};
//---------------------------------------------------------------------------
#endif
