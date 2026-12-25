//---------------------------------------------------------------------------
//	mc6800.h
//
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mc6800H
#define mc6800H

#include "cpu.h"

#define M6800_TYPE_6800     0
#define M6800_TYPE_6303     2

#define M6800_WAI           1		// waiting for an interrupt
//---------------------------------------------------------------------------

class mc6800 : public cpu_8bit
{
public:
    typedef void (mc6800::*handler)(void);

    int         cycles;				// 298
    int         extra_cycles;		// 29c
    Byte        wai_state;			// 2a0
    Byte        nmi_state;			// 2a1
    Byte        irq_state[2];		// 2a2
    Byte        port1_ddr;			// 2a4
    Byte        unk2a5;
    Byte        port2;				// 2a6
    Byte        unk2a7;
    int         type;				// 2a8

    __fastcall mc6800(void);
    void __fastcall ENTER_INTERRUPT(int vector);
    virtual Byte __fastcall read2(int addr);
    virtual void __fastcall write2(int addr, Byte value);
    virtual void __fastcall reset(void);
    virtual int  __fastcall step(void);
    virtual int  __fastcall dasm(int pc, char *buff, int registers);

protected:
    static const handler insn_6800[256];
    static const handler insn_6303[256];

    void illegal(void); void nop(void); void lsrd(void); void asld(void);
    void tap(void); void tpa(void); void inx(void); void dex(void);
    void clv(void); void sev(void); void clc(void); void sec(void);
    void cli(void); void sei(void); void sba(void); void cba(void);
    void tab(void); void tba(void); void xgdx(void); void daa(void);
    void aba(void); void bra(void); void brn(void); void bhi(void);
    void bls(void); void bcc(void); void bcs(void); void bne(void);
    void beq(void); void bvc(void); void bvs(void); void bpl(void);
    void bmi(void); void bge(void); void blt(void); void bgt(void);
    void ble(void); void tsx(void); void ins(void); void pula(void);
    void pulb(void); void des(void); void txs(void); void psha(void);
    void pshb(void); void pulx(void); void rts(void); void abx(void);
    void rti(void); void pshx(void); void mul(void); void wai(void);
    void swi(void); void nega(void); void coma(void); void lsra(void);
    void rora(void); void asra(void); void asla(void); void rola(void);
    void deca(void); void inca(void); void tsta(void); void clra(void);
    void negb(void); void comb(void); void lsrb(void); void rorb(void);
    void asrb(void); void aslb(void); void rolb(void); void decb(void);
    void incb(void); void tstb(void); void clrb(void); void neg_ix(void);
    void aim_ix(void); void oim_ix(void); void com_ix(void); void lsr_ix(void);
    void eim_ix(void); void ror_ix(void); void asr_ix(void); void asl_ix(void);
    void rol_ix(void); void dec_ix(void); void tim_ix(void); void inc_ix(void);
    void tst_ix(void); void jmp_ix(void); void clr_ix(void); void neg_ex(void);
    void aim_di(void); void oim_di(void); void com_ex(void); void lsr_ex(void);
    void eim_di(void); void ror_ex(void); void asr_ex(void); void asl_ex(void);
    void rol_ex(void); void dec_ex(void); void tim_di(void); void inc_ex(void);
    void tst_ex(void); void jmp_ex(void); void clr_ex(void); void suba_im(void);
    void cmpa_im(void); void sbca_im(void); void subd_im(void); void anda_im(void);
    void bita_im(void); void lda_im(void); void sta_im(void); void eora_im(void);
    void adca_im(void); void ora_im(void); void adda_im(void); void cmpx_im(void);
    void cpx_im(void); void bsr(void); void lds_im(void); void sts_im(void);
    void suba_di(void); void cmpa_di(void); void sbca_di(void); void subd_di(void);
    void anda_di(void); void bita_di(void); void lda_di(void); void sta_di(void);
    void eora_di(void); void adca_di(void); void ora_di(void); void adda_di(void);
    void cmpx_di(void); void cpx_di(void); void jsr_di(void); void lds_di(void);
    void sts_di(void); void suba_ix(void); void cmpa_ix(void); void sbca_ix(void);
    void subd_ix(void); void anda_ix(void); void bita_ix(void); void lda_ix(void);
    void sta_ix(void); void eora_ix(void); void adca_ix(void); void ora_ix(void);
    void adda_ix(void); void cmpx_ix(void); void cpx_ix(void); void jsr_ix(void);
    void lds_ix(void); void sts_ix(void); void suba_ex(void); void cmpa_ex(void);
    void sbca_ex(void); void subd_ex(void); void anda_ex(void); void bita_ex(void);
    void lda_ex(void); void sta_ex(void); void eora_ex(void); void adca_ex(void);
    void ora_ex(void); void adda_ex(void); void cmpx_ex(void); void cpx_ex(void);
    void jsr_ex(void); void lds_ex(void); void sts_ex(void); void subb_im(void);
    void cmpb_im(void); void sbcb_im(void); void addd_im(void); void andb_im(void);
    void bitb_im(void); void ldb_im(void); void stb_im(void); void eorb_im(void);
    void adcb_im(void); void orb_im(void); void addb_im(void); void ldd_im(void);
    void std_im(void); void ldx_im(void); void stx_im(void); void subb_di(void);
    void cmpb_di(void); void sbcb_di(void); void addd_di(void); void andb_di(void);
    void bitb_di(void); void ldb_di(void); void stb_di(void); void eorb_di(void);
    void adcb_di(void); void orb_di(void); void addb_di(void); void ldd_di(void);
    void std_di(void); void ldx_di(void); void stx_di(void); void subb_ix(void);
    void cmpb_ix(void); void sbcb_ix(void); void addd_ix(void); void andb_ix(void);
    void bitb_ix(void); void ldb_ix(void); void stb_ix(void); void eorb_ix(void);
    void adcb_ix(void); void orb_ix(void); void addb_ix(void); void ldd_ix(void);
    void std_ix(void); void ldx_ix(void); void stx_ix(void); void subb_ex(void);
    void cmpb_ex(void); void sbcb_ex(void); void addd_ex(void); void andb_ex(void);
    void bitb_ex(void); void ldb_ex(void); void stb_ex(void); void eorb_ex(void);
    void adcb_ex(void); void orb_ex(void); void addb_ex(void); void ldd_ex(void);
    void addx_ex(void); void std_ex(void); void ldx_ex(void); void stx_ex(void);
};
//---------------------------------------------------------------------------

