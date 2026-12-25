//---------------------------------------------------------------------------
//	mc6800.cpp
//
//	MC6800 and HD6303 cores. The opcode bodies descend from MAME's m6800.c.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "mc6800.h"
//---------------------------------------------------------------------------

#define	pPC 	pc
#define pX		x

#define PC		pc.w.l
#define S		s.w.l
#define X		x.w.l
#define D		d.w.l
#define A		d.b.h
#define B		d.b.l
#define CC		cc
#define EAD		EA
#define EA		ea.w.l

#define RM(Addr)			read2(Addr)
#define WM(Addr,Value)		write2(Addr,Value)
#define RM16(Addr)			read2_word(Addr)
#define WM16(Addr,p)		write_word(Addr,(p)->w.l)
#define M_RDOP_ARG(Addr)	read2(Addr)
#define PCD					PC

#define IMMBYTE(b)	b = read2(PC); PC++
#define IMMWORD(r)	(r).w.l = read2_word(PC); PC+=2

/* words go on the stack high byte first at the lower address */
#define PUSHBYTE(b) write2(S,b); --S
#define PUSHWORD(r) write_word(S-1,(r).w.l); S-=2
#define PULLBYTE(b) S++; b = read2(S)
#define PULLWORD(r) (r).w.l = read2_word(S+1); S+=2

/* CC masks                       HI NZVC
								7654 3210	*/
#define CLR_HNZVC	CC&=0xd0
#define CLR_NZV 	CC&=0xf1
#define CLR_HNZC	CC&=0xd2
#define CLR_NZVC	CC&=0xf0
#define CLR_Z		CC&=0xfb
#define CLR_NZC 	CC&=0xf2
#define CLR_ZC		CC&=0xfa
#define CLR_C		CC&=0xfe

/*  macros for CC --
    CC bits affected should be reset before calling */
#define SET_Z(a)		if(!a)SEZ
#define SET_Z8(a)		SET_Z((UINT8)a)
#define SET_Z16(a)		SET_Z((UINT16)a)
#define SET_N8(a)		CC|=((a&0x80)>>4)
#define SET_N16(a)		CC|=((a&0x8000)>>12)
#define SET_H(a,b,r)	CC|=(((a^b^r)&0x10)<<1)
#define SET_C8(a)		CC|=((a&0x100)>>8)
#define SET_C16(a)		CC|=((a&0x10000)>>16)
#define SET_V8(a,b,r)	CC|=(((a^b^r^(r>>1))&0x80)>>6)
#define SET_V16(a,b,r)	CC|=(((a^b^r^(r>>1))&0x8000)>>14)

/* for treating an UINT8 as a signed INT16 */
#define SIGNED(b) ((INT16)(b&0x80?b|0xff00:b))

/* Macros for addressing modes */
#define DIRECT IMMBYTE(EAD)
#define IMM8 EA=PC++
#define IMM16 {EA=PC;PC+=2;}
#define EXTENDED IMMWORD(ea)
#define INDEXED {EA=X+(UINT8)M_RDOP_ARG(PCD);PC++;}

/* macros to set status flags */
#define SEC CC|=0x01
#define CLC CC&=0xfe
#define SEZ CC|=0x04
#define CLZ CC&=0xfb
#define SEN CC|=0x08
#define CLN CC&=0xf7
#define SEV CC|=0x02
#define CLV CC&=0xfd
#define SEH CC|=0x20
#define CLH CC&=0xdf
#define SEI CC|=0x10
#define CLI CC&=~0x10

/* macros for convenience */
#define DIRBYTE(b) {DIRECT;b=RM(EAD);}
#define DIRWORD(r) {DIRECT;(r).w.l=RM16(EAD);}
#define EXTBYTE(b) {EXTENDED;b=RM(EAD);}
#define EXTWORD(r) {EXTENDED;(r).w.l=RM16(EAD);}

#define IDXBYTE(b) {INDEXED;b=RM(EAD);}
#define IDXWORD(r) {INDEXED;(r).w.l=RM16(EAD);}

/* Macros for branch instructions */
#define BRANCH(f) {IMMBYTE(t);if(f){PC+=SIGNED(t);}}
#define NXORV  ((CC&0x08)^((CC&0x02)<<2))

/* N and Z come from the table the constructor builds (cpu::init_flags) */
#undef SET_N8
#define SET_NZ8(a)			{CC=(CC&0xf3)|nz[(UINT8)(a)];}
#define SET_NZ16(a)			{SET_N16(a);SET_Z(a);}
#define SET_FLAGS8I(a)		{SET_NZ8(a);if((UINT8)(a)==0x80)SEV;}
#define SET_FLAGS8D(a)		{SET_NZ8(a);if((UINT8)(a)==0x7f)SEV;}
#define SET_FLAGS8(a,b,r)	{SET_NZ8(r);SET_V8(a,b,r);SET_C8(r);}
#define SET_FLAGS16(a,b,r)	{SET_N16(r);SET_Z16(r);SET_V16(a,b,r);SET_C16(r);}

static const Byte cycles_6800[256] = {		// aa27a4
   0, 2, 0, 0, 0, 0, 2, 2, 4, 4, 2, 2, 2, 2, 2, 2,
   2, 2, 0, 0, 0, 0, 2, 2, 0, 2, 0, 2, 0, 0, 0, 0,
   4, 0, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
   4, 4, 4, 4, 4, 4, 4, 4, 0, 5, 0,10, 0, 0, 9,12,
   2, 0, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2,
   2, 0, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2,
   7, 0, 0, 7, 7, 0, 7, 7, 7, 7, 7, 0, 7, 7, 4, 7,
   6, 0, 0, 6, 6, 0, 6, 6, 6, 6, 6, 0, 6, 6, 3, 6,
   2, 2, 2, 0, 2, 2, 2, 0, 2, 2, 2, 2, 3, 8, 3, 0,
   3, 3, 3, 0, 3, 3, 3, 4, 3, 3, 3, 3, 4, 0, 4, 5,
   5, 5, 5, 0, 5, 5, 5, 6, 5, 5, 5, 5, 6, 8, 6, 7,
   4, 4, 4, 0, 4, 4, 4, 5, 4, 4, 4, 4, 5, 9, 5, 6,
   2, 2, 2, 0, 2, 2, 2, 0, 2, 2, 2, 2, 0, 0, 3, 0,
   3, 3, 3, 0, 3, 3, 3, 4, 3, 3, 3, 3, 0, 0, 4, 5,
   5, 5, 5, 0, 5, 5, 5, 6, 5, 5, 5, 5, 0, 0, 6, 7,
   4, 4, 4, 0, 4, 4, 4, 5, 4, 4, 4, 4, 0, 0, 5, 6,
};

static const Byte cycles_6303[256] = {		// aa28a4
   0, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 0, 0, 0, 0, 1, 1, 2, 2, 4, 1, 0, 0, 0, 0,
   3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
   1, 1, 3, 3, 1, 1, 4, 4, 4, 5, 1,10, 5, 7, 9,12,
   1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 9, 1,
   1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1,
   6, 7, 7, 6, 6, 7, 6, 6, 6, 6, 6, 5, 6, 4, 3, 5,
   6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 4, 6, 4, 3, 5,
   2, 2, 2, 3, 2, 2, 2, 0, 2, 2, 2, 2, 3, 5, 3, 0,
   3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 3, 4, 5, 4, 4,
   4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5,
   4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 4, 5, 6, 5, 5,
   2, 2, 2, 3, 2, 2, 2, 0, 2, 2, 2, 2, 3, 0, 3, 0,
   3, 3, 3, 4, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4,
   4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5,
   4, 4, 4, 5, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5,
};

