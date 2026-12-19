//---------------------------------------------------------------------------
#ifndef timerH
#define timerH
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

#define TIMER_MCR 0x0
#define TIMER_IR 0x04
#define TIMER_CR 0x06
#define TIMER_SR 0x08
#define TIMER_CNTR 0x0a
#define TIMER_PREL1 0x0c
#define TIMER_PREL2 0x0e
#define TIMER_COM 0x10

#define SWR 0x8000
#define CPE 0x200
#define CLK 0x100
#define PCLK 0x400
#define TGE 0x800
#define POT(a)  (((a) & 0xe0) >> 5)

#define SR_COM 0x100
#define SR_TC  0x1000
#define SR_TO  0x4000
#define SR_TG  0x2000
#define SR_IRQ 0x8000
#define SR_ON  0x0400
#define SR_PREL  0x00ff



class timer_module {
public:

  struct reg {
      uint16 dummy[23];
      uint16 com;
      uint16 prel2;
      uint16 prel1;
      uint16 cntr;
      uint16 sr;
      uint16 cr;
      uint16 ir;
      uint16 res;
      uint16 mcr;
  };
  union timers {
    uint8 memory[0x80];
    struct reg regs[2];
  } timer;
  uint prescale;
  uint ticks;
  bool enabled[2];
  void write(uint offset, uint8 value);
  void write(uint offset, uint16 value);
  void write(uint offset, uint value);
  uint read8(uint offset);
  uint read16(uint offset);
  uint read32(uint offset);
  void reset(void);
  void tick(uint clks);
private:
  uint makeint16(uint base);
  uint makeint(uint base);
  void update(uint base);
};

