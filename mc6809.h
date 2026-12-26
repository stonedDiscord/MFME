//---------------------------------------------------------------------------
//	mc6809.h
//
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mc6809H
#define mc6809H

#include "cpu.h"

#define M6809_CWAI		1		// CWAI has stacked the state and waits for an interrupt
#define M6809_SYNC		2		// waiting for an interrupt, enabled or not
#define M6809_LDS		4		// S has been loaded, NMI is enabled

#define M6809_NMI		1		// interrupts for ENTER_INTERRUPT
#define M6809_FIRQ		2
#define M6809_IRQ		3
//---------------------------------------------------------------------------

// The registers are in cpu_8bit::m09

class mc6809 : public cpu_8bit
{
public:
    typedef void (mc6809::*handler)(void);

    Byte        int_state;			// 298
    Byte        illegal_op;			// 299	set by undefined opcodes and by TFR or EXG with an undefined register
    int         cycles;				// 29c
    int         extra_cycles;		// 2a0
    Word       *index[4];			// 2a4	X, Y, U and S for the postbytes
    Word        ea09;				// 2b4	effective address
    Word        ppc;				// 2b6	address of the current instruction

    __fastcall mc6809(void);
    void __fastcall ENTER_INTERRUPT(Byte type);
    virtual Byte __fastcall read2(int addr);
    virtual void __fastcall write2(int addr, Byte value);
    virtual Byte __fastcall read_bank(int addr, int bank);
    virtual void __fastcall reset(void);
    virtual int  __fastcall dasm(int addr, char *p, int bank);
    virtual int  __fastcall step(void);

protected:
    static const handler insn_6809[256];