//---------------------------------------------------------------------------
const mc6800::handler mc6800::insn_6800[256] = {
  &mc6800::illegal, &mc6800::nop, &mc6800::illegal, &mc6800::illegal,
  &mc6800::illegal, &mc6800::illegal, &mc6800::tap, &mc6800::tpa,
  &mc6800::inx, &mc6800::dex, &mc6800::clv, &mc6800::sev,
  &mc6800::clc, &mc6800::sec, &mc6800::cli, &mc6800::sei,
  &mc6800::sba, &mc6800::cba, &mc6800::illegal, &mc6800::illegal,
  &mc6800::illegal, &mc6800::illegal, &mc6800::tab, &mc6800::tba,
  &mc6800::illegal, &mc6800::daa, &mc6800::illegal, &mc6800::aba,
  &mc6800::illegal, &mc6800::illegal, &mc6800::illegal, &mc6800::illegal,
  &mc6800::bra, &mc6800::brn, &mc6800::bhi, &mc6800::bls,
  &mc6800::bcc, &mc6800::bcs, &mc6800::bne, &mc6800::beq,
  &mc6800::bvc, &mc6800::bvs, &mc6800::bpl, &mc6800::bmi,
  &mc6800::bge, &mc6800::blt, &mc6800::bgt, &mc6800::ble,
  &mc6800::tsx, &mc6800::ins, &mc6800::pula, &mc6800::pulb,
  &mc6800::des, &mc6800::txs, &mc6800::psha, &mc6800::pshb,
  &mc6800::illegal, &mc6800::rts, &mc6800::illegal, &mc6800::rti,
  &mc6800::illegal, &mc6800::illegal, &mc6800::wai, &mc6800::swi,
  &mc6800::nega, &mc6800::illegal, &mc6800::illegal, &mc6800::coma,
  &mc6800::lsra, &mc6800::illegal, &mc6800::rora, &mc6800::asra,
  &mc6800::asla, &mc6800::rola, &mc6800::deca, &mc6800::illegal,
  &mc6800::inca, &mc6800::tsta, &mc6800::illegal, &mc6800::clra,
  &mc6800::negb, &mc6800::illegal, &mc6800::illegal, &mc6800::comb,
  &mc6800::lsrb, &mc6800::illegal, &mc6800::rorb, &mc6800::asrb,
  &mc6800::aslb, &mc6800::rolb, &mc6800::decb, &mc6800::illegal,
  &mc6800::incb, &mc6800::tstb, &mc6800::illegal, &mc6800::clrb,
  &mc6800::neg_ix, &mc6800::illegal, &mc6800::illegal, &mc6800::com_ix,
  &mc6800::lsr_ix, &mc6800::illegal, &mc6800::ror_ix, &mc6800::asr_ix,
  &mc6800::asl_ix, &mc6800::rol_ix, &mc6800::dec_ix, &mc6800::illegal,
  &mc6800::inc_ix, &mc6800::tst_ix, &mc6800::jmp_ix, &mc6800::clr_ix,
  &mc6800::neg_ex, &mc6800::illegal, &mc6800::illegal, &mc6800::com_ex,
  &mc6800::lsr_ex, &mc6800::illegal, &mc6800::ror_ex, &mc6800::asr_ex,
  &mc6800::asl_ex, &mc6800::rol_ex, &mc6800::dec_ex, &mc6800::illegal,
  &mc6800::inc_ex, &mc6800::tst_ex, &mc6800::jmp_ex, &mc6800::clr_ex,
  &mc6800::suba_im, &mc6800::cmpa_im, &mc6800::sbca_im, &mc6800::subd_im,
  &mc6800::anda_im, &mc6800::bita_im, &mc6800::lda_im, &mc6800::sta_im,
  &mc6800::eora_im, &mc6800::adca_im, &mc6800::ora_im, &mc6800::adda_im,
  &mc6800::cmpx_im, &mc6800::bsr, &mc6800::lds_im, &mc6800::sts_im,
  &mc6800::suba_di, &mc6800::cmpa_di, &mc6800::sbca_di, &mc6800::illegal,
  &mc6800::anda_di, &mc6800::bita_di, &mc6800::lda_di, &mc6800::sta_di,
  &mc6800::eora_di, &mc6800::adca_di, &mc6800::ora_di, &mc6800::adda_di,
  &mc6800::cmpx_di, &mc6800::jsr_di, &mc6800::lds_di, &mc6800::sts_di,
  &mc6800::suba_ix, &mc6800::cmpa_ix, &mc6800::sbca_ix, &mc6800::illegal,
  &mc6800::anda_ix, &mc6800::bita_ix, &mc6800::lda_ix, &mc6800::sta_ix,
  &mc6800::eora_ix, &mc6800::adca_ix, &mc6800::ora_ix, &mc6800::adda_ix,
  &mc6800::cmpx_ix, &mc6800::jsr_ix, &mc6800::lds_ix, &mc6800::sts_ix,
  &mc6800::suba_ex, &mc6800::cmpa_ex, &mc6800::sbca_ex, &mc6800::illegal,
  &mc6800::anda_ex, &mc6800::bita_ex, &mc6800::lda_ex, &mc6800::sta_ex,
  &mc6800::eora_ex, &mc6800::adca_ex, &mc6800::ora_ex, &mc6800::adda_ex,
  &mc6800::cmpx_ex, &mc6800::jsr_ex, &mc6800::lds_ex, &mc6800::sts_ex,
  &mc6800::subb_im, &mc6800::cmpb_im, &mc6800::sbcb_im, &mc6800::illegal,
  &mc6800::andb_im, &mc6800::bitb_im, &mc6800::ldb_im, &mc6800::stb_im,
  &mc6800::eorb_im, &mc6800::adcb_im, &mc6800::orb_im, &mc6800::addb_im,
  &mc6800::illegal, &mc6800::illegal, &mc6800::ldx_im, &mc6800::stx_im,
  &mc6800::subb_di, &mc6800::cmpb_di, &mc6800::sbcb_di, &mc6800::illegal,
  &mc6800::andb_di, &mc6800::bitb_di, &mc6800::ldb_di, &mc6800::stb_di,
  &mc6800::eorb_di, &mc6800::adcb_di, &mc6800::orb_di, &mc6800::addb_di,
  &mc6800::illegal, &mc6800::illegal, &mc6800::ldx_di, &mc6800::stx_di,
  &mc6800::subb_ix, &mc6800::cmpb_ix, &mc6800::sbcb_ix, &mc6800::illegal,
  &mc6800::andb_ix, &mc6800::bitb_ix, &mc6800::ldb_ix, &mc6800::stb_ix,
  &mc6800::eorb_ix, &mc6800::adcb_ix, &mc6800::orb_ix, &mc6800::addb_ix,
  &mc6800::illegal, &mc6800::illegal, &mc6800::ldx_ix, &mc6800::stx_ix,
  &mc6800::subb_ex, &mc6800::cmpb_ex, &mc6800::sbcb_ex, &mc6800::illegal,
  &mc6800::andb_ex, &mc6800::bitb_ex, &mc6800::ldb_ex, &mc6800::stb_ex,
  &mc6800::eorb_ex, &mc6800::adcb_ex, &mc6800::orb_ex, &mc6800::addb_ex,
  &mc6800::addx_ex, &mc6800::illegal, &mc6800::ldx_ex, &mc6800::stx_ex,
};
		// aa29a4
//---------------------------------------------------------------------------
const mc6800::handler mc6800::insn_6303[256] = {
  &mc6800::illegal, &mc6800::nop, &mc6800::illegal, &mc6800::illegal,
  &mc6800::lsrd, &mc6800::asld, &mc6800::tap, &mc6800::tpa,
  &mc6800::inx, &mc6800::dex, &mc6800::clv, &mc6800::sev,
  &mc6800::clc, &mc6800::sec, &mc6800::cli, &mc6800::sei,
  &mc6800::sba, &mc6800::cba, &mc6800::illegal, &mc6800::illegal,
  &mc6800::illegal, &mc6800::illegal, &mc6800::tab, &mc6800::tba,
  &mc6800::xgdx, &mc6800::daa, &mc6800::illegal, &mc6800::aba,
  &mc6800::illegal, &mc6800::illegal, &mc6800::illegal, &mc6800::illegal,
  &mc6800::bra, &mc6800::brn, &mc6800::bhi, &mc6800::bls,
  &mc6800::bcc, &mc6800::bcs, &mc6800::bne, &mc6800::beq,
  &mc6800::bvc, &mc6800::bvs, &mc6800::bpl, &mc6800::bmi,
  &mc6800::bge, &mc6800::blt, &mc6800::bgt, &mc6800::ble,
  &mc6800::tsx, &mc6800::ins, &mc6800::pula, &mc6800::pulb,
  &mc6800::des, &mc6800::txs, &mc6800::psha, &mc6800::pshb,
  &mc6800::pulx, &mc6800::rts, &mc6800::abx, &mc6800::rti,
  &mc6800::pshx, &mc6800::mul, &mc6800::wai, &mc6800::swi,
  &mc6800::nega, &mc6800::illegal, &mc6800::illegal, &mc6800::coma,
  &mc6800::lsra, &mc6800::illegal, &mc6800::rora, &mc6800::asra,
  &mc6800::asla, &mc6800::rola, &mc6800::deca, &mc6800::illegal,
  &mc6800::inca, &mc6800::tsta, &mc6800::illegal, &mc6800::clra,
  &mc6800::negb, &mc6800::illegal, &mc6800::illegal, &mc6800::comb,
  &mc6800::lsrb, &mc6800::illegal, &mc6800::rorb, &mc6800::asrb,
  &mc6800::aslb, &mc6800::rolb, &mc6800::decb, &mc6800::illegal,
  &mc6800::incb, &mc6800::tstb, &mc6800::illegal, &mc6800::clrb,
  &mc6800::neg_ix, &mc6800::aim_ix, &mc6800::oim_ix, &mc6800::com_ix,
  &mc6800::lsr_ix, &mc6800::eim_ix, &mc6800::ror_ix, &mc6800::asr_ix,
  &mc6800::asl_ix, &mc6800::rol_ix, &mc6800::dec_ix, &mc6800::tim_ix,
  &mc6800::inc_ix, &mc6800::tst_ix, &mc6800::jmp_ix, &mc6800::clr_ix,
  &mc6800::neg_ex, &mc6800::aim_di, &mc6800::oim_di, &mc6800::com_ex,
  &mc6800::lsr_ex, &mc6800::eim_di, &mc6800::ror_ex, &mc6800::asr_ex,
  &mc6800::asl_ex, &mc6800::rol_ex, &mc6800::dec_ex, &mc6800::tim_di,
  &mc6800::inc_ex, &mc6800::tst_ex, &mc6800::jmp_ex, &mc6800::clr_ex,
  &mc6800::suba_im, &mc6800::cmpa_im, &mc6800::sbca_im, &mc6800::subd_im,
  &mc6800::anda_im, &mc6800::bita_im, &mc6800::lda_im, &mc6800::sta_im,
  &mc6800::eora_im, &mc6800::adca_im, &mc6800::ora_im, &mc6800::adda_im,
  &mc6800::cpx_im, &mc6800::bsr, &mc6800::lds_im, &mc6800::sts_im,
  &mc6800::suba_di, &mc6800::cmpa_di, &mc6800::sbca_di, &mc6800::subd_di,
  &mc6800::anda_di, &mc6800::bita_di, &mc6800::lda_di, &mc6800::sta_di,
  &mc6800::eora_di, &mc6800::adca_di, &mc6800::ora_di, &mc6800::adda_di,
  &mc6800::cpx_di, &mc6800::jsr_di, &mc6800::lds_di, &mc6800::sts_di,
  &mc6800::suba_ix, &mc6800::cmpa_ix, &mc6800::sbca_ix, &mc6800::subd_ix,
  &mc6800::anda_ix, &mc6800::bita_ix, &mc6800::lda_ix, &mc6800::sta_ix,
  &mc6800::eora_ix, &mc6800::adca_ix, &mc6800::ora_ix, &mc6800::adda_ix,
  &mc6800::cpx_ix, &mc6800::jsr_ix, &mc6800::lds_ix, &mc6800::sts_ix,
  &mc6800::suba_ex, &mc6800::cmpa_ex, &mc6800::sbca_ex, &mc6800::subd_ex,
  &mc6800::anda_ex, &mc6800::bita_ex, &mc6800::lda_ex, &mc6800::sta_ex,
  &mc6800::eora_ex, &mc6800::adca_ex, &mc6800::ora_ex, &mc6800::adda_ex,
  &mc6800::cpx_ex, &mc6800::jsr_ex, &mc6800::lds_ex, &mc6800::sts_ex,
  &mc6800::subb_im, &mc6800::cmpb_im, &mc6800::sbcb_im, &mc6800::addd_im,
  &mc6800::andb_im, &mc6800::bitb_im, &mc6800::ldb_im, &mc6800::stb_im,
  &mc6800::eorb_im, &mc6800::adcb_im, &mc6800::orb_im, &mc6800::addb_im,
  &mc6800::ldd_im, &mc6800::std_im, &mc6800::ldx_im, &mc6800::stx_im,
  &mc6800::subb_di, &mc6800::cmpb_di, &mc6800::sbcb_di, &mc6800::addd_di,
  &mc6800::andb_di, &mc6800::bitb_di, &mc6800::ldb_di, &mc6800::stb_di,
  &mc6800::eorb_di, &mc6800::adcb_di, &mc6800::orb_di, &mc6800::addb_di,
  &mc6800::ldd_di, &mc6800::std_di, &mc6800::ldx_di, &mc6800::stx_di,
  &mc6800::subb_ix, &mc6800::cmpb_ix, &mc6800::sbcb_ix, &mc6800::addd_ix,
  &mc6800::andb_ix, &mc6800::bitb_ix, &mc6800::ldb_ix, &mc6800::stb_ix,
  &mc6800::eorb_ix, &mc6800::adcb_ix, &mc6800::orb_ix, &mc6800::addb_ix,
  &mc6800::ldd_ix, &mc6800::std_ix, &mc6800::ldx_ix, &mc6800::stx_ix,
  &mc6800::subb_ex, &mc6800::cmpb_ex, &mc6800::sbcb_ex, &mc6800::addd_ex,
  &mc6800::andb_ex, &mc6800::bitb_ex, &mc6800::ldb_ex, &mc6800::stb_ex,
  &mc6800::eorb_ex, &mc6800::adcb_ex, &mc6800::orb_ex, &mc6800::addb_ex,
  &mc6800::ldd_ex, &mc6800::std_ex, &mc6800::ldx_ex, &mc6800::stx_ex,
};
		// aa35b0
