//---------------------------------------------------------------------------
#ifndef sim40H
#define sim40H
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

#define MCR 0
#define SYNCR 0x4
#define AVR 0x6
#define RSR 0x7
#define PORTA 0x11
#define DDRA 0x13
#define PPRA1 0x15
#define PPRA2 0x17
#define PORTB 0x19
#define PORTB1 0x1b
#define DDRB 0x1d
#define PPARB 0x1f
#define SWIV 0x20
#define SYPCR 0x21
#define PICR 0x22
#define PITR 0x24
#define SWSR 0x27
#define CS0AM 0x40
#define CS0BA 0x44
#define CS1AM 0x48
#define CS1BA 0x4c
#define CS2AM 0x50
#define CS2BA 0x54
#define CS3AM 0x58
#define CS3BA 0x5c

class mc68000;

class sim40_module {
public:

struct regs {
  uint cs3ba;
  uint cs3am;
  uint cs2ba;
  uint cs2am;
  uint cs1ba;
  uint cs1am;
  uint cs0ba;
  uint cs0am;
  uint16 dummy3[12];
  uint16 swsr;
  uint16 pitr;
  uint16 picr;
  uint8 sypcr;
  uint8 swiv;
  uint16 pparb;
  uint16 ddrb;
  uint16 portb1;
  uint16 portb;
  uint16 ppra2;
  uint16 ppra1;
  uint16 ddra;
  uint16 porta;
  uint16 dummy2[4];
  uint8 rsr;
  uint8 avr;
  uint16 syncr;
  uint16 dummy1;
  uint16 mcr;
  };
  union {
    uint8 memory[0x60];
    struct regs reg;
  } sim40;
  uint ticks;
  uint prescale;
  uint8 modulus;
  mc68000 *parent;
  bool interrupt;
  void write(uint offset, uint8 value);
  void write(uint offset, uint16 value);
  void write(uint offset, uint value);
  uint read8(uint offset);
  uint read16(uint offset);
  uint read32(uint offset);
  void ext_signal_interrupt(uint mask, uint vector);
  void tick(uint num_clks);
  void reset(void);
  sim40_module(mc68000 *ptr);
  uint cs0amaddr;
  uint cs0amfc;
  uint cs0baaddr;
  uint cs0fcmask;
  uint cs1amaddr;
  uint cs1amfc;
  uint cs1baaddr;
  uint cs1fcmask;
  uint cs2amaddr;
  uint cs2amfc;
  uint cs2baaddr;
  uint cs2fcmask;
  uint cs3amaddr;
  uint cs3amfc;
  uint cs3baaddr;
  uint cs3fcmask;
private:
  void update(uint base);
};

/*address & ~((ptr->cs0am&0xffffff00)+0xff))
(ptr->cs0ba & 0xffffff00))
(fc & ~(ptr->cs0am & 0xf0))
((ptr->cs0ba & 0xf0) & ~(ptr->cs0am & 0xf0))

*/