class mc6303 : public mc6800
{
public:
    Byte        ram_ctrl;			// 2ac
    Byte        port1;				// 2ad
    Byte        unk2ae;
    Byte        unk2af[2];
    Byte        tcsr1;				// 2b1	register 08
    Byte        frch;				// 2b2	09
    Byte        frcl;				// 2b3	0a
    Byte        ocr1h;				// 2b4	0b
    Byte        ocr1l;				// 2b5	0c
    Byte        icrh;				// 2b6	0d
    Byte        icrl;				// 2b7	0e
    Byte        tcsr2;				// 2b8	0f
    Byte        rmcr;				// 2b9	10
    Byte        trcsr1;				// 2ba	11
    Byte        rdr;				// 2bb	12
    Byte        tdr;				// 2bc	13
    Byte        rp5cr;				// 2bd	14
    Byte        port5;				// 2be	15
    Byte        p6ddr;				// 2bf	16
    Byte        port6;				// 2c0	17
    Byte        unk2c1;
    Byte        ocr2h;				// 2c2	19
    Byte        ocr2l;				// 2c3	1a
    Byte        tcsr3;				// 2c4	1b
    Byte        tconr;				// 2c5	1c
    Byte        t2cnt;				// 2c6	1d
    Byte        trcsr2;				// 2c7	1e
    Byte        unk2c8;
    Byte        p5ddr;				// 2c9	20
    Byte        p6csr;				// 2ca	21
    Byte        t2_prescale;		// 2cb
    Byte        t2_reload;			// 2cc
    Byte        unk2cd[0x40];
    Byte        ram[0x100];			// 30d	0040-013f
    int         tx_timer;			// 410
    int         rx_timer;			// 414
    Byte        frc_latch;			// 418
    Byte        tx_data;			// 419
    Byte        tx_done;			// 41a

    __fastcall mc6303(void);
    void __fastcall tick(int nbr);
    void __fastcall receive(Byte value);
    virtual Byte __fastcall read2(int addr);
    virtual void __fastcall write2(int addr, Byte value);
    virtual void __fastcall writeport(int port, Byte value, Byte changed) = 0;
    virtual Byte __fastcall readport(int port) = 0;
    virtual void __fastcall reset(void);
    virtual int  __fastcall step(void);
    virtual void __fastcall writeinternal(int addr, Byte value) = 0;
    virtual Byte __fastcall readinternal(int addr, Byte value) = 0;
};
//---------------------------------------------------------------------------
#endif