//---------------------------------------------------------------------------

void mc6800::illegal( void )
{
}
// 545140

/* $00 ILLEGAL */

/* $01 NOP */
void mc6800::nop( void )
{
}
// 545144

/* $02 ILLEGAL */

/* $03 ILLEGAL */

/* $04 LSRD inherent -0*-* */
void mc6800::lsrd (void)
{
	UINT16 t;
	CLR_NZC; t = D; CC|=(t&0x0001);
	t>>=1; SET_Z8(t); D=t;		/* v20.1 tests the low byte only */
}
// 545148

/* $05 ASLD inherent ?**** */
void mc6800::asld (void)
{
	int r;
	UINT16 t;
	t = D; r=t<<1;
	CLR_NZVC; SET_FLAGS16(t,t,r);
	D=r;
}
// 545164

/* $06 TAP inherent ##### */
void mc6800::tap (void)
{
	CC=A&0x3f;
}
// 5451bc

/* $07 TPA inherent ----- */
void mc6800::tpa (void)
{
	A=CC;
}
// 5451c8

/* $08 INX inherent --*-- */
void mc6800::inx (void)
{
	++X;
	CLR_Z; SET_Z16(X);
}
// 5451d0

/* $09 DEX inherent --*-- */
void mc6800::dex (void)
{
	--X;
	CLR_Z; SET_Z16(X);
}
// 5451e4

/* $0a CLV */
void mc6800::clv (void)
{
	CLV;
}
// 5451f8

/* $0b SEV */
void mc6800::sev (void)
{
	SEV;
}
// 545200

/* $0c CLC */
void mc6800::clc (void)
{
	CLC;
}
// 545208

/* $0d SEC */
void mc6800::sec (void)
{
	SEC;
}
// 545210

/* $0e CLI */
void mc6800::cli (void)
{
	CLI;
}
// 545218

/* $0f SEI */
void mc6800::sei (void)
{
	SEI;
}
// 545220

/* $10 SBA inherent -**** */
void mc6800::sba (void)
{
	UINT16 t;
	t=A-B;
	CLR_NZVC; SET_FLAGS8(A,B,t);
	A=t;
}
// 545228

/* $11 CBA inherent -**** */
void mc6800::cba (void)
{
	UINT16 t;
	t=A-B;
	CLR_NZVC; SET_FLAGS8(A,B,t);
}
// 545284




/* $14 ILLEGAL */

/* $15 ILLEGAL */

/* $16 TAB inherent -**0- */
void mc6800::tab (void)
{
	B=A;
	CLR_NZV; SET_NZ8(B);
}
// 5452e0

/* $17 TBA inherent -**0- */
void mc6800::tba (void)
{
	A=B;
	CLR_NZV; SET_NZ8(A);
}
// 545300

/* $18 XGDX inherent ----- */ /* HD63701YO only */
void mc6800::xgdx( void )
{
	UINT16 t = X;
	X = D;
	D=t;
}
// 545320

/* $19 DAA inherent (A) -**0* */
void mc6800::daa( void )
{
	UINT8 msn, lsn;
	UINT16 t, cf = 0;
	msn=A & 0xf0; lsn=A & 0x0f;
	if( lsn>0x09 || CC&0x20 ) cf |= 0x06;
	if( msn>0x80 && lsn>0x09 ) cf |= 0x60;
	if( msn>0x90 || CC&0x01 ) cf |= 0x60;
	t = cf + A;
	CLR_NZV; /* keep carry from previous operation */
	SET_NZ8((UINT8)t); SET_C8(t);
	A = t;
}
// 545334

/* $1a ILLEGAL */


/* $1b ABA inherent ***** */
void mc6800::aba (void)
{
	UINT16 t;
	t=A+B;
	CLR_HNZVC; SET_FLAGS8(A,B,t); SET_H(A,B,t);
	A=t;
}
// 5453c0

/* $1c ILLEGAL */

/* $1d ILLEGAL */

/* $1e ILLEGAL */

/* $1f ILLEGAL */

/* $20 BRA relative ----- */
void mc6800::bra( void )
{
	UINT8 t;
	IMMBYTE(t);PC+=SIGNED(t);
}
// 54542c

/* $21 BRN relative ----- */
void mc6800::brn( void )
{
	UINT8 t;
	IMMBYTE(t);
}
// 545458

/* $22 BHI relative ----- */
void mc6800::bhi( void )
{
	UINT8 t;
	BRANCH(!(CC&0x05));
}
// 54546c

/* $23 BLS relative ----- */
void mc6800::bls( void )
{
	UINT8 t;
	BRANCH(CC&0x05);
}
// 5454a0

/* $24 BCC relative ----- */
void mc6800::bcc( void )
{
	UINT8 t;
	BRANCH(!(CC&0x01));
}
// 5454d4

/* $25 BCS relative ----- */
void mc6800::bcs( void )
{
	UINT8 t;
	BRANCH(CC&0x01);
}
// 545508

/* $26 BNE relative ----- */
void mc6800::bne( void )
{
	UINT8 t;
	BRANCH(!(CC&0x04));
}
// 54553c

/* $27 BEQ relative ----- */
void mc6800::beq( void )
{
	UINT8 t;
	BRANCH(CC&0x04);
}
// 545570

/* $28 BVC relative ----- */
void mc6800::bvc( void )
{
	UINT8 t;
	BRANCH(!(CC&0x02));
}
// 5455a4

/* $29 BVS relative ----- */
void mc6800::bvs( void )
{
	UINT8 t;
	BRANCH(CC&0x02);
}
// 5455d8

/* $2a BPL relative ----- */
void mc6800::bpl( void )
{
	UINT8 t;
	BRANCH(!(CC&0x08));
}
// 54560c

/* $2b BMI relative ----- */
void mc6800::bmi( void )
{
	UINT8 t;
	BRANCH(CC&0x08);
}
// 545640

/* $2c BGE relative ----- */
void mc6800::bge( void )
{
	UINT8 t;
	BRANCH(!NXORV);
}
// 545674

/* $2d BLT relative ----- */
void mc6800::blt( void )
{
	UINT8 t;
	BRANCH(NXORV);
}
// 5456b4

/* $2e BGT relative ----- */
void mc6800::bgt( void )
{
	UINT8 t;
	BRANCH(!(NXORV||CC&0x04));
}
// 5456f4

/* $2f BLE relative ----- */
void mc6800::ble( void )
{
	UINT8 t;
	BRANCH(NXORV||CC&0x04);
}
// 54573c

