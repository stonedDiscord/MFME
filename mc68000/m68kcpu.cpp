/* ======================================================================== */
/* ========================= LICENSING & COPYRIGHT ======================== */
/* ======================================================================== */

#if 0
static const char* copyright_notice =
"MUSASHI\n"
"Version 2.1 (1999-07-20)\n"
"A portable Motorola M680x0 processor emulation engine.\n"
"Copyright 1999 Karl Stenerud.  All rights reserved.\n"
"\n"
"This code may be freely used for non-commercial purpooses as long as this\n"
"copyright notice remains unaltered in the source code and any binary files\n"
"containing this code in compiled form.\n"
"\n"
"Any commercial ventures wishing to use this code must contact the author\n"
"(Karl Stenerud) to negotiate commercial licensing terms.\n"
"\n"
"The latest version of this code can be obtained at:\n"
"(homepage pending)\n"
;
#endif


/* ======================================================================== */
/* ================================= NOTES ================================ */
/* ======================================================================== */



/* ======================================================================== */
/* ================================ INCLUDES ============================== */
/* ======================================================================== */

//#include <stdio.h>
#include "typedefs.h"
#include "m68kcpu.h"
#include "68307timer.h"
#include "68307serial.h"
#include "sim.h"
#include "mbus.h"
//#include "m68kops.hpp"

/* ======================================================================== */
/* =============================== PROTOTYPES ============================= */
/* ======================================================================== */

/* Build the opcode handler table */
//void m68ki_build_opcode_table(void);

extern char buffer[];

/* ======================================================================== */
/* ================================= DATA ================================= */
/* ======================================================================== */

/* Mask which bits of the SR ar eimplemented */
uint m68k_sr_implemented_bits[33] =
{
   0x0000, /* invalid */
   0xa71f, /* 68000:   T1 -- S  -- -- I2 I1 I0 -- -- -- X  N  Z  V  C  */
   0xa71f, /* 68010:   T1 -- S  -- -- I2 I1 I0 -- -- -- X  N  Z  V  C  */
   0x0000, /* invalid */
   0xf71f, /* 68EC020: T1 T0 S  M  -- I2 I1 I0 -- -- -- X  N  Z  V  C  */
   0x0000, /* invalid */
   0x0000, /* invalid */
   0x0000, /* invalid */
   0xf71f, /* 68020:   T1 T0 S  M  -- I2 I1 I0 -- -- -- X  N  Z  V  C  */
   0, 0, 0, 0, 0, 0, 0,
   0xf71f, /* 5206 */
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0xf71f, /* 5372 */
}; // aa7958


/* Used when checking for pending interrupts */
uint8 m68k_int_masks[] = {0xfe, 0xfc, 0xf8, 0xf0, 0xe0, 0xc0, 0x80, 0x80}; // aa7944

/* Used by shift & rotate instructions */
uint8 m68k_shift_8_table[65] =
{
    0x00, 0x80, 0xc0, 0xe0, 0xf0, 0xf8, 0xfc, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};
uint16 m68k_shift_16_table[65] =
{
    0x0000, 0x8000, 0xc000, 0xe000, 0xf000, 0xf800, 0xfc00, 0xfe00, 0xff00, 0xff80, 0xffc0, 0xffe0,
    0xfff0, 0xfff8, 0xfffc, 0xfffe, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
    0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
    0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
    0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff, 0xffff,
    0xffff, 0xffff, 0xffff, 0xffff, 0xffff
};
uint m68k_shift_32_table[65] =
{
    0x00000000, 0x80000000, 0xc0000000, 0xe0000000, 0xf0000000, 0xf8000000, 0xfc000000, 0xfe000000,
    0xff000000, 0xff800000, 0xffc00000, 0xffe00000, 0xfff00000, 0xfff80000, 0xfffc0000, 0xfffe0000,
    0xffff0000, 0xffff8000, 0xffffc000, 0xffffe000, 0xfffff000, 0xfffff800, 0xfffffc00, 0xfffffe00,
    0xffffff00, 0xffffff80, 0xffffffc0, 0xffffffe0, 0xfffffff0, 0xfffffff8, 0xfffffffc, 0xfffffffe,
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff,
    0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff, 0xffffffff
};


/* Number of clock cycles to use for exception processing.
 * I used 4 for any vectors that are undocumented for processing times.
 */
