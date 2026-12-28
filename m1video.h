//---------------------------------------------------------------------------
//	m1video.h
//
//	Maygay M1 video board with its reel board
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef m1videoH
#define m1videoH

#include "m68kcpu.h"
#include "debugr.h"
#include "systembase.h"
#include "mcs51.h"
#include "mc6821.h"
#include "scn68681.h"
#include "I8279.h"
#include "ym2413.h"
#include "vsdd.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "datapak.h"

class TM1VIDEO;
//---------------------------------------------------------------------------

// DS80C320 that drives the reels and plays the samples

class M1REELS : public ds80c320, public debugr	// 795ba0 bytes hex
{
public:
  reels  reel;					// 781808
  int    unk785b90;
  Byte   memory[0x10000];		// 785b94
  Byte   old_reels1;			// 795b94
  Byte   old_reels2;			// 795b95
  Byte   unk795b96;
  Byte   port1;					// 795b97	data for the reels, or number of the sample
  Byte   unk795b98;
  Byte   port3;					// 795b99	strobes
  bool   playing;				// 795b9a
  TM1VIDEO *parent;				// 795b9c

  void receive(Byte data, bool bit9);
  void __fastcall sample_done(int tag);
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
};
//---------------------------------------------------------------------------

class M1VIDEO : public mc68000, public debugr	// b446cc bytes hex
{
public:
  mc6821        pia;			// 900ee8	inhibits and meters
  scn68681      duart;			// 900f0c
  meters        meter;			// 901074
  lamps         lamp;			// 901090
  triacs        triac;			// 92352c
  I8279         io;				// 92357c
  vsdd          video;			// 9235ac
  ym2413        fm;				// 9235d0
  datapak       pak;			// 924548
  Byte          latch[8];		// 924694	2 = triac enable, 4 = watchdog
  Byte          lockouts;		// 92469c
  int           watchdog;		// 9246a0
  int           frame_cycles;	// 9246a4
  int           frame_count;	// 9246a8
  int           line_count;		// 9246ac
  int           meter_count;	// 9246b0
  int           blink_count;	// 9246b4	frames until blink changes
  int           unk9246b8;
  int           unk9246bc;
  int           fm_count;		// 9246c0
  bool          blink;			// 9246c4	blinking objects are visible
  Byte          unk9246c5[3];
  Byte          memory[0x180000];	// 9246c8	both ROMs at their addresses, the space between is not used
  Byte          ram[0x20000];	// aa46c8
  Word          video_ram[VSDD_RAM];	// ac46c8
  TM1VIDEO     *parent;			// b446c8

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
  virtual int  getpc(void);									// b8
  virtual int  getstack(void);								// bc
  virtual int  getstacktop(void);							// c0
  virtual int  getmemory(unsigned int address, int space, int page);	// c4
  virtual int  memory_size(Byte space);						// c8
  virtual void setmemory(int address, Byte value, int space);	// cc
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// d0
  virtual void hard_reset(Byte mode);						// d4
  virtual void ClearRAM(void);								// d8
  virtual void trace_text(const trace_t *ptr, char *text);	// dc

  Byte __fastcall read_keys(Byte column);
  void __fastcall transmitA(Byte data);
  void __fastcall transmitB(Byte data);
  void reel_receive(Byte data, bool bit9);

protected:
  Byte *find(uint address);
  void new_frame(void);
  void write_lamps(uint address, Byte value);
  void write_pia(uint address, Byte value);
  void show(const char *text, uint value, uint address);
};
//---------------------------------------------------------------------------

class TM1VIDEO : public TSystem	// 12da358 bytes hex
{
public:
  M1VIDEO board;				// e8
  M1REELS reel_board;			// b447b4

  __fastcall TM1VIDEO(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                      TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual bool __fastcall HasTwoProcessors(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual int  __fastcall GetReelPosition(int nbr);
  virtual void __fastcall UpdateVideo2(void);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual void __fastcall InitReels(bool state);
};
//---------------------------------------------------------------------------
#endif