/* $30 TSX inherent ----- */
void mc6800::tsx (void)
{
	X = ( S + 1 );
}
// 545784

/* $31 INS inherent ----- */
void mc6800::ins (void)
{
	++S;
}
// 545790

/* $32 PULA inherent ----- */
void mc6800::pula (void)
{
	PULLBYTE(d.b.h);
}
// 545798

/* $33 PULB inherent ----- */
void mc6800::pulb (void)
{
	PULLBYTE(d.b.l);
}
// 5457b0

/* $34 DES inherent ----- */
void mc6800::des (void)
{
	--S;
}
// 5457c8

/* $35 TXS inherent ----- */
void mc6800::txs (void)
{
	S = ( X - 1 );
}
// 5457d0

/* $36 PSHA inherent ----- */
void mc6800::psha (void)
{
	PUSHBYTE(d.b.h);
}
// 5457e0

/* $37 PSHB inherent ----- */
void mc6800::pshb (void)
{
	PUSHBYTE(d.b.l);
}
// 5457f4

/* $38 PULX inherent ----- */
void mc6800::pulx (void)
{
	PULLWORD(pX);
}
// 545808

/* $39 RTS inherent ----- */
void mc6800::rts( void )
{
	PULLWORD(pPC);

}
// 545824

/* $3a ABX inherent ----- */
void mc6800::abx( void )
{
	X += B;
}
// 545840

/* $3b RTI inherent ##### */
void mc6800::rti( void )
{
	PULLBYTE(CC);
	PULLBYTE(B);
	PULLBYTE(A);
	PULLWORD(pX);
	PULLWORD(pPC);

}
// 54584c

/* $3c PSHX inherent ----- */
void mc6800::pshx (void)
{
	PUSHWORD(pX);
}
// 5458b4

/* $3d MUL inherent --*-@ */
void mc6800::mul( void )
{
	UINT16 t;
	t=A*B;
	CLR_C; if(t&0x80) SEC;
	D=t;
}
// 5458d8

/* $3e WAI inherent ----- */
void mc6800::wai( void )
{
	/* stacks the machine state, then stays on this instruction until an interrupt */
	wai_state |= M6800_WAI;
	PUSHWORD(pPC);
	PUSHWORD(pX);
	PUSHBYTE(A);
	PUSHBYTE(B);
	PUSHBYTE(CC);
	PC--;
}
// 5458f8

/* $3f SWI absolute indirect ----- */
void mc6800::swi( void )
{
	PUSHWORD(pPC);
	PUSHWORD(pX);
	PUSHBYTE(A);
	PUSHBYTE(B);
    PUSHBYTE(CC);
    SEI;
	PCD = RM16(0xfffa);

}
// 545978

/* $40 NEGA inherent ?**** */
void mc6800::nega( void )
{
	UINT16 r;
	r=-A;
	CLR_NZVC; SET_FLAGS8(0,A,r);
	A=r;
}
// 545a00

/* $41 ILLEGAL */

/* $42 ILLEGAL */

/* $43 COMA inherent -**01 */
void mc6800::coma( void )
{
	A = ~A;
	CLR_NZV; SET_NZ8(A); SEC;
}
// 545a54

/* $44 LSRA inherent -0*-* */
void mc6800::lsra( void )
{
	CLR_NZC; CC|=(A&0x01);
	A>>=1; SET_Z8(A);
}
// 545a78

/* $45 ILLEGAL */

/* $46 RORA inherent -**-* */
void mc6800::rora( void )
{
	UINT8 r;
	r=(CC&0x01)<<7;
	CLR_NZC; CC|=(A&0x01);
	r |= A>>1; SET_NZ8(r);
	A=r;
}
// 545a94

/* $47 ASRA inherent ?**-* */
void mc6800::asra( void )
{
	CLR_NZC; CC|=(A&0x01);
	A>>=1; A|=((A&0x40)<<1);
	SET_NZ8(A);
}
// 545ad0

/* $48 ASLA inherent ?**** */
void mc6800::asla( void )
{
	UINT16 r;
	r=A<<1;
	CLR_NZVC; SET_FLAGS8(A,A,r);
	A=r;
}
// 545b04

/* $49 ROLA inherent -**** */
void mc6800::rola( void )
{
	UINT16 t,r;
	t = A; r = CC&0x01; r |= t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	A=r;
}
// 545b5c

/* $4a DECA inherent -***- */
void mc6800::deca( void )
{
	--A;
	CLR_NZV; SET_FLAGS8D(A);
}
// 545bbc

/* $4b ILLEGAL */

/* $4c INCA inherent -***- */
void mc6800::inca( void )
{
	++A;
	CLR_NZV; SET_FLAGS8I(A);
}
// 545be8

/* $4d TSTA inherent -**0- */
void mc6800::tsta( void )
{
	CLR_NZVC; SET_NZ8(A);
}
// 545c18

/* $4e ILLEGAL */

/* $4f CLRA inherent -0100 */
void mc6800::clra( void )
{
	A=0;
	CLR_NZVC; SEZ;
}
// 545c34

/* $50 NEGB inherent ?**** */
void mc6800::negb( void )
{
	UINT16 r;
	r=-B;
	CLR_NZVC; SET_FLAGS8(0,B,r);
	B=r;
}
// 545c44

/* $51 ILLEGAL */

/* $52 ILLEGAL */

/* $53 COMB inherent -**01 */
void mc6800::comb( void )
{
	B = ~B;
	CLR_NZV; SET_NZ8(B); SEC;
}
// 545c98

/* $54 LSRB inherent -0*-* */
void mc6800::lsrb( void )
{
	CLR_NZC; CC|=(B&0x01);
	B>>=1; SET_Z8(B);
}
// 545cbc

/* $55 ILLEGAL */

/* $56 RORB inherent -**-* */
void mc6800::rorb( void )
{
	UINT8 r;
	r=(CC&0x01)<<7;
	CLR_NZC; CC|=(B&0x01);
	r |= B>>1; SET_NZ8(r);
	B=r;
}
// 545cd8

/* $57 ASRB inherent ?**-* */
void mc6800::asrb( void )
{
	CLR_NZC; CC|=(B&0x01);
	B>>=1; B|=((B&0x40)<<1);
	SET_NZ8(B);
}
// 545d14

/* $58 ASLB inherent ?**** */
void mc6800::aslb( void )
{
	UINT16 r;
	r=B<<1;
	CLR_NZVC; SET_FLAGS8(B,B,r);
	B=r;
}
// 545d48

/* $59 ROLB inherent -**** */
void mc6800::rolb( void )
{
	UINT16 t,r;
	t = B; r = CC&0x01; r |= t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	B=r;
}
// 545da0

/* $5a DECB inherent -***- */
void mc6800::decb( void )
{
	--B;
	CLR_NZV; SET_FLAGS8D(B);
}
// 545e00

/* $5b ILLEGAL */

/* $5c INCB inherent -***- */
void mc6800::incb( void )
{
	++B;
	CLR_NZV; SET_FLAGS8I(B);
}
// 545e2c

/* $5d TSTB inherent -**0- */
void mc6800::tstb( void )
{
	CLR_NZVC; SET_NZ8(B);
}
// 545e5c

/* $5e ILLEGAL */

/* $5f CLRB inherent -0100 */
void mc6800::clrb( void )
{
	B=0;
	CLR_NZVC; SEZ;
}
// 545e78

/* $60 NEG indexed ?**** */
void mc6800::neg_ix( void )
{
	UINT16 r,t;
	IDXBYTE(t); r=-t;
	CLR_NZVC; SET_FLAGS8(0,t,r);
	WM(EAD,r);
}
// 545e88

