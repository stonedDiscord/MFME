//---------------------------------------------------------------------------
#ifndef simH
#define simH
//---------------------------------------------------------------------------
#endif

#undef int8
#undef int16
#undef int32
#undef uint
#undef uint8
#undef uint16
#undef uint

#define int8   signed char			/* ASG: changed from char to signed char */
#define uint8  unsigned char
#define int16  short
#define uint16 unsigned short
#define int32  long
#define uint   unsigned int

#define PACNT 0x11
#define PADDR 0x13
#define PADAT 0x15
#define PBCNT 0x16
#define PBDDR 0x18
#define PBDAT 0x1a
#define LICR1 0x20
#define LICR2 0x22
#define PICR 0x24
#define PIVR 0x27
#define BR0 0x40
#define OR0 0x42
#define BR1 0x44
#define OR1 0x46
#define BR2 0x48
#define OR2 0x4a
#define BR3 0x4c
#define OR3 0x4e


class mc68000;

class sim_module {
public:

struct regs {
  uint16 or3;
  uint16 br3;
  uint16 or2;
  uint16 br2;
  uint16 or1;
  uint16 br1;
  uint16 or0;
  uint16 br0;
  uint16 dummy3[12];
  uint16 pivr;
  uint16 picr;
  uint16 licr2;
  uint16 licr1;
  uint16 dummy2[2];
  uint16 pbdat;
  uint16 pbddr;
  uint16 pbcnt;
  uint16 padat;
  uint16 paddr;
  uint16 pacnt;
  uint16 dummy[8];
  };
  union {
    uint8 memory[0x50];
    struct regs reg;
  } sim;
  uint16 old_pa, old_pb;
  uint16 pain, pbin;
  uint ticks;
  uint8 modulus;
  mc68000 *parent;
  bool interrupt;
  void write(uint offset, uint8 value);
  void write(uint offset, uint16 value);
  void write(uint offset, uint value);
  uint read8(uint offset);
  uint read16(uint offset);
  uint read32(uint offset);
  void setporta(uint16 value);
  void setportb(uint16 value);
  void tick(uint num_clks);
  void reset(void);
  sim_module(mc68307 *ptr);
private:
  void update(uint base);
};

