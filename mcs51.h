//---------------------------------------------------------------------------
#ifndef mcs51H
#define mcs51H

#include "typedefs.h"

/*****************************************************************************
 *
 *   Portable MCS-51 Family Emulator
 *
 *   Copyright Steve Ellenoff
 *   All rights reserved.
 *
 *   This code is based on code by Manuel Abadia and, since 2008, Couriersud;
 *   it was part of MAME and is used under its old licence: source code and
 *   binaries may be redistributed for non commercial purposes only and must
 *   keep this notice.
 *
 *   C++ classes for MFME.
 *
 *****************************************************************************/

enum {							// features of the members of the family
  MCS51_I8052     = 0x01,		// timer 2
  MCS51_CMOS      = 0x02,		// idle and power down modes
  MCS51_I80C52    = 0x04,		// four interrupt levels, slave addresses
  MCS51_DS80C320  = 0x10		// second data pointer and serial port
};

enum {							// lines for set_irq_line
  MCS51_INT0_LINE,
  MCS51_INT1_LINE,
  MCS51_RX_LINE,
  MCS51_T0_LINE,
  MCS51_T1_LINE,
  MCS51_T2_LINE,
  MCS51_T2EX_LINE
};

enum {							// addresses for read_port and write_port
  MCS51_PORT_P0 = 0x20000,
  MCS51_PORT_P1,
  MCS51_PORT_P2,
  MCS51_PORT_P3
};

struct mcs51_uart				// 18 bytes hex
{
  Byte data_out;				// 00
  Byte bits_to_send;			// 01
  int  smod_div;				// 04
  int  rx_clk;					// 08
  int  tx_clk;					// 0c
  Byte delay_cycles;			// 10
  Byte tx_done;					// 11	data_out has been sent
  Byte rx_data;					// 12
  Byte rx_ready;				// 13	rx_data has been set
  Byte bit9;					// 14	ninth bit, sent or received
};

class mcs51						// a84 bytes hex
{
public:
  Word  ppc;					// 04	address of the last instruction
  Word  pc;						// 06
  Word  features;				// 08
  Byte  rwm;					// 0a	read/modify/write: read the latches of the ports
  int   inst_cycles;			// 0c
  int   ram_mask;				// 10
  int   num_interrupts;			// 14
  int   recalc_parity;			// 18
  unsigned int last_line_state;	// 1c
  int   t0_cnt;					// 20	pulses on the inputs of the timers
  int   t1_cnt;					// 24
  int   t2_cnt;					// 28
  int   t2ex_cnt;				// 2c
  int   cur_irq_prio;			// 30	-1 = none
  Byte  irq_active;				// 34	bit for each level
  Byte  irq_prio[8];			// 35
  Byte  dps;					// 3d	address of the register that selects the data pointer
  int   icount;					// 40
  mcs51_uart uart[2];			// 44
  Byte  timed_access;			// 74
  Byte  ram[0x200];				// 75	the second half has the special function registers
  const char *names[0x200];		// 278	of the memory and of the bits, for the disassembler
  bool  names_ready;			// a78
  Byte  unka7c[8];				// a7c	used by the DS5002FP

  mcs51();

  virtual Byte read_code(unsigned int address) = 0;				// 00
  virtual Byte read_port(int port) = 0;							// 04
  virtual void write_port(int port, Byte value) = 0;			// 08
  virtual Byte read_data(unsigned int address) = 0;				// 0c
  virtual void write_data(unsigned int address, Byte value) = 0;	// 10
  virtual void ram_read(int address, Byte value) = 0;			// 14	for breakpoints
  virtual void ram_write(int address, Byte value) = 0;			// 18
  virtual void sfr_write(int address, Byte value);				// 1c
  virtual Byte sfr_read(int address);							// 20
  virtual int  step(void);										// 24

  void reset(void);
  void set_irq_line(int line, int state);
  void serial_receive(void);
  int  disassemble(char *buffer, int address, const Byte *code);

protected:
  // register access
  Byte &sfr(int address)  { return ram[0x100 + address]; }
  Byte &reg(int r)        { return ram[r | (sfr(0xd0) & 0x18)]; }
  Byte &dpl(void)         { return sfr((sfr(dps) & 1) ? 0x84 : 0x82); }
  Byte &dph(void)         { return sfr((sfr(dps) & 1) ? 0x85 : 0x83); }
  Word dptr(void)         { return (Word)((dph() << 8) | dpl()); }
  Byte fetch(void)        { return read_code(pc++); }
  void set_acc(Byte value) { sfr(0xe0) = value; recalc_parity |= 1; }
  void set_flag(Byte mask, bool state);
  int  carry(void)        { return sfr(0xd0) >> 7; }
  bool sfr_bit(int address, Byte mask) { return (sfr(address) & mask) != 0; }

  // memory access
  Byte iram_read(int address);
  void iram_write(int address, Byte value);
  Byte iram_iread(int address);
  void iram_iwrite(int address, Byte value);
  unsigned int external_address(unsigned int offset, int mask);
  Byte bit_read(Byte bit);
  void bit_write(Byte bit, Byte value);

  // arithmetic
  void do_add_flags(Byte a, Byte data, int c);
  void do_sub_flags(Byte a, Byte data, int c);
  void add(Byte data, int c);
  void subb(Byte data);
  void compare(Byte a, Byte b);
  void da_a(void);
  void mul_ab(void);
  void div_ab(void);
  void movx_read(unsigned int address);
  void branch(bool state);
  void push_pc(void);
  void pop_pc(void);

  void calc_parity(void);
  void clear_current_irq(void);
  void execute_op(Byte op);
  void update_irq_prio(Byte ipl, Byte iph);
  void update_timer_t0(int cycles);
  void update_timer_t1(int cycles);
  void update_timer_t2(int cycles);
  void update_timers(int cycles);
  void transmit_receive(int source);
  void transmit(Byte data);
  void update_serial(int cycles);
  void check_irqs(void);
  void burn_cycles(int cycles);

  void init_names(void);
  const char *data_name(Byte address);
  const char *bit_name(Byte address);
};

class i8051 : public mcs51
{
public:
  i8051();
};

class i8052 : public i8051
{
public:
  i8052();
  virtual void sfr_write(int address, Byte value);
  virtual Byte sfr_read(int address);
};

class i80c52 : public i8052
{
public:
  i80c52();
  virtual void sfr_write(int address, Byte value);
  virtual Byte sfr_read(int address);
};

class ds80c320 : public i80c52
{
public:
  ds80c320();
  virtual void sfr_write(int address, Byte value);
  virtual Byte sfr_read(int address);
};
//---------------------------------------------------------------------------
#endif