/* $61 AIM --**0- */ /* HD63701YO only */
void mc6800::aim_ix( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	IDXBYTE(r);
	r &= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 545f10

/* $62 OIM --**0- */ /* HD63701YO only */
void mc6800::oim_ix( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	IDXBYTE(r);
	r |= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 545f7c

/* $63 COM indexed -**01 */
void mc6800::com_ix( void )
{
	UINT8 t;
	IDXBYTE(t); t = ~t;
	CLR_NZV; SET_NZ8(t); SEC;
	WM(EAD,t);
}
// 545fe8

/* $64 LSR indexed -0*-* */
void mc6800::lsr_ix( void )
{
	UINT8 t;
	IDXBYTE(t); CLR_NZC; CC|=(t&0x01);
	t>>=1; SET_Z8(t);
	WM(EAD,t);
}
// 546044

/* $65 EIM --**0- */ /* HD63701YO only */
void mc6800::eim_ix( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	IDXBYTE(r);
	r ^= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 546098

/* $66 ROR indexed -**-* */
void mc6800::ror_ix( void )
{
	UINT8 t,r;
	IDXBYTE(t); r=(CC&0x01)<<7;
	CLR_NZC; CC|=(t&0x01);
	r |= t>>1; SET_NZ8(r);
	WM(EAD,r);
}
// 546104

/* $67 ASR indexed ?**-* */
void mc6800::asr_ix( void )
{
	UINT8 t;
	IDXBYTE(t); CLR_NZC; CC|=(t&0x01);
	t>>=1; t|=((t&0x40)<<1);
	SET_NZ8(t);
	WM(EAD,t);
}
// 546174

/* $68 ASL indexed ?**** */
void mc6800::asl_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r=t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5461dc

/* $69 ROL indexed -**** */
void mc6800::rol_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r = CC&0x01; r |= t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 546268

/* $6a DEC indexed -***- */
void mc6800::dec_ix( void )
{
	UINT8 t;
	IDXBYTE(t); --t;
	CLR_NZV; SET_FLAGS8D(t);
	WM(EAD,t);
}
// 546300

/* $6b TIM --**0- */ /* HD63701YO only */
void mc6800::tim_ix( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	IDXBYTE(r);
	r &= t;
	CLR_NZV; SET_NZ8(r);
}
// 546360

/* $6c INC indexed -***- */
void mc6800::inc_ix( void )
{
	UINT8 t;
	IDXBYTE(t); ++t;
	CLR_NZV; SET_FLAGS8I(t);
	WM(EAD,t);
}
// 5463c0

/* $6d TST indexed -**0- */
void mc6800::tst_ix( void )
{
	UINT8 t;
	IDXBYTE(t); CLR_NZVC; SET_NZ8(t);
}
// 546424

/* $6e JMP indexed ----- */
void mc6800::jmp_ix( void )
{
	INDEXED; PC=EA;
}
// 54646c

/* $6f CLR indexed -0100 */
void mc6800::clr_ix( void )
{
	INDEXED; WM(EAD,0);
	CLR_NZVC; SEZ;
}
// 546498

/* $70 NEG extended ?**** */
void mc6800::neg_ex( void )
{
	UINT16 r,t;
	EXTBYTE(t); r=-t;
	CLR_NZVC; SET_FLAGS8(0,t,r);
	WM(EAD,r);
}
// 5464d4

/* $71 AIM --**0- */ /* HD63701YO only */
void mc6800::aim_di( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	DIRBYTE(r);
	r &= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 546558

/* $72 OIM --**0- */ /* HD63701YO only */
void mc6800::oim_di( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	DIRBYTE(r);
	r |= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 5465c0

/* $73 COM extended -**01 */
void mc6800::com_ex( void )
{
	UINT8 t;
	EXTBYTE(t); t = ~t;
	CLR_NZV; SET_NZ8(t); SEC;
	WM(EAD,t);
}
// 546628

/* $74 LSR extended -0*-* */
void mc6800::lsr_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	CLR_NZC;
	CC|=(t&0x01);
	t>>=1;
	SET_Z8(t);
	WM(EAD,t);
}
// 546678

/* $75 EIM --**0- */ /* HD63701YO only */
void mc6800::eim_di( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	DIRBYTE(r);
	r ^= t;
	CLR_NZV; SET_NZ8(r);
	WM(EAD,r);
}
// 5466c0

/* $76 ROR extended -**-* */
void mc6800::ror_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t); r=(CC&0x01)<<7;
	CLR_NZC; CC|=(t&0x01);
	r |= t>>1; SET_NZ8(r);
	WM(EAD,r);
}
// 546728

/* $77 ASR extended ?**-* */
void mc6800::asr_ex( void )
{
	UINT8 t;
	EXTBYTE(t); CLR_NZC; CC|=(t&0x01);
	t>>=1; t|=((t&0x40)<<1);
	SET_NZ8(t);
	WM(EAD,t);
}
// 546790

/* $78 ASL extended ?**** */
void mc6800::asl_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r=t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5467ec

/* $79 ROL extended -**** */
void mc6800::rol_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = CC&0x01; r |= t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 546870

/* $7a DEC extended -***- */
void mc6800::dec_ex( void )
{
	UINT8 t;
	EXTBYTE(t); --t;
	CLR_NZV; SET_FLAGS8D(t);
	WM(EAD,t);
}
// 546900

/* $7b TIM --**0- */ /* HD63701YO only */
void mc6800::tim_di( void )
{
	UINT8 t, r;
	IMMBYTE(t);
	DIRBYTE(r);
	r &= t;
	CLR_NZV; SET_NZ8(r);
}
// 546954

/* $7c INC extended -***- */
void mc6800::inc_ex( void )
{
	UINT8 t;
	EXTBYTE(t); ++t;
	CLR_NZV; SET_FLAGS8I(t);
	WM(EAD,t);
}
// 5469b0

/* $7d TST extended -**0- */
void mc6800::tst_ex( void )
{
	UINT8 t;
	EXTBYTE(t); CLR_NZVC; SET_NZ8(t);
}
// 546a08

/* $7e JMP extended ----- */
void mc6800::jmp_ex( void )
{
	EXTENDED; PC=EA;
}
// 546a48

/* $7f CLR extended -0100 */
void mc6800::clr_ex( void )
{
    UINT8 t;
    EXTBYTE(t);
    WM(EAD,0);
	CLR_NZVC; SEZ;
}
// 546a6c

/* $80 SUBA immediate ?**** */
void mc6800::suba_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 546aa8

/* $81 CMPA immediate ?**** */
void mc6800::cmpa_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
}
// 546b18

/* $82 SBCA immediate ?**** */
void mc6800::sbca_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = A-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 546b84

/* $83 SUBD immediate -**** */
void mc6800::subd_im( void )
{
	UINT32 r,dst;
	PAIR b;
	IMMWORD(b);
	dst = D;
	r = dst - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 546c00

/* $84 ANDA immediate -**0- */
void mc6800::anda_im( void )
{
	UINT8 t;
	IMMBYTE(t); A &= t;
	CLR_NZV; SET_NZ8(A);
}
// 546c6c

/* $85 BITA immediate -**0- */
void mc6800::bita_im( void )
{
	UINT8 t,r;
	IMMBYTE(t); r = A&t;
	CLR_NZV; SET_NZ8(r);
}
// 546c9c

/* $86 LDA immediate -**0- */
void mc6800::lda_im( void )
{
	IMMBYTE(A);
	CLR_NZV; SET_NZ8(A);
}
// 546ccc

/* is this a legal instruction? */
/* $87 STA immediate -**0- */
void mc6800::sta_im( void )
{
	CLR_NZV; SET_NZ8(A);
	IMM8; WM(EAD,A);
}
// 546cfc

/* $88 EORA immediate -**0- */
void mc6800::eora_im( void )
{
	UINT8 t;
	IMMBYTE(t); A ^= t;
	CLR_NZV; SET_NZ8(A);
}
// 546d2c

/* $89 ADCA immediate ***** */
void mc6800::adca_im( void )
{
	UINT16 t,r;
	IMMBYTE(t); r = A+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 546d5c

/* $8a ORA immediate -**0- */
void mc6800::ora_im( void )
{
	UINT8 t;
	IMMBYTE(t); A |= t;
	CLR_NZV; SET_NZ8(A);
}
// 546de8

/* $8b ADDA immediate ***** */
void mc6800::adda_im( void )
{
	UINT16 t,r;
	IMMBYTE(t); r = A+t;
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 546e18

/* $8c CMPX immediate -***- */
void mc6800::cmpx_im( void )
{
	UINT32 r,dst;
	PAIR b;
	IMMWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZV;
	SET_NZ16(r); SET_V16(dst,b.w.l,r);
}
// 546e98

/* $8c CPX immediate -**** (6803) */
void mc6800::cpx_im( void )
{
	UINT32 r,dst;
	PAIR b;
	IMMWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZVC; SET_FLAGS16(dst,b.w.l,r);
}
// 546ee8


/* $8d BSR ----- */
void mc6800::bsr( void )
{
	UINT8 t;
	IMMBYTE(t);
	PUSHWORD(pPC);
	PC += SIGNED(t);

}
// 546f48

/* $8e LDS immediate -**0- */
void mc6800::lds_im( void )
{
	IMMWORD(s);
	CLR_NZV;
	SET_NZ16(S);
}
// 546f94

/* $8f STS immediate -**0- */
void mc6800::sts_im( void )
{
	CLR_NZV;
	SET_NZ16(S);
	IMM16;
	WM16(EAD,&s);
}
// 546fcc

/* $90 SUBA direct ?**** */
void mc6800::suba_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 547008

/* $91 CMPA direct ?**** */
void mc6800::cmpa_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
}
// 54708c

/* $92 SBCA direct ?**** */
void mc6800::sbca_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = A-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 54710c

/* $93 SUBD direct -**** */
void mc6800::subd_di( void )
{
	UINT32 r,dst;
	PAIR b;
	DIRWORD(b);
	dst = D;
	r = dst - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D=r;
}
// 54719c

/* $94 ANDA direct -**0- */
void mc6800::anda_di( void )
{
	UINT8 t;
	DIRBYTE(t); A &= t;
	CLR_NZV; SET_NZ8(A);
}
// 54721c

/* $95 BITA direct -**0- */
void mc6800::bita_di( void )
{
	UINT8 t,r;
	DIRBYTE(t); r = A&t;
	CLR_NZV; SET_NZ8(r);
}
// 547264

/* $96 LDA direct -**0- */
void mc6800::lda_di( void )
{
	DIRBYTE(A);
	CLR_NZV; SET_NZ8(A);
}
// 5472ac

/* $97 STA direct -**0- */
void mc6800::sta_di( void )
{
	CLR_NZV; SET_NZ8(A);
	DIRECT; WM(EAD,A);
}
// 5472f4

/* $98 EORA direct -**0- */
void mc6800::eora_di( void )
{
	UINT8 t;
	DIRBYTE(t); A ^= t;
	CLR_NZV; SET_NZ8(A);
}
// 54733c

/* $99 ADCA direct ***** */
void mc6800::adca_di( void )
{
	UINT16 t,r;
	DIRBYTE(t); r = A+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 547384

/* $9a ORA direct -**0- */
void mc6800::ora_di( void )
{
	UINT8 t;
	DIRBYTE(t); A |= t;
	CLR_NZV; SET_NZ8(A);
}
// 547424

/* $9b ADDA direct ***** */
void mc6800::adda_di( void )
{
	UINT16 t,r;
	DIRBYTE(t); r = A+t;
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 54746c

/* $9c CMPX direct -***- */
void mc6800::cmpx_di( void )
{
	UINT32 r,dst;
	PAIR b;
	DIRWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZV;
	SET_NZ16(r); SET_V16(dst,b.w.l,r);
}
// 547500

/* $9c CPX direct -**** (6803) */
void mc6800::cpx_di( void )
{
	UINT32 r,dst;
	PAIR b;
	DIRWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZVC; SET_FLAGS16(dst,b.w.l,r);
}
// 547568

/* $9d JSR direct ----- */
void mc6800::jsr_di( void )
{
	DIRECT;
	PUSHWORD(pPC);
    PC = EA;

}
// 5475dc

/* $9e LDS direct -**0- */
void mc6800::lds_di( void )
{
	DIRWORD(s);
	CLR_NZV;
	SET_NZ16(S);
}
// 54761c

/* $9f STS direct -**0- */
void mc6800::sts_di( void )
{
	CLR_NZV;
	SET_NZ16(S);
	DIRECT;
	WM16(EAD,&s);
}
// 54766c

/* $a0 SUBA indexed ?**** */
void mc6800::suba_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 5476bc

/* $a1 CMPA indexed ?**** */
void mc6800::cmpa_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
}
// 547744

/* $a2 SBCA indexed ?**** */
void mc6800::sbca_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = A-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 5477c8

/* $a3 SUBD indexed -**** */
void mc6800::subd_ix( void )
{
	UINT32 r,dst;
	PAIR b;
	IDXWORD(b);
	dst = D;
	r = dst - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 54785c

/* $a4 ANDA indexed -**0- */
void mc6800::anda_ix( void )
{
	UINT8 t;
	IDXBYTE(t); A &= t;
	CLR_NZV; SET_NZ8(A);
}
// 5478e0

/* $a5 BITA indexed -**0- */
void mc6800::bita_ix( void )
{
	UINT8 t,r;
	IDXBYTE(t); r = A&t;
	CLR_NZV; SET_NZ8(r);
}
// 54792c

/* $a6 LDA indexed -**0- */
void mc6800::lda_ix( void )
{
	IDXBYTE(A);
	CLR_NZV; SET_NZ8(A);
}
// 547978

/* $a7 STA indexed -**0- */
void mc6800::sta_ix( void )
{
	CLR_NZV; SET_NZ8(A);
	INDEXED; WM(EAD,A);
}
// 5479c4

/* $a8 EORA indexed -**0- */
void mc6800::eora_ix( void )
{
	UINT8 t;
	IDXBYTE(t); A ^= t;
	CLR_NZV; SET_NZ8(A);
}
// 547a10

/* $a9 ADCA indexed ***** */
void mc6800::adca_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r = A+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 547a5c

/* $aa ORA indexed -**0- */
void mc6800::ora_ix( void )
{
	UINT8 t;
	IDXBYTE(t); A |= t;
	CLR_NZV; SET_NZ8(A);
}
// 547b00

/* $ab ADDA indexed ***** */
void mc6800::adda_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r = A+t;
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 547b4c

/* $ac CMPX indexed -***- */
void mc6800::cmpx_ix( void )
{
	UINT32 r,dst;
	PAIR b;
	IDXWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZV;
	SET_NZ16(r); SET_V16(dst,b.w.l,r);
}
// 547be4

/* $ac CPX indexed -**** (6803)*/
void mc6800::cpx_ix( void )
{
	UINT32 r,dst;
	PAIR b;
	IDXWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZVC; SET_FLAGS16(dst,b.w.l,r);
}
// 547c50

/* $ad JSR indexed ----- */
void mc6800::jsr_ix( void )
{
	INDEXED;
	PUSHWORD(pPC);
    PC = EA;

}
// 547cc8

/* $ae LDS indexed -**0- */
void mc6800::lds_ix( void )
{
	IDXWORD(s);
	CLR_NZV;
	SET_NZ16(S);
}
// 547d0c

/* $af STS indexed -**0- */
void mc6800::sts_ix( void )
{
	CLR_NZV;
	SET_NZ16(S);
	INDEXED;
	WM16(EAD,&s);
}
// 547d60

/* $b0 SUBA extended ?**** */
void mc6800::suba_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 547db4

/* $b1 CMPA extended ?**** */
void mc6800::cmpa_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = A-t;
	CLR_NZVC; SET_FLAGS8(A,t,r);
}
// 547e34

/* $b2 SBCA extended ?**** */
void mc6800::sbca_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = A-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(A,t,r);
	A = r;
}
// 547eb0

/* $b3 SUBD extended -**** */
void mc6800::subd_ex( void )
{
	UINT32 r,dst;
	PAIR b;
	EXTWORD(b);
	dst = D;
	r = dst - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D=r;
}
// 547f3c

/* $b4 ANDA extended -**0- */
void mc6800::anda_ex( void )
{
	UINT8 t;
	EXTBYTE(t); A &= t;
	CLR_NZV; SET_NZ8(A);
}
// 547fb4

/* $b5 BITA extended -**0- */
void mc6800::bita_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t); r = A&t;
	CLR_NZV; SET_NZ8(r);
}
// 547ff4

/* $b6 LDA extended -**0- */
void mc6800::lda_ex( void )
{
	EXTBYTE(A);
	CLR_NZV; SET_NZ8(A);
}
// 548034

/* $b7 STA extended -**0- */
void mc6800::sta_ex( void )
{
	CLR_NZV; SET_NZ8(A);
	EXTENDED; WM(EAD,A);
}
// 548074

/* $b8 EORA extended -**0- */
void mc6800::eora_ex( void )
{
	UINT8 t;
	EXTBYTE(t); A ^= t;
	CLR_NZV; SET_NZ8(A);
}
// 5480b4

/* $b9 ADCA extended ***** */
void mc6800::adca_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = A+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 5480f4

/* $ba ORA extended -**0- */
void mc6800::ora_ex( void )
{
	UINT8 t;
	EXTBYTE(t); A |= t;
	CLR_NZV; SET_NZ8(A);
}
// 548190

/* $bb ADDA extended ***** */
void mc6800::adda_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = A+t;
	CLR_HNZVC; SET_FLAGS8(A,t,r); SET_H(A,t,r);
	A = r;
}
// 5481d0