uint8 m68k_exception_cycle_table[256] =
{
   40, /*  0: Reset - should never be called                                 */
   40, /*  1: Reset - should never be called                                 */
   50, /*  2: Bus Error                                (unused in emulation) */
   50, /*  3: Address Error                            (unused in emulation) */
   34, /*  4: Illegal Instruction                                            */
   38, /*  5: Divide by Zero -- ASG: changed from 42                         */
   40, /*  6: CHK -- ASG: chanaged from 44                                   */
   34, /*  7: TRAPV                                                          */
   34, /*  8: Privilege Violation                                            */
   34, /*  9: Trace                                                          */
    4, /* 10: 1010                                                           */
    4, /* 11: 1111                                                           */
    4, /* 12: RESERVED                                                       */
    4, /* 13: Coprocessor Protocol Violation           (unused in emulation) */
    4, /* 14: Format Error                             (unused in emulation) */
   44, /* 15: Uninitialized Interrupt                                        */
    4, /* 16: RESERVED                                                       */
    4, /* 17: RESERVED                                                       */
    4, /* 18: RESERVED                                                       */
    4, /* 19: RESERVED                                                       */
    4, /* 20: RESERVED                                                       */
    4, /* 21: RESERVED                                                       */
    4, /* 22: RESERVED                                                       */
    4, /* 23: RESERVED                                                       */
   44, /* 24: Spurious Interrupt                                             */
   44, /* 25: Level 1 Interrupt Autovector                                   */
   44, /* 26: Level 2 Interrupt Autovector                                   */
   44, /* 27: Level 3 Interrupt Autovector                                   */
   44, /* 28: Level 4 Interrupt Autovector                                   */
   44, /* 29: Level 5 Interrupt Autovector                                   */
   44, /* 30: Level 6 Interrupt Autovector                                   */
   44, /* 31: Level 7 Interrupt Autovector                                   */
   34, /* 32: TRAP #0 -- ASG: chanaged from 38                               */
   34, /* 33: TRAP #1                                                        */
   34, /* 34: TRAP #2                                                        */
   34, /* 35: TRAP #3                                                        */
   34, /* 36: TRAP #4                                                        */
   34, /* 37: TRAP #5                                                        */
   34, /* 38: TRAP #6                                                        */
   34, /* 39: TRAP #7                                                        */
   34, /* 40: TRAP #8                                                        */
   34, /* 41: TRAP #9                                                        */
   34, /* 42: TRAP #10                                                       */
   34, /* 43: TRAP #11                                                       */
   34, /* 44: TRAP #12                                                       */
   34, /* 45: TRAP #13                                                       */
   34, /* 46: TRAP #14                                                       */
   34, /* 47: TRAP #15                                                       */
    4, /* 48: FP Branch or Set on Unknown Condition    (unused in emulation) */
    4, /* 49: FP Inexact Result                        (unused in emulation) */
    4, /* 50: FP Divide by Zero                        (unused in emulation) */
    4, /* 51: FP Underflow                             (unused in emulation) */
    4, /* 52: FP Operand Error                         (unused in emulation) */
    4, /* 53: FP Overflow                              (unused in emulation) */
    4, /* 54: FP Signaling NAN                         (unused in emulation) */
    4, /* 55: FP Unimplemented Data Type               (unused in emulation) */
    4, /* 56: MMU Configuration Error                  (unused in emulation) */
    4, /* 57: MMU Illegal Operation Error              (unused in emulation) */
    4, /* 58: MMU Access Level Violation Error         (unused in emulation) */
    4, /* 59: RESERVED                                                       */
    4, /* 60: RESERVED                                                       */
    4, /* 61: RESERVED                                                       */
    4, /* 62: RESERVED                                                       */
    4, /* 63: RESERVED                                                       */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /*  64- 79: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /*  80- 95: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /*  96-111: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 112-127: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 128-143: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 144-159: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 160-175: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 176-191: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 192-207: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 208-223: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 224-239: User Defined */
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, /* 240-255: User Defined */
};



/* ======================================================================== */
/* ================================= API ================================== */
/* ======================================================================== */

void mc68000::m68k_set_cpu_mode(int cpu_mode)
{
   switch(cpu_mode)
   {
      case M68K_CPU_MODE_68000:
      case M68K_CPU_MODE_68010:
      case M68K_CPU_MODE_68EC020:
      case M68K_CPU_MODE_68020:
      case M68K_CPU_MODE_5206:
      case M68K_CPU_MODE_5372:
         CPU_MODE = cpu_mode;
         return;
      default:
         CPU_MODE = M68K_DEFAULT_CPU_MODE;
   }
}
// 5698d8

/* Execute one instruction */
int mc68000::execute(void)
{
   num_clks = 0;

   /* Make sure we're not stopped */
   if(!CPU_STOPPED)
   {
      /* ASG: update cycles */
      num_clks += CPU_INT_CYCLES;
      CPU_INT_CYCLES = 0;

      CPU_PPC = CPU_PC;

      /* Read an instruction and call its handler */
      CPU_IR = m68ki_read_instruction();
      (this->*m68k_instruction_jump_table[CPU_IR])();
   } else
     num_clks = 20;

   return num_clks;
}
// 56990c

