//---------------------------------------------------------------------------
//	tms99xx.cpp
//
//	Texas Instruments TMS9980 and TMS9995 processors
//	Addresses in comments refer to MFME v20.1.
//
//	Based on the MAME core: original TMS9900 emulator by Edward Swartz, smoothed
//	out by Raphael Nabet, converted for MAME by M. Coates. Processor timing,
//	support for TMS9980 and TMS9995 and many bug fixes by R. Nabet.
//---------------------------------------------------------------------------
#include <stdio.h>
#include <string.h>
#include "tms99xx.h"

/*
 TMS9980: 8 bit data bus, 14 bit address. Words are read and written with
 read16 and write16, a byte is written by reading and writing its word.

 TMS9995: 8 bit data bus, internal RAM, timer and flags
 f000 - f0fb RAM
 fffa - fffb decrementer
 fffc - ffff RAM, vector of the NMI
 CRU 0f70 - 0f7f flags: event counter, timer enable, latches, 5 .. for the program
 CRU 0fed        illegal instruction (MID)

 v20.1 did not mask the addresses of registers: with a workspace above ffe0 it
 wrote behind the internal RAM.
*/

#define RAM_START		0xf000
#define RAM_END			0xf0fc
#define TIMER_ADDR		0xfffa
#define VECTOR_ADDR		0xfffc
#define ADDR_MASK9980	0x3fff
#define CRU_MASK9980	0x7ff
#define CRU_FLAGS		0xf70
#define CRU_MID			0xfed

#define FLAG_COUNTER	1		// the decrementer counts events
#define FLAG_ENABLE		2

#define NO_LEVEL		16		// never lower than the mask

enum opcodes {
  _a,    _ab,   _c,    _cb,   _s,    _sb,   _soc,  _socb, _szc,  _szcb,
  _mov,  _movb, _coc,  _czc,  _xor,  _mpy,  _div,  _xop,  _b,    _bl,
  _blwp, _clr,  _seto, _inv,  _neg,  _abs,  _swpb, _inc,  _inct, _dec,
  _dect, _x,    _ldcr, _stcr, _sbo,  _sbz,  _tb,   _jeq,  _jgt,  _jh,
  _jhe,  _jl,   _jle,  _jlt,  _jmp,  _jnc,  _jne,  _jno,  _joc,  _jop,
  _sla,  _sra,  _src,  _srl,  _ai,   _andi, _ci,   _li,   _ori,  _lwpi,
  _limi, _stst, _stwp, _rtwp, _idle, _rset, _ckof, _ckon, _lrex, _mpys,
  _divs, _ill
};

static const char *token[] = {					// ae8640
  "a",    "ab",   "c",    "cb",   "s",    "sb",   "soc",  "socb", "szc",  "szcb",
  "mov",  "movb", "coc",  "czc",  "xor",  "mpy",  "div",  "xop",  "b",    "bl",
  "blwp", "clr",  "seto", "inv",  "neg",  "abs",  "swpb", "inc",  "inct", "dec",
  "dect", "x",    "ldcr", "stcr", "sbo",  "sbz",  "tb",   "jeq",  "jgt",  "jh",
  "jhe",  "jl",   "jle",  "jlt",  "jmp",  "jnc",  "jne",  "jno",  "joc",  "jop",
  "sla",  "sra",  "src",  "srl",  "ai",   "andi", "ci",   "li",   "ori",  "lwpi",
  "limi", "stst", "stwp", "rtwp", "idle", "rset", "ckof", "ckon", "lrex", "mpys",
  "divs", "ill"
};

static const Byte ops0to3[16] = {				// ae8760
  _ill,  _ill,  _ill,  _ill,  _szc,  _szcb, _s,    _sb,
  _c,    _cb,   _a,    _ab,   _mov,  _movb, _soc,  _socb
};

static const Byte ops2to5[16] = {				// ae8770
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,
  _coc,  _czc,  _xor,  _xop,  _ldcr, _stcr, _mpy,  _div
};

static const Byte ops5to9[32] = {				// ae8780
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _divs, _mpys,
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,
  _blwp, _b,    _x,    _clr,  _neg,  _inv,  _inc,  _inct,
  _dec,  _dect, _bl,   _swpb, _seto, _abs,  _ill,  _ill
};

static const Byte ops3to7[32] = {				// ae87a0
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,
  _sra,  _srl,  _sla,  _src,  _ill,  _ill,  _ill,  _ill,
  _jmp,  _jlt,  _jle,  _jeq,  _jhe,  _jgt,  _jne,  _jnc,
  _joc,  _jno,  _jl,   _jh,   _jop,  _sbo,  _sbz,  _tb
};

static const Byte ops6to10[32] = {				// ae87c0
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,
  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,  _ill,
  _li,   _ai,   _andi, _ori,  _ci,   _stwp, _stst, _lwpi,
  _limi, _ill,  _idle, _rset, _rtwp, _ckon, _ckof, _lrex
};

static Byte odd_parity[256];					// ba0cfc
//---------------------------------------------------------------------------

const tms99xx::opcode_t tms99xx::table9980[128] =
{
  &tms99xx::illegal, &tms99xx::h0200, &tms99xx::h0400, &tms99xx::h0400,
  &tms99xx::h0800, &tms99xx::h0800, &tms99xx::illegal, &tms99xx::illegal,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::xop, &tms99xx::xop,
  &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b
};
// ae8a04
//---------------------------------------------------------------------------

const tms99xx::opcode_t tms99xx::table9995[256] =
{
  &tms99xx::h0040, &tms99xx::h0100, &tms99xx::h0200, &tms99xx::h0200,
  &tms99xx::h0400, &tms99xx::h0400, &tms99xx::h0400, &tms99xx::h0400,
  &tms99xx::h0800, &tms99xx::h0800, &tms99xx::h0800, &tms99xx::h0800,
  &tms99xx::illegal, &tms99xx::illegal, &tms99xx::illegal, &tms99xx::illegal,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000, &tms99xx::h1000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::xop, &tms99xx::xop, &tms99xx::xop, &tms99xx::xop,
  &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr,
  &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr, &tms99xx::ldcr_stcr,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000, &tms99xx::h2000,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w, &tms99xx::h4000w,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b,
  &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b, &tms99xx::h4000b
};
// ae9004
//---------------------------------------------------------------------------

