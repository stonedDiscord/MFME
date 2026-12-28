//---------------------------------------------------------------------------
//  68307 system integration module: ports, interrupt levels, chip selects
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef simH
#define simH
//---------------------------------------------------------------------------
#include "typedefs.h"

class mc68307;

class sim_module {
public:

struct regs {
  uint16 or3;           // 00
  uint16 br3;           // 02
  uint16 or2;           // 04
  uint16 br2;           // 06
  uint16 or1;           // 08
  uint16 br1;           // 0a
  uint16 or0;           // 0c
  uint16 br0;           // 0e
  uint16 dummy3[12];
  uint16 pivr;          // 28
  uint16 picr;          // 2a
  uint16 licr2;         // 2c
  uint16 licr1;         // 2e
  uint16 dummy2[2];
  uint16 pbdat;         // 34
  uint16 pbddr;         // 36
  uint16 pbcnt;         // 38
  uint16 padat;         // 3a
  uint16 paddr;         // 3c
  uint16 pacnt;         // 3e
  uint16 dummy[8];
  };
  union {
    uint8 memory[0x50];
    struct regs reg;
  } sim;
  uint16 old_pa, old_pb;    // 50, 52
  uint16 pain, pbin;        // 54, 56 levels at the input pins
  uint16 licr1;         // 58 copies made when the program writes them
  uint16 licr2;         // 5a
  uint16 vector;        // 5c upper half of the interrupt vectors
  uint32 cs_base[4];    // 60 decoded chip selects
  uint32 cs_mask[4];    // 70
  uint8 int8_pending;   // 80 bit 7: INT8 pin
  uint32 ticks;         // 84
  uint8 modulus;        // 88
  mc68307 *parent;      // 8c
  bool interrupt;       // 90
  bool vector_set;      // 91 no interrupts before the program has set PIVR
  void write(uint32 offset, uint8 value);
  void write(uint32 offset, uint16 value);
  void write(uint32 offset, uint32 value);
  uint8 read8(uint32 offset);
  uint16 read16(uint32 offset);
  uint32 read32(uint32 offset);
  void setportb(uint16 value);
  void reset(void);
  sim_module(mc68307 *ptr);
private:
  void update(uint32 base);
};

#endif