mc68000::mc68000()
{
  g_initialized = 0;
  m68k_cpu_dar[0] = this->CPU_D;
  m68k_cpu_dar[1] = this->CPU_A;
  m68k_movem_pi_table[0] = this->CPU_D;
  m68k_movem_pi_table[1] = this->CPU_D+1;
  m68k_movem_pi_table[2] = this->CPU_D+2;
  m68k_movem_pi_table[3] = this->CPU_D+3;
  m68k_movem_pi_table[4] = this->CPU_D+4;
  m68k_movem_pi_table[5] = this->CPU_D+5;
  m68k_movem_pi_table[6] = this->CPU_D+6;
  m68k_movem_pi_table[7] = this->CPU_D+7;
  m68k_movem_pi_table[8] = this->CPU_A;
  m68k_movem_pi_table[9] = this->CPU_A+1;
  m68k_movem_pi_table[10] = this->CPU_A+2;
  m68k_movem_pi_table[11] = this->CPU_A+3;
  m68k_movem_pi_table[12] = this->CPU_A+4;
  m68k_movem_pi_table[13] = this->CPU_A+5;
  m68k_movem_pi_table[14] = this->CPU_A+6;
  m68k_movem_pi_table[15] = this->CPU_A+7;
  m68k_movem_pd_table[0] = this->CPU_A+7;
  m68k_movem_pd_table[1] = this->CPU_A+6;
  m68k_movem_pd_table[2] = this->CPU_A+5;
  m68k_movem_pd_table[3] = this->CPU_A+4;
  m68k_movem_pd_table[4] = this->CPU_A+3;
  m68k_movem_pd_table[5] = this->CPU_A+2;
  m68k_movem_pd_table[6] = this->CPU_A+1;
  m68k_movem_pd_table[7] = this->CPU_A;
  m68k_movem_pd_table[8] = this->CPU_D+7;
  m68k_movem_pd_table[9] = this->CPU_D+6;
  m68k_movem_pd_table[10] = this->CPU_D+5;
  m68k_movem_pd_table[11] = this->CPU_D+4;
  m68k_movem_pd_table[12] = this->CPU_D+3;
  m68k_movem_pd_table[13] = this->CPU_D+2;
  m68k_movem_pd_table[14] = this->CPU_D+1;
  m68k_movem_pd_table[15] = this->CPU_D;
  m68k_emulation_initialized = 0;
  unused_handler = NULL;
}
// 569978

uint mc68000::getccr(void)
{
  return m68ki_get_sr();
}
// 569b50

/* Reset the M68K */
void mc68000::reset(int cpu_mode)
{
   CPU_HALTED = 0;
   CPU_STOPPED = 0;
   CPU_INT_STATE = 0;	/* ASG: changed from CPU_INTS_PENDING */
   CPU_T1 = CPU_T0 = 0;
   CPU_S = 1;
   CPU_M = 0;
   CPU_INT_MASK = 7;
   CPU_VBR = 0;
   reset_pending = 0;
   CPU_A[7] = m68ki_read_32(0);
   m68ki_set_pc(m68ki_read_32(4));
   CPU_PPC = CPU_PC;
   nmi_active = false;

   if (CPU_MODE == 0) CPU_MODE = M68K_DEFAULT_CPU_MODE;	/* KW 990319 */
   m68k_set_cpu_mode(cpu_mode);

   /* The first call to this function initializes the opcode handler jump table */
   if(!m68k_emulation_initialized)
   {
      m68ki_build_opcode_table(m68k_opcode_handler_table);
      m68k_emulation_initialized = 1;
   }
}
// 569bfc


/* ======================================================================== */
/* =========================== UTILITY FUNCTIONS ========================== */
/* ======================================================================== */

uint mc68000::m68ki_get_ea_ix(void)
{
   uint extension = m68ki_read_imm_16();
   uint ea_index = m68k_cpu_dar[EXT_INDEX_AR(extension)!=0][EXT_INDEX_REGISTER(extension)];
   uint base = AY;
   uint outer = 0;

   /* Sign-extend the index value if needed */
   if(!EXT_INDEX_LONG(extension))
      ea_index = MAKE_INT_16(ea_index);

   /* If we're running 010 or less, there's no scale or full extension word mode */
   if(CPU_MODE & CPU_MODE_010_LESS)
      return base + ea_index + MAKE_INT_8(extension);

   /* Scale the index value */
   ea_index <<= EXT_INDEX_SCALE(extension);

   /* If we're using brief extension mode, we are done */
   if(EXT_BRIEF_FORMAT(extension))
      return base + ea_index + MAKE_INT_8(extension);

   /* Decode the long extension format */
   if(EXT_IX_SUPPRESSED(extension))
      ea_index = 0;
   if(EXT_BR_SUPPRESSED(extension))
      base = 0;
   if(EXT_BD_PRESENT(extension))
      base += EXT_BD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_NO_MEMORY_INDIRECT(extension))
      return base + ea_index;

   if(EXT_OD_PRESENT(extension))
      outer = EXT_OD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_POSTINDEX(extension))
      return m68ki_read_32(base) + ea_index + outer;
   return m68ki_read_32(base + ea_index) + outer;
}
// 569cd0