tms99xx::tms99xx()
{
  int i, bits;

  WP = PC = IR = 0;
  STATUS = 0xffff;
  interrupt_pending = 0;
  load_state = 0;
  irq_level = NO_LEVEL;
  irq_state = 0;
  icount = 0;
  no_interrupts = 0;
  memset(internal_ram, 0, sizeof(internal_ram));
  for ( i = 0; i < 256; i++ ) {
    odd_parity[i] = 0;
    for ( bits = i; bits; bits >>= 1 )
      odd_parity[i] ^= bits & 1;
  }
}
// 628dc8
//---------------------------------------------------------------------------

void tms99xx::reset(const tms9995reset_param *param, int Atype)
{
  type = Atype & 1;
  contextswitch(0);
  STATUS = 0;
  idle = 0;
  if ( type == TMS9995_ID ) {
    if ( !param ) {
      wait_byte = 0;
      wait_word = 0;
    } else {
      wait_byte = param->auto_wait_state ? 4 : 0;
      wait_word = param->auto_wait_state ? 12 : 4;
    }
    mid_flag = 0;
    set_flag0(0);
    set_flag1(0);
    int_latch = 0;
    flag &= 0xffe3;
  }
  decrementer_interval = 0;
  field_interrupt();
  CYCLES(26, 14);
}
// 628e84
//---------------------------------------------------------------------------

int tms99xx::execute_one(void)
{
  int level, mask;

  icount = 0;
  if ( idle ) {
    external_instruction_notify(2);
    CYCLES(2, 2);
  } else {
    no_interrupts = 0;
    IR = fetch();
    exec(IR);
    if ( type == TMS9995_ID && (STATUS & ST_OV_EN) && (STATUS & ST_OV) && irq_level > 2 )
      irq_level = 2;
  }

  // LOAD and level 0 can not be masked: while the line remains active the first
  // instruction of the interrupt routine is executed again and again

  if ( interrupt_pending ) {
    level = irq_level;
    if ( load_state ) {
      contextswitch(VECTOR_ADDR);
      STATUS &= ~ST_IMASK;
      idle = 0;
      CYCLES(22, 14);
      load_state = 0;
    } else if ( !no_interrupts ) {
      if ( level <= (STATUS & ST_IMASK) ) {
        contextswitch(level << 2);
        if ( level ) {
          STATUS = (STATUS & ~ST_IMASK) | (level - 1);
          interrupt_pending = 0;
        } else
          STATUS &= ~ST_IMASK;
        if ( type == TMS9995_ID )
          STATUS &= 0xfe0f;
        idle = 0;
        if ( type == TMS9995_ID && level != 2 ) {
          mask = 1 << (level & 0x1f);
          int_latch &= ~mask;
          flag &= ~(level == 1 ? 4 : mask);
        }
        CYCLES(22, 14);
      } else
        interrupt_pending = 0;
    }
  }
  if ( decrementer ) {
    decrementer -= icount;
    if ( decrementer <= 0 ) {
      decrementer += decrementer_interval * 4;
      decrementer_callback();
    }
  }
  return icount;
}
// 628f40
//---------------------------------------------------------------------------

void tms99xx::decrementer_callback(void)
{
  int_latch |= 8;
  flag |= 8;
  field_interrupt();
}
// 6290e8
//---------------------------------------------------------------------------

void tms99xx::set_irq_line(int line, int state)
{
  int mask, flag_mask;

  if ( type < TMS9995_ID ) {
    irq_state = 0;
    load_state = 0;
    if ( !state )
      irq_level = NO_LEVEL;
    else
      switch ( line ) {
        case 0:
        case 1:
          irq_level = NO_LEVEL;
          reset(NULL, type);
          break;
        case 2:
          load_state = 1;
          irq_level = NO_LEVEL;
          break;
        case 7:
          irq_level = NO_LEVEL;
          break;
        default:
          irq_state = 1;
          irq_level = line - 2;
          break;
      }
    field_interrupt();
  } else if ( line == TMS_LOAD_LINE ) {
    load_state = state;
    field_interrupt();
  } else {
    // Line 0 is level 1, line 1 is level 4 or the input of the event counter

    if ( line == 0 ) {
      mask = 2;
      flag_mask = 4;
    } else {
      mask = 0x10;
      flag_mask = 0x10;
    }
    if ( ((irq_state & mask) != 0) != (state != 0) ) {
      if ( !state )
        irq_state &= ~mask;
      else {
        irq_state |= mask;
        if ( line == 1 && (flag & FLAG_COUNTER) ) {
          if ( decrementer_enabled && --decrementer_count == 0 ) {
            decrementer_callback();
            decrementer_count = decrementer_interval;
          }
        } else {
          int_latch |= mask;
          flag |= flag_mask;
        }
      }
      field_interrupt();
    }
  }
}
// 6290fc
//---------------------------------------------------------------------------

void tms99xx::reset_decrementer(void)
{
  decrementer = 0;
  decrementer_enabled = (flag & FLAG_ENABLE) && decrementer_interval;
  if ( decrementer_enabled )
    if ( flag & FLAG_COUNTER )
      decrementer_count = decrementer_interval;
    else
      decrementer = decrementer_interval << 2;
}
// 62924c
//---------------------------------------------------------------------------

void tms99xx::set_flag0(int value)
{
  if ( value )
    flag |= FLAG_COUNTER;
  else
    flag &= ~FLAG_COUNTER;
  reset_decrementer();
}
// 6292a4
//---------------------------------------------------------------------------

