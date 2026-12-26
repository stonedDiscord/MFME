//---------------------------------------------------------------------------
//	cpu.h
//
//	Base of the 8 bit processor cores. Virtual functions are in vtable order.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef cpuH
#define cpuH

#include "typedefs.h"
#include "machdep.h"

class mc6800;
class mc6809;
//---------------------------------------------------------------------------

class cpu_8bit
{
public:
    PAIR        pc;					// 04
    union {
      struct {							// 6800
        PAIR    s;					// 08
        PAIR    x;					// 0c
        PAIR    d;					// 10
        PAIR    ea;					// 14
        Byte    cc;					// 18
      };
      struct {							// 6809
        PAIR    u;					// 08
        PAIR    s;					// 0c
        PAIR    x;					// 10
        PAIR    y;					// 14
        PAIR    d;					// 18
        Byte    dp;					// 1c
        Byte    unk1d[3];
        Byte    cc;					// 20
      } m09;
      Byte      unk08[0x7c];
    };
    int         unk84;
    union {
      void (mc6800::* const *insn)(void);			// 88	opcode table
      void (mc6809::* const *insn09)(void);
    };
    int         unk8c;
    int         unk90;
    int         unk94;
    Byte        nz[0x200];			// 98	N and Z flags for each result

    __fastcall cpu_8bit(void);
    void __fastcall init_flags(Byte zero, Byte negative, Byte carry, int unused1, int unused2);

    virtual int  __fastcall unk00(void);							// 00
    virtual void __fastcall unk04(void);							// 04
    virtual int  __fastcall read_word(int addr);					// 08
    virtual void __fastcall write_word_hw(int addr, int value);		// 0c
    virtual Byte __fastcall read(int addr);							// 10
    virtual Byte __fastcall read_bank(int addr, int bank);			// 14
    virtual void __fastcall write(int addr, Byte value);			// 18
    virtual void __fastcall write2(int addr, Byte value) = 0;		// 1c
    virtual void __fastcall write_word(int addr, int value);		// 20
    virtual Byte __fastcall read2(int addr) = 0;					// 24
    virtual int  __fastcall read2_word(int addr);					// 28
    virtual void __fastcall writeport(int port, Byte value, Byte changed);	// 2c
    virtual Byte __fastcall readport(int port);						// 30
    virtual void __fastcall reset(void) = 0;						// 34
    virtual int  __fastcall dasm(int pc, char *buff, int registers) = 0;	// 38
    virtual int  __fastcall step(void) = 0;							// 3c
};
//---------------------------------------------------------------------------
#endif