/* Decode address register indirect with index for MOVE destination */
uint mc68000::m68ki_get_ea_ix_dst(void)
{
   uint extension = m68ki_read_imm_16();
   uint ea_index = m68k_cpu_dar[EXT_INDEX_AR(extension)!=0][EXT_INDEX_REGISTER(extension)];
   uint base = AX; /* This is the only thing different from m68ki_get_ea_ix() */
   uint outer = 0;

   /* Sign-extend the index value if needed */
   if(!EXT_INDEX_LONG(extension))
      ea_index = MAKE_INT_16(ea_index);

   /* If we're running 010 or less, there's no scale or full extension word mode */
   if(CPU_MODE & CPU_MODE_010_LESS)
      return base + ea_index + MAKE_INT_8(extension);

   /* Scale the index value */
   ea_index <<= EXT_INDEX_SCALE(extension);

   /* If we're using brief extension mode, we are done */
   if(EXT_BRIEF_FORMAT(extension))
      return base + ea_index + MAKE_INT_8(extension);

   /* Decode the long extension format */
   if(EXT_IX_SUPPRESSED(extension))
      ea_index = 0;
   if(EXT_BR_SUPPRESSED(extension))
      base = 0;
   if(EXT_BD_PRESENT(extension))
      base += EXT_BD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_NO_MEMORY_INDIRECT(extension))
      return base + ea_index;

   if(EXT_OD_PRESENT(extension))
      outer = EXT_OD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_POSTINDEX(extension))
      return m68ki_read_32(base) + ea_index + outer;
   return m68ki_read_32(base + ea_index) + outer;
}
// 569df4

/* Decode program counter indirect with index */
uint mc68000::m68ki_get_ea_pcix(void)
{
   uint base = (CPU_PC+=2) - 2;
   uint extension = m68ki_read_16(base);
   uint ea_index = m68k_cpu_dar[EXT_INDEX_AR(extension)!=0][EXT_INDEX_REGISTER(extension)];
   uint outer = 0;

   /* Sign-extend the index value if needed */
   if(!EXT_INDEX_LONG(extension))
      ea_index = MAKE_INT_16(ea_index);

   /* If we're running 010 or less, there's no scale or full extension word mode */
   if(CPU_MODE & CPU_MODE_010_LESS)
      return base + ea_index + MAKE_INT_8(extension);

   /* Scale the index value */
   ea_index <<= EXT_INDEX_SCALE(extension);

   /* If we're using brief extension mode, we are done */
   if(EXT_BRIEF_FORMAT(extension))
      return base + ea_index + MAKE_INT_8(extension);

   /* Decode the long extension format */
   if(EXT_IX_SUPPRESSED(extension))
      ea_index = 0;
   if(EXT_BR_SUPPRESSED(extension))
      base = 0;
   if(EXT_BD_PRESENT(extension))
      base += EXT_BD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_NO_MEMORY_INDIRECT(extension))
      return base + ea_index;

   if(EXT_OD_PRESENT(extension))
      outer = EXT_OD_LONG(extension) ? m68ki_read_imm_32() : MAKE_INT_16(m68ki_read_imm_16());
   if(EXT_POSTINDEX(extension))
      return m68ki_read_32(base) + ea_index + outer;
   return m68ki_read_32(base + ea_index) + outer;
}
// 569f1c


/* Set the S flag and change the active stack pointer. */
void mc68000::m68ki_set_s_flag(int value)
{
   /* ASG: Only do the rest if we're changing */
   value = (value != 0);
   if (CPU_S != value)
   {
      /* Backup the old stack pointer */
      CPU_SP[CPU_S | (CPU_M & (CPU_S<<1))] = CPU_A[7];
      /* Set the S flag */
      CPU_S = value;
      /* Set the new stack pointer */
      CPU_A[7] = CPU_SP[CPU_S | (CPU_M & (CPU_S<<1))];
   }
}
// 56a044

/* Set the S and M flags and change the active stack pointer. */
void mc68000::m68ki_set_sm_flag(int s_value, int m_value)
{
   /* ASG: Only do the rest if we're changing */
   s_value = (s_value != 0);
   m_value = (m_value != 0 && CPU_MODE & CPU_MODE_EC020_PLUS)<<1;
   if (CPU_S != s_value || CPU_M != m_value)
   {
      /* Backup the old stack pointer */
      CPU_SP[CPU_S | (CPU_M & (CPU_S<<1))] = CPU_A[7];
      /* Set the S and M flags */
      CPU_S = s_value != 0;
      CPU_M = (m_value != 0 && CPU_MODE & CPU_MODE_EC020_PLUS)<<1;
      /* Set the new stack pointer */
      CPU_A[7] = CPU_SP[CPU_S | (CPU_M & (CPU_S<<1))];
   }
}
// 56a098


/* Set the condition code register */
void mc68000::m68ki_set_ccr(uint value)
{
   CPU_X = BIT_4(value);
   CPU_N = BIT_3(value);
   CPU_NOT_Z = !BIT_2(value);
   CPU_V = BIT_1(value);
   CPU_C = BIT_0(value);
}
// 56a134