void tms99xx::set_flag1(int value)
{
  if ( value )
    flag |= FLAG_ENABLE;
  else
    flag &= ~FLAG_ENABLE;
  reset_decrementer();
}
// 6292c4
//---------------------------------------------------------------------------

Word tms99xx::fetch(void)
{
  Word value = readword(PC);

  PC += 2;
  return value;
}
// 6292e4
//---------------------------------------------------------------------------

// Finds out whether an interrupt is pending. Called when an interrupt line or the
// mask has changed.

void tms99xx::field_interrupt(void)
{
  int lines;

  if ( type < TMS9995_ID ) {
    interrupt_pending = irq_level <= (STATUS & ST_IMASK) || load_state;
    return;
  }
  if ( load_state ) {
    interrupt_pending = 1;
    return;
  }
  if ( flag & FLAG_COUNTER )
    lines = (irq_state & ~0x10) | int_latch;
  else
    lines = irq_state | int_latch;
  if ( lines )
    for ( irq_level = 0; !(lines & 1); lines >>= 1 )
      irq_level++;
  else
    irq_level = NO_LEVEL;
  interrupt_pending = irq_level <= (STATUS & ST_IMASK);
}
// 6292fc
//---------------------------------------------------------------------------

// Some instructions write to a special CRU address. Only the TMS9980 does it here.

void tms99xx::external_instruction_notify(Byte code)
{
  if ( type < TMS9995_ID )
    writeport((code & 3) << 11, (code & 4) ? 1 : 0);
}
// 629608
//---------------------------------------------------------------------------

void tms99xx::writeCRU(int address, int count, Word value)
{
  Word mask = type < TMS9995_ID ? CRU_MASK9980 : 0xffff;
  int i;

  address &= mask;
  for ( i = 0; i < count; i++ ) {
    if ( type != TMS9995_ID )
      writeport(address, value & 1);
    else if ( address == CRU_FLAGS )
      set_flag0(value & 1);
    else if ( address == CRU_FLAGS + 1 )
      set_flag1(value & 1);
    else if ( address >= CRU_FLAGS + 2 && address < CRU_FLAGS + 5 )
      ;							// read only
    else if ( address >= CRU_FLAGS + 5 && address < CRU_FLAGS + 0x10 ) {
      if ( value & 1 )
        flag |= 1 << (address - CRU_FLAGS);
      else
        flag &= ~(1 << (address - CRU_FLAGS));
    } else if ( address == CRU_MID )
      mid_flag = value & 1;
    else
      writeport(address, value & 1);
    value >>= 1;
    address = (address + 1) & mask;
  }
}
// 629628
//---------------------------------------------------------------------------

int tms99xx::readCRUbit(int port)
{
  if ( type >= TMS9995_ID ) {
    if ( port >= CRU_FLAGS && port < CRU_FLAGS + 0x10 )
      return (flag >> (port - CRU_FLAGS)) & 1;
    if ( port == CRU_MID )
      return mid_flag;
  }
  return readport(port);
}
// 629754
//---------------------------------------------------------------------------

Word tms99xx::readCRU(int address, int count)
{
  int mask = type < TMS9995_ID ? CRU_MASK9980 : 0xffff;
  Word value = 0;
  int i;

  for ( i = 0; i < count; i++ ) {
    address &= mask;
    value |= (readCRUbit(address) & 1) << i;
    address++;
  }
  return value;
}
// 6297b8
//---------------------------------------------------------------------------

// Part of 629814 and 629a50

int tms99xx::decrementer_value(void)
{
  if ( flag & FLAG_COUNTER )
    return decrementer_count;
  if ( decrementer_enabled )
    return decrementer / 4;
  return 0;
}
//---------------------------------------------------------------------------

int tms99xx::readbyte(int address)
{
  int value;

  address &= 0xffff;
  if ( type < TMS9995_ID ) {
    icount += 2;
    if ( address & 1 )
      return read16((address - 1) & ADDR_MASK9980) & 0xff;
    return read16(address & ADDR_MASK9980) >> 8;
  }
  if ( address >= RAM_START && address < RAM_END ) {
    read(address);				// only for the breakpoints
    return internal_ram[address & 0xff];
  }
  if ( address >= VECTOR_ADDR )
    return internal_ram[address & 0xff];
  if ( address >= TIMER_ADDR ) {
    value = decrementer_value();
    return (address & 1) ? value & 0xff : value >> 8;
  }
  icount += wait_byte;
  return read(address);
}
// 629814
//---------------------------------------------------------------------------

void tms99xx::writebyte(int address, int data)
{
  Word other;

  address &= 0xffff;
  if ( type < TMS9995_ID ) {
    icount += 2;
    if ( address & 1 ) {
      other = read((address - 1) & ADDR_MASK9980);
      write16((address - 1) & ADDR_MASK9980, (other << 8) + (data & 0xff));
    } else {
      other = read((address + 1) & ADDR_MASK9980);
      write16(address & ADDR_MASK9980, ((data & 0xff) << 8) + other);
    }
  } else if ( address >= RAM_START && address < RAM_END ) {
    internal_ram[address & 0xff] = data;
    write(address, data);
  } else if ( address >= VECTOR_ADDR )
    internal_ram[address & 0xff] = data;
  else if ( address >= TIMER_ADDR ) {
    decrementer_interval = ((data & 0xff) << 8) | (data & 0xff);
    reset_decrementer();
  } else {
    icount += wait_byte;
    write(address, data);
  }
}
// 629924
//---------------------------------------------------------------------------

