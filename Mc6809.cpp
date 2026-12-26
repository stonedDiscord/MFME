//---------------------------------------------------------------------------
//	mc6809.cpp
//
//	MC6809 core. The opcode bodies descend from MAME's m6809.c.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "mc6809.h"
//---------------------------------------------------------------------------

#define PC  	pc.w.l
#define U		m09.u.w.l
#define S		m09.s.w.l
#define X		m09.x.w.l
#define Y		m09.y.w.l
#define D   	m09.d.w.l
#define A   	m09.d.b.h
#define B		m09.d.b.l
#define DP		m09.dp
#define CC  	m09.cc
#define PCD 	PC
#define XD		X
#define YD		Y
#define SD		S
#define UD		U
#define EAD		EA
#define EA		ea09
#define pPC		PC
#define pU		U
#define pX		X
#define pY		Y
#define pS		S
#define pD		D

#define CC_C    0x01        /* Carry */
#define CC_V    0x02        /* Overflow */
#define CC_Z    0x04        /* Zero */
#define CC_N    0x08        /* Negative */
#define CC_II   0x10        /* Inhibit IRQ */
#define CC_H    0x20        /* Half (auxiliary) carry */
#define CC_IF   0x40        /* Inhibit FIRQ */
#define CC_E    0x80        /* entire state pushed */

#define RM(Addr)			read(Addr)
#define WM(Addr,Value)		write(Addr,Value)
#define ROP(Addr)			read(Addr)
#define RM16(Addr)			read_word(Addr)
#define WM16(Addr,Value)	write_word_hw(Addr,Value)

#define IMMBYTE(b)	b = read(PC++)
#define IMMWORD(r)	r = read_word(PC); PC+=2

/* words go on the stacks high byte first at the lower address */
#define PUSHBYTE(b) --S; write(S,b)
#define PUSHWORD(w) S-=2; write_word_hw(S,w)
#define PULLBYTE(b) b = read(S++)
#define PULLWORD(w) w = read_word(S); S+=2
#define PSHUBYTE(b) --U; write(U,b)
#define PSHUWORD(w) U-=2; write_word_hw(U,w)
#define PULUBYTE(b) b = read(U++)
#define PULUWORD(w) w = read_word(U); U+=2

#define CLR_HNZVC   CC&=~(CC_H|CC_N|CC_Z|CC_V|CC_C)
#define CLR_NZV 	CC&=~(CC_N|CC_Z|CC_V)
#define CLR_NZVC	CC&=~(CC_N|CC_Z|CC_V|CC_C)
#define CLR_Z		CC&=~(CC_Z)
#define CLR_NZC 	CC&=~(CC_N|CC_Z|CC_C)
#define CLR_ZC		CC&=~(CC_Z|CC_C)

/* N, Z and C come from the table the constructor builds (cpu_8bit::init_flags) */
#define SET_Z(a)		if(!(a))SEZ
#define SET_Z8(a)		SET_Z((UINT8)(a))
#define SET_Z16(a)		SET_Z((UINT16)(a))
#define SET_N16(a)		CC|=(((a)&0x8000)>>12)
#define SET_H(a,b,r)	CC|=((((a)^(b)^(r))&0x10)<<1)
#define SET_C8(a)		CC|=(((a)&0x100)>>8)
#define SET_C16(a)		CC|=(((a)&0x10000)>>16)
#define SET_V8(a,b,r)	CC|=((((a)^(b)^(r)^((r)>>1))&0x80)>>6)
#define SET_V16(a,b,r)	CC|=((((a)^(b)^(r)^((r)>>1))&0x8000)>>14)
#define SET_NZ8(a)			CC|=nz[(UINT8)(a)]
#define SET_NZ16(a)			{SET_N16(a);SET_Z16(a);}
#define SET_FLAGS8I(a)		{SET_NZ8(a);if((UINT8)(a)==0x80)SEV;}
#define SET_FLAGS8D(a)		{SET_NZ8(a);if((UINT8)(a)==0x7f)SEV;}
#define SET_FLAGS8(a,b,r)	{CC|=nz[(r)&0x1ff];SET_V8(a,b,r);}
#define SET_FLAGS16(a,b,r)	{SET_N16(r);SET_Z16(r);SET_V16(a,b,r);SET_C16(r);}

/* for treating an unsigned byte as a signed word */
#define SIGNED(b) ((UINT16)((b)&0x80?(b)|0xff00:(b)))

/* macros for addressing modes (postbytes have their own code) */
#define DIRECT	{UINT8 lo; IMMBYTE(lo); EA=(DP<<8)|lo;}
#define EXTENDED IMMWORD(EA)

#define SEC CC|=CC_C
#define SEZ CC|=CC_Z
#define SEV CC|=CC_V

/* macros for convenience */
#define DIRBYTE(b) {DIRECT;b=RM(EAD);}
#define DIRWORD(r) {DIRECT;r=RM16(EAD);}
#define EXTBYTE(b) {EXTENDED;b=RM(EAD);}
#define EXTWORD(r) {EXTENDED;r=RM16(EAD);}

/* macros for branch instructions */
#define BRANCH(f) { 					\
	UINT8 t;							\
	IMMBYTE(t); 						\
	if( f ) 							\
		PC += SIGNED(t);				\
}

#define LBRANCH(f) {                    \
	UINT16 t; 							\
	IMMWORD(t); 						\
	if( f ) 							\
	{									\
		cycles += 1;					\
		PC += t;						\
	}									\
}

#define NXORV  ((CC&CC_N)^((CC&CC_V)<<2))

static const Byte cycles_6809[256] = {		// ac36ec
   5, 0, 0, 6, 6, 0, 6, 6, 6, 6, 6, 0, 6, 6, 3, 6,
   0, 0, 2, 2, 0, 0, 5, 9, 0, 2, 3, 0, 3, 2, 7, 6,
   3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
   4, 4, 4, 4, 5, 5, 5, 5, 0, 5, 3, 6,20,11, 0,19,
   2, 0, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2,
   2, 0, 0, 2, 2, 0, 2, 2, 2, 2, 2, 0, 2, 2, 0, 2,
   6, 0, 0, 6, 6, 0, 6, 6, 6, 6, 6, 0, 6, 6, 3, 6,
   7, 0, 0, 7, 7, 0, 7, 7, 7, 7, 7, 0, 7, 7, 4, 7,
   2, 2, 2, 4, 2, 2, 2, 0, 2, 2, 2, 2, 4, 7, 3, 0,
   4, 4, 4, 6, 4, 4, 4, 4, 4, 4, 4, 4, 6, 7, 5, 5,
   4, 4, 4, 6, 4, 4, 4, 4, 4, 4, 4, 4, 6, 7, 5, 5,
   5, 5, 5, 7, 5, 5, 5, 5, 5, 5, 5, 5, 7, 8, 6, 6,
   2, 2, 2, 4, 2, 2, 2, 0, 2, 2, 2, 2, 3, 0, 3, 0,
   4, 4, 4, 6, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5,
   4, 4, 4, 6, 4, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5,
   5, 5, 5, 7, 5, 5, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6,
};

// Extra cycles of each index postbyte
static const Byte cycles_index[256] = {		// ac37ec
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
   2, 3, 2, 3, 0, 1, 1, 0, 1, 4, 0, 4, 1, 5, 0, 0,
   0, 6, 0, 6, 3, 4, 4, 0, 4, 7, 0, 7, 4, 8, 0, 5,
   2, 3, 2, 3, 0, 1, 1, 0, 1, 4, 0, 4, 1, 5, 0, 0,
   0, 6, 0, 6, 3, 4, 4, 0, 4, 7, 0, 7, 4, 8, 0, 0,
   2, 3, 2, 3, 0, 1, 1, 0, 1, 4, 0, 4, 1, 5, 0, 0,
   0, 6, 0, 6, 3, 4, 4, 0, 4, 7, 0, 7, 4, 8, 0, 0,
   2, 3, 2, 3, 0, 1, 1, 0, 1, 4, 0, 4, 1, 5, 0, 0,
   0, 6, 0, 6, 3, 4, 4, 0, 4, 7, 0, 7, 4, 8, 0, 0,
};