/* Set the status register */
void mc68000::m68ki_set_sr(uint value)
{
   /* Mask out the "unimplemented" bits */
   value &= m68k_sr_implemented_bits[CPU_MODE];

   /* Now set the status register */
   CPU_T1 = BIT_F(value);
   CPU_T0 = BIT_E(value);
   CPU_INT_MASK = (value >> 8) & 7;
   CPU_X = BIT_4(value);
   CPU_N = BIT_3(value);
   CPU_NOT_Z = !BIT_2(value);
   CPU_V = BIT_1(value);
   CPU_C = BIT_0(value);
   m68ki_set_sm_flag(BIT_D(value), BIT_C(value));
}
// 56a170


/* I set the PC this way to let host programs be nicer.
 * This is mainly for programs running from separate ram banks.
 * If the host program knows where the PC is, it can offer faster
 * ram access times for data to be retrieved immediately following
 * the PC.
 */
void mc68000::m68ki_set_pc(uint address)
{
   CPU_PC = address & 0xffffff;
}
// 56a1fc


/* Process an exception */
void mc68000::m68ki_exception(uint vector)
{
   /* Save the old status register */
   uint old_sr = m68ki_get_sr();

   /* Use up some clock cycles */
   USE_CLKS(m68k_exception_cycle_table[vector]);

   /* Turn off stopped state and trace flag, clear pending traces */
   CPU_STOPPED = 0;
   CPU_T1 = CPU_T0 = 0;
   /* Enter supervisor mode */
   m68ki_set_s_flag(1);
   /* Push a stack frame */
   if(CPU_MODE & CPU_MODE_010_PLUS)
      m68ki_push_16(vector<<2); /* This is format 0 */
   m68ki_push_32(CPU_PPC);	/* save previous PC, ie. PC that contains an offending instruction */
   m68ki_push_16(old_sr);
   /* Generate a new program counter from the vector */
   m68ki_set_pc(m68ki_read_32((vector<<2)+CPU_VBR));
}
// 56a20c


/* Process an interrupt (or trap) */
void mc68000::m68ki_interrupt(uint vector)
{
   /* Save the old status register */
   uint old_sr = m68ki_get_sr();

   /* Use up some clock cycles */
   USE_CLKS(m68k_exception_cycle_table[vector]);
   CPU_INT_CYCLES += m68k_exception_cycle_table[vector];

   /* Turn off stopped state and trace flag, clear pending traces */
   CPU_STOPPED = 0;
   CPU_T1 = CPU_T0 = 0;
   /* Enter supervisor mode */
   m68ki_set_s_flag(1);
   /* Push a stack frame */
   if(CPU_MODE & CPU_MODE_010_PLUS)
      m68ki_push_16(vector<<2); /* This is format 0 */
   m68ki_push_32(CPU_PC);
   m68ki_push_16(old_sr);
   /* Generate a new program counter from the vector */
   m68ki_set_pc(m68ki_read_32((vector<<2)+CPU_VBR));
}
// 56a364


bool mc68000::signal_interrupt(uint mask, uint vector)
{
   mask &= 7;   // the module registers may hold more, v20.1 does not check it
   uint pending_mask = 1 << mask;

   if (!(pending_mask & m68k_int_masks[CPU_INT_MASK]))
      return true;

   /* Generate an interupt */
   m68ki_interrupt(vector);

   /* Set the interrupt mask to the level of the one being serviced */
   CPU_INT_MASK = mask;
   return false;
}
// 56a4c8

bool mc68000::signal_interrupt(uint16 ilr)
{
   uint pending_mask = 1 << ((ilr & 0x700) >> 8);

   if (!(pending_mask & m68k_int_masks[CPU_INT_MASK]))
      return true;

   m68ki_interrupt(ilr & 0xff);
   CPU_INT_MASK = (ilr & 0x700) >> 8;
   return false;
}
// 56a508


/* ======================================================================== */
/* =========================== UTILITY FUNCTIONS ========================== */
/* ======================================================================== */

/* Read memory from anywhere. */
uint8 mc68000::m68ki_read_8(uint address)
{
   return m68k_read_memory_8(address);
}
// 56a554
uint16 mc68000::m68ki_read_16(uint address)
{
   return m68k_read_memory_16(address);
}
// 56a55c
uint mc68000::m68ki_read_32(uint address)
{
   return m68k_read_memory_32(address);
}
// 56a564

/* Write memory to anywhere. */
void mc68000::m68ki_write_8(uint address, uint8 value)
{
   m68k_write_memory_8(address, value);
}
// 56a56c
void mc68000::m68ki_write_16(uint address, uint16 value)
{
   m68k_write_memory_16(address, value);
}
// 56a574
void mc68000::m68ki_write_32(uint address, uint value)
{
   m68k_write_memory_32(address, value);
}
// 56a57c

/* Read memory immediately following the PC. */
uint8 mc68000::m68ki_read_imm_8(void)
{
   CPU_PC += 2;
   return m68k_read_immediate_8(CPU_PC-1);
}
// 56a584
uint16 mc68000::m68ki_read_imm_16(void)
{
   CPU_PC += 2;
   return m68k_read_immediate_16(CPU_PC-2);
}
// 56a598
uint mc68000::m68ki_read_imm_32(void)
{
   CPU_PC += 4;
   return m68k_read_immediate_32(CPU_PC-4);
}
// 56a5b0

