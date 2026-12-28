//---------------------------------------------------------------------------
//	z80support.h
//
//	Z80 family chips: CTC, PIO and SIO
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef __z80support_h__
#define __z80support_h__

#include "typedefs.h"
//---------------------------------------------------------------------------

class Z80CTC					// 84 bytes hex
{
public:
  struct channel {				// 20 bytes hex
    int          unk00;
    int          mode;			// 04	control word
    int          tconst;		// 08	time constant
    int          down;			// 0c	down counter
    int          int_state;		// 10
    unsigned int prescaler;		// 14	cycles not yet counted
    int          shift;			// 18	4 or 8
    unsigned int mask;			// 1c
  };
  int     vector;				// 00
  channel ch[4];				// 04

  int  interrupt_check(void);
  void reset(void);
  void write(int offset, int data);
  int  read(int offset);
  int  interrupt(int now);
  void reti(void);
  void tick(unsigned int cycles);
};
//---------------------------------------------------------------------------

class Z80PIO					// 68 bytes hex
{
public:
  int  vector[2];				// 00
  void (*intr)(int which);		// 08	not used
  void (*rdyr[2])(int data);	// 0c	not used
  int  mode[2];					// 14	0 = out, 1 = in, 2 = both, 3 = bits
  int  enable[2];				// 1c	interrupt enable
  int  mask[2];					// 24
  int  dir[2];					// 2c	inputs of the bit mode
  int  rdy[2];					// 34
  int  in[2];					// 3c
  int  out[2];					// 44
  int  changed[2];				// 4c	output bits changed by the last write
  bool written[2];				// 54	the last write went to this output
  int  strobe[2];				// 58
  int  int_state[2];			// 60

  int  interrupt_check(void);
  void check_irq(int ch);
  void reset(void);
  void write(int offset, int data);
  int  read(int offset);
protected:
  void d_w(int ch, int data);
  void c_w(int ch, int data);
  int  d_r(int ch);
};
//---------------------------------------------------------------------------

class Z80SIO					// 80 bytes hex
{
public:
  struct channel {				// 3c bytes hex
    Byte regs[8];				// 00	0 = register pointer
    Byte status;				// 08	1 = received, 4 = transmitter empty
    Byte unk09;
    Byte unk0a;
    Byte rx_data[3];			// 0b
    Byte tx_next;				// 0e
    Byte tx_shift;				// 0f
    Byte tx_data;				// 10	last character sent
    int  tx_count;				// 14
    int  rx_count;				// 18
    int  tx_timer;				// 1c
    int  rx_timer;				// 20
    int  tx_time;				// 24	cycles for one character
    int  rx_time;				// 28
    int  tx_clock;				// 2c
    int  rx_clock;				// 30
    int  unk34;
    Byte lines;					// 38	CTS and DCD in the bits of the status
    bool sent;					// 39
  };
  int     vector;				// 00
  int     clock;				// 04
  channel ch[2];				// 08

  void reset(void);
  void write(int offset, Byte data);
  Byte read(int offset);
  void receive(Byte data);
  void tick(int cycles);
  void set_clocks(int nbr, int new_clock, int tx_clock, int rx_clock);
  void set_clock(int nbr, int new_clock, int baud_clock);
  void set_lines(Byte lines);
protected:
  void reset(int nbr);
  void write_reg(int nbr, Byte data);
  void write_data(int nbr, Byte data);
  Byte read_reg(int nbr);
  Byte read_data(int nbr);
  void set_times(channel *ptr);
};
//---------------------------------------------------------------------------
#endif
