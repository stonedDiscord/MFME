//---------------------------------------------------------------------------
//	mach2000.h
//
//	Mach 2000 with one processor (A) and with a second one for the reels (E)
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mach2000H
#define mach2000H
#include "mc6800.h"
#include "debugr.h"
#include "systembase.h"
#include "alpha.h"
#include "mc6821.h"
#include "ay8910.h"
#include "icm7170.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "led.h"
#include "datapak.h"

#define MACH_FRAMES 16
#define MACH_REELS  4

class TMACH2000E;
//---------------------------------------------------------------------------

// Lamps and the four reels, which take their commands from the serial port of
// the processor. Part of the boards in v20.1.
class mach_io						// 40 bytes hex
{
public:
  Byte    column;					// 00	lamps
  Byte    lamp_high;				// 01
  Byte    lamp_low;					// 02
  bool    receiving;				// 03	a command
  Byte    count;					// 04	nibbles of it, bytes when it is complete
  Byte    command[20];				// 05
  Byte    reply[23];				// 19	sum, header, data, sum
  Byte   *command_ptr;				// 30
  Byte    bytes_left;				// 34
  Byte   *reply_ptr;				// 38
  Byte    reply_left;				// 3c	nibbles
  Byte    unk3d;
  Byte    inhibits;					// 3e

  void start(void);
  bool receive(Byte value, reels *reel);
  Byte transmit(void);
  bool update(reels *reel, bool all);
  bool write_pia(mc6821 *pia, lamps *lamp, Word address, Byte value);
  Byte read_switches(void);

protected:
  void move(reels *reel, Byte nbr, int steps, int direction);
};
//---------------------------------------------------------------------------

class MACH2000A : public mc6303, public debugr	// 7e5054 bytes hex
{
public:
  alpha         display;		// 7811a0
  mc6821        pia;			// 792b90
  ay8910        gi1;			// 792bb4
  ay8910        gi2;			// 792cd0
  reels         reel;			// 792dec
  meters        meter;			// 797174
  lamps         lamp;			// 797190
  triacs        triac;			// 7b962c
  led           seg7;			// 7b967c
  datapak       pak;			// 7d1e94
  int           refresh;		// 7d1fe0
  int           irq2_timer;		// 7d1fe4
  int           nmi_timer;		// 7d1fe8
  Byte          psg_data;		// 7d1fec
  bool          nmi;			// 7d1fed
  bool          nmi_flag;		// 7d1fee
  bool          irq2;			// 7d1fef
  bool          nmi_enable;		// 7d1ff0
  int           unk7d1ff4;
  mach_io       io;				// 7d1ff8
  int           frame_timer;	// 7d2038	until the display memory is shown
  int           reel_timer;		// 7d203c
  int           serial_state;	// 7d2040	bit of the character for the data logger
  int           serial_timer;	// 7d2044
  Byte          serial_data;	// 7d2048
  Byte          serial_parity;	// 7d2049
  Byte          unk7d204a;
  Byte          old_meters;		// 7d204b
  Byte          memory[0x10000];	// 7d204c
  Byte          ram[0x2000];	// 7e204c
  Byte          frames[MACH_FRAMES][0x100];	// 7e404c
  int           frame_out;		// 7e504c
  int           frame_in;		// 7e5050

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
  virtual int  memory_size(Byte space);					// 58
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 5c
  virtual void hard_reset(Byte mode);					// 60
  virtual void ClearRAM(void);							// 64
  virtual void trace_text(const trace_t *ptr, char *text);	// 68

protected:
  void write_output(Word address, Byte value);
  void message(const char *text, Word address, Byte value);
  void clock_serial(int time);
};
//---------------------------------------------------------------------------

class TMACH2000A : public TSystem	// 7e5140 bytes hex
{
public:
  MACH2000A board;				// e8

  __fastcall TMACH2000A(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
  virtual bool __fastcall Getbc(int value);
};
//---------------------------------------------------------------------------

// Sound, meters, triacs and clock

class MACH2000E : public mc6303, public debugr	// 7aa5c0 bytes hex
{
public:
  ay8910        gi1;			// 7811a0
  ay8910        gi2;			// 7812bc
  meters        meter;			// 7813d8
  triacs        triac;			// 7813f4
  led           seg7;			// 781444
  ICM7170       rtc;			// 799c5c
  datapak       pak;			// 799c60
  int           refresh;		// 799dac
  int           irq2_timer;		// 799db0
  bool          irq2;			// 799db4
  Byte          expected;		// 799db5	compared with the inputs
  Byte          port5_in;		// 799db6	from the second processor
  Byte          ticks;			// 799db7
  Byte          tick_flag;		// 799db8
  Byte          psg_data;		// 799db9
  Byte          port6_in;		// 799dba	from the second processor
  Byte          old_meters;		// 799dbb
  Byte          memory[0x10000];	// 799dbc
  Byte          ram[0x800];		// 7a9dbc
  TMACH2000E   *parent;			// 7aa5bc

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
  virtual int  memory_size(Byte space);					// 58
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 5c
  virtual void hard_reset(Byte mode);					// 60
  virtual void ClearRAM(void);							// 64
  virtual void trace_text(const trace_t *ptr, char *text);	// 68
};
//---------------------------------------------------------------------------

// Lamps, inputs, reels and dot matrix

class MACHREELS : public mc6303, public debugr	// 7b9248 bytes hex
{
public:
  mc6821        pia;			// 7811a0
  reels         reel;			// 7811c4
  lamps         lamp;			// 78554c
  int           nmi_timer;		// 7a79e8
  bool          nmi;			// 7a79ec
  Byte          unk7a79ed;
  Byte          unk7a79ee;
  bool          nmi_enable;		// 7a79ef
  mach_io       io;				// 7a79f0
  int           frame_timer;	// 7a7a30	until the display memory is shown
  int           reel_timer;		// 7a7a34
  Byte          unk7a7a38;
  Byte          port6_in;		// 7a7a39	from the first processor
  Byte          memory[0x10000];	// 7a7a3a
  Byte          ram[0x800];		// 7b7a3a
  Byte          unk7b823a[2];
  Byte          frames[MACH_FRAMES][0x100];	// 7b823c
  int           frame_out;		// 7b923c
  int           frame_in;		// 7b9240
  TMACH2000E   *parent;			// 7b9244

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
  virtual int  memory_size(Byte space);					// 58
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 5c
  virtual void hard_reset(Byte mode);					// 60
  virtual void ClearRAM(void);							// 64
  virtual void trace_text(const trace_t *ptr, char *text);	// 68
};
//---------------------------------------------------------------------------

class TMACH2000E : public TSystem	// f638f4 bytes hex
{
public:
  MACH2000E board;				// e8
  MACHREELS reel_board;			// 7aa6a8

  __fastcall TMACH2000E(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                        TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual bool __fastcall HasTwoProcessors(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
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