/* Read an instruction immediately following the PC. */
uint16 mc68000::m68ki_read_instruction(void)
{
   CPU_PC += 2;
   return m68k_read_instruction(CPU_PC-2);
}
// 56a5c8

/* Read/Write data with a specific function code (used by MOVES) */
uint mc68000::m68ki_read_8_fc(uint address, uint fc)
{
   return m68k_read_memory_8(address);
}
// 56a5e0
uint mc68000::m68ki_read_16_fc(uint address, uint fc)
{
   return m68k_read_memory_16(address);
}
// 56a5f8
uint mc68000::m68ki_read_32_fc(uint address, uint fc)
{
   return m68k_read_memory_32(address);
}
// 56a610

void mc68000::m68ki_write_8_fc(uint address, uint fc, uint value)
{
   m68k_write_memory_8(address, value);
}
// 56a618
void mc68000::m68ki_write_16_fc(uint address, uint fc, uint value)
{
   m68k_write_memory_16(address, value);
}
// 56a62c
void mc68000::m68ki_write_32_fc(uint address, uint fc, uint value)
{
   m68k_write_memory_32(address, value);
}
// 56a640

void mc68000::padat_updated(uint16 changed, uint16 value)
{
}
// 56a654
void mc68000::pbdat_updated(uint16 changed, uint16 value)
{
}
// 56a658
void mc68000::ppdat_updated(uint8 changed, uint8 value)
{
}
// 56a65c
uint8 mc68000::ppdat_read(uint8 ddr)
{
   return 0;
}
// 56a660
void mc68000::mbus_start(uint8 device, uint8 rw, bool *ack)
{
}
// 56a664
void mc68000::mbus_restart(void)
{
}
// 56a66c
void mc68000::mbus_stop(void)
{
}
// 56a670
void mc68000::mbus_write(uint8 device, int address, uint8 data)
{
}
// 56a674
void mc68000::mbus_read(uint8 device, int address, uint8 *data)
{
}
// 56a67c
void mc68000::reset_peripherals(void)
{
}
// 56a684

mc68307::mc68307() : mc68000()
{
  sim = new sim_module(this);
  timer = new timer307;
  serial = new serial307;
  mbus = new mbus_module(this);
}

void mc68307::reset(void)
{
  sim->reset();
  timer->reset();
  serial->reset();
  mbus->reset();
  mc68000::reset();
  mbar_real = 0xbfff;
  scr = 0x0007F010;
}
int mc68307::execute(void)
{

   mc68000::execute();

   timer->tick(num_clks);
   if ( (timer->timer.regs[1].tmr & 0x10) && (timer->timer.regs[1].ter & 2) )
     signal_interrupt( (sim->sim.reg.picr & 0x7000) >> 12, (sim->sim.reg.pivr & 0xf0) | 0x0a );
   if ( (timer->timer.regs[0].tmr & 0x10) && (timer->timer.regs[0].ter & 2) )
     signal_interrupt( (sim->sim.reg.picr & 0x0700) >> 8, (sim->sim.reg.pivr & 0xf0) | 0x0b );
   sim->tick(num_clks);
//   if ( sim->interrupt ) {
//     sim->interrupt = false;
//     signal_interrupt( (sim->sim.reg.picr & 0x700) >> 8, sim->sim.reg.picr & 0xff );
//   }
   serial->tick(num_clks);
   if ( serial->uisr & serial->uimr )
     signal_interrupt( (sim->sim.reg.picr & 0x0070) >> 4, serial->uivr);
   mbus->tick(num_clks);
   if ( (mbus->mbcr & MIEN) && (mbus->mbsr & MIF) )
     signal_interrupt( sim->sim.reg.picr & 0x007, (sim->sim.reg.pivr & 0xf0) | 0x0d );
   /* We get here if the CPU is stopped */
   m68k_clks_left = 0;

	#if A68000_COREDEBUG
		Asgard68000MiniTrace(&CPU_D[0], &CPU_A[0], m68k_peek_pc(), m68k_peek_sr(), m68k_clks_left);
	#endif

   return num_clks;
}

uint mc68307::getcs(uint address, uint fc)
{
struct sim_module::regs *ptr = &sim->sim.reg;

  if ( (ptr->br0 & 1) && ((address & ((ptr->or0&0x1ffc)<<11)) == ((ptr->br0 & 0x1ffc)<<11)) /*&&
         (fc & ~(ptr->br0 & 0xe000)) */)
    return 1;
  else if ( (ptr->br1 & 1) && ((address & ((ptr->or1&0x1ffc)<<11)) == ((ptr->br1 & 0x1ffc)<<11)) /*&&
            (fc & ~(ptr->br1 & 0xe000)) */)
    return 2;
  else if ( (ptr->br2 & 1) && ((address & ((ptr->or2&0x1ffc)<<11)) == ((ptr->br2 & 0x1ffc)<<11)) /*&&
            (fc & ~(ptr->br2 & 0xe000)) */)
    return 3;
  else if ( (ptr->br3 & 1) && ((address & ((ptr->or3 & 0x1ffc)<<11)) == ((ptr->br3 & 0x1ffc)<<11)) /*&&
            (fc & ~(ptr->br3 & 0xe000)) */)
    return 4;
  else
    return 0;
}