//---------------------------------------------------------------------------
const mc6809::handler mc6809::insn_6809[256] = {		// ac2aec
  &mc6809::neg_di, &mc6809::illegal, &mc6809::illegal, &mc6809::com_di,
  &mc6809::lsr_di, &mc6809::illegal, &mc6809::ror_di, &mc6809::asr_di,
  &mc6809::asl_di, &mc6809::rol_di, &mc6809::dec_di, &mc6809::illegal,
  &mc6809::inc_di, &mc6809::tst_di, &mc6809::jmp_di, &mc6809::clr_di,
  &mc6809::pref10, &mc6809::pref11, &mc6809::nop, &mc6809::sync,
  &mc6809::illegal, &mc6809::illegal, &mc6809::lbra, &mc6809::lbsr,
  &mc6809::illegal, &mc6809::daa, &mc6809::orcc, &mc6809::illegal,
  &mc6809::andcc, &mc6809::sex, &mc6809::exg, &mc6809::tfr,
  &mc6809::bra, &mc6809::brn, &mc6809::bhi, &mc6809::bls,
  &mc6809::bcc, &mc6809::bcs, &mc6809::bne, &mc6809::beq,
  &mc6809::bvc, &mc6809::bvs, &mc6809::bpl, &mc6809::bmi,
  &mc6809::bge, &mc6809::blt, &mc6809::bgt, &mc6809::ble,
  &mc6809::leax, &mc6809::leay, &mc6809::leas, &mc6809::leau,
  &mc6809::pshs, &mc6809::puls, &mc6809::pshu, &mc6809::pulu,
  &mc6809::illegal, &mc6809::rts, &mc6809::abx, &mc6809::rti,
  &mc6809::cwai, &mc6809::mul, &mc6809::illegal, &mc6809::swi,
  &mc6809::nega, &mc6809::illegal, &mc6809::illegal, &mc6809::coma,
  &mc6809::lsra, &mc6809::illegal, &mc6809::rora, &mc6809::asra,
  &mc6809::asla, &mc6809::rola, &mc6809::deca, &mc6809::illegal,
  &mc6809::inca, &mc6809::tsta, &mc6809::illegal, &mc6809::clra,
  &mc6809::negb, &mc6809::illegal, &mc6809::illegal, &mc6809::comb,
  &mc6809::lsrb, &mc6809::illegal, &mc6809::rorb, &mc6809::asrb,
  &mc6809::aslb, &mc6809::rolb, &mc6809::decb, &mc6809::illegal,
  &mc6809::incb, &mc6809::tstb, &mc6809::illegal, &mc6809::clrb,
  &mc6809::neg_ix, &mc6809::illegal, &mc6809::illegal, &mc6809::com_ix,
  &mc6809::lsr_ix, &mc6809::illegal, &mc6809::ror_ix, &mc6809::asr_ix,
  &mc6809::asl_ix, &mc6809::rol_ix, &mc6809::dec_ix, &mc6809::illegal,
  &mc6809::inc_ix, &mc6809::tst_ix, &mc6809::jmp_ix, &mc6809::clr_ix,
  &mc6809::neg_ex, &mc6809::illegal, &mc6809::illegal, &mc6809::com_ex,
  &mc6809::lsr_ex, &mc6809::illegal, &mc6809::ror_ex, &mc6809::asr_ex,
  &mc6809::asl_ex, &mc6809::rol_ex, &mc6809::dec_ex, &mc6809::illegal,
  &mc6809::inc_ex, &mc6809::tst_ex, &mc6809::jmp_ex, &mc6809::clr_ex,
  &mc6809::suba_im, &mc6809::cmpa_im, &mc6809::sbca_im, &mc6809::subd_im,
  &mc6809::anda_im, &mc6809::bita_im, &mc6809::lda_im, &mc6809::illegal,
  &mc6809::eora_im, &mc6809::adca_im, &mc6809::ora_im, &mc6809::adda_im,
  &mc6809::cmpx_im, &mc6809::bsr, &mc6809::ldx_im, &mc6809::illegal,
  &mc6809::suba_di, &mc6809::cmpa_di, &mc6809::sbca_di, &mc6809::subd_di,
  &mc6809::anda_di, &mc6809::bita_di, &mc6809::lda_di, &mc6809::sta_di,
  &mc6809::eora_di, &mc6809::adca_di, &mc6809::ora_di, &mc6809::adda_di,
  &mc6809::cmpx_di, &mc6809::jsr_di, &mc6809::ldx_di, &mc6809::stx_di,
  &mc6809::suba_ix, &mc6809::cmpa_ix, &mc6809::sbca_ix, &mc6809::subd_ix,
  &mc6809::anda_ix, &mc6809::bita_ix, &mc6809::lda_ix, &mc6809::sta_ix,
  &mc6809::eora_ix, &mc6809::adca_ix, &mc6809::ora_ix, &mc6809::adda_ix,
  &mc6809::cmpx_ix, &mc6809::jsr_ix, &mc6809::ldx_ix, &mc6809::stx_ix,
  &mc6809::suba_ex, &mc6809::cmpa_ex, &mc6809::sbca_ex, &mc6809::subd_ex,
  &mc6809::anda_ex, &mc6809::bita_ex, &mc6809::lda_ex, &mc6809::sta_ex,
  &mc6809::eora_ex, &mc6809::adca_ex, &mc6809::ora_ex, &mc6809::adda_ex,
  &mc6809::cmpx_ex, &mc6809::jsr_ex, &mc6809::ldx_ex, &mc6809::stx_ex,
  &mc6809::subb_im, &mc6809::cmpb_im, &mc6809::sbcb_im, &mc6809::addd_im,
  &mc6809::andb_im, &mc6809::bitb_im, &mc6809::ldb_im, &mc6809::illegal,
  &mc6809::eorb_im, &mc6809::adcb_im, &mc6809::orb_im, &mc6809::addb_im,
  &mc6809::ldd_im, &mc6809::illegal, &mc6809::ldu_im, &mc6809::illegal,
  &mc6809::subb_di, &mc6809::cmpb_di, &mc6809::sbcb_di, &mc6809::addd_di,
  &mc6809::andb_di, &mc6809::bitb_di, &mc6809::ldb_di, &mc6809::stb_di,
  &mc6809::eorb_di, &mc6809::adcb_di, &mc6809::orb_di, &mc6809::addb_di,
  &mc6809::ldd_di, &mc6809::std_di, &mc6809::ldu_di, &mc6809::stu_di,
  &mc6809::subb_ix, &mc6809::cmpb_ix, &mc6809::sbcb_ix, &mc6809::addd_ix,
  &mc6809::andb_ix, &mc6809::bitb_ix, &mc6809::ldb_ix, &mc6809::stb_ix,
  &mc6809::eorb_ix, &mc6809::adcb_ix, &mc6809::orb_ix, &mc6809::addb_ix,
  &mc6809::ldd_ix, &mc6809::std_ix, &mc6809::ldu_ix, &mc6809::stu_ix,
  &mc6809::subb_ex, &mc6809::cmpb_ex, &mc6809::sbcb_ex, &mc6809::addd_ex,
  &mc6809::andb_ex, &mc6809::bitb_ex, &mc6809::ldb_ex, &mc6809::stb_ex,
  &mc6809::eorb_ex, &mc6809::adcb_ex, &mc6809::orb_ex, &mc6809::addb_ex,
  &mc6809::ldd_ex, &mc6809::std_ex, &mc6809::ldu_ex, &mc6809::stu_ex,
};
//---------------------------------------------------------------------------

void mc6809::illegal( void )
{
	illegal_op = 1;
}
// 5af690

/* $00 NEG direct ?**** */
void mc6809::neg_di( void )
{
	UINT16 r,t;
	DIRBYTE(t);
	r = -t;
	CLR_NZVC;
	SET_FLAGS8(0,t,r);
	WM(EAD,r);
}
// 5af698

/* $01 ILLEGAL */

/* $02 ILLEGAL */

/* $03 COM direct -**01 */
void mc6809::com_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	t = ~t;
	CLR_NZV;
	SET_NZ8(t);
	SEC;
	WM(EAD,t);
}
// 5af71c

/* $04 LSR direct -0*-* */
void mc6809::lsr_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	CLR_NZC;
	CC |= (t & CC_C);
	t >>= 1;
	SET_Z8(t);
	WM(EAD,t);
}
// 5af780

/* $05 ILLEGAL */

/* $06 ROR direct -**-* */
void mc6809::ror_di( void )
{
	UINT8 t,r;
	DIRBYTE(t);
	r= (CC & CC_C) << 7;
	CLR_NZC;
	CC |= (t & CC_C);
	r |= t>>1;
	SET_NZ8(r);
	WM(EAD,r);
}
// 5af7ec

/* $07 ASR direct ?**-* */
void mc6809::asr_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	CLR_NZC;
	CC |= (t & CC_C);
	t = (t & 0x80) | (t >> 1);
	SET_NZ8(t);
	WM(EAD,t);
}
// 5af86c

/* $08 ASL direct ?**** */
void mc6809::asl_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = t << 1;
	CLR_NZVC;
	SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5af8e4

/* $09 ROL direct -**** */
void mc6809::rol_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = (CC & CC_C) | (t << 1);
	CLR_NZVC;
	SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5af968

/* $0A DEC direct -***- */
void mc6809::dec_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	--t;
	CLR_NZV;
	SET_FLAGS8D(t);
	WM(EAD,t);
}
// 5af9f8

/* $0B ILLEGAL */

/* $OC INC direct -***- */
void mc6809::inc_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	++t;
	CLR_NZV;
	SET_FLAGS8I(t);
	WM(EAD,t);
}
// 5afa60

/* $OD TST direct -**0- */
void mc6809::tst_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	CLR_NZV;
	SET_NZ8(t);
}
// 5afac8

/* $0E JMP direct ----- */
void mc6809::jmp_di( void )
{
	DIRECT;
	PCD = EAD;

}
// 5afb14

/* $0F CLR direct -0100 */
void mc6809::clr_di( void )
{
	DIRECT;
	RM(EAD);
	WM(EAD,0);
	CLR_NZVC;
	SEZ;
}
// 5afb48

/* $10 FLAG */

/* $11 FLAG */

/* $12 NOP inherent ----- */
void mc6809::nop( void )
{
	;
}
// 5afb9c

/* $13 SYNC inherent ----- */
void mc6809::sync( void )
{
	/* stays on this instruction until an interrupt */
	int_state |= M6809_SYNC;
	PC--;
}
// 5afba0

/* $14 ILLEGAL */

/* $15 ILLEGAL */

/* $16 LBRA relative ----- */
void mc6809::lbra( void )
{
	IMMWORD(EA);
	PC += EA;

//	if ( EA == 0xfffd )  /* EHC 980508 speed up busy loop */
}
// 5afbac

/* $17 LBSR relative ----- */
void mc6809::lbsr( void )
{
	IMMWORD(EA);
	PUSHWORD(pPC);
	PC += EA;

}
// 5afbd4

/* $18 ILLEGAL */

/* $19 DAA inherent (A) -**0* */
void mc6809::daa( void )
{
	UINT8 msn, lsn;
	UINT16 t, cf = 0;
	msn = A & 0xf0; lsn = A & 0x0f;
	if( lsn>0x09 || CC & CC_H) cf |= 0x06;
	if( msn>0x80 && lsn>0x09 ) cf |= 0x60;
	if( msn>0x90 || CC & CC_C) cf |= 0x60;
	t = cf + A;
	CLR_NZV; /* keep carry from previous operation */
	SET_NZ8(t); SET_C8(t);
	A = t;
}
// 5afc14

