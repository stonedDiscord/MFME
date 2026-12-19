//---------------------------------------------------------------------------
#ifndef timer307H
#define timer307H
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

#define TIMER_TMR 0x0
#define TIMER_TRR 0x2
#define TIMER_TCR 0x4
#define TIMER_TCN 0x6
#define TIMER_TER 0x8
#define TIMER_WRR 0xa
#define TIMER_WCR 0xc

#define REF 2
#define CAP 1

#define FRR 8
#define ICLK 6

#define ORI 0x10
#define CE  0xC0

class timer307 {
public:

  struct reg {
      uint16 dummy;
      uint16 wcr;
      uint16 wrr;
      uint16 ter;
      uint16 tcn;
      uint16 tcr;
      uint16 trr;
      uint16 tmr;
  };
  union timers {
    uint8 memory[0x20];
    struct reg regs[2];
  } timer;
  uint prescale;
  uint ticks[2];
  uint wdogticks;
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
  void update(uint base, int value = 0);

};