uint mc68307::m68ki_read_8(uint address)
{
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        return sim->read8(0x4f-offset);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        return serial->read8(offset-0x100); // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        return timer->read8(0x1f - (offset-0x120)); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        return mbus->read8(offset-0x140); // MBUS Module
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM8 read from %02X", address);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        default:
          break;
      }
      return 0;
    }
   uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
   return m68k_read_memory_8(ADDRESS_68K(address), cs);
  }
}
uint mc68307::m68ki_read_16(uint address)
{
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        return sim->read16(0x4f-offset);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        return 0; // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        return timer->read16(0x1f - (offset-0x120)); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        return 0; // MBUS Module
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM16 read from %02X", address);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        case 0xf2:
          return mbar_real;
        case 0xf4:
          return scr >> 16;
        case 0xf6:
          return scr & 0xffff;
        default:
//          printf("doh");
          break;
      }
      return 0;
    }
   uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
   return m68k_read_memory_16(ADDRESS_68K(address),cs);
  }
}
uint mc68307::m68ki_read_32(uint address)
{
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        return sim->read32(0x4f-offset);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        return 0; // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        return timer->read32(0x1f - (offset-0x120)); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        return 0; // MBUS Module
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM32 read from %02X", address);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        default:
          break;
      }
      return 0;
    }
   uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
   return m68k_read_memory_32(ADDRESS_68K(address),cs);
  }
}


/* Set the function code and write memory to anywhere. */
void mc68307::m68ki_write_8(uint address, uint value)
{
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        sim->write(0x4f-offset, (uint8)value);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        serial->write(offset-0x100, (uint8)value); // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        timer->write(0x1f - (offset-0x120), (uint8)value); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        mbus->write(offset-0x140, (uint8)value); // MBUS Module
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM8 write at %02X value %02x", address, value);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        default:
          break;
      }
      return;
    }
   uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
   m68k_write_memory_8(ADDRESS_68K(address), value, cs);
  }
}
void mc68307::m68ki_write_16(uint address, uint value)
{
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        sim->write(0x4f-offset, (uint16)value);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        ; // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        timer->write(0x1f - (offset-0x120), (uint16)value); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        ;//mbus->write(0x1f - (offset-0x140), (uint16)value);
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM16 write at %02X value %04x", address, value);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        case 0xf2:
          mbar_real = value;
          mbar = (value & 0xfff) << 12;
          mbar_valid = true;
          amask = (value & 0xe000) >> 13;
          if ( value & 0x1000 )
          {
            amask |= 7;
          }
          break;
        case 0xf4:
          scr = (scr & 0xffff) | ( value << 16 );
          break;
        case 0xf6:
          scr = (scr & 0xffff0000) | value;
          break;
        default:
//          printf("doh");
          break;
      }
      return;
    }
    uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
    m68k_write_memory_16(ADDRESS_68K(address), value, cs);
  }
}
void mc68307::m68ki_write_32(uint address, uint value)
{
  m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
  if ( (address & 0xfffff000) == mbar && mbar_valid && !(amask & (1 << m68k_cpu.fc)) )
  {
      uint offset = address - mbar;
      if ( offset < 0x50 ) {
        sim->write(0x4f-offset,value);
      } else if ( offset >= 0x100 && offset < 0x120 ) {
        ; // Serial Ports
      } else if ( offset >= 0x120 && offset < 0x140 ) {
        timer->write(0x1f - (offset-0x120),value); // Timer Module
      } else if ( offset >= 0x140 && offset < 0x14A ) {
        ;//mbus->write(0x1f - (offset-0x140), value);
      }
  }
  else
  {
    if ( address >= 0xf0 && address < 0x100 ) {
//      sprintf(buffer, "SIM32 write at %02X value %08x", address, value);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      switch ( address ) {
        case 0xf2:
          mbar = (value & 0xfff) << 12;
          mbar_valid = true;
          amask = (value & 0xe000) >> 13;
          if ( value & 0x1000 )
          {
            amask |= 7;
          }
          scr = (scr & 0xffff0000) | (value & 0xffff);
          break;
        case 0xf4:
          scr = value;
          break;
        default:
//          printf("doh");
          break;
      }
      return;
    }
   uint cs = getcs(address,CPU_S ? FUNCTION_CODE_SUPERVISOR_DATA : FUNCTION_CODE_USER_DATA);
   m68k_write_memory_32(ADDRESS_68K(address), value, cs);
  }
}