/* $1A ORCC immediate ##### */
void mc6809::orcc( void )
{
	UINT8 t;
	IMMBYTE(t);
	CC |= t;

}
// 5afc9c

/* $1B ILLEGAL */

/* $1C ANDCC immediate ##### */
void mc6809::andcc( void )
{
	UINT8 t;
	IMMBYTE(t);
	CC &= t;

}
// 5afcb4

/* $1D SEX inherent -**0- */
void mc6809::sex( void )
{
	UINT16 t;
	t = SIGNED(B);
	D = t;
	CLR_NZV;
	SET_NZ16(t);
}
// 5afccc

/* $1E EXG inherent ----- */
void mc6809::exg( void )
{
	UINT16 t1=0,t2=0;
	UINT8 tb;

	IMMBYTE(tb);
	switch(tb>>4) {
		case  0: t1 = D; break;
		case  1: t1 = X; break;
		case  2: t1 = Y; break;
		case  3: t1 = U; break;
		case  4: t1 = S; break;
		case  5: t1 = PC; break;
		case  8: t1 = A; break;
		case  9: t1 = B; break;
		case 10: t1 = CC; break;
		case 11: t1 = DP; break;
		default: illegal_op = 1; break;
	}
	switch(tb&15) {
		case  0: t2 = D; break;
		case  1: t2 = X; break;
		case  2: t2 = Y; break;
		case  3: t2 = U; break;
		case  4: t2 = S; break;
		case  5: t2 = PC; break;
		case  8: t2 = A; break;
		case  9: t2 = B; break;
		case 10: t2 = CC; break;
		case 11: t2 = DP; break;
		default: illegal_op = 1; break;
	}
	switch(tb>>4) {
		case  0: D = t2; break;
		case  1: X = t2; break;
		case  2: Y = t2; break;
		case  3: U = t2; break;
		case  4: S = t2; break;
		case  5: PC = t2; break;
		case  8: A = t2; break;
		case  9: B = t2; break;
		case 10: CC = t2; break;
		case 11: DP = t2; break;
	}
	switch(tb&15) {
		case  0: D = t1; break;
		case  1: X = t1; break;
		case  2: Y = t1; break;
		case  3: U = t1; break;
		case  4: S = t1; break;
		case  5: PC = t1; break;
		case  8: A = t1; break;
		case  9: B = t1; break;
		case 10: CC = t1; break;
		case 11: DP = t1; break;
	}
}
// 5afd0c

/* $1F TFR inherent ----- */
void mc6809::tfr( void )
{
	UINT16 t=0;
	UINT8 tb;

	IMMBYTE(tb);
	switch(tb>>4) {
		case  0: t = D; break;
		case  1: t = X; break;
		case  2: t = Y; break;
		case  3: t = U; break;
		case  4: t = S; break;
		case  5: t = PC; break;
		case  8: t = A; break;
		case  9: t = B; break;
		case 10: t = CC; break;
		case 11: t = DP; break;
		default: illegal_op = 1; break;
	}
	switch(tb&15) {
		case  0: D = t; break;
		case  1: X = t; break;
		case  2: Y = t; break;
		case  3: U = t; break;
		case  4: S = t; break;
		case  5: PC = t; break;
		case  8: A = t; break;
		case  9: B = t; break;
		case 10: CC = t; break;
		case 11: DP = t; break;
	}
}
// 5aff34

/* $20 BRA relative ----- */
void mc6809::bra( void )
{
	UINT8 t;
	IMMBYTE(t);
	PC += SIGNED(t);

	/* JB 970823 - speed up busy loops */
//	if( t == 0xfe )
}
// 5b005c

/* $21 BRN relative ----- */
void mc6809::brn( void )
{
	UINT8 t;
	IMMBYTE(t);
}
// 5b0088

/* $1021 LBRN relative ----- */
void mc6809::lbrn( void )
{
	UINT16 ea;
	IMMWORD(ea);
}
// 5b00b4

/* $22 BHI relative ----- */
void mc6809::bhi( void )
{
	BRANCH( !(CC & (CC_Z|CC_C)) );
}
// 5b00d8

/* $1022 LBHI relative ----- */
void mc6809::lbhi( void )
{
	LBRANCH( !(CC & (CC_Z|CC_C)) );
}
// 5b010c

/* $23 BLS relative ----- */
void mc6809::bls( void )
{
	BRANCH( (CC & (CC_Z|CC_C)) );
}
// 5b0134

/* $1023 LBLS relative ----- */
void mc6809::lbls( void )
{
	LBRANCH( (CC&(CC_Z|CC_C)) );
}
// 5b0168

/* $24 BCC relative ----- */
void mc6809::bcc( void )
{
	BRANCH( !(CC&CC_C) );
}
// 5b0190

/* $1024 LBCC relative ----- */
void mc6809::lbcc( void )
{
	LBRANCH( !(CC&CC_C) );
}
// 5b01c4

/* $25 BCS relative ----- */
void mc6809::bcs( void )
{
	BRANCH( (CC&CC_C) );
}
// 5b01ec

/* $1025 LBCS relative ----- */
void mc6809::lbcs( void )
{
	LBRANCH( (CC&CC_C) );
}
// 5b0220

/* $26 BNE relative ----- */
void mc6809::bne( void )
{
	BRANCH( !(CC&CC_Z) );
}
// 5b0248

/* $1026 LBNE relative ----- */
void mc6809::lbne( void )
{
	LBRANCH( !(CC&CC_Z) );
}
// 5b027c

/* $27 BEQ relative ----- */
void mc6809::beq( void )
{
	BRANCH( (CC&CC_Z) );
}
// 5b02a4

/* $1027 LBEQ relative ----- */
void mc6809::lbeq( void )
{
	LBRANCH( (CC&CC_Z) );
}
// 5b02d8

/* $28 BVC relative ----- */
void mc6809::bvc( void )
{
	BRANCH( !(CC&CC_V) );
}
// 5b0300

/* $1028 LBVC relative ----- */
void mc6809::lbvc( void )
{
	LBRANCH( !(CC&CC_V) );
}
// 5b0334

/* $29 BVS relative ----- */
void mc6809::bvs( void )
{
	BRANCH( (CC&CC_V) );
}
// 5b035c

/* $1029 LBVS relative ----- */
void mc6809::lbvs( void )
{
	LBRANCH( (CC&CC_V) );
}
// 5b0390

/* $2A BPL relative ----- */
void mc6809::bpl( void )
{
	BRANCH( !(CC&CC_N) );
}
// 5b03b8

/* $102A LBPL relative ----- */
void mc6809::lbpl( void )
{
	LBRANCH( !(CC&CC_N) );
}
// 5b03ec

/* $2B BMI relative ----- */
void mc6809::bmi( void )
{
	BRANCH( (CC&CC_N) );
}
// 5b0414

/* $102B LBMI relative ----- */
void mc6809::lbmi( void )
{
	LBRANCH( (CC&CC_N) );
}
// 5b0448

/* $2C BGE relative ----- */
void mc6809::bge( void )
{
	BRANCH( !NXORV );
}
// 5b0470

/* $102C LBGE relative ----- */
void mc6809::lbge( void )
{
	LBRANCH( !NXORV );
}
// 5b04b0

/* $2D BLT relative ----- */
void mc6809::blt( void )
{
	BRANCH( NXORV );
}
// 5b04e8

/* $102D LBLT relative ----- */
void mc6809::lblt( void )
{
	LBRANCH( NXORV );
}
// 5b0528

/* $2E BGT relative ----- */
void mc6809::bgt( void )
{
	BRANCH( !(NXORV || (CC&CC_Z)) );
}
// 5b0560

/* $102E LBGT relative ----- */
void mc6809::lbgt( void )
{
	LBRANCH( !(NXORV || (CC&CC_Z)) );
}
// 5b05a8

/* $2F BLE relative ----- */
void mc6809::ble( void )
{
	BRANCH( (NXORV || (CC&CC_Z)) );
}
// 5b05e8

/* $102F LBLE relative ----- */
void mc6809::lble( void )
{
	LBRANCH( (NXORV || (CC&CC_Z)) );
}
// 5b0630

/* $30 LEAX indexed --*-- */
void mc6809::leax( void )
{
	UINT16 ea = effective_address();
	X = ea;
	CLR_Z;
	SET_Z(X);
}
// 5b0670

/* $31 LEAY indexed --*-- */
void mc6809::leay( void )
{
	UINT16 ea = effective_address();
	Y = ea;
	CLR_Z;
	SET_Z(Y);
}
// 5b0694

/* $32 LEAS indexed ----- */
void mc6809::leas( void )
{
	UINT16 ea = effective_address();
	S = ea;
	int_state |= M6809_LDS;
}
// 5b06b8

/* $33 LEAU indexed ----- */
void mc6809::leau( void )
{
	UINT16 ea = effective_address();
	U = ea;
}
// 5b06d0

/* $34 PSHS inherent ----- */
void mc6809::pshs( void )
{
	UINT8 t;
	IMMBYTE(t);
	if( t&0x80 ) { PUSHWORD(pPC); cycles += 2; }
	if( t&0x40 ) { PUSHWORD(pU);  cycles += 2; }
	if( t&0x20 ) { PUSHWORD(pY);  cycles += 2; }
	if( t&0x10 ) { PUSHWORD(pX);  cycles += 2; }
	if( t&0x08 ) { PUSHBYTE(DP);  cycles += 1; }
	if( t&0x04 ) { PUSHBYTE(B);   cycles += 1; }
	if( t&0x02 ) { PUSHBYTE(A);   cycles += 1; }
	if( t&0x01 ) { PUSHBYTE(CC);  cycles += 1; }
}
// 5b06e0