Word tms99xx::readword(int address)
{
  Word value;

  address &= 0xffff;
  if ( type < TMS9995_ID ) {
    icount += 2;
    return read16(address & ADDR_MASK9980);
  }
  if ( (address >= RAM_START && address < RAM_END) || address >= VECTOR_ADDR ) {
    if ( address < RAM_END ) {	// only for the breakpoints
      read(address);
      read(address + 1);
    }
    return (internal_ram[address & 0xff] << 8) | internal_ram[(address + 1) & 0xff];
  }
  if ( address >= TIMER_ADDR )
    return decrementer_value();
  icount++;
  value = read(address) << 8;
  return value + read(address + 1);
}
// 629a50
//---------------------------------------------------------------------------

void tms99xx::writeword(int address, int data)
{
  address &= 0xffff;
  data &= 0xffff;
  if ( type < TMS9995_ID ) {
    icount += 2;
    write16(address & ADDR_MASK9980, data);
    return;
  }
  if ( address >= TIMER_ADDR && address < VECTOR_ADDR ) {
    decrementer_interval = data;
    reset_decrementer();
    return;
  }
  if ( address < TIMER_ADDR ) {
    write(address, data >> 8);
    write(address + 1, data & 0xff);
  }
  if ( (address >= RAM_START && address < RAM_END) || address >= VECTOR_ADDR ) {
    internal_ram[address & 0xff] = data >> 8;
    internal_ram[(address + 1) & 0xff] = data;
  }
}
// 629b98
//---------------------------------------------------------------------------

// Loads PC and WP and saves them with the status, as BLWP does

void tms99xx::contextswitch(Word address)
{
  Word oldPC = PC;
  Word oldWP = WP;

  WP = readword(address) & ~1;
  PC = readword(address + 2) & ~1;
  writereg(R13, oldWP);
  writereg(R14, oldPC);
  writereg(R15, STATUS);
}
// 629ca0
//---------------------------------------------------------------------------

// Effective address of a word (increment 2) or byte operand. Bit 0 of a word's is
// not cleared because of XOP.

Word tms99xx::decipheraddr(Word opcode, int increment)
{
  int reg = (opcode & 0x0f) * 2;
  Word address, ptr;

  switch ( (opcode & 0x30) >> 4 ) {
    case 1:		// *Rx
      CYCLES(4, 0);
      return readreg(reg);
    case 2:		// @address, @address(Rx)
      address = fetch();
      if ( reg ) {
        CYCLES(8, 1);
        address += readreg(reg);
      } else
        CYCLES(8, 0);
      return address;
    case 3:		// *Rx+
      ptr = WP + reg;
      CYCLES(increment == 2 ? 8 : 6, 2);
      address = readword(ptr);
      writeword(ptr, address + increment);
      return address;
    default:	// Rx
      return WP + reg;
  }
}
// 629d10 (word), 629e10 (byte)
//---------------------------------------------------------------------------

void tms99xx::illegal(Word)
{
  if ( type < TMS9995_ID ) {
    icount += 6;
    return;
  }
  mid_flag = 1;
  contextswitch(8);
  CYCLES(26, 11);
  STATUS = (STATUS & 0xfe00) | 1;
  no_interrupts = 1;
}
// 629f10
//---------------------------------------------------------------------------

// 0040 - 00ff: LST, LWP

void tms99xx::h0040(Word opcode)
{
  Word address = (WP + (opcode & 0x0f) * 2) & ~1;

  switch ( (opcode & 0xf0) >> 4 ) {
    case 8:		// LST
      STATUS = readword(address);
      CYCLES(12, 7);
      field_interrupt();
      break;
    case 9:		// LWP
      WP = readword(address);
      CYCLES(12, 6);
      break;
    default:
      illegal(opcode);
      break;
  }
}
// 629f68
//---------------------------------------------------------------------------

// 0100 - 01ff: DIVS, MPYS

void tms99xx::h0100(Word opcode)
{
  Word address = decipheraddr(opcode, 2);
  int dividend, quotient, product;
  short value;

  switch ( (opcode & 0xc0) >> 6 ) {
    case 2:		// DIVS
      value = readword(address & ~1);
      dividend = readreg(R0) << 16;
      dividend |= readreg(R1);
      if ( value ) {
        quotient = dividend / value;
        if ( quotient < -0x8000 || quotient > 0x7fff ) {
          STATUS |= ST_OV;
          CYCLES(24, 10);
        } else {
          STATUS &= ~ST_OV;
          setst_lae(quotient);
          writereg(R0, quotient);
          writereg(R1, dividend % value);
          CYCLES(102, 33);
        }
      }
      break;
    case 3:		// MPYS
      value = readreg(R0);
      product = value * (short)readword(address & ~1);
      STATUS &= ~(ST_LGT | ST_AGT | ST_EQ);
      if ( product > 0 )
        STATUS |= ST_LGT | ST_AGT;
      else if ( product < 0 )
        STATUS |= ST_LGT;
      else
        STATUS |= ST_EQ;
      writereg(R0, product >> 16);
      writereg(R1, product);
      CYCLES(56, 25);
      break;
    default:
      illegal(opcode);
      break;
  }
}
// 629ff4
//---------------------------------------------------------------------------

// 0200 - 03ff: immediate and control