/* $bc CMPX extended -***- */
void mc6800::cmpx_ex( void )
{
	UINT32 r,dst;
	PAIR b;
	EXTWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZV;
	SET_NZ16(r); SET_V16(dst,b.w.l,r);
}
// 548260

/* $bc CPX extended -**** (6803) */
void mc6800::cpx_ex( void )
{
	UINT32 r,dst;
	PAIR b;
	EXTWORD(b);
	dst = X;
	r = dst - b.w.l;
	CLR_NZVC; SET_FLAGS16(dst,b.w.l,r);
}
// 5482c0

/* $bd JSR extended ----- */
void mc6800::jsr_ex( void )
{
	EXTENDED;
	PUSHWORD(pPC);
    PC = EA;

}
// 548330

/* $be LDS extended -**0- */
void mc6800::lds_ex( void )
{
	EXTWORD(s);
	CLR_NZV;
	SET_NZ16(S);
}
// 548370

/* $bf STS extended -**0- */
void mc6800::sts_ex( void )
{
	CLR_NZV;
	SET_NZ16(S);
	EXTENDED;
	WM16(EAD,&s);
}
// 5483b8

/* $c0 SUBB immediate ?**** */
void mc6800::subb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 548400

/* $c1 CMPB immediate ?**** */
void mc6800::cmpb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
}
// 548470

/* $c2 SBCB immediate ?**** */
void mc6800::sbcb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t); r = B-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 5484dc

