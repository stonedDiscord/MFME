//---------------------------------------------------------------------------
//	scorpion4.h
//
//	BFM Scorpion 4
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef scorpion4H
#define scorpion4H

#include "mc68307.h"
#include "debugr.h"
#include "systembase.h"
#include "BFMDotAlpha.h"
#include "BFMAlpha.h"
#include "serlatch.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "scn68681.h"
#include "bfmhopper.h"
#include "sec.h"
#include "serhopper.h"
#include "validator.h"
#include "datapak.h"
#include "dotmatrix.h"
//---------------------------------------------------------------------------
class TSCORPION4;

// Random number generator on the first serial port, there are two types

class rng_device		// 12 bytes hex
{
public:
  Byte pos;				// 00
  Byte data[16];		// 01
  Byte count;			// 11	bytes still to send

  void receive(Byte ch);
  Byte reply(void);		// type 1, after a request
  Byte next(void);		// type 2, sends all the time
};
//---------------------------------------------------------------------------

#define LEDFRAME_BYTES		0x180
#define LEDFRAME_COLUMNS	0x30	// bytes that the program sends for a picture
#define LEDFRAMES			16

struct led_frame		// 186 bytes hex
{
  Byte data[LEDFRAME_BYTES];
  Byte brightness[6];
};
//---------------------------------------------------------------------------

class SCORPION4 : public mc68307, public debugr
{
public:
  BFMDotAlpha   display;		// 9010d0
  BFMalpha      display2;		// 91adb8	gets the same data
  serial_latch  alpha_latch;	// 92c7b0
  serial_latch  led_latch;		// 92c7c0	LED matrix on the expansion connector
  serial_latch  aux_latch;		// 92c7d0
  led           seg7;			// 92c7e0
  reels         reel;			// 944ff8
  meters        meter;			// 949380
  lamps         lamp;			// 94939c
  triacs        triac;			// 96b838
  scn68681      duart;			// 96b888
  scn68681      duart2;			// 96b9f0
  bfmhopper     hopper;			// 96bb58
  SEC           sec;			// 96bb80
  SerialHopper  serial_hopper1;	// 96bc20
  SerialHopper  serial_hopper2;	// 96bf90
  NoteValidator validator;		// 96c300
  datapak       pak;			// 96c660
  rng_device    rng;			// 96c7ac
  int           refresh;		// 96c7c0	until the meters are updated
  Byte          coins;			// 96c7c4
  Byte          meter_latch;	// 96c7c5
  int           volume;			// 96c7c8	0 .. 100
  Byte          volume_latch;	// 96c7cc
  Byte          payen1;			// 96c7cd
  Byte          payen2;			// 96c7ce	'M' enables the payout
  Byte          pay_latch;		// 96c7cf
  Byte          aux_lines;		// 96c7d0
  bool          mux_int;		// 96c7d1
  bool          mux_pending;	// 96c7d2	the processor has not seen it yet
  unsigned int  column;			// 96c7d4	of the lamps
  Byte          blanking;		// 96c7d8
  int           unk96c7dc;
  int           mux_timer;		// 96c7e0
  int           watchdog;		// 96c7e4
  Byte          inhibits;		// 96c7e8
  Byte          dvts;			// 96c7e9
  // Security device on the M-Bus: 16 bytes are written, 8 can be read
  Byte          dongle_in[16];	// 96c7ea
  Byte          dongle_out[0x1c];	// 96c7fa
  led_frame     frame;			// 96c816	being received
  Byte          unk96c99c[2];
  // Note acceptor on the AUX connector
  Byte          note_control;	// 96c99e	outputs to it
  Byte          note_code;		// 96c99f
  int           note_wait;		// 96c9a0	cycles until note_held changes
  bool          note_held;		// 96c9a4
  Byte          coin_lockout;	// 96c9a5
  bool          has_matrix;		// 96c9a6
  Byte          rtc_control;	// 96c9a7
  Byte          note_input;		// 96c9a8
  Word          rtc_address;	// 96c9aa
  Word          eeprom_address;	// 96c9ac
  int           hopper_timer;	// 96c9b0
  int           alpha_time;		// 96c9b4	when the last character was sent
  bool          eeprom_used;	// 96c9b8
  bool          rtc_used;		// 96c9b9
  int           key_address;	// 96c9bc	where the program reads the key, -1 = known
  int           led_bytes;		// 96c9c0	received since the select line went high
  Word          led_word;		// 96c9c4
  int           led_columns;	// 96c9c8
  int           led_commands;	// 96c9cc
  Byte         *led_ptr;		// 96c9d0
  Byte          rom[0x200000];	// 96c9d4
  Byte          ram[0x10000];	// b6c9d4
  Byte          rtc[0x100];		// b7c9d4
  Byte          eeprom[0x2000];	// b7cad4
  led_frame     frames[LEDFRAMES];	// b7ead4	pictures to show
  int           frame_out;		// b80334
  int           frame_in;		// b80338
  TSCORPION4   *parent;			// b8033c