/* 35 PULS inherent ----- */
void mc6809::puls( void )
{
	UINT8 t;
	IMMBYTE(t);
	if( t&0x01 ) { PULLBYTE(CC); cycles += 1; }
	if( t&0x02 ) { PULLBYTE(A);  cycles += 1; }
	if( t&0x04 ) { PULLBYTE(B);  cycles += 1; }
	if( t&0x08 ) { PULLBYTE(DP); cycles += 1; }
	if( t&0x10 ) { PULLWORD(XD); cycles += 2; }
	if( t&0x20 ) { PULLWORD(YD); cycles += 2; }
	if( t&0x40 ) { PULLWORD(UD); cycles += 2; }
	if( t&0x80 ) { PULLWORD(PCD); cycles += 2; }

	/* HJB 990225: moved check after all PULLs */
}
// 5b07f4

/* $36 PSHU inherent ----- */
void mc6809::pshu( void )
{
	UINT8 t;
	IMMBYTE(t);
	if( t&0x80 ) { PSHUWORD(pPC); cycles += 2; }
	if( t&0x40 ) { PSHUWORD(pS);  cycles += 2; }
	if( t&0x20 ) { PSHUWORD(pY);  cycles += 2; }
	if( t&0x10 ) { PSHUWORD(pX);  cycles += 2; }
	if( t&0x08 ) { PSHUBYTE(DP);  cycles += 1; }
	if( t&0x04 ) { PSHUBYTE(B);   cycles += 1; }
	if( t&0x02 ) { PSHUBYTE(A);   cycles += 1; }
	if( t&0x01 ) { PSHUBYTE(CC);  cycles += 1; }
}
// 5b0900

/* 37 PULU inherent ----- */
void mc6809::pulu( void )
{
	UINT8 t;
	IMMBYTE(t);
	if( t&0x01 ) { PULUBYTE(CC); cycles += 1; }
	if( t&0x02 ) { PULUBYTE(A);  cycles += 1; }
	if( t&0x04 ) { PULUBYTE(B);  cycles += 1; }
	if( t&0x08 ) { PULUBYTE(DP); cycles += 1; }
	if( t&0x10 ) { PULUWORD(XD); cycles += 2; }
	if( t&0x20 ) { PULUWORD(YD); cycles += 2; }
	if( t&0x40 ) { PULUWORD(SD); cycles += 2; }
	if( t&0x80 ) { PULUWORD(PCD); cycles += 2; }

	/* HJB 990225: moved check after all PULLs */
}
// 5b0a14

/* $38 ILLEGAL */

/* $39 RTS inherent ----- */
void mc6809::rts( void )
{
	PULLWORD(PCD);

}
// 5b0b20

/* $3A ABX inherent ----- */
void mc6809::abx( void )
{
	X += B;
}
// 5b0b3c

/* $3B RTI inherent ##### */
void mc6809::rti( void )
{
	UINT8 t;
	PULLBYTE(CC);
	t = CC & CC_E;		/* HJB 990225: entire state saved? */
	if(t)
	{
        cycles += 9;
		PULLBYTE(A);
		PULLBYTE(B);
		PULLBYTE(DP);
		PULLWORD(XD);
		PULLWORD(YD);
		PULLWORD(UD);
	}
	PULLWORD(PCD);

}
// 5b0b48

/* $3C CWAI inherent ----1 */
void mc6809::cwai( void )
{
	UINT8 t;
	IMMBYTE(t);
	CC &= t;
	/*
     * CWAI stacks the entire machine state on the hardware stack,
     * then waits for an interrupt; when the interrupt is taken
     * later, the state is *not* saved again after CWAI.
     */
	CC |= CC_E; 		/* HJB 990225: save entire state */
	PUSHWORD(pPC);
	PUSHWORD(pU);
	PUSHWORD(pY);
	PUSHWORD(pX);
	PUSHBYTE(DP);
	PUSHBYTE(B);
	PUSHBYTE(A);
	PUSHBYTE(CC);
	int_state |= M6809_CWAI;	 /* HJB 990228 */

//	if( int_state & M6809_CWAI )
}
// 5b0bf8

/* $3D MUL inherent --*-@ */
void mc6809::mul( void )
{
	UINT16 t;
	t = A * B;
	CLR_ZC; SET_Z16(t); if(t&0x80) SEC;
	D = t;
}
// 5b0cb8

/* $3E ILLEGAL */

/* $3F SWI (SWI2 SWI3) absolute indirect ----- */
void mc6809::swi( void )
{
	CC |= CC_E; 			/* HJB 980225: save entire state */
	PUSHWORD(pPC);
	PUSHWORD(pU);
	PUSHWORD(pY);
	PUSHWORD(pX);
	PUSHBYTE(DP);
	PUSHBYTE(B);
	PUSHBYTE(A);
	PUSHBYTE(CC);
	CC |= CC_IF | CC_II;	/* inhibit FIRQ and IRQ */
	PCD=RM16(0xfffa);

}
// 5b0ce8

/* $103F SWI2 absolute indirect ----- */
void mc6809::swi2( void )
{
	CC |= CC_E; 			/* HJB 980225: save entire state */
	PUSHWORD(pPC);
	PUSHWORD(pU);
	PUSHWORD(pY);
	PUSHWORD(pX);
	PUSHBYTE(DP);
	PUSHBYTE(B);
	PUSHBYTE(A);
	PUSHBYTE(CC);
	PCD = RM16(0xfff4);

}
// 5b0da4

/* $113F SWI3 absolute indirect ----- */
void mc6809::swi3( void )
{
	CC |= CC_E; 			/* HJB 980225: save entire state */
	PUSHWORD(pPC);
	PUSHWORD(pU);
	PUSHWORD(pY);
	PUSHWORD(pX);
	PUSHBYTE(DP);
	PUSHBYTE(B);
	PUSHBYTE(A);
	PUSHBYTE(CC);
	PCD = RM16(0xfff2);

}
// 5b0e5c

/* $40 NEGA inherent ?**** */
void mc6809::nega( void )
{
	UINT16 r;
	r = -A;
	CLR_NZVC;
	SET_FLAGS8(0,A,r);
	A = r;
}
// 5b0f14

/* $41 ILLEGAL */

/* $42 ILLEGAL */

/* $43 COMA inherent -**01 */
void mc6809::coma( void )
{
	A = ~A;
	CLR_NZV;
	SET_NZ8(A);
	SEC;
}
// 5b0f58

/* $44 LSRA inherent -0*-* */
void mc6809::lsra( void )
{
	CLR_NZC;
	CC |= (A & CC_C);
	A >>= 1;
	SET_Z8(A);
}
// 5b0f74

/* $45 ILLEGAL */

/* $46 RORA inherent -**-* */
void mc6809::rora( void )
{
	UINT8 r;
	r = (CC & CC_C) << 7;
	CLR_NZC;
	CC |= (A & CC_C);
	r |= A >> 1;
	SET_NZ8(r);
	A = r;
}
// 5b0f9c

/* $47 ASRA inherent ?**-* */
void mc6809::asra( void )
{
	CLR_NZC;
	CC |= (A & CC_C);
	A = (A & 0x80) | (A >> 1);
	SET_NZ8(A);
}
// 5b0fd4

/* $48 ASLA inherent ?**** */
void mc6809::asla( void )
{
	UINT16 r;
	r = A << 1;
	CLR_NZVC;
	SET_FLAGS8(A,A,r);
	A = r;
}
// 5b1010

/* $49 ROLA inherent -**** */
void mc6809::rola( void )
{
	UINT16 t,r;
	t = A;
	r = (CC & CC_C) | (t<<1);
	CLR_NZVC; SET_FLAGS8(t,t,r);
	A = r;
}
// 5b1058

/* $4A DECA inherent -***- */
void mc6809::deca( void )
{
	--A;
	CLR_NZV;
	SET_FLAGS8D(A);
}
// 5b10a8

/* $4B ILLEGAL */

/* $4C INCA inherent -***- */
void mc6809::inca( void )
{
	++A;
	CLR_NZV;
	SET_FLAGS8I(A);
}
// 5b10d0

/* $4D TSTA inherent -**0- */
void mc6809::tsta( void )
{
	CLR_NZV;
	SET_NZ8(A);
}
// 5b10f8

/* $4E ILLEGAL */

/* $4F CLRA inherent -0100 */
void mc6809::clra( void )
{
	A = 0;
	CLR_NZVC; SEZ;
}
// 5b110c

/* $50 NEGB inherent ?**** */
void mc6809::negb( void )
{
	UINT16 r;
	r = -B;
	CLR_NZVC;
	SET_FLAGS8(0,B,r);
	B = r;
}
// 5b111c

/* $51 ILLEGAL */

/* $52 ILLEGAL */

/* $53 COMB inherent -**01 */
void mc6809::comb( void )
{
	B = ~B;
	CLR_NZV;
	SET_NZ8(B);
	SEC;
}
// 5b1160

/* $54 LSRB inherent -0*-* */
void mc6809::lsrb( void )
{
	CLR_NZC;
	CC |= (B & CC_C);
	B >>= 1;
	SET_Z8(B);
}
// 5b117c

/* $55 ILLEGAL */

/* $56 RORB inherent -**-* */
void mc6809::rorb( void )
{
	UINT8 r;
	r = (CC & CC_C) << 7;
	CLR_NZC;
	CC |= (B & CC_C);
	r |= B >> 1;
	SET_NZ8(r);
	B = r;
}
// 5b11a4

/* $57 ASRB inherent ?**-* */
void mc6809::asrb( void )
{
	CLR_NZC;
	CC |= (B & CC_C);
	B= (B & 0x80) | (B >> 1);
	SET_NZ8(B);
}
// 5b11dc

/* $58 ASLB inherent ?**** */
void mc6809::aslb( void )
{
	UINT16 r;
	r = B << 1;
	CLR_NZVC;
	SET_FLAGS8(B,B,r);
	B = r;
}
// 5b1218

/* $59 ROLB inherent -**** */
void mc6809::rolb( void )
{
	UINT16 t,r;
	t = B;
	r = CC & CC_C;
	r |= t << 1;
	CLR_NZVC;
	SET_FLAGS8(t,t,r);
	B = r;
}
// 5b1260