void tms99xx::h0200(Word opcode)
{
  Word address = (WP + (opcode & 0x0f) * 2) & ~1;
  Word value;

  if ( type == TMS9995_ID &&
       ((opcode < 0x2e0 && (opcode & 0x10)) || (opcode >= 0x2e0 && (opcode & 0x1f))) ) {
    illegal(opcode);
    return;
  }
  switch ( (opcode & 0x1e0) >> 5 ) {
    case 0:		// LI
      value = fetch();
      writeword(address, value);
      setst_lae(value);
      CYCLES(12, 3);
      break;
    case 1:		// AI
      value = fetch();
      writeword(address, setst_add_laeco(readword(address), value));
      CYCLES(14, 4);
      break;
    case 2:		// ANDI
      value = fetch();
      value &= readword(address);
      writeword(address, value);
      setst_lae(value);
      CYCLES(14, 4);
      break;
    case 3:		// ORI
      value = fetch();
      value |= readword(address);
      writeword(address, value);
      setst_lae(value);
      CYCLES(14, 4);
      break;
    case 4:		// CI
      value = fetch();
      setst_c_lae(value, readword(address));
      CYCLES(14, 4);
      break;
    case 5:		// STWP
      writeword(address, WP);
      CYCLES(8, 3);
      break;
    case 6:		// STST
      writeword(address, STATUS);
      CYCLES(8, 3);
      break;
    case 7:		// LWPI
      WP = fetch();
      CYCLES(10, 4);
      break;
    case 8:		// LIMI
      value = fetch();
      STATUS = (STATUS & ~ST_IMASK) | (value & ST_IMASK);
      field_interrupt();
      CYCLES(16, 5);
      break;
    case 9:
      illegal(opcode);
      break;
    case 10:	// IDLE
      idle = 1;
      external_instruction_notify(2);
      CYCLES(12, 7);
      break;
    case 11:	// RSET
      STATUS &= ~ST_IMASK;
      field_interrupt();
      external_instruction_notify(3);
      CYCLES(12, 7);
      break;
    case 12:	// RTWP
      STATUS = readreg(R15);
      PC = readreg(R14);
      WP = readreg(R13);
      field_interrupt();
      CYCLES(14, 6);
      break;
    default:	// CKON, CKOF, LREX
      external_instruction_notify((opcode & 0xe0) >> 5);
      CYCLES(12, 7);
      break;
  }
}
// 62a17c
//---------------------------------------------------------------------------

// 0400 - 07ff: one operand

void tms99xx::h0400(Word opcode)
{
  Word address = decipheraddr(opcode, 2) & ~1;
  Word value;

  switch ( (opcode & 0x3c0) >> 6 ) {
    case 0:		// BLWP
      contextswitch(address);
      CYCLES(26, 11);
      no_interrupts = 1;
      break;
    case 1:		// B
      PC = address;
      CYCLES(8, 3);
      break;
    case 2:		// X
      exec(readword(address));
      CYCLES(4, 2);
      break;
    case 3:		// CLR
      writeword(address, 0);
      CYCLES(10, 3);
      break;
    case 4:		// NEG
      value = -readword(address);
      if ( value )
        STATUS &= ~ST_C;
      else
        STATUS |= ST_C;
      setst_laeo(value);
      writeword(address, value);
      CYCLES(12, 3);
      break;
    case 5:		// INV
      value = ~readword(address);
      writeword(address, value);
      setst_lae(value);
      CYCLES(10, 3);
      break;
    case 6:		// INC
      writeword(address, setst_add_laeco(readword(address), 1));
      CYCLES(10, 3);
      break;
    case 7:		// INCT
      writeword(address, setst_add_laeco(readword(address), 2));
      CYCLES(10, 3);
      break;
    case 8:		// DEC
      writeword(address, setst_sub_laeco(readword(address), 1));
      CYCLES(10, 3);
      break;
    case 9:		// DECT
      writeword(address, setst_sub_laeco(readword(address), 2));
      CYCLES(10, 3);
      break;
    case 10:	// BL
      writereg(R11, PC);
      PC = address;
      CYCLES(12, 5);
      break;
    case 11:	// SWPB
      value = readword(address);
      writeword(address, (value >> 8) | (value << 8));
      CYCLES(10, 13);
      break;
    case 12:	// SETO
      writeword(address, 0xffff);
      CYCLES(10, 3);
      break;
    case 13:	// ABS, the TMS9980 only writes the result when it has changed
      STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV);
      value = readword(address);
      CYCLES(12, 3);
      setst_sign(value);
      if ( value & 0x8000 ) {
        if ( value == 0x8000 )
          STATUS |= ST_OV;
        value = -value;
        writeword(address, value);
        CYCLES(2, 0);
      } else if ( type >= TMS9995_ID )
        writeword(address, value);
      break;
    default:
      illegal(opcode);
      break;
  }
}
// 62a530
//---------------------------------------------------------------------------

// 0800 - 0bff: shift

void tms99xx::h0800(Word opcode)
{
  Word address = (WP + (opcode & 0x0f) * 2) & ~1;
  Word count = (opcode & 0xf0) >> 4;
  Word value;

  CYCLES(12, 5);
  if ( !count ) {
    CYCLES(8, 2);
    count = readreg(R0) & 0x0f;
    if ( !count )
      count = 16;
  }
  CYCLES(count + count, count);
  value = readword(address);
  switch ( (opcode & 0x300) >> 8 ) {
    case 0:		// SRA
      value = setst_sra_laec(value, count);
      break;
    case 1:		// SRL
      value = setst_srl_laec(value, count);
      break;
    case 2:		// SLA
      value = setst_sla_laeco(value, count);
      break;
    case 3:		// SRC
      value = setst_src_laec(value, count);
      break;
  }
  writeword(address, value);
}
// 62a9a8
//---------------------------------------------------------------------------

// Part of 62aae8

void tms99xx::jump(bool condition, Word opcode)
{
  if ( condition ) {
    PC += (signed char)opcode * 2;
    CYCLES(10, 3);
  } else
    CYCLES(8, 3);
}
//---------------------------------------------------------------------------

// 1000 - 1fff: jumps, single CRU bits

