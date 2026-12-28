//---------------------------------------------------------------------------
//	tms99xx.h
//
//	Texas Instruments TMS9980 and TMS9995 processors
//	Offsets and addresses in comments refer to MFME v20.1.
//
//	Based on the MAME core by Raphael Nabet, M. Coates and Edward Swartz.
//---------------------------------------------------------------------------
#ifndef tms99xxH
#define tms99xxH

#include "typedefs.h"

// Status register

#define ST_LGT		0x8000		// logical greater than
#define ST_AGT		0x4000		// arithmetical greater than
#define ST_EQ		0x2000		// equal
#define ST_C		0x1000		// carry
#define ST_OV		0x0800		// overflow
#define ST_OP		0x0400		// odd parity, byte operands only
#define ST_X		0x0200		// in an XOP
#define ST_OV_EN	0x0020		// overflow interrupt enable
#define ST_IMASK	0x000f		// interrupt mask

// Offsets of the registers in the workspace

#define R0			0
#define R1			2
#define R11			22
#define R12			24
#define R13			26
#define R14			28
#define R15			30

enum tms_type {
  TMS9980_ID,					// 8 bit variant of the TMS9900, also TMS9981
  TMS9995_ID
};

#define TMS_LOAD_LINE	0x7f	// interrupt line for LOAD or NMI

struct tms9995reset_param
{
  int auto_wait_state;			// a wait state is added to each memory access
};
//---------------------------------------------------------------------------

class tms99xx					// 15c bytes hex
{
public:
  int  type;					// 04	tms_type
  int  unk08;
  int  no_interrupts;			// 0c	until the next instruction, after XOP, BLWP and MID
  Word WP;						// 10	workspace pointer
  Word PC;						// 12
  Word STATUS;					// 14
  Word IR;						// 16
  int  interrupt_pending;		// 18
  int  load_state;				// 1c	LOAD or NMI
  int  irq_level;				// 20	highest one requested, 16 = none
  int  irq_state;				// 24	of the lines
  int  int_latch;				// 28
  int  idle;					// 2c	waiting for an interrupt
  Word dasm_pc;					// 30
  Word unk32;
  Byte internal_ram[0x100];		// 34	f000 - f0fb, then fffc - ffff
  int  decrementer_enabled;		// 134
  Word decrementer_interval;	// 138
  int  decrementer;				// 13c	cycles left
  Word decrementer_count;		// 140	when it counts events
  int  unk144;
  Word flag;					// 148
  int  mid_flag;				// 14c	illegal instruction
  int  wait_byte;				// 150
  int  wait_word;				// 154	not used
  int  icount;					// 158	cycles taken by the instruction

  tms99xx();

  virtual int  execute_one(void);								// 00
  virtual Byte read(Word address) = 0;							// 04
  virtual Byte read_immediate(Word address, Byte page) = 0;		// 08	for the disassembler
  virtual void write(Word address, Byte value) = 0;				// 0c
  virtual Word read16(Word address) = 0;						// 10	TMS9980
  virtual void write16(Word address, Word value) = 0;			// 14	TMS9980
  virtual Byte readport(Word address) = 0;						// 18
  virtual void writeport(Word address, Byte value) = 0;			// 1c

  void reset(const tms9995reset_param *param, int Atype);
  void set_irq_line(int line, int state);
  int  readbyte(int address);
  void writebyte(int address, int data);
  Word readword(int address);
  void writeword(int address, int data);
  int  dasm(int pc, char *buff, Byte page);

protected:
  typedef void (tms99xx::*opcode_t)(Word opcode);
  static const opcode_t table9980[128];		// ae8a04
  static const opcode_t table9995[256];		// ae9004

  void illegal(Word opcode);
  void h0040(Word opcode);
  void h0100(Word opcode);
  void h0200(Word opcode);
  void h0400(Word opcode);
  void h0800(Word opcode);
  void h1000(Word opcode);
  void h2000(Word opcode);
  void xop(Word opcode);
  void ldcr_stcr(Word opcode);
  void h4000w(Word opcode);
  void h4000b(Word opcode);
  void exec(Word opcode);

  void CYCLES(int a, int b) { icount += type < TMS9995_ID ? a : b; }
  Word readreg(int reg) { return readword(WP + reg); }
  void writereg(int reg, int data) { writeword(WP + reg, data); }
  Word fetch(void);
  void contextswitch(Word address);
  Word decipheraddr(Word opcode, int increment);
  void decrementer_callback(void);
  void reset_decrementer(void);
  int  decrementer_value(void);
  void set_flag0(int value);
  void set_flag1(int value);
  void field_interrupt(void);
  void external_instruction_notify(Byte code);
  void writeCRU(int address, int count, Word value);
  int  readCRUbit(int port);
  Word readCRU(int address, int count);
  void jump(bool condition, Word opcode);

  Word logical_right_shift(Word value, int count);
  short arithmetic_right_shift(short value, int count);
  void setst_sign(short value);
  void setst_lae(short value);
  void setst_parity(signed char value);
  void setst_byte_laep(signed char value);
  void setst_e(Word value, Word to);
  void setst_c_lae(Word to, Word value);
  short setst_add_laeco(int a, int b);
  short setst_sub_laeco(int a, int b);
  signed char setst_addbyte_laecop(int a, int b);
  signed char setst_subbyte_laecop(int a, int b);
  void setst_laeo(short value);
  Word setst_sra_laec(short a, Word count);
  Word setst_srl_laec(Word a, Word count);
  Word setst_src_laec(Word a, Word count);
  Word setst_sla_laeco(Word a, Word count);

  Word read_dasm(Byte page);
  char *print_arg(int mode, int arg, Byte page);
};
//---------------------------------------------------------------------------
#endif