/* $5A DECB inherent -***- */
void mc6809::decb( void )
{
	--B;
	CLR_NZV;
	SET_FLAGS8D(B);
}
// 5b12b0

/* $5B ILLEGAL */

/* $5C INCB inherent -***- */
void mc6809::incb( void )
{
	++B;
	CLR_NZV;
	SET_FLAGS8I(B);
}
// 5b12d8

/* $5D TSTB inherent -**0- */
void mc6809::tstb( void )
{
	CLR_NZV;
	SET_NZ8(B);
}
// 5b1300

/* $5E ILLEGAL */

/* $5F CLRB inherent -0100 */
void mc6809::clrb( void )
{
	B = 0;
	CLR_NZVC; SEZ;
}
// 5b1314

/* $60 NEG indexed ?**** */
void mc6809::neg_ix( void )
{
	UINT16 r,t;
	EA = effective_address();
	t = RM(EA);
	r=-t;
	CLR_NZVC;
	SET_FLAGS8(0,t,r);
	WM(EA,r);
}
// 5b1324

/* $61 ILLEGAL */

/* $62 ILLEGAL */

/* $63 COM indexed -**01 */
void mc6809::com_ix( void )
{
	UINT8 t;
	EA = effective_address();
	t = ~RM(EA);
	CLR_NZV;
	SET_NZ8(t);
	SEC;
	WM(EA,t);
}
// 5b1390

/* $64 LSR indexed -0*-* */
void mc6809::lsr_ix( void )
{
	UINT8 t;
	EA = effective_address();
	t=RM(EA);
	CLR_NZC;
	CC |= (t & CC_C);
	t>>=1; SET_Z8(t);
	WM(EA,t);
}
// 5b13d8

/* $65 ILLEGAL */

/* $66 ROR indexed -**-* */
void mc6809::ror_ix( void )
{
	UINT8 t,r;
	EA = effective_address();
	t=RM(EA);
	r = (CC & CC_C) << 7;
	CLR_NZC;
	CC |= (t & CC_C);
	r |= t>>1; SET_NZ8(r);
	WM(EA,r);
}
// 5b1428

/* $67 ASR indexed ?**-* */
void mc6809::asr_ix( void )
{
	UINT8 t;
	EA = effective_address();
	t=RM(EA);
	CLR_NZC;
	CC |= (t & CC_C);
	t=(t&0x80)|(t>>1);
	SET_NZ8(t);
	WM(EA,t);
}
// 5b148c

/* $68 ASL indexed ?**** */
void mc6809::asl_ix( void )
{
	UINT16 t,r;
	EA = effective_address();
	t=RM(EA);
	r = t << 1;
	CLR_NZVC;
	SET_FLAGS8(t,t,r);
	WM(EA,r);
}
// 5b14ec

/* $69 ROL indexed -**** */
void mc6809::rol_ix( void )
{
	UINT16 t,r;
	EA = effective_address();
	t=RM(EA);
	r = CC & CC_C;
	r |= t << 1;
	CLR_NZVC;
	SET_FLAGS8(t,t,r);
	WM(EA,r);
}
// 5b1558

/* $6A DEC indexed -***- */
void mc6809::dec_ix( void )
{
	UINT8 t;
	EA = effective_address();
	t = RM(EA) - 1;
	CLR_NZV; SET_FLAGS8D(t);
	WM(EA,t);
}
// 5b15d0

/* $6B ILLEGAL */

/* $6C INC indexed -***- */
void mc6809::inc_ix( void )
{
	UINT8 t;
	EA = effective_address();
	t = RM(EA) + 1;
	CLR_NZV; SET_FLAGS8I(t);
	WM(EA,t);
}
// 5b1620

/* $6D TST indexed -**0- */
void mc6809::tst_ix( void )
{
	UINT8 t;
	UINT16 ea = effective_address();
	t = RM(ea);
	CLR_NZV;
	SET_NZ8(t);
}
// 5b1670

/* $6E JMP indexed ----- */
void mc6809::jmp_ix( void )
{
	UINT16 ea = effective_address();
	PCD = ea;

}
// 5b1698

/* $6F CLR indexed -0100 */
void mc6809::clr_ix( void )
{
	EA = effective_address();
	RM(EAD);
	WM(EA,0);
	CLR_NZVC; SEZ;
}
// 5b16a8

/* $70 NEG extended ?**** */
void mc6809::neg_ex( void )
{
	UINT16 r,t;
	EXTBYTE(t); r=-t;
	CLR_NZVC; SET_FLAGS8(0,t,r);
	WM(EAD,r);
}
// 5b16e0

/* $71 ILLEGAL */

/* $72 ILLEGAL */

/* $73 COM extended -**01 */
void mc6809::com_ex( void )
{
	UINT8 t;
	EXTBYTE(t); t = ~t;
	CLR_NZV; SET_NZ8(t); SEC;
	WM(EAD,t);
}
// 5b1758

/* $74 LSR extended -0*-* */
void mc6809::lsr_ex( void )
{
	UINT8 t;
	EXTBYTE(t); CLR_NZC; CC |= (t & CC_C);
	t>>=1; SET_Z8(t);
	WM(EAD,t);
}
// 5b17ac

/* $75 ILLEGAL */

/* $76 ROR extended -**-* */
void mc6809::ror_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t); r=(CC & CC_C) << 7;
	CLR_NZC; CC |= (t & CC_C);
	r |= t>>1; SET_NZ8(r);
	WM(EAD,r);
}
// 5b1808

/* $77 ASR extended ?**-* */
void mc6809::asr_ex( void )
{
	UINT8 t;
	EXTBYTE(t); CLR_NZC; CC |= (t & CC_C);
	t=(t&0x80)|(t>>1);
	SET_NZ8(t);
	WM(EAD,t);
}
// 5b1878

/* $78 ASL extended ?**** */
void mc6809::asl_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r=t<<1;
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5b18e4

/* $79 ROL extended -**** */
void mc6809::rol_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t); r = (CC & CC_C) | (t << 1);
	CLR_NZVC; SET_FLAGS8(t,t,r);
	WM(EAD,r);
}
// 5b195c

/* $7A DEC extended -***- */
void mc6809::dec_ex( void )
{
	UINT8 t;
	EXTBYTE(t); --t;
	CLR_NZV; SET_FLAGS8D(t);
	WM(EAD,t);
}
// 5b19e0

/* $7B ILLEGAL */

/* $7C INC extended -***- */
void mc6809::inc_ex( void )
{
	UINT8 t;
	EXTBYTE(t); ++t;
	CLR_NZV; SET_FLAGS8I(t);
	WM(EAD,t);
}
// 5b1a38

/* $7D TST extended -**0- */
void mc6809::tst_ex( void )
{
	UINT8 t;
	EXTBYTE(t); CLR_NZV; SET_NZ8(t);
}
// 5b1a94

/* $7E JMP extended ----- */
void mc6809::jmp_ex( void )
{
	EXTENDED;
	PCD = EAD;

}
// 5b1ad0

/* $7F CLR extended -0100 */
void mc6809::clr_ex( void )
{
	EXTENDED;
	WM(EAD,0);
	CLR_NZVC; SEZ;
}
// 5b1af8

/* $80 SUBA immediate ?**** */
void mc6809::suba_im( void )
{
	UINT16 t,r;
	IMMBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b1b30

/* $81 CMPA immediate ?**** */
void mc6809::cmpa_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
}
// 5b1b8c

/* $82 SBCA immediate ?**** */
void mc6809::sbca_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t);
	r = A - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b1be4

/* $83 SUBD (CMPD CMPU) immediate -**** */
void mc6809::subd_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b1c4c

/* $1083 CMPD immediate -**** */
void mc6809::cmpd_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b1cb8