void tms99xx::h1000(Word opcode)
{
  int offset = (signed char)opcode;

  switch ( (opcode & 0xf00) >> 8 ) {
    case 0:		// JMP
      jump(true, opcode);
      break;
    case 1:		// JLT
      jump(!(STATUS & (ST_AGT | ST_EQ)), opcode);
      break;
    case 2:		// JLE
      jump(!(STATUS & ST_LGT) || (STATUS & ST_EQ), opcode);
      break;
    case 3:		// JEQ
      jump((STATUS & ST_EQ) != 0, opcode);
      break;
    case 4:		// JHE
      jump((STATUS & (ST_LGT | ST_EQ)) != 0, opcode);
      break;
    case 5:		// JGT
      jump((STATUS & ST_AGT) != 0, opcode);
      break;
    case 6:		// JNE
      jump(!(STATUS & ST_EQ), opcode);
      break;
    case 7:		// JNC
      jump(!(STATUS & ST_C), opcode);
      break;
    case 8:		// JOC
      jump((STATUS & ST_C) != 0, opcode);
      break;
    case 9:		// JNO
      jump(!(STATUS & ST_OV), opcode);
      break;
    case 10:	// JL
      jump(!(STATUS & (ST_LGT | ST_EQ)), opcode);
      break;
    case 11:	// JH
      jump((STATUS & ST_LGT) && !(STATUS & ST_EQ), opcode);
      break;
    case 12:	// JOP
      jump((STATUS & ST_OP) != 0, opcode);
      break;
    case 13:	// SBO
      writeCRU((readreg(R12) >> 1) + offset, 1, 1);
      CYCLES(12, 8);
      break;
    case 14:	// SBZ
      writeCRU((readreg(R12) >> 1) + offset, 1, 0);
      CYCLES(12, 8);
      break;
    case 15:	// TB
      setst_e(readCRU((readreg(R12) >> 1) + offset, 1) & 1, 1);
      CYCLES(12, 8);
      break;
  }
}
// 62aae8
//---------------------------------------------------------------------------

// 2000 - 3fff: an operand and a register

void tms99xx::h2000(Word opcode)
{
  Word src = decipheraddr(opcode, 2) & ~1;
  Word dest = (WP + ((opcode & 0x3c0) >> 6) * 2) & ~1;
  Word value, high;
  unsigned int dividend, product;

  switch ( (opcode & 0x1c00) >> 10 ) {
    case 0:		// COC
      value = readword(src);
      setst_e(value & readword(dest), value);
      CYCLES(14, 4);
      break;
    case 1:		// CZC
      value = readword(src);
      setst_e(value & ~readword(dest), value);
      CYCLES(14, 4);
      break;
    case 2:		// XOR
      value = readword(dest);
      value ^= readword(src);
      setst_lae(value);
      writeword(dest, value);
      CYCLES(14, 4);
      break;
    case 6:		// MPY
      product = readword(dest);
      product *= readword(src);
      writeword(dest, product >> 16);
      writeword(dest + 2, product);
      CYCLES(52, 23);
      break;
    case 7:		// DIV
      value = readword(src);
      high = readword(dest);
      dividend = ((unsigned int)high << 16) | readword(dest + 2);
      if ( value <= high ) {
        STATUS |= ST_OV;
        CYCLES(16, 6);
      } else {
        STATUS &= ~ST_OV;
        writeword(dest, dividend / value);
        writeword(dest + 2, dividend % value);
        CYCLES(92, 28);
      }
      break;
  }
}
// 62afa4
//---------------------------------------------------------------------------

void tms99xx::xop(Word opcode)
{
  Word address = decipheraddr(opcode, 2);

  if ( type < TMS9995_ID )
    readword(address & ~1);		// dummy
  contextswitch(((opcode & 0x3c0) >> 6) * 4 + 0x40);
  STATUS |= ST_X;
  STATUS &= 0xfe0f;
  writereg(R11, address);
  CYCLES(36, 15);
  no_interrupts = 1;
}
// 62b1f4
//---------------------------------------------------------------------------

void tms99xx::ldcr_stcr(Word opcode)
{
  int count = (opcode & 0x3c0) >> 6;
  Word address, value;

  if ( !count )
    count = 16;
  if ( count <= 8 )
    address = decipheraddr(opcode, 1);
  else
    address = decipheraddr(opcode, 2) & ~1;

  // The second read of each instruction is a dummy one

  if ( opcode < 0x3400 ) {		// LDCR
    if ( count <= 8 ) {
      value = readbyte(address);
      readreg(count * 2);
      setst_byte_laep(value);
    } else {
      value = readword(address);
      readreg(count * 2);
      setst_lae(value);
    }
    writeCRU(readreg(R12) >> 1, count, value);
    CYCLES(20 + count * 2, 9 + count * 2);
  } else if ( count <= 8 ) {	// STCR
    readbyte(address);
    readreg(count * 2);
    value = readCRU(readreg(R12) >> 1, count);
    setst_byte_laep(value);
    writebyte(address, value);
    CYCLES(count == 8 ? 44 : 42, 19 + count);
  } else {
    readword(address);
    readreg(count * 2);
    value = readCRU(readreg(R12) >> 1, count);
    setst_lae(value);
    writeword(address, value);
    CYCLES(count == 16 ? 60 : 58, 27 + count);
  }
}
// 62b270
//---------------------------------------------------------------------------

// 4000 - ffff: two operands. The order of the accesses matters for breakpoints.

void tms99xx::h4000w(Word opcode)
{
  Word src = decipheraddr(opcode, 2) & ~1;
  Word dest = decipheraddr(opcode >> 6, 2) & ~1;
  Word a, b;

  switch ( opcode >> 13 ) {
    case 2:		// SZC
      a = readword(dest);
      b = readword(src);
      a &= ~b;
      setst_lae(a);
      writeword(dest, a);
      CYCLES(14, 4);
      break;
    case 3:		// S
      a = readword(dest);
      b = readword(src);
      writeword(dest, setst_sub_laeco(a, b));
      CYCLES(14, 4);
      break;
    case 4:		// C
      a = readword(dest);
      b = readword(src);
      setst_c_lae(a, b);
      CYCLES(14, 4);
      break;
    case 5:		// A
      a = readword(dest);
      b = readword(src);
      writeword(dest, setst_add_laeco(a, b));
      CYCLES(14, 4);
      break;
    case 6:		// MOV
      b = readword(src);
      setst_lae(b);
      readword(dest);			// dummy
      writeword(dest, b);
      CYCLES(14, 3);
      break;
    case 7:		// SOC
      a = readword(dest);
      b = readword(src);
      a |= b;
      setst_lae(a);
      writeword(dest, a);
      CYCLES(14, 4);
      break;
  }
}
// 62b4ac
//---------------------------------------------------------------------------