    Word __fastcall effective_address(void);
    void illegal(void); void neg_di(void); void com_di(void);
    void lsr_di(void); void ror_di(void); void asr_di(void);
    void asl_di(void); void rol_di(void); void dec_di(void);
    void inc_di(void); void tst_di(void); void jmp_di(void);
    void clr_di(void); void nop(void); void sync(void); void lbra(void);
    void lbsr(void); void daa(void); void orcc(void); void andcc(void);
    void sex(void); void exg(void); void tfr(void); void bra(void);
    void brn(void); void lbrn(void); void bhi(void); void lbhi(void);
    void bls(void); void lbls(void); void bcc(void); void lbcc(void);
    void bcs(void); void lbcs(void); void bne(void); void lbne(void);
    void beq(void); void lbeq(void); void bvc(void); void lbvc(void);
    void bvs(void); void lbvs(void); void bpl(void); void lbpl(void);
    void bmi(void); void lbmi(void); void bge(void); void lbge(void);
    void blt(void); void lblt(void); void bgt(void); void lbgt(void);
    void ble(void); void lble(void); void leax(void); void leay(void);
    void leas(void); void leau(void); void pshs(void); void puls(void);
    void pshu(void); void pulu(void); void rts(void); void abx(void);
    void rti(void); void cwai(void); void mul(void); void swi(void);
    void swi2(void); void swi3(void); void nega(void); void coma(void);
    void lsra(void); void rora(void); void asra(void); void asla(void);
    void rola(void); void deca(void); void inca(void); void tsta(void);
    void clra(void); void negb(void); void comb(void); void lsrb(void);
    void rorb(void); void asrb(void); void aslb(void); void rolb(void);
    void decb(void); void incb(void); void tstb(void); void clrb(void);
    void neg_ix(void); void com_ix(void); void lsr_ix(void);
    void ror_ix(void); void asr_ix(void); void asl_ix(void);
    void rol_ix(void); void dec_ix(void); void inc_ix(void);
    void tst_ix(void); void jmp_ix(void); void clr_ix(void);
    void neg_ex(void); void com_ex(void); void lsr_ex(void);
    void ror_ex(void); void asr_ex(void); void asl_ex(void);
    void rol_ex(void); void dec_ex(void); void inc_ex(void);
    void tst_ex(void); void jmp_ex(void); void clr_ex(void);
    void suba_im(void); void cmpa_im(void); void sbca_im(void);
    void subd_im(void); void cmpd_im(void); void cmpu_im(void);
    void anda_im(void); void bita_im(void); void lda_im(void);
    void eora_im(void); void adca_im(void); void ora_im(void);
    void adda_im(void); void cmpx_im(void); void cmpy_im(void);
    void cmps_im(void); void bsr(void); void ldx_im(void);
    void ldy_im(void); void suba_di(void); void cmpa_di(void);
    void sbca_di(void); void subd_di(void); void cmpd_di(void);
    void cmpu_di(void); void anda_di(void); void bita_di(void);
    void lda_di(void); void sta_di(void); void eora_di(void);
    void adca_di(void); void ora_di(void); void adda_di(void);
    void cmpx_di(void); void cmpy_di(void); void cmps_di(void);
    void jsr_di(void); void ldx_di(void); void ldy_di(void);
    void stx_di(void); void sty_di(void); void suba_ix(void);
    void cmpa_ix(void); void sbca_ix(void); void subd_ix(void);
    void cmpd_ix(void); void cmpu_ix(void); void anda_ix(void);
    void bita_ix(void); void lda_ix(void); void sta_ix(void);
    void eora_ix(void); void adca_ix(void); void ora_ix(void);
    void adda_ix(void); void cmpx_ix(void); void cmpy_ix(void);
    void cmps_ix(void); void jsr_ix(void); void ldx_ix(void);
    void ldy_ix(void); void stx_ix(void); void sty_ix(void);
    void suba_ex(void); void cmpa_ex(void); void sbca_ex(void);
    void subd_ex(void); void cmpd_ex(void); void cmpu_ex(void);
    void anda_ex(void); void bita_ex(void); void lda_ex(void);
    void sta_ex(void); void eora_ex(void); void adca_ex(void);
    void ora_ex(void); void adda_ex(void); void cmpx_ex(void);
    void cmpy_ex(void); void cmps_ex(void); void jsr_ex(void);
    void ldx_ex(void); void ldy_ex(void); void stx_ex(void);
    void sty_ex(void); void subb_im(void); void cmpb_im(void);
    void sbcb_im(void); void addd_im(void); void andb_im(void);
    void bitb_im(void); void ldb_im(void); void eorb_im(void);
    void adcb_im(void); void orb_im(void); void addb_im(void);
    void ldd_im(void); void ldu_im(void); void lds_im(void);
    void subb_di(void); void cmpb_di(void); void sbcb_di(void);
    void addd_di(void); void andb_di(void); void bitb_di(void);
    void ldb_di(void); void stb_di(void); void eorb_di(void);
    void adcb_di(void); void orb_di(void); void addb_di(void);
    void ldd_di(void); void std_di(void); void ldu_di(void);
    void lds_di(void); void stu_di(void); void sts_di(void);
    void subb_ix(void); void cmpb_ix(void); void sbcb_ix(void);
    void addd_ix(void); void andb_ix(void); void bitb_ix(void);
    void ldb_ix(void); void stb_ix(void); void eorb_ix(void);
    void adcb_ix(void); void orb_ix(void); void addb_ix(void);
    void ldd_ix(void); void std_ix(void); void ldu_ix(void);
    void lds_ix(void); void stu_ix(void); void sts_ix(void);
    void subb_ex(void); void cmpb_ex(void); void sbcb_ex(void);
    void addd_ex(void); void andb_ex(void); void bitb_ex(void);
    void ldb_ex(void); void stb_ex(void); void eorb_ex(void);
    void adcb_ex(void); void orb_ex(void); void addb_ex(void);
    void ldd_ex(void); void std_ex(void); void ldu_ex(void);
    void lds_ex(void); void stu_ex(void); void sts_ex(void);
    void pref10(void); void pref11(void);
};
//---------------------------------------------------------------------------
#endif