/* $1183 CMPU immediate -**** */
void mc6809::cmpu_im( void )
{
	UINT32 r, d;
	PAIR b;
	IMMWORD(b.w.l);
	d = U;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b1d1c

/* $84 ANDA immediate -**0- */
void mc6809::anda_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	A &= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b1d80

/* $85 BITA immediate -**0- */
void mc6809::bita_im( void )
{
	UINT8 t,r;
	IMMBYTE(t);
	r = A & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5b1dac

/* $86 LDA immediate -**0- */
void mc6809::lda_im( void )
{
	IMMBYTE(A);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b1dd8

/* is this a legal instruction? */
/* $88 EORA immediate -**0- */
void mc6809::eora_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	A ^= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b1e04

/* $89 ADCA immediate ***** */
void mc6809::adca_im( void )
{
	UINT16 t,r;
	IMMBYTE(t);
	r = A + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b1e30

/* $8A ORA immediate -**0- */
void mc6809::ora_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	A |= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b1eac

/* $8B ADDA immediate ***** */
void mc6809::adda_im( void )
{
	UINT16 t,r;
	IMMBYTE(t);
	r = A + t;
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b1ed8

/* $8C CMPX (CMPY CMPS) immediate -**** */
void mc6809::cmpx_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = X;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b1f48

/* $108C CMPY immediate -**** */
void mc6809::cmpy_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = Y;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b1fac

/* $118C CMPS immediate -**** */
void mc6809::cmps_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = S;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2010

/* $8D BSR ----- */
void mc6809::bsr( void )
{
	UINT8 t;
	IMMBYTE(t);
	PUSHWORD(pPC);
	PC += SIGNED(t);

}
// 5b2074

/* $8E LDX (LDY) immediate -**0- */
void mc6809::ldx_im( void )
{
	IMMWORD(pX);
	CLR_NZV;
	SET_NZ16(X);
}
// 5b20bc

/* $108E LDY immediate -**0- */
void mc6809::ldy_im( void )
{
	IMMWORD(pY);
	CLR_NZV;
	SET_NZ16(Y);
}
// 5b20fc

/* is this a legal instruction? */
/* is this a legal instruction? */
/* $90 SUBA direct ?**** */
void mc6809::suba_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b213c

/* $91 CMPA direct ?**** */
void mc6809::cmpa_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
}
// 5b21bc

/* $92 SBCA direct ?**** */
void mc6809::sbca_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = A - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b2238

/* $93 SUBD (CMPD CMPU) direct -**** */
void mc6809::subd_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b22c4

/* $1093 CMPD direct -**** */
void mc6809::cmpd_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2354

/* $1193 CMPU direct -**** */
void mc6809::cmpu_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = U;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(U,b.w.l,r);
}
// 5b23dc

/* $94 ANDA direct -**0- */
void mc6809::anda_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	A &= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2464

/* $95 BITA direct -**0- */
void mc6809::bita_di( void )
{
	UINT8 t,r;
	DIRBYTE(t);
	r = A & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5b24b4

/* $96 LDA direct -**0- */
void mc6809::lda_di( void )
{
	DIRBYTE(A);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2504

/* $97 STA direct -**0- */
void mc6809::sta_di( void )
{
	CLR_NZV;
	SET_NZ8(A);
	DIRECT;
	WM(EAD,A);
}
// 5b2554

/* $98 EORA direct -**0- */
void mc6809::eora_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	A ^= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b25a4

/* $99 ADCA direct ***** */
void mc6809::adca_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = A + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b25f4

/* $9A ORA direct -**0- */
void mc6809::ora_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	A |= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2694

/* $9B ADDA direct ***** */
void mc6809::adda_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = A + t;
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b26e4

/* $9C CMPX (CMPY CMPS) direct -**** */
void mc6809::cmpx_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = X;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2774

/* $109C CMPY direct -**** */
void mc6809::cmpy_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = Y;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b27fc

/* $119C CMPS direct -**** */
void mc6809::cmps_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = S;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2884

/* $9D JSR direct ----- */
void mc6809::jsr_di( void )
{
	DIRECT;
	PUSHWORD(pPC);
	PCD = EAD;

}
// 5b290c

/* $9E LDX (LDY) direct -**0- */
void mc6809::ldx_di( void )
{
	DIRWORD(pX);
	CLR_NZV;
	SET_NZ16(X);
}
// 5b2958

/* $109E LDY direct -**0- */
void mc6809::ldy_di( void )
{
	DIRWORD(pY);
	CLR_NZV;
	SET_NZ16(Y);
}
// 5b29bc

/* $9F STX (STY) direct -**0- */
void mc6809::stx_di( void )
{
	CLR_NZV;
	SET_NZ16(X);
	DIRECT;
	WM16(EAD,X);
}
// 5b2a20

/* $109F STY direct -**0- */
void mc6809::sty_di( void )
{
	CLR_NZV;
	SET_NZ16(Y);
	DIRECT;
	WM16(EAD,Y);
}
// 5b2a80

/* $a0 SUBA indexed ?**** */
void mc6809::suba_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b2ae0

/* $a1 CMPA indexed ?**** */
void mc6809::cmpa_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
}
// 5b2b3c

/* $a2 SBCA indexed ?**** */
void mc6809::sbca_ix( void )
{
	UINT16	  t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = A - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b2b94

/* $a3 SUBD (CMPD CMPU) indexed -**** */
void mc6809::subd_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b2bfc

/* $10a3 CMPD indexed -**** */
void mc6809::cmpd_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2c68

/* $11a3 CMPU indexed -**** */
void mc6809::cmpu_ix( void )
{
	UINT32 r;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	r = U - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(U,b.w.l,r);
}
// 5b2ccc

/* $a4 ANDA indexed -**0- */
void mc6809::anda_ix( void )
{
	UINT16 ea = effective_address();
	A &= RM(ea);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2d30

/* $a5 BITA indexed -**0- */
void mc6809::bita_ix( void )
{
	UINT8 r;
	UINT16 ea = effective_address();
	r = A & RM(ea);
	CLR_NZV;
	SET_NZ8(r);
}
// 5b2d5c

/* $a6 LDA indexed -**0- */
void mc6809::lda_ix( void )
{
	UINT16 ea = effective_address();
	A = RM(ea);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2d88

/* $a7 STA indexed -**0- */
void mc6809::sta_ix( void )
{
	CLR_NZV;
	SET_NZ8(A);
	UINT16 ea = effective_address();
	WM(ea,A);
}
// 5b2db4

/* $a8 EORA indexed -**0- */
void mc6809::eora_ix( void )
{
	UINT16 ea = effective_address();
	A ^= RM(ea);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2de0

/* $a9 ADCA indexed ***** */
void mc6809::adca_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = A + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b2e0c

/* $aA ORA indexed -**0- */
void mc6809::ora_ix( void )
{
	UINT16 ea = effective_address();
	A |= RM(ea);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b2e8c

/* $aB ADDA indexed ***** */
void mc6809::adda_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = A + t;
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b2eb8

/* $aC CMPX (CMPY CMPS) indexed -**** */
void mc6809::cmpx_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = X;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2f28

/* $10aC CMPY indexed -**** */
void mc6809::cmpy_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = Y;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2f8c

/* $11aC CMPS indexed -**** */
void mc6809::cmps_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = S;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b2ff0

/* $aD JSR indexed ----- */
void mc6809::jsr_ix( void )
{
	EA = effective_address();
	PUSHWORD(pPC);
	PCD = EA;

}
// 5b3054

/* $aE LDX (LDY) indexed -**0- */
void mc6809::ldx_ix( void )
{
	UINT16 ea = effective_address();
	X=RM16(ea);
	CLR_NZV;
	SET_NZ16(X);
}
// 5b308c

/* $10aE LDY indexed -**0- */
void mc6809::ldy_ix( void )
{
	UINT16 ea = effective_address();
	Y=RM16(ea);
	CLR_NZV;
	SET_NZ16(Y);
}
// 5b30cc

/* $aF STX (STY) indexed -**0- */
void mc6809::stx_ix( void )
{
	CLR_NZV;
	SET_NZ16(X);
	EA = effective_address();
	WM16(EA,X);
}
// 5b310c

/* $10aF STY indexed -**0- */
void mc6809::sty_ix( void )
{
	CLR_NZV;
	SET_NZ16(Y);
	EA = effective_address();
	WM16(EA,Y);
}
// 5b3154

/* $b0 SUBA extended ?**** */
void mc6809::suba_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b319c

/* $b1 CMPA extended ?**** */
void mc6809::cmpa_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = A - t;
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
}
// 5b320c

/* $b2 SBCA extended ?**** */
void mc6809::sbca_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = A - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(A,t,r);
	A = r;
}
// 5b327c

/* $b3 SUBD (CMPD CMPU) extended -**** */
void mc6809::subd_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b32f8

/* $10b3 CMPD extended -**** */
void mc6809::cmpd_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = D;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b3378

/* $11b3 CMPU extended -**** */
void mc6809::cmpu_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = U;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b33f0

/* $b4 ANDA extended -**0- */
void mc6809::anda_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	A &= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b3468

/* $b5 BITA extended -**0- */
void mc6809::bita_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t);
	r = A & t;
	CLR_NZV; SET_NZ8(r);
}
// 5b34a8

/* $b6 LDA extended -**0- */
void mc6809::lda_ex( void )
{
	EXTBYTE(A);
	CLR_NZV;
	SET_NZ8(A);
}
// 5b34e8

/* $b7 STA extended -**0- */
void mc6809::sta_ex( void )
{
	CLR_NZV;
	SET_NZ8(A);
	EXTENDED;
	WM(EAD,A);
}
// 5b3528

/* $b8 EORA extended -**0- */
void mc6809::eora_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	A ^= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b3568

/* $b9 ADCA extended ***** */
void mc6809::adca_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t);
	r = A + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b35a8

/* $bA ORA extended -**0- */
void mc6809::ora_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	A |= t;
	CLR_NZV;
	SET_NZ8(A);
}
// 5b363c

/* $bB ADDA extended ***** */
void mc6809::adda_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t);
	r = A + t;
	CLR_HNZVC;
	SET_FLAGS8(A,t,r);
	SET_H(A,t,r);
	A = r;
}
// 5b367c

/* $bC CMPX (CMPY CMPS) extended -**** */
void mc6809::cmpx_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = X;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b3700

/* $10bC CMPY extended -**** */
void mc6809::cmpy_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = Y;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b3778

/* $11bC CMPS extended -**** */
void mc6809::cmps_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = S;
	r = d - b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
}
// 5b37f0

/* $bD JSR extended ----- */
void mc6809::jsr_ex( void )
{
	EXTENDED;
	PUSHWORD(pPC);
	PCD = EAD;

}
// 5b3868

/* $bE LDX (LDY) extended -**0- */
void mc6809::ldx_ex( void )
{
	EXTWORD(pX);
	CLR_NZV;
	SET_NZ16(X);
}
// 5b38a8

/* $10bE LDY extended -**0- */
void mc6809::ldy_ex( void )
{
	EXTWORD(pY);
	CLR_NZV;
	SET_NZ16(Y);
}
// 5b38fc

/* $bF STX (STY) extended -**0- */
void mc6809::stx_ex( void )
{
	CLR_NZV;
	SET_NZ16(X);
	EXTENDED;
	WM16(EAD,X);
}
// 5b3950

/* $10bF STY extended -**0- */
void mc6809::sty_ex( void )
{
	CLR_NZV;
	SET_NZ16(Y);
	EXTENDED;
	WM16(EAD,Y);
}
// 5b39a4

/* $c0 SUBB immediate ?**** */
void mc6809::subb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b39f8

/* $c1 CMPB immediate ?**** */
void mc6809::cmpb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t);
	r = B - t;
	CLR_NZVC; SET_FLAGS8(B,t,r);
}
// 5b3a54