/* Set the function code and read memory immediately following the PC. */
uint mc68307::m68ki_read_imm_8(void)
{
#if M68K_USE_PREFETCH
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   if(MASK_OUT_BELOW_2(CPU_PC) != CPU_PREF_ADDR)
   {
      CPU_PREF_ADDR = MASK_OUT_BELOW_2(CPU_PC);
      CPU_PREF_DATA = m68k_read_immediate_32(ADDRESS_68K(CPU_PREF_ADDR));
   }
   CPU_PC += 2;
   return MASK_OUT_ABOVE_8(CPU_PREF_DATA >> ((2-((CPU_PC-2)&2))<<3));
#else
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   CPU_PC += 2;
   uint cs = getcs(CPU_PC-1,CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   return m68k_read_immediate_8(ADDRESS_68K(CPU_PC-1), cs);
#endif /* M68K_USE_PREFETCH */
}
uint mc68307::m68ki_read_imm_16(void)
{
#if M68K_USE_PREFETCH
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   if(MASK_OUT_BELOW_2(CPU_PC) != CPU_PREF_ADDR)
   {
      CPU_PREF_ADDR = MASK_OUT_BELOW_2(CPU_PC);
      CPU_PREF_DATA = m68k_read_immediate_32(ADDRESS_68K(CPU_PREF_ADDR));
   }
   CPU_PC += 2;
   return MASK_OUT_ABOVE_16(CPU_PREF_DATA >> ((2-((CPU_PC-2)&2))<<3));
#else
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   CPU_PC += 2;
   uint cs = getcs(CPU_PC-2,CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   return m68k_read_immediate_16(ADDRESS_68K(CPU_PC-2),cs);
#endif /* M68K_USE_PREFETCH */
}
uint mc68307::m68ki_read_imm_32(void)
{
#if M68K_USE_PREFETCH
   uint temp_val;

   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   if(MASK_OUT_BELOW_2(CPU_PC) != CPU_PREF_ADDR)
   {
      CPU_PREF_ADDR = MASK_OUT_BELOW_2(CPU_PC);
      CPU_PREF_DATA = m68k_read_immediate_32(ADDRESS_68K(CPU_PREF_ADDR));
   }
   temp_val = CPU_PREF_DATA;
   CPU_PC += 2;
   if(MASK_OUT_BELOW_2(CPU_PC) != CPU_PREF_ADDR)
   {
      CPU_PREF_ADDR = MASK_OUT_BELOW_2(CPU_PC);
      CPU_PREF_DATA = m68k_read_immediate_32(ADDRESS_68K(CPU_PREF_ADDR));
      temp_val = MASK_OUT_ABOVE_32((temp_val << 16) | (CPU_PREF_DATA >> 16));
   }
   CPU_PC += 2;

   return temp_val;
#else
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   CPU_PC += 4;
   uint cs = getcs(CPU_PC-4,CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   return m68k_read_immediate_32(ADDRESS_68K(CPU_PC-4),cs);
#endif /* M68K_USE_PREFETCH */
}


/* Set the function code and read an instruction immediately following the PC. */
uint mc68307::m68ki_read_instruction(void)
{
#if M68K_USE_PREFETCH
   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   if(MASK_OUT_BELOW_2(CPU_PC) != CPU_PREF_ADDR)
   {
      CPU_PREF_ADDR = MASK_OUT_BELOW_2(CPU_PC);
      CPU_PREF_DATA = m68k_read_immediate_32(ADDRESS_68K(CPU_PREF_ADDR));
   }
   CPU_PC += 2;
   return MASK_OUT_ABOVE_16(CPU_PREF_DATA >> ((2-((CPU_PC-2)&2))<<3));
#else
//   m68ki_set_fc(CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   CPU_PC += 2;
   uint cs = getcs(CPU_PC-2,CPU_S ? FUNCTION_CODE_SUPERVISOR_PROGRAM : FUNCTION_CODE_USER_PROGRAM);
   return m68k_read_instruction(ADDRESS_68K(CPU_PC-2),cs);
#endif /* M68k_USE_PREFETCH */
}


/* Read/Write data with a specific function code (used by MOVES) */
uint mc68307::m68ki_read_8_fc(uint address, uint fc)
{
   uint cs = getcs(address,fc&7);
   return m68k_read_memory_8(ADDRESS_68K(address),cs);
}
uint mc68307::m68ki_read_16_fc(uint address, uint fc)
{
   uint cs = getcs(address,fc&7);
   return m68k_read_memory_16(ADDRESS_68K(address),cs);
}
uint mc68307::m68ki_read_32_fc(uint address, uint fc)
{
   uint cs = getcs(address, fc&7);
   return m68k_read_memory_32(ADDRESS_68K(address),cs);
}

void mc68307::m68ki_write_8_fc(uint address, uint fc, uint value)
{
   uint cs = getcs(address, fc&7);
   m68k_write_memory_8(ADDRESS_68K(address), value, cs);
}
void mc68307::m68ki_write_16_fc(uint address, uint fc, uint value)
{
   uint cs = getcs(address, fc&7);
   m68k_write_memory_16(ADDRESS_68K(address), value, cs);
}
void mc68307::m68ki_write_32_fc(uint address, uint fc, uint value)
{
  uint cs = getcs(address, fc&7);
  m68k_write_memory_32(ADDRESS_68K(address), value, cs);
}


/* ======================================================================== */
/* ============================== END OF FILE ============================= */
/* ======================================================================== */