/* $c3 ADDD immediate -**** */
void mc6800::addd_im( void )
{
	UINT32 r,dst;
	PAIR b;
	IMMWORD(b);
	dst = D;
	r = dst + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 548558

/* $c4 ANDB immediate -**0- */
void mc6800::andb_im( void )
{
	UINT8 t;
	IMMBYTE(t); B &= t;
	CLR_NZV; SET_NZ8(B);
}
// 5485c0

/* $c5 BITB immediate -**0- */
void mc6800::bitb_im( void )
{
	UINT8 t,r;
	IMMBYTE(t); r = B&t;
	CLR_NZV; SET_NZ8(r);
}
// 5485f0

/* $c6 LDB immediate -**0- */
void mc6800::ldb_im( void )
{
	IMMBYTE(B);
	CLR_NZV; SET_NZ8(B);
}
// 548620

/* is this a legal instruction? */
/* $c7 STB immediate -**0- */
void mc6800::stb_im( void )
{
	CLR_NZV; SET_NZ8(B);
	IMM8; WM(EAD,B);
}
// 548650

/* $c8 EORB immediate -**0- */
void mc6800::eorb_im( void )
{
	UINT8 t;
	IMMBYTE(t); B ^= t;
	CLR_NZV; SET_NZ8(B);
}
// 548680

/* $c9 ADCB immediate ***** */
void mc6800::adcb_im( void )
{
	UINT16 t,r;
	IMMBYTE(t); r = B+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 5486b0

/* $ca ORB immediate -**0- */
void mc6800::orb_im( void )
{
	UINT8 t;
	IMMBYTE(t); B |= t;
	CLR_NZV; SET_NZ8(B);
}
// 54873c

/* $cb ADDB immediate ***** */
void mc6800::addb_im( void )
{
	UINT16 t,r;
	IMMBYTE(t); r = B+t;
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 54876c

/* $CC LDD immediate -**0- */
void mc6800::ldd_im( void )
{
	IMMWORD(d);
	CLR_NZV;
	SET_NZ16(D);
}
// 5487ec

/* is this a legal instruction? */
/* $cd STD immediate -**0- */
void mc6800::std_im( void )
{
	IMM16;
	CLR_NZV;
	SET_NZ16(D);
	WM16(EAD,&d);
}
// 548824

/* $ce LDX immediate -**0- */
void mc6800::ldx_im( void )
{
	IMMWORD(x);
	CLR_NZV;
	SET_NZ16(X);
}
// 548860

/* $cf STX immediate -**0- */
void mc6800::stx_im( void )
{
	CLR_NZV;
	SET_NZ16(X);
	IMM16;
	WM16(EAD,&x);
}
// 548898

/* $d0 SUBB direct ?**** */
void mc6800::subb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 5488d4

/* $d1 CMPB direct ?**** */
void mc6800::cmpb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
}
// 548958

/* $d2 SBCB direct ?**** */
void mc6800::sbcb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t); r = B-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 5489d8

/* $d3 ADDD direct -**** */
void mc6800::addd_di( void )
{
	UINT32 r,dst;
	PAIR b;
	DIRWORD(b);
	dst = D;
	r = dst + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 548a68

/* $d4 ANDB direct -**0- */
void mc6800::andb_di( void )
{
	UINT8 t;
	DIRBYTE(t); B &= t;
	CLR_NZV; SET_NZ8(B);
}
// 548ae8

/* $d5 BITB direct -**0- */
void mc6800::bitb_di( void )
{
	UINT8 t,r;
	DIRBYTE(t); r = B&t;
	CLR_NZV; SET_NZ8(r);
}
// 548b30

/* $d6 LDB direct -**0- */
void mc6800::ldb_di( void )
{
	DIRBYTE(B);
	CLR_NZV; SET_NZ8(B);
}
// 548b78

/* $d7 STB direct -**0- */
void mc6800::stb_di( void )
{
	CLR_NZV; SET_NZ8(B);
	DIRECT; WM(EAD,B);
}
// 548bc0

/* $d8 EORB direct -**0- */
void mc6800::eorb_di( void )
{
	UINT8 t;
	DIRBYTE(t); B ^= t;
	CLR_NZV; SET_NZ8(B);
}
// 548c08

/* $d9 ADCB direct ***** */
void mc6800::adcb_di( void )
{
	UINT16 t,r;
	DIRBYTE(t); r = B+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 548c50

/* $da ORB direct -**0- */
void mc6800::orb_di( void )
{
	UINT8 t;
	DIRBYTE(t); B |= t;
	CLR_NZV; SET_NZ8(B);
}
// 548cf0

/* $db ADDB direct ***** */
void mc6800::addb_di( void )
{
	UINT16 t,r;
	DIRBYTE(t); r = B+t;
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 548d38

/* $dc LDD direct -**0- */
void mc6800::ldd_di( void )
{
	DIRWORD(d);
	CLR_NZV;
	SET_NZ16(D);
}
// 548dcc

/* $dd STD direct -**0- */
void mc6800::std_di( void )
{
	DIRECT;
	CLR_NZV;
	SET_NZ16(D);
	WM16(EAD,&d);
}
// 548e1c

/* $de LDX direct -**0- */
void mc6800::ldx_di( void )
{
	DIRWORD(x);
	CLR_NZV;
	SET_NZ16(X);
}
// 548e68

/* $dF STX direct -**0- */
void mc6800::stx_di( void )
{
	CLR_NZV;
	SET_NZ16(X);
	DIRECT;
	WM16(EAD,&x);
}
// 548eb8

/* $e0 SUBB indexed ?**** */
void mc6800::subb_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 548f08

/* $e1 CMPB indexed ?**** */
void mc6800::cmpb_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
}
// 548f90

/* $e2 SBCB indexed ?**** */
void mc6800::sbcb_ix( void )
{
	UINT16	  t,r;
	IDXBYTE(t); r = B-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 549014

/* $e3 ADDD indexed -**** */
void mc6800::addd_ix( void )
{
	UINT32 r,dst;
	PAIR b;
	IDXWORD(b);
	dst = D;
	r = dst + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 5490a8

/* $e4 ANDB indexed -**0- */
void mc6800::andb_ix( void )
{
	UINT8 t;
	IDXBYTE(t); B &= t;
	CLR_NZV; SET_NZ8(B);
}
// 54912c

/* $e5 BITB indexed -**0- */
void mc6800::bitb_ix( void )
{
	UINT8 t,r;
	IDXBYTE(t); r = B&t;
	CLR_NZV; SET_NZ8(r);
}
// 549178

/* $e6 LDB indexed -**0- */
void mc6800::ldb_ix( void )
{
	IDXBYTE(B);
	CLR_NZV; SET_NZ8(B);
}
// 5491c4

/* $e7 STB indexed -**0- */
void mc6800::stb_ix( void )
{
	CLR_NZV; SET_NZ8(B);
	INDEXED; WM(EAD,B);
}
// 549210

/* $e8 EORB indexed -**0- */
void mc6800::eorb_ix( void )
{
	UINT8 t;
	IDXBYTE(t); B ^= t;
	CLR_NZV; SET_NZ8(B);
}
// 54925c

/* $e9 ADCB indexed ***** */
void mc6800::adcb_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r = B+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 5492a8

/* $ea ORB indexed -**0- */
void mc6800::orb_ix( void )
{
	UINT8 t;
	IDXBYTE(t); B |= t;
	CLR_NZV; SET_NZ8(B);
}
// 54934c

/* $eb ADDB indexed ***** */
void mc6800::addb_ix( void )
{
	UINT16 t,r;
	IDXBYTE(t); r = B+t;
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 549398

/* $ec LDD indexed -**0- */
void mc6800::ldd_ix( void )
{
	IDXWORD(d);
	CLR_NZV;
	SET_NZ16(D);
}
// 549430

/* $ed STD indexed -**0- */
void mc6800::std_ix( void )
{
	INDEXED;
	CLR_NZV;
	SET_NZ16(D);
	WM16(EAD,&d);
}
// 549484

/* $ee LDX indexed -**0- */
void mc6800::ldx_ix( void )
{
	IDXWORD(x);
	CLR_NZV;
	SET_NZ16(X);
}
// 5494d4

/* $ef STX indexed -**0- */
void mc6800::stx_ix( void )
{
	CLR_NZV;
	SET_NZ16(X);
	INDEXED;
	WM16(EAD,&x);
}
// 549528

/* $f0 SUBB extended ?**** */
void mc6800::subb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 54957c

/* $f1 CMPB extended ?**** */
void mc6800::cmpb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = B-t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
}
// 5495fc

/* $f2 SBCB extended ?**** */
void mc6800::sbcb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t); r = B-t-(CC&0x01);
	CLR_NZVC; SET_FLAGS8(B,t,r);
	B = r;
}
// 549678

/* $f3 ADDD extended -**** */
void mc6800::addd_ex( void )
{
	UINT32 r,dst;
	PAIR b;
	EXTWORD(b);
	dst = D;
	r = dst + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	D = r;
}
// 549704

/* $f4 ANDB extended -**0- */
void mc6800::andb_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	B &= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 54977c

/* $f5 BITB extended -**0- */
void mc6800::bitb_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t);
	r = B & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5497bc

/* $f6 LDB extended -**0- */
void mc6800::ldb_ex( void )
{
	EXTBYTE(B);
	CLR_NZV;
	SET_NZ8(B);
}
// 5497fc

/* $f7 STB extended -**0- */
void mc6800::stb_ex( void )
{
	CLR_NZV; SET_NZ8(B);
	EXTENDED; WM(EAD,B);
}
// 54983c

/* $f8 EORB extended -**0- */
void mc6800::eorb_ex( void )
{
	UINT8 t;
	EXTBYTE(t); B ^= t;
	CLR_NZV; SET_NZ8(B);
}
// 54987c

/* $f9 ADCB extended ***** */
void mc6800::adcb_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = B+t+(CC&0x01);
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 5498bc

/* $fa ORB extended -**0- */
void mc6800::orb_ex( void )
{
	UINT8 t;
	EXTBYTE(t); B |= t;
	CLR_NZV; SET_NZ8(B);
}
// 549958

/* $fb ADDB extended ***** */
void mc6800::addb_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = B+t;
	CLR_HNZVC; SET_FLAGS8(B,t,r); SET_H(B,t,r);
	B = r;
}
// 549998

/* $fc LDD extended -**0- */
void mc6800::ldd_ex( void )
{
	EXTWORD(d);
	CLR_NZV;
	SET_NZ16(D);
}
// 549a28

/* $fc ADDX extended -****    NSC8105 only.  Flags are a guess */
void mc6800::addx_ex( void )
{
	UINT32 r,dst;
	PAIR b;
	EXTWORD(b);
	dst = X;
	r = dst + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(dst,b.w.l,r);
	X = r;
}
// 549a70

/* $fd STD extended -**0- */
void mc6800::std_ex( void )
{
	EXTENDED;
	CLR_NZV;
	SET_NZ16(D);
	WM16(EAD,&d);
}
// 549ae8

/* $fe LDX extended -**0- */
void mc6800::ldx_ex( void )
{
	EXTWORD(x);
	CLR_NZV;
	SET_NZ16(X);
}
// 549b30

/* $ff STX extended -**0- */
void mc6800::stx_ex( void )
{
	CLR_NZV;
	SET_NZ16(X);
	EXTENDED;
	WM16(EAD,&x);
}
// 549b78


//---------------------------------------------------------------------------
__fastcall mc6800::mc6800(void)
{
  type = M6800_TYPE_6800;
  insn = insn_6800;
  init_flags(4, 8, 0, 0, 0);
  cc |= 0xc0;
}
// 549d48
//---------------------------------------------------------------------------

void __fastcall mc6800::ENTER_INTERRUPT(int vector)
{
  if ( wai_state & 3 ) {
    // WAI has already stacked the registers
    if ( wai_state & M6800_WAI )
      extra_cycles += 4;
    wai_state &= 0xfc;
  } else {
    PUSHWORD(pPC);
    PUSHWORD(pX);
    PUSHBYTE(A);
    PUSHBYTE(B);
    PUSHBYTE(CC);
    extra_cycles = 12;
  }
  SEI;
  PC = read2_word(vector);
}
// 549bc0
//---------------------------------------------------------------------------

void __fastcall mc6800::reset(void)
{
  SEI;
  PC = read2_word(0xfffe);
  wai_state = 0;
  nmi_state = 0;
  irq_state[0] = 0;
  irq_state[1] = 0;
  port1_ddr = 0;
  type = M6800_TYPE_6800;
  extra_cycles = 0;
  cycles = 0;
}
// 549c74
//---------------------------------------------------------------------------

Byte __fastcall mc6800::read2(int addr)
{
  return read(addr);
}
// 549cc8
//---------------------------------------------------------------------------

void __fastcall mc6800::write2(int addr, Byte value)
{
  write(addr, value);
}
// 549cd0
//---------------------------------------------------------------------------

// Runs one instruction and returns the cycles it took
int __fastcall mc6800::step(void)
{
  cycles = extra_cycles;
  extra_cycles = 0;
  if ( wai_state & M6800_WAI )
    cycles += 2;
  else {
    Byte ireg = read2(PC++);
    (this->*insn[ireg])();
    cycles += cycles_6800[ireg];
  }
  return cycles;
}
// 549cd8
//---------------------------------------------------------------------------
//	HD6303
//---------------------------------------------------------------------------
__fastcall mc6303::mc6303(void)
{
  type = M6800_TYPE_6303;
  insn = insn_6303;
}
// 549da8
//---------------------------------------------------------------------------

void __fastcall mc6303::reset(void)
{
  SEI;
  CC &= 0x3f;
  PC = read2_word(0xfffe);
  wai_state = 0;
  nmi_state = 0;
  irq_state[0] = 0;
  ram_ctrl |= 0x40;
  irq_state[1] = 0xfe;
  port1_ddr = 0;
  port1 = 0xfe;
  unk2ae = 0;
  tcsr1 = 0;
  frch = 0;
  frcl = 0;
  ocr1h = 0xff;
  ocr1l = 0xff;
  icrh = 0;
  icrl = 0;
  tcsr2 = 0;
  rmcr = 0;
  trcsr1 = 0x20;
  rdr = 0;
  tdr = 0;
  rp5cr = 0xf8;
  p6ddr = 0;
  ocr2h = 0xff;
  ocr2l = 0xff;
  tcsr3 = 0;
  tconr = 0xff;
  t2cnt = 0;
  trcsr2 = 0x28;
  p5ddr = 0;
  port6 = 0xff;
  p6csr = 7;
  tx_timer = 0;
  rx_timer = 0;
  t2_prescale = 1;
  t2_reload = 1;
  tx_done = 0;
}
// 549df0
//---------------------------------------------------------------------------

int __fastcall mc6303::step(void)
{
  cycles = 0;
  if ( wai_state & M6800_WAI )
    cycles += 2;
  else {
    Byte ireg = read2(PC++);
    (this->*insn[ireg])();
    cycles += cycles_6303[ireg];
  }
  tick(cycles);
  return cycles;
}
// 549f0c
//---------------------------------------------------------------------------

Byte __fastcall mc6303::read2(int addr)
{
Byte ret = 0;		// v20.1 returns an undefined value for the write only registers

  addr &= 0xffff;
  if ( addr < 0x28 ) {
    switch ( addr ) {
      case 0x00:
      case 0x02:
      case 0x04:
      case 0x05:
      case 0x06:
      case 0x07:
      case 0x18: ret = read(addr); break;
      case 0x03: ret = readport(2); break;
      case 0x08: ret = tcsr1; break;
      case 0x09: ret = frch; break;
      case 0x0a: ret = frcl; tcsr1 &= 0xdf; break;
      case 0x0b: ret = ocr1h; break;
      case 0x0c: ret = ocr1l; break;
      case 0x0d: ret = icrh; break;
      case 0x0e: ret = icrl; break;
      case 0x0f: ret = tcsr2; break;
      case 0x10: ret = rmcr; break;
      case 0x11: ret = trcsr1; break;
      case 0x12: ret = rdr; trcsr1 &= 0x7f; break;
      case 0x14: ret = rp5cr; break;
      case 0x15: ret = readport(5); break;
      case 0x17: p6csr &= 0x7f; ret = readport(6); break;
      case 0x19: ret = ocr2h; break;
      case 0x1a: ret = ocr2l; break;
      case 0x1b: ret = tcsr3; break;
      case 0x1c: ret = tconr; break;
      case 0x1d: ret = t2cnt; break;
      case 0x1e: ret = (trcsr2 & 0x1f) | (trcsr1 & 0xe0); break;
      case 0x21: ret = p6csr; break;
    }
    return readinternal(addr, ret);
  }
  if ( addr >= 0x40 && addr <= 0x13f && (rp5cr & 0x40) )
    return readinternal(addr, ram[addr - 0x40]);
  return read(addr);
}
// 549f7c
//---------------------------------------------------------------------------

void __fastcall mc6303::write2(int addr, Byte value)
{
  addr &= 0xffff;
  if ( addr < 0x28 ) {
    switch ( addr ) {
      case 0x00:
      case 0x02:
      case 0x04:
      case 0x05:
      case 0x06:
      case 0x07:
      case 0x18: write(addr, value); return;
      case 0x01: port1_ddr = value; break;
      case 0x03: writeport(2, value, port2 ^ value); port2 = value; break;
      case 0x08: tcsr1 = (tcsr1 & 0xe0) | (value & 0x1f); break;
      case 0x09: frc_latch = value; frch = 0xff; frcl = 0xf8; break;
      case 0x0a: frch = frc_latch; frcl = value; break;
      case 0x0b: ocr1h = value; tcsr1 &= 0xbf; tcsr2 &= 0xbf; break;
      case 0x0c: ocr1l = value; tcsr1 &= 0xbf; tcsr2 &= 0xbf; break;
      case 0x0f: tcsr2 = (tcsr2 & 0xf0) | (value & 0x0f); break;
      case 0x10: rmcr = value; break;
      case 0x11: trcsr1 = (trcsr1 & 0xe0) | (value & 0x1f); break;
      case 0x13: tdr = value; trcsr1 &= 0xdf; tx_timer = 2000; tx_data = tdr; break;
      case 0x14: rp5cr = value; break;
      case 0x15: writeport(5, value, port5 ^ value); port5 = value; break;
      case 0x16: p6ddr = value; break;
      case 0x17: p6csr &= 0x7f; writeport(6, value, port6 ^ value); port6 = value; break;
      case 0x19: ocr2h = value; tcsr2 &= 0xdf; break;
      case 0x1a: ocr2l = value; tcsr2 &= 0xdf; break;
      case 0x1b:
        tcsr3 = value & 0x7f;
        switch ( value & 3 ) {
          case 0: t2_reload = 1; break;
          case 1: t2_reload = 8; break;
          case 2: t2_reload = 0x80; break;
        }
        break;
      case 0x1c: tconr = value; break;
      case 0x1d: t2cnt = value; break;
      case 0x1e: trcsr2 = (trcsr2 & 0xe0) | (value & 0x1f); break;
      case 0x20: p5ddr = value; break;
      case 0x21: p6csr = value & 0x7f; break;
    }
    writeinternal(addr, value);
  } else if ( addr >= 0x40 && addr <= 0x13f && (rp5cr & 0x40) ) {
    ram[addr - 0x40] = value;
    writeinternal(addr, value);
  } else
    write(addr, value);
}
// 54a19c
//---------------------------------------------------------------------------

// Advances the serial port and both timers
void __fastcall mc6303::tick(int nbr)
{
  if ( tx_timer ) {
    tx_timer -= nbr;
    if ( tx_timer <= 0 ) {
      tx_timer = 0;
      tx_done = 1;
      trcsr1 |= 0x20;
    }
  }
  if ( rx_timer ) {
    rx_timer -= nbr;
    if ( rx_timer <= 0 ) {
      rx_timer = 0;
      trcsr1 |= 0x80;
    }
  }
  while ( nbr-- ) {
    if ( ++frcl == 0 && ++frch == 0 )
      tcsr1 |= 0x20;
    if ( frcl == ocr1l && frch == ocr1h ) {
      tcsr1 |= 0x40;
      tcsr2 |= 0x40;
    }
    if ( frcl == ocr2l && frch == ocr2h )
      tcsr2 |= 0x20;
    if ( (tcsr3 & 0x10) && --t2_prescale == 0 ) {
      t2_prescale = t2_reload;
      if ( ++t2cnt == tconr ) {
        t2cnt = 0;
        tcsr3 |= 0x80;
      }
    }
  }
}
// 54a4bc
//---------------------------------------------------------------------------

void __fastcall mc6303::receive(Byte value)
{
  rdr = value;
  rx_timer = 2000;
}
// 54a5e4
//---------------------------------------------------------------------------
