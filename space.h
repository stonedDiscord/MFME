//---------------------------------------------------------------------------
//	space.h
//
//	ACE Space system
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef spaceH
#define spaceH

#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "mc6821.h"
#include "alpha.h"
#include "ay8910.h"
#include "acereels.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "led.h"
#include "datapak.h"
#include "hopper.h"

#define SPACE_FRAMES 16
//---------------------------------------------------------------------------

class SPACE : public mc6303, public debugr	// 7e51d8 bytes hex
{
public:
  alpha         display;		// 7811a0
  mc6821        pia;			// 792b90
  ay8910        gi1;			// 792bb4
  ay8910        gi2;			// 792cd0
  ace_reels     drives;			// 792dec
  reels         reel;			// 792ecc
  meters        meter;			// 797254
  lamps         lamp;			// 797270
  triacs        triac;			// 7b970c
  led           seg7;			// 7b975c
  datapak       pak;			// 7d1f74
  hopper        hopper1;		// 7d20c0
  hopper        hopper2;		// 7d2100
  int           refresh;		// 7d2140
  int           slow_timer;		// 7d2144	interrupt 2, serial dongle
  int           nmi_timer;		// 7d2148
  Byte          psg_data;		// 7d214c	port 6
  bool          nmi;			// 7d214d
  bool          nmi_flag;		// 7d214e
  bool          irq2;			// 7d214f
  bool          nmi_enable;		// 7d2150
  Byte          shifts;			// 7d2151
  Word          out1;			// 7d2152	shift registers for the outputs
  Word          out2;			// 7d2154
  Word          old_out1;		// 7d2156
  Word          old_out2;		// 7d2158
  Word          in1;			// 7d215a	and for the inputs
  Word          in2;			// 7d215c
  Byte          in3;			// 7d215e
  Byte          column;			// 7d215f	lamps
  Byte          lamp_high;		// 7d2160
  Byte          lamp_low;		// 7d2161
  int           frame_timer;	// 7d2164	until the display memory is shown
  bool          has_command;	// 7d2168	of the auxiliary board
  Byte          command;		// 7d2169
  Byte          command_reply;	// 7d216a
  int           last_tune;		// 7d216c
  int           tune[2];		// 7d2170
  int           unk7d2178;
  int           unk7d217c;
  int           unk7d2180;
  Byte          unk7d2184;
  bool          ram_enable;		// 7d2185
  Byte          phrase;			// 7d2186
  Byte          sample_ready;	// 7d2187
  Byte          sample_quiet;	// 7d2188
  bool          starting[2];	// 7d2189	a sample waits for its start
  int           ready_timer;	// 7d218c
  Byte          lamp_config;	// 7d2190
  Byte          old_reels;		// 7d2191
  Byte          display_data;	// 7d2192
  Byte          extender_data;	// 7d2193
  int           watchdog;		// 7d2194
  int           column_time;	// 7d2198
  bool          second_lamps;	// 7d219c
  bool          first_lamps;	// 7d219d
  int           blank_time;		// 7d21a0
  int           start_timer[2];	// 7d21a4
  Byte          memory[0x10000];	// 7d21ac
  Byte          ram[0x2000];	// 7e21ac
  int           dongle_state;	// 7e41ac	serial dongle
  Byte          dongle_out;		// 7e41b0
  Byte          dongle_pos;		// 7e41b1
  Byte          dongle_sum;		// 7e41b2
  Byte          dongle_data;	// 7e41b3
  Byte          dongle_parity;	// 7e41b4
  Byte          test_switch;	// 7e41b5
  int           hopper_timer;	// 7e41b8
  Byte          frames[SPACE_FRAMES][0x100];	// 7e41bc
  int           frame_out;		// 7e51bc
  int           frame_in;		// 7e51c0
  Byte          digits[16];		// 7e51c4	shown for the characters of the display

  SPACE();
  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual void __fastcall writeport(int port, Byte value, Byte changed);	// 2c
  virtual Byte __fastcall readport(int port);			// 30
  virtual void __fastcall writeinternal(int addr, Byte value);	// 40
  virtual Byte __fastcall readinternal(int addr, Byte value);	// 44
  virtual int  execute(void);							// 48
  virtual int  getmemory(unsigned int address, int space, int page);	// 4c
  virtual int  getpc(void);								// 50
  virtual void setmemory(int address, Byte value, int space);	// 54
  virtual int  getstack(void);							// 58
  virtual int  getstacktop(void);						// 5c
  virtual int  memory_size(Byte space);					// 60
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 64
  virtual void hard_reset(Byte mode);					// 68
  virtual void ClearRAM(void);							// 6c
  virtual void trace_text(const trace_t *ptr, char *text);	// 70
  void __fastcall sample_done(int tag);

protected:
  void clock_dongle(void);
  void dongle_bit(Byte bit);
  void latch_ports(void);
  void write_serial(Byte value);
  void show_digits(void);
  void write_lamps(void);
};
//---------------------------------------------------------------------------

class TSPACE : public TSystem		// 7e52c0 bytes hex
{
public:
  SPACE board;					// e8

  __fastcall TSPACE(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
};
//---------------------------------------------------------------------------
#endif