/* $c2 SBCB immediate ?**** */
void mc6809::sbcb_im( void )
{
	UINT16	  t,r;
	IMMBYTE(t);
	r = B - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b3aac

/* $c3 ADDD immediate -**** */
void mc6809::addd_im( void )
{
	UINT32 r,d;
	PAIR b;
	IMMWORD(b.w.l);
	d = D;
	r = d + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b3b14

/* $c4 ANDB immediate -**0- */
void mc6809::andb_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	B &= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b3b80

/* $c5 BITB immediate -**0- */
void mc6809::bitb_im( void )
{
	UINT8 t,r;
	IMMBYTE(t);
	r = B & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5b3bac

/* $c6 LDB immediate -**0- */
void mc6809::ldb_im( void )
{
	IMMBYTE(B);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b3bd8

/* is this a legal instruction? */
/* $c8 EORB immediate -**0- */
void mc6809::eorb_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	B ^= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b3c04

/* $c9 ADCB immediate ***** */
void mc6809::adcb_im( void )
{
	UINT16 t,r;
	IMMBYTE(t);
	r = B + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b3c30

/* $cA ORB immediate -**0- */
void mc6809::orb_im( void )
{
	UINT8 t;
	IMMBYTE(t);
	B |= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b3cac

/* $cB ADDB immediate ***** */
void mc6809::addb_im( void )
{
	UINT16 t,r;
	IMMBYTE(t);
	r = B + t;
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b3cd8

/* $cC LDD immediate -**0- */
void mc6809::ldd_im( void )
{
	IMMWORD(pD);
	CLR_NZV;
	SET_NZ16(D);
}
// 5b3d48

/* is this a legal instruction? */
/* $cE LDU (LDS) immediate -**0- */
void mc6809::ldu_im( void )
{
	IMMWORD(pU);
	CLR_NZV;
	SET_NZ16(U);
}
// 5b3d88

/* $10cE LDS immediate -**0- */
void mc6809::lds_im( void )
{
	IMMWORD(pS);
	CLR_NZV;
	SET_NZ16(S);
	int_state |= M6809_LDS;
}
// 5b3dc8

/* is this a legal instruction? */
/* is this a legal instruction? */
/* $d0 SUBB direct ?**** */
void mc6809::subb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b3e0c

/* $d1 CMPB direct ?**** */
void mc6809::cmpb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
}
// 5b3e8c

/* $d2 SBCB direct ?**** */
void mc6809::sbcb_di( void )
{
	UINT16	  t,r;
	DIRBYTE(t);
	r = B - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b3f08

/* $d3 ADDD direct -**** */
void mc6809::addd_di( void )
{
	UINT32 r,d;
	PAIR b;
	DIRWORD(b.w.l);
	d = D;
	r = d + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b3f94

/* $d4 ANDB direct -**0- */
void mc6809::andb_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	B &= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4024

/* $d5 BITB direct -**0- */
void mc6809::bitb_di( void )
{
	UINT8 t,r;
	DIRBYTE(t);
	r = B & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5b4074

/* $d6 LDB direct -**0- */
void mc6809::ldb_di( void )
{
	DIRBYTE(B);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b40c4

/* $d7 STB direct -**0- */
void mc6809::stb_di( void )
{
	CLR_NZV;
	SET_NZ8(B);
	DIRECT;
	WM(EAD,B);
}
// 5b4114

/* $d8 EORB direct -**0- */
void mc6809::eorb_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	B ^= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4164

/* $d9 ADCB direct ***** */
void mc6809::adcb_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = B + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b41b4

/* $dA ORB direct -**0- */
void mc6809::orb_di( void )
{
	UINT8 t;
	DIRBYTE(t);
	B |= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4254

/* $dB ADDB direct ***** */
void mc6809::addb_di( void )
{
	UINT16 t,r;
	DIRBYTE(t);
	r = B + t;
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b42a4

/* $dC LDD direct -**0- */
void mc6809::ldd_di( void )
{
	DIRWORD(pD);
	CLR_NZV;
	SET_NZ16(D);
}
// 5b4334

/* $dD STD direct -**0- */
void mc6809::std_di( void )
{
	CLR_NZV;
	SET_NZ16(D);
	DIRECT;
	WM16(EAD,D);
}
// 5b4398

/* $dE LDU (LDS) direct -**0- */
void mc6809::ldu_di( void )
{
	DIRWORD(pU);
	CLR_NZV;
	SET_NZ16(U);
}
// 5b43f8

/* $10dE LDS direct -**0- */
void mc6809::lds_di( void )
{
	DIRWORD(pS);
	CLR_NZV;
	SET_NZ16(S);
	int_state |= M6809_LDS;
}
// 5b445c

/* $dF STU (STS) direct -**0- */
void mc6809::stu_di( void )
{
	CLR_NZV;
	SET_NZ16(U);
	DIRECT;
	WM16(EAD,U);
}
// 5b44c4

/* $10dF STS direct -**0- */
void mc6809::sts_di( void )
{
	CLR_NZV;
	SET_NZ16(S);
	DIRECT;
	WM16(EAD,S);
}
// 5b4524

/* $e0 SUBB indexed ?**** */
void mc6809::subb_ix( void )
{
	UINT16	  t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b4584

/* $e1 CMPB indexed ?**** */
void mc6809::cmpb_ix( void )
{
	UINT16	  t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
}
// 5b45e0

/* $e2 SBCB indexed ?**** */
void mc6809::sbcb_ix( void )
{
	UINT16	  t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = B - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b4638

/* $e3 ADDD indexed -**** */
void mc6809::addd_ix( void )
{
	UINT32 r,d;
	PAIR b;
	UINT16 ea = effective_address();
	b.w.l=RM16(ea);
	d = D;
	r = d + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b46a0

/* $e4 ANDB indexed -**0- */
void mc6809::andb_ix( void )
{
	UINT16 ea = effective_address();
	B &= RM(ea);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b470c

/* $e5 BITB indexed -**0- */
void mc6809::bitb_ix( void )
{
	UINT8 r;
	UINT16 ea = effective_address();
	r = B & RM(ea);
	CLR_NZV;
	SET_NZ8(r);
}
// 5b4738

/* $e6 LDB indexed -**0- */
void mc6809::ldb_ix( void )
{
	UINT16 ea = effective_address();
	B = RM(ea);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4764

/* $e7 STB indexed -**0- */
void mc6809::stb_ix( void )
{
	CLR_NZV;
	SET_NZ8(B);
	UINT16 ea = effective_address();
	WM(ea,B);
}
// 5b4790

/* $e8 EORB indexed -**0- */
void mc6809::eorb_ix( void )
{
	UINT16 ea = effective_address();
	B ^= RM(ea);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b47bc

/* $e9 ADCB indexed ***** */
void mc6809::adcb_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = B + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b47e8

/* $eA ORB indexed -**0- */
void mc6809::orb_ix( void )
{
	UINT16 ea = effective_address();
	B |= RM(ea);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4868

/* $eB ADDB indexed ***** */
void mc6809::addb_ix( void )
{
	UINT16 t,r;
	UINT16 ea = effective_address();
	t = RM(ea);
	r = B + t;
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b4894

/* $eC LDD indexed -**0- */
void mc6809::ldd_ix( void )
{
	UINT16 ea = effective_address();
	D=RM16(ea);
	CLR_NZV; SET_NZ16(D);
}
// 5b4904

/* $eD STD indexed -**0- */
void mc6809::std_ix( void )
{
	CLR_NZV;
	SET_NZ16(D);
	EA = effective_address();
	WM16(EA,D);
}
// 5b4944

/* $eE LDU (LDS) indexed -**0- */
void mc6809::ldu_ix( void )
{
	UINT16 ea = effective_address();
	U=RM16(ea);
	CLR_NZV;
	SET_NZ16(U);
}
// 5b498c

/* $10eE LDS indexed -**0- */
void mc6809::lds_ix( void )
{
	UINT16 ea = effective_address();
	S=RM16(ea);
	CLR_NZV;
	SET_NZ16(S);
	int_state |= M6809_LDS;
}
// 5b49cc

/* $eF STU (STS) indexed -**0- */
void mc6809::stu_ix( void )
{
	CLR_NZV;
	SET_NZ16(U);
	EA = effective_address();
	WM16(EA,U);
}
// 5b4a10

/* $10eF STS indexed -**0- */
void mc6809::sts_ix( void )
{
	CLR_NZV;
	SET_NZ16(S);
	EA = effective_address();
	WM16(EA,S);
}
// 5b4a58

/* $f0 SUBB extended ?**** */
void mc6809::subb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b4aa0

/* $f1 CMPB extended ?**** */
void mc6809::cmpb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = B - t;
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
}
// 5b4b10

/* $f2 SBCB extended ?**** */
void mc6809::sbcb_ex( void )
{
	UINT16	  t,r;
	EXTBYTE(t);
	r = B - t - (CC & CC_C);
	CLR_NZVC;
	SET_FLAGS8(B,t,r);
	B = r;
}
// 5b4b80

/* $f3 ADDD extended -**** */
void mc6809::addd_ex( void )
{
	UINT32 r,d;
	PAIR b;
	EXTWORD(b.w.l);
	d = D;
	r = d + b.w.l;
	CLR_NZVC;
	SET_FLAGS16(d,b.w.l,r);
	D = r;
}
// 5b4bfc

/* $f4 ANDB extended -**0- */
void mc6809::andb_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	B &= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4c7c

/* $f5 BITB extended -**0- */
void mc6809::bitb_ex( void )
{
	UINT8 t,r;
	EXTBYTE(t);
	r = B & t;
	CLR_NZV;
	SET_NZ8(r);
}
// 5b4cbc

/* $f6 LDB extended -**0- */
void mc6809::ldb_ex( void )
{
	EXTBYTE(B);
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4cfc

/* $f7 STB extended -**0- */
void mc6809::stb_ex( void )
{
	CLR_NZV;
	SET_NZ8(B);
	EXTENDED;
	WM(EAD,B);
}
// 5b4d3c

/* $f8 EORB extended -**0- */
void mc6809::eorb_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	B ^= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4d7c

/* $f9 ADCB extended ***** */
void mc6809::adcb_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t);
	r = B + t + (CC & CC_C);
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b4dbc

/* $fA ORB extended -**0- */
void mc6809::orb_ex( void )
{
	UINT8 t;
	EXTBYTE(t);
	B |= t;
	CLR_NZV;
	SET_NZ8(B);
}
// 5b4e50

/* $fB ADDB extended ***** */
void mc6809::addb_ex( void )
{
	UINT16 t,r;
	EXTBYTE(t);
	r = B + t;
	CLR_HNZVC;
	SET_FLAGS8(B,t,r);
	SET_H(B,t,r);
	B = r;
}
// 5b4e90

/* $fC LDD extended -**0- */
void mc6809::ldd_ex( void )
{
	EXTWORD(pD);
	CLR_NZV;
	SET_NZ16(D);
}
// 5b4f14

/* $fD STD extended -**0- */
void mc6809::std_ex( void )
{
	CLR_NZV;
	SET_NZ16(D);
	EXTENDED;
	WM16(EAD,D);
}
// 5b4f68

/* $fE LDU (LDS) extended -**0- */
void mc6809::ldu_ex( void )
{
	EXTWORD(pU);
	CLR_NZV;
	SET_NZ16(U);
}
// 5b4fbc

/* $10fE LDS extended -**0- */
void mc6809::lds_ex( void )
{
	EXTWORD(pS);
	CLR_NZV;
	SET_NZ16(S);
	int_state |= M6809_LDS;
}
// 5b5010

/* $fF STU (STS) extended -**0- */
void mc6809::stu_ex( void )
{
	CLR_NZV;
	SET_NZ16(U);
	EXTENDED;
	WM16(EAD,U);
}
// 5b506c

/* $10fF STS extended -**0- */
void mc6809::sts_ex( void )
{
	CLR_NZV;
	SET_NZ16(S);
	EXTENDED;
	WM16(EAD,S);
}
// 5b50c0

/* $10xx opcodes */
void mc6809::pref10( void )
{
	UINT8 ireg2 = ROP(PC++);
	switch( ireg2 )
	{
		case 0x21: lbrn();		cycles +=5;	break;
		case 0x22: lbhi();		cycles +=5;	break;
		case 0x23: lbls();		cycles +=5;	break;
		case 0x24: lbcc();		cycles +=5;	break;
		case 0x25: lbcs();		cycles +=5;	break;
		case 0x26: lbne();		cycles +=5;	break;
		case 0x27: lbeq();		cycles +=5;	break;
		case 0x28: lbvc();		cycles +=5;	break;
		case 0x29: lbvs();		cycles +=5;	break;
		case 0x2a: lbpl();		cycles +=5;	break;
		case 0x2b: lbmi();		cycles +=5;	break;
		case 0x2c: lbge();		cycles +=5;	break;
		case 0x2d: lblt();		cycles +=5;	break;
		case 0x2e: lbgt();		cycles +=5;	break;
		case 0x2f: lble();		cycles +=5;	break;

		case 0x3f: swi2();		cycles +=20;	break;

		case 0x83: cmpd_im();	cycles +=5;	break;
		case 0x8c: cmpy_im();	cycles +=5;	break;
		case 0x8e: ldy_im();	cycles +=4;	break;

		case 0x93: cmpd_di();	cycles +=7;	break;
		case 0x9c: cmpy_di();	cycles +=7;	break;
		case 0x9e: ldy_di();	cycles +=6;	break;
		case 0x9f: sty_di();	cycles +=6;	break;

		case 0xa3: cmpd_ix();	cycles +=7;	break;
		case 0xac: cmpy_ix();	cycles +=7;	break;
		case 0xae: ldy_ix();	cycles +=6;	break;
		case 0xaf: sty_ix();	cycles +=6;	break;

		case 0xb3: cmpd_ex();	cycles +=8;	break;
		case 0xbc: cmpy_ex();	cycles +=8;	break;
		case 0xbe: ldy_ex();	cycles +=7;	break;
		case 0xbf: sty_ex();	cycles +=7;	break;

		case 0xce: lds_im();	cycles +=4;	break;

		case 0xde: lds_di();	cycles +=6;	break;
		case 0xdf: sts_di();	cycles +=6;	break;

		case 0xee: lds_ix();	cycles +=6;	break;
		case 0xef: sts_ix();	cycles +=6;	break;

		case 0xfe: lds_ex();	cycles +=7;	break;
		case 0xff: sts_ex();	cycles +=7;	break;

		default:   illegal();						break;
	}
}
// 5b5114

/* $11xx opcodes */
void mc6809::pref11( void )
{
	UINT8 ireg2 = ROP(PC++);
	switch( ireg2 )
	{
		case 0x3f: swi3();		cycles +=20;	break;

		case 0x83: cmpu_im();	cycles +=5;	break;
		case 0x8c: cmps_im();	cycles +=5;	break;

		case 0x93: cmpu_di();	cycles +=7;	break;
		case 0x9c: cmps_di();	cycles +=7;	break;

		case 0xa3: cmpu_ix();	cycles +=7;	break;
		case 0xac: cmps_ix();	cycles +=7;	break;

		case 0xb3: cmpu_ex();	cycles +=8;	break;
		case 0xbc: cmps_ex();	cycles +=8;	break;

		default:   illegal();						break;
	}
}
// 5b5544
//---------------------------------------------------------------------------

Word __fastcall mc6809::effective_address(void)
{
  UINT8 postbyte, t;
  UINT16 r;
  Word *reg;

  IMMBYTE(postbyte);
  reg = index[(postbyte >> 5) & 3];
  if ( postbyte < 0x80 ) {
    // five bit offset
    t = postbyte & 0xf;
    if ( postbyte & 0x10 )
      t -= 0x10;
    r = *reg + (signed char)t;
  } else {
    switch ( postbyte & 0xf ) {
      case 0:
        r = (*reg)++;
        break;
      case 1:
        r = *reg;
        *reg += 2;
        break;
      case 2:
        r = --(*reg);
        break;
      case 3:
        *reg -= 2;
        r = *reg;
        break;
      case 4:
        r = *reg;
        break;
      case 5:
        r = *reg + SIGNED(B);
        break;
      case 6:
        r = *reg + SIGNED(A);
        break;
      case 8:
        IMMBYTE(t);
        r = *reg + SIGNED(t);
        break;
      case 9:
        IMMWORD(r);
        r += *reg;
        break;
      case 0xb:
        r = *reg + D;
        break;
      case 0xc:
        IMMBYTE(t);
        r = PC + SIGNED(t);
        break;
      case 0xd:
        IMMWORD(r);
        r += PC;
        break;
      case 0xf:
        IMMWORD(r);
        break;
      default:							// not defined
        cycles += 2;
        return 0;
    }
    if ( postbyte & 0x10 )
      r = read_word(r);
  }
  cycles += cycles_index[postbyte];
  return r;
}
// 5af248
//---------------------------------------------------------------------------

__fastcall mc6809::mc6809(void)
{
  insn09 = insn_6809;
  init_flags(4, 8, 1, 0, 0);
  index[0] = &X;
  index[1] = &Y;
  index[2] = &U;
  index[3] = &S;
}
// 5af120
//---------------------------------------------------------------------------

void __fastcall mc6809::reset(void)
{
  int_state = 0;
  extra_cycles = 0;
  DP = 0;
  CC |= CC_II | CC_IF;
  PC = read_word(0xfffe);
  illegal_op = 0;
}
// 5af198
//---------------------------------------------------------------------------

Byte __fastcall mc6809::read_bank(int addr, int)
{
  return read(addr);
}
// 5b5638
//---------------------------------------------------------------------------

Byte __fastcall mc6809::read2(int)
{
  return 0;
}
// 42dcdc
//---------------------------------------------------------------------------

void __fastcall mc6809::write2(int, Byte)
{
}
// 42dcd8
//---------------------------------------------------------------------------

// Runs one instruction and returns the cycles it took
int __fastcall mc6809::step(void)
{
  cycles = extra_cycles;
  extra_cycles = 0;
  if ( int_state & M6809_CWAI )
    cycles += 2;
  else {
    ppc = PC;
    Byte ireg = read(PC++);
    (this->*insn09[ireg])();
    cycles += cycles_6809[ireg];
  }
  return cycles;
}
// 5af1cc
//---------------------------------------------------------------------------

void __fastcall mc6809::ENTER_INTERRUPT(Byte type)
{
  Word vector;

  if ( !type )
    return;
  if ( int_state & M6809_SYNC ) {
    PC++;
    int_state &= ~M6809_SYNC;
  }
  switch ( type ) {
    case M6809_NMI:
      if ( !(int_state & M6809_LDS) )
        return;
      vector = 0xfffc;
      break;
    case M6809_FIRQ:
      if ( CC & CC_IF )
        return;
      vector = 0xfff6;
      break;
    case M6809_IRQ:
      if ( CC & CC_II )
        return;
      vector = 0xfff8;
      break;
    default:
      return;
  }
  if ( int_state & M6809_CWAI ) {
    // CWAI has already stacked the registers
    int_state &= ~M6809_CWAI;
    extra_cycles += 7;
  } else if ( type == M6809_FIRQ ) {
    CC &= ~CC_E;
    PUSHWORD(pPC);
    PUSHBYTE(CC);
    extra_cycles += 10;
  } else {
    CC |= CC_E;
    PUSHWORD(pPC);
    PUSHWORD(pU);
    PUSHWORD(pY);
    PUSHWORD(pX);
    PUSHBYTE(DP);
    PUSHBYTE(B);
    PUSHBYTE(A);
    PUSHBYTE(CC);
    extra_cycles += 19;
  }
  CC |= type == M6809_IRQ ? CC_II : (CC_II | CC_IF);
  PC = read_word(vector);
}
// 5af428
//---------------------------------------------------------------------------