void tms99xx::h4000b(Word opcode)
{
  Word src = decipheraddr(opcode, 1);
  Word dest = decipheraddr(opcode >> 6, 1);
  Byte a, b;

  switch ( opcode >> 13 ) {
    case 2:		// SZCB
      a = readbyte(dest);
      b = readbyte(src);
      a &= ~b;
      setst_byte_laep(a);
      writebyte(dest, a);
      CYCLES(14, 4);
      break;
    case 3:		// SB
      b = readbyte(src);
      a = readbyte(dest);
      writebyte(dest, setst_subbyte_laecop(a, b));
      CYCLES(14, 4);
      break;
    case 4:		// CB
      b = readbyte(src);
      a = readbyte(dest);
      setst_c_lae(a << 8, b << 8);
      if ( odd_parity[b] )
        STATUS |= ST_OP;
      else
        STATUS &= ~ST_OP;
      CYCLES(14, 4);
      break;
    case 5:		// AB
      b = readbyte(src);
      a = readbyte(dest);
      writebyte(dest, setst_addbyte_laecop(a, b));
      CYCLES(14, 4);
      break;
    case 6:		// MOVB
      b = readbyte(src);
      setst_byte_laep(b);
      readbyte(dest);			// dummy
      writebyte(dest, b);
      CYCLES(14, 3);
      break;
    case 7:		// SOCB
      a = readbyte(dest);
      b = readbyte(src);
      a |= b;
      setst_byte_laep(a);
      writebyte(dest, a);
      CYCLES(14, 4);
      break;
  }
}
// 62b6dc
//---------------------------------------------------------------------------

void tms99xx::exec(Word opcode)
{
  opcode_t handler;

  if ( type < TMS9995_ID )
    handler = table9980[opcode >> 9];
  else
    handler = table9995[opcode >> 8];
  (this->*handler)(opcode);
}
// 62b940
//---------------------------------------------------------------------------

Word tms99xx::logical_right_shift(Word value, int count)
{
  return value >> count;
}
// 62b970
//---------------------------------------------------------------------------

short tms99xx::arithmetic_right_shift(short value, int count)
{
  return value >> count;
}
// 62b984
//---------------------------------------------------------------------------

// Part of the functions that follow

void tms99xx::setst_sign(short value)
{
  if ( value > 0 )
    STATUS |= ST_LGT | ST_AGT;
  else if ( value < 0 )
    STATUS |= ST_LGT;
  else
    STATUS |= ST_EQ;
}
//---------------------------------------------------------------------------

// v20.1 uses the signed value as the index of its table, so that it takes the
// parity of a negative byte from whatever is in front of it (the brightness of
// the lamps). Only CB does it right there.

void tms99xx::setst_parity(signed char value)
{
  if ( odd_parity[(Byte)value] )
    STATUS |= ST_OP;
  else
    STATUS &= ~ST_OP;
}
//---------------------------------------------------------------------------

void tms99xx::setst_lae(short value)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ);
  setst_sign(value);
}
// 62b9b0
//---------------------------------------------------------------------------

void tms99xx::setst_byte_laep(signed char value)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ);
  setst_sign(value);
  setst_parity(value);
}
// 62b9d8
//---------------------------------------------------------------------------

void tms99xx::setst_e(Word value, Word to)
{
  if ( value == to )
    STATUS |= ST_EQ;
  else
    STATUS &= ~ST_EQ;
}
// 62ba18
//---------------------------------------------------------------------------

void tms99xx::setst_c_lae(Word to, Word value)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ);
  if ( value == to )
    STATUS |= ST_EQ;
  else {
    if ( (short)value > (short)to )
      STATUS |= ST_AGT;
    if ( value > to )
      STATUS |= ST_LGT;
  }
}
// 62ba2c
//---------------------------------------------------------------------------

short tms99xx::setst_add_laeco(int a, int b)
{
  int res = (a & 0xffff) + (b & 0xffff);

  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV);
  if ( res & 0x10000 )
    STATUS |= ST_C;
  if ( (res ^ b) & (res ^ a) & 0x8000 )
    STATUS |= ST_OV;
  setst_sign(res);
  return res;
}
// 62ba58
//---------------------------------------------------------------------------

short tms99xx::setst_sub_laeco(int a, int b)
{
  int res = (a & 0xffff) - (b & 0xffff);

  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV);
  if ( !(res & 0x10000) )
    STATUS |= ST_C;
  if ( (a ^ b) & (a ^ res) & 0x8000 )
    STATUS |= ST_OV;
  setst_sign(res);
  return res;
}
// 62bab8
//---------------------------------------------------------------------------

signed char tms99xx::setst_addbyte_laecop(int a, int b)
{
  int res = (a & 0xff) + (b & 0xff);

  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV | ST_OP);
  if ( res & 0x100 )
    STATUS |= ST_C;
  if ( (res ^ b) & (res ^ a) & 0x80 )
    STATUS |= ST_OV;
  setst_sign((signed char)res);
  setst_parity(res);
  return res;
}
// 62bb18
//---------------------------------------------------------------------------

signed char tms99xx::setst_subbyte_laecop(int a, int b)
{
  int res = (a & 0xff) - (b & 0xff);

  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV | ST_OP);
  if ( !(res & 0x100) )
    STATUS |= ST_C;
  if ( (a ^ b) & (a ^ res) & 0x80 )
    STATUS |= ST_OV;
  setst_sign((signed char)res);
  setst_parity(res);
  return res;
}
// 62bb90
//---------------------------------------------------------------------------

void tms99xx::setst_laeo(short value)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_OV);
  setst_sign(value);
  if ( (Word)value == 0x8000 )
    STATUS |= ST_OV;
}
// 62bc08
//---------------------------------------------------------------------------

