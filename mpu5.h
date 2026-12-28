//---------------------------------------------------------------------------
//	mpu5.h
//
//	Barcrest MPU 5
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mpu5H
#define mpu5H

#include "mc68340.h"
#include "debugr.h"
#include "systembase.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "scn68681.h"
#include "hopper.h"
#include "asic.h"
#include "pic.h"
#include "reel5.h"
#include "mux5.h"
#include "sec.h"
#include "serhopper.h"
#include "coinmech.h"
#include "validator.h"
#include "datapak.h"

#define NBR_BARBUS		8		// boards of each kind
#define NBR_REEL5		2		// of them can have reels
#define NBR_VOICES		3
//---------------------------------------------------------------------------

class MPU5 : public mc68340, public debugr
{
public:
  Byte          rom[0x800000];	// 901258
  Byte          ram[0x20000];	// 1101258
  alpha         display[4];		// 1121258	the others are on the lamp boards
  led           seg7;			// 1167a18
  reels         reel;			// 1180230
  meters        meter;			// 11845b8
  lamps         lamp;			// 11845d4
  triacs        triac;			// 11a6a70
  scn68681      duart;			// 11a6ac0
  hopper        hopper1;		// 11a6c28
  hopper        hopper2;		// 11a6c68
  asic_module   asic;			// 11a6ca8
  pic_module    pic;			// 11a6dd4
  Reel5        *reel_boards[NBR_BARBUS];	// 11a6e54	NULL until addressed
  Mux5         *lamp_boards[NBR_BARBUS];	// 11a6e74
  SEC           sec;			// 11a6e94
  SerialHopper  serial_hopper1;	// 11a6f34
  SerialHopper  serial_hopper2;	// 11a72a4
  CoinMech      coin_mech;		// 11a7614
  NoteValidator validator;		// 11a79a8
  datapak       pak;			// 11a7d08
  Byte          unk11a7e54[0x148];	// 5beb18, a device that is only reset
  int           refresh;		// 11a7f9c
  int           tick_timer;		// 11a7fa0	20000 cycles
  int           hopper_timer;	// 11a7fa4
  int           current_sense;	// 11a7fa8
  Byte          column;			// 11a7fac	last lamp strobe
  Byte          left[NBR_VOICES];	// 11a7fad	volume
  Byte          right[NBR_VOICES];	// 11a7fb0
  Word          frequency[NBR_VOICES];	// 11a7fb4
  Byte          dsp_skip;		// 11a7fba	commands to ignore
  int           unk11a7fbc;
  int           reel_time;		// 11a7fc0	20000 cycles
  Byte          unk11a7fc4;
  Byte          aux;			// 11a7fc5	outputs of port A
  int           unk11a7fc8;
  int           next_lamp;		// 11a7fcc	first lamp of the next board
  unsigned int  strobe_time;	// 11a7fd0
  bool          power_fail;		// 11a7fd4
  unsigned int  pic_code;		// 11a7fd8	where the program compares it, 0 = known
  bool          strobe_on;		// 11a7fdc
  unsigned int  play_time[NBR_VOICES];	// 11a7fe0
  TSystem      *parent;			// 11a7fec
  Byte          dsp_data[0x1c];	// 11a7ff0	last message to the DSP
  unsigned int  ram_mask;		// 11a800c
  int           ram_type;		// 11a8010	ExtendedRAM of the RAM contents

  MPU5(TSystem *Aparent);
  ~MPU5();

// Processor
  virtual uint8  m68k_read_immediate_8(uint address, int cs);
  virtual uint16 m68k_read_immediate_16(uint address, int cs);
  virtual uint   m68k_read_immediate_32(uint address, int cs);
  virtual uint16 m68k_read_instruction(uint address, int cs);
  virtual void m68k_write_memory_8(uint address, uint8 value, int cs);
  virtual void m68k_write_memory_16(uint address, uint16 value, int cs);
  virtual void m68k_write_memory_32(uint address, uint value, int cs);
  virtual uint8  m68k_read_memory_8(uint address, int cs);
  virtual uint16 m68k_read_memory_16(uint address, int cs);
  virtual uint   m68k_read_memory_32(uint address, int cs);
  virtual void reset_peripherals(void);
  virtual bool dma_busy(int channel);
  virtual void dma_start(int channel, uint32 source, uint32 dest, uint32 count, uint32 size) {}	// 5cc6e8
  virtual void dma_end(int channel, uint32 remaining) {}	// 5cc6f0
  virtual uint8 porta_read(void);
  virtual uint8 ip_read(void);
  virtual void porta_write(uint8 value);
  virtual void portb_write(uint8 value) {}				// 5cdcd4

// Debugger
  virtual int  execute(void);							// fc
  virtual int  getmemory(unsigned int address, int space, int page);	// 100
  virtual int  getpc(void);								// 104
  virtual void setmemory(int address, Byte value, int space);	// 108
  virtual int  getstack(void);							// 10c
  virtual int  getstacktop(void);						// 110
  virtual int  memory_size(Byte space);					// 114
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 118
  virtual void hard_reset(Byte mode);					// 11c
  virtual void trace_text(const trace_t *ptr, char *text);	// 120
  virtual void ClearRAM(void);							// 124

  void remove_boards(bool redraw);
  void read_block(unsigned int address, Byte *ptr, int size);
  void write_block(unsigned int address, const Byte *ptr, int size);

  void __fastcall duart_transmitA(Byte data);
  void __fastcall duart_transmitB(Byte data);
  void __fastcall serial_transmitA(Byte data);
  void __fastcall serial_transmitB(Byte data);
  void __fastcall serial_output(Byte value, Byte changed);
  void __fastcall pak_transmit(Byte data);
protected:
  unsigned int ram_offset(unsigned int address, int cs);
  void error(void);
  void message(Byte *ptr, Byte length);
  void reset_displays(void);
  void find_code(void);
  void update_reels(void);
  void write_duart(unsigned int offset, Byte value);
  void write_asic(unsigned int offset, Byte value);
  Byte read_duart(unsigned int offset);
  void read_optos(void);
  Byte dsp_message(void);
};
//---------------------------------------------------------------------------

class TMPU5 : public TSystem
{
public:
  MPU5 board;					// e8

  __fastcall TMPU5(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list);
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
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall UpdateLedDisplay(void);
  virtual void __fastcall UpdateSEC(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);
  virtual void __fastcall InitReels(bool state);
  virtual void __fastcall Insert8c(int value);
  virtual bool __fastcall Insert90(int value);
  virtual bool __fastcall Get98(int value);
  virtual bool __fastcall Get9c(int value);
  virtual Byte __fastcall Geta4(void);
  virtual void __fastcall Setac(int ch, int, int);
  virtual bool __fastcall CanTerminate(void);
  virtual bool __fastcall Getbc(int value);
protected:
  void find_pic_code(void);
};
//---------------------------------------------------------------------------
#endif
