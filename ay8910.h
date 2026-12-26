//
//
//	ay8910.h
//
//	AY-3-8910 sound chip
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __ay8910__
#define __ay8910__

/* register id's */
#define AY_AFINE	(0)
#define AY_ACOARSE	(1)
#define AY_BFINE	(2)
#define AY_BCOARSE	(3)
#define AY_CFINE	(4)
#define AY_CCOARSE	(5)
#define AY_NOISEPER	(6)
#define AY_ENABLE	(7)
#define AY_AVOL		(8)
#define AY_BVOL		(9)
#define AY_CVOL		(10)
#define AY_EFINE	(11)
#define AY_ECOARSE	(12)
#define AY_ESHAPE	(13)

#define AY_PORTA	(14)
#define AY_PORTB	(15)

#define STEP 0x2000

class ay8910 {

// Internal registers

public:
    struct tone {
      unsigned int count;       // 00
      unsigned int level;       // 04 square wave
      unsigned int period;      // 08
      int     tone_off;         // 0c mixer bits of register 7
      int     noise_off;        // 10
      Byte    unk14;
      Byte    output;           // 15
    };

    Byte    Regs[16];           // 00
    tone    channel[3];         // 10
    int     UpdateStep;         // 58
    int     VolTable[32];       // 5c
    unsigned int PeriodN;       // dc
    unsigned int CountN;        // e0
    int     RNG;                // e4
    unsigned int prescaleN;     // e8 the noise generator runs at half speed
    unsigned int PeriodE;       // ec
    Byte    Hold;               // f0
    Byte    Alternate;          // f1
    Byte    Attack;             // f2
    Byte    Holding;            // f3
    unsigned int CountE;        // f4
    signed char CountEnv;       // f8
    signed char EnvMask;        // f9 15 steps
    Byte    VolE;               // fa index into VolTable
    int     unkfc;              // fc
    bool    unk100;             // 100
    bool    unk101;             // 101
    Byte    address;            // 102
    Byte    direction;          // 103 port bits of register 7
    int     porta, portb;       // 104
    int     porta_in, portb_in; // 10c
    Byte    porta_changed;      // 114 changed bits
    Byte    portb_changed;      // 115
    int     output;             // 118 sum of the three channels

// Read and write functions
public:
    void    write_data(Byte d, Byte bc2, Byte bdir, Byte bc1);
    void    write_bus(Byte d, Byte bc2, Byte bdir, Byte bc1);
    void    _AYWriteReg(int r, int v);
    void    AYWriteReg(int r, int v);
    Byte    AYReadReg(int r);
    void    AY8910Write(int a, Byte data);
    Byte    AY8910Read(void);
    bool    tick(void);
    void    AY8910_set_clock(int clock, int rate);
    void    build_mixer_table(void);
    void    AY8910_reset(int unk);

// Public constructor and destructor

                 ay8910();
};

#endif // __ay8910_h__