Word tms99xx::setst_sra_laec(short a, Word count)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C);
  if ( count ) {
    a = arithmetic_right_shift(a, count - 1);
    if ( a & 1 )
      STATUS |= ST_C;
    a = arithmetic_right_shift(a, 1);
  }
  setst_sign(a);
  return a;
}
// 62bc40
//---------------------------------------------------------------------------

Word tms99xx::setst_srl_laec(Word a, Word count)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C);
  if ( count ) {
    a = logical_right_shift(a, count - 1);
    if ( a & 1 )
      STATUS |= ST_C;
    a = logical_right_shift(a, 1);
  }
  setst_sign(a);
  return a;
}
// 62bc9c
//---------------------------------------------------------------------------

Word tms99xx::setst_src_laec(Word a, Word count)
{
  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C);
  if ( count ) {
    a = logical_right_shift(a, count) | (a << (16 - count));
    if ( a & 0x8000 )
      STATUS |= ST_C;
  }
  setst_sign(a);
  return a;
}
// 62bcf8
//---------------------------------------------------------------------------

Word tms99xx::setst_sla_laeco(Word a, Word count)
{
  Word mask, out;

  STATUS &= ~(ST_LGT | ST_AGT | ST_EQ | ST_C | ST_OV);
  if ( count ) {
    mask = count < 16 ? 0xffff << (15 - count) : 0;
    out = a & mask;				// bits that pass the sign
    if ( out && out != mask )
      STATUS |= ST_OV;
    a <<= count - 1;
    if ( a & 0x8000 )
      STATUS |= ST_C;
    a <<= 1;
  }
  setst_sign(a);
  return a;
}
// 62bd60
//---------------------------------------------------------------------------

// Part of 62bdd4 and 62bec0

Word tms99xx::read_dasm(Byte page)
{
  Word value = read_immediate(dasm_pc, page) << 8;

  value += read_immediate(dasm_pc + 1, page);
  dasm_pc += 2;
  return value;
}
//---------------------------------------------------------------------------

char *tms99xx::print_arg(int mode, int arg, Byte page)
{
  static char temp[20];							// ba0e00
  int base;

  switch ( mode ) {
    case 0:
      sprintf(temp, "R%d", arg);
      break;
    case 1:
      sprintf(temp, "*R%d", arg);
      break;
    case 2:
      base = read_dasm(page);
      if ( arg )
        sprintf(temp, "@$%04x(R%d)", base, arg);
      else
        sprintf(temp, "$%04x", base);
      break;
    case 3:
      sprintf(temp, "*R%d+", arg);
      break;
  }
  return temp;
}
// 62bdd4
//---------------------------------------------------------------------------

int tms99xx::dasm(int pc, char *buff, Byte page)
{
  int op, opc, smode, sarg, darg, value, i;
  char text[100], *ptr = text;

  dasm_pc = pc;
  op = read_dasm(page);
  smode = (op >> 4) & 3;
  sarg = op & 0x0f;
  darg = (op >> 6) & 0x0f;
  text[0] = 0;

  if ( (opc = ops0to3[op >> 12]) != _ill ) {
    ptr += sprintf(ptr, "%-4s ", token[opc]);
    strcat(ptr, print_arg(smode, sarg, page));
    strcat(ptr, ",");
    strcat(ptr, print_arg((op >> 10) & 3, darg, page));
  } else if ( op < 0x4000 && (opc = ops2to5[(op >> 10) & 0x0f]) != _ill ) {
    if ( !darg && (opc == _ldcr || opc == _stcr) )
      darg = 16;
    if ( opc == _xop || opc == _ldcr || opc == _stcr )
      sprintf(ptr, "%-4s %s,%d", token[opc], print_arg(smode, sarg, page), darg);
    else
      sprintf(ptr, "%-4s %s,R%d", token[opc], print_arg(smode, sarg, page), darg);
  } else if ( op < 0x2000 && (opc = ops3to7[(op >> 8) & 0x1f]) != _ill ) {
    if ( opc >= _sbo && opc <= _tb ) {
      if ( op & 0x80 )
        sprintf(ptr, "%-4s $-%02x", token[opc], op & 0xff);
      else
        sprintf(ptr, "%-4s $%02x", token[opc], op & 0xff);
    } else if ( opc >= _jeq && opc <= _jop )
      sprintf(ptr, "%-4s $%04x", token[opc], (dasm_pc + (signed char)op * 2) & 0xffff);
    else
      sprintf(ptr, "%-4s R%d,%d", token[opc], sarg, (op >> 4) & 0x0f);
  } else if ( op < 0x800 && (opc = ops5to9[(op >> 6) & 0x1f]) != _ill )
    sprintf(ptr, "%-4s %s", token[opc], print_arg(smode, sarg, page));
  else if ( op < 0x400 && (opc = ops6to10[(op >> 5) & 0x1f]) != _ill ) {
    if ( opc <= _ori ) {
      value = read_dasm(page);
      sprintf(ptr, "%-4s R%d,#%04x", token[opc], sarg, value);
    } else if ( opc == _lwpi || opc == _limi ) {
      value = read_dasm(page);
      sprintf(ptr, "%-4s #%04x", token[opc], value);
    } else if ( opc == _stst || opc == _stwp )
      sprintf(ptr, "%-4s R%d", token[opc], sarg);
    else
      sprintf(ptr, "%-4s", token[opc]);
  } else
    sprintf(ptr, "data $%04x", op);

  buff += sprintf(buff, "%02X:%04X   ", page, pc);
  for ( i = 0; i < 6; i++ )
    if ( i < dasm_pc - pc )
      buff += sprintf(buff, "%02x ", read_immediate(pc + i, page));
    else
      buff += sprintf(buff, "   ");
  strcpy(buff, text);
  return dasm_pc - pc;
}
// 62bec0
//---------------------------------------------------------------------------