  SCORPION4(TSystem *Aparent);

  using mc68307::m68k_read_immediate_8;		// the ones without a chip select
  using mc68307::m68k_read_immediate_16;
  using mc68307::m68k_read_immediate_32;
  using mc68307::m68k_read_instruction;
  using mc68307::m68k_write_memory_8;
  using mc68307::m68k_write_memory_16;
  using mc68307::m68k_write_memory_32;
  using mc68307::m68k_read_memory_8;
  using mc68307::m68k_read_memory_16;
  using mc68307::m68k_read_memory_32;

  virtual void padat_updated(uint16 changed, uint16 value);			// 6c
  virtual void pbdat_updated(uint16 changed, uint16 value);			// 70
  virtual void mbus_start(uint8 device, uint8 rw, bool *ack);		// 7c
  virtual void mbus_write(uint8 device, int address, uint8 data);	// 88
  virtual void mbus_read(uint8 device, int address, uint8 *data);	// 8c
  virtual void reset_peripherals(void);								// a8
  virtual uint8  m68k_read_immediate_8(uint address, int cs);		// b4
  virtual uint16 m68k_read_immediate_16(uint address, int cs);		// b8
  virtual uint   m68k_read_immediate_32(uint address, int cs);		// bc
  virtual uint16 m68k_read_instruction(uint address, int cs);		// c0
  virtual void m68k_write_memory_8(uint address, uint8 value, int cs);	// c4
  virtual void m68k_write_memory_16(uint address, uint16 value, int cs);	// c8
  virtual void m68k_write_memory_32(uint address, uint value, int cs);	// cc
  virtual uint8  m68k_read_memory_8(uint address, int cs);			// d0
  virtual uint16 m68k_read_memory_16(uint address, int cs);			// d4
  virtual uint   m68k_read_memory_32(uint address, int cs);			// d8
  virtual int  execute(void);							// dc
  virtual int  getmemory(unsigned int address, int space, int page);	// e0
  virtual int  getpc(void);								// e4
  virtual void setmemory(int address, Byte value, int space);	// e8
  virtual int  memory_size(Byte space);					// ec
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// f0
  virtual void hard_reset(Byte mode);					// f4
  virtual void ClearRAM(void);							// f8
  virtual void trace_text(const trace_t *ptr, char *text);	// fc

  void find_key(void);
  void __fastcall serial_transmit(Byte data);
  void __fastcall duart_transmitA(Byte data);
  void __fastcall duart_transmitB(Byte data);
  void __fastcall duart2_transmitA(Byte data);
  void __fastcall duart2_transmitB(Byte data);
  void __fastcall pak_transmit(Byte data);

protected:
  void  send_external(Byte port, Byte data, int baud);
  void  write_meters(Byte value);
  void  write_mux1(uint offset, Byte value);
  void  write_mux2(uint offset, Byte value);
  void  write_leds(Byte value);
  void  write_notes(Byte value);
  Byte  read_mux1(uint offset);
  Byte  read_mux2(uint offset, uint address);
  void  show_frame(void);
  void  stop(void) { if ( errors ) state = MS_EXECUTE_BP; }
};
//---------------------------------------------------------------------------

class TSCORPION4 : public TSystem
{
friend class SCORPION4;
public:
  SCORPION4 board;				// e8
  DOTMATRIX matrix;				// b80428

  __fastcall TSCORPION4(TCanvasPanel *ACanvas, String AGame, String AGamePath,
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
  virtual void __fastcall UpdateMatrix2(void);
  virtual void __fastcall UpdateReel(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall UpdateSEC(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
  virtual void __fastcall Insert8c(int value);
  virtual bool __fastcall Get98(int value);
  virtual bool __fastcall Get9c(int value);
  virtual Byte __fastcall Geta4(void);
  virtual void __fastcall Seta8(int channel);
  virtual void __fastcall Setac(int ch, int port, int unused);
  virtual bool __fastcall Getbc(int value);

protected:
  void __fastcall EffectDone(int tag);
};
//---------------------------------------------------------------------------
#endif
