//---------------------------------------------------------------------------
//	scmp.h
//
//	National Semiconductor SC/MP
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef scmpH
#define scmpH

#include "cpu.h"

#define SCMP_CY			0x80		// status register: carry and link
#define SCMP_OV			0x40		// overflow
#define SCMP_SB			0x20		// sense B
#define SCMP_SA			0x10		// sense A
#define SCMP_IE			0x08		// interrupt enable, bits 0 to 2 are the flags
//---------------------------------------------------------------------------

class scmp : public cpu_8bit
{
public:
    PAIR        PC;					// 298
    PAIR        P1;					// 29c
    PAIR        P2;					// 2a0
    PAIR        P3;					// 2a4
    Byte        AC;					// 2a8	accumulator
    Byte        ER;					// 2a9	extension
    Byte        SR;					// 2aa	status
    PAIR       *ptr[4];				// 2ac	PC, P1, P2 and P3
    bool        skip_int;			// 2bc	no interrupt before the next instruction
    int         icount;				// 2c0	cycles left of the last instruction

    __fastcall scmp(void);
    virtual void __fastcall write2(int addr, Byte value);			// 1c
    virtual Byte __fastcall read2(int addr);						// 24
    virtual void __fastcall reset(void);							// 34
    virtual int  __fastcall dasm(int pc, char *buff, int registers);	// 38
    virtual int  __fastcall step(void);								// 3c
    virtual void __fastcall serial_out(Byte level);					// 40
    virtual bool __fastcall serial_in(void);						// 44
    virtual void __fastcall halt(Byte level);						// 48
    virtual bool __fastcall sense_a(void);							// 4c	interrupt
    virtual bool __fastcall sense_b(void);							// 50
    virtual void __fastcall flags_out(Byte flags);					// 54
    int __fastcall disassemble(char *buff, int pc, const Byte *oprom, const Byte *opram, char **labels);

protected:
    static Word __fastcall add12(Word base, signed char disp);
    Byte __fastcall fetch(void);
    void __fastcall add(Byte value);
    void __fastcall add_decimal(Byte value);
    Word __fastcall effective_address(Byte code);
    void __fastcall branch(Byte code, bool taken);
    void __fastcall take_interrupt(void);
    void __fastcall execute_op(Byte code);
};
//---------------------------------------------------------------------------
#endif
