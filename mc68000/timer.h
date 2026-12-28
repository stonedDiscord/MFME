//---------------------------------------------------------------------------
//  68340 timer modules
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef timerH
#define timerH
//---------------------------------------------------------------------------
#include "typedefs.h"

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
#define SR_OUT 0x0200
#define SR_PREL  0x00ff

class timer_module {
public:

  struct reg {
      uint16 dummy[23];
      uint16 com;       // 2e
      uint16 prel2;     // 30
      uint16 prel1;     // 32
      uint16 cntr;      // 34
      uint16 sr;        // 36
      uint16 cr;        // 38
      uint16 ir;        // 3a
      uint16 res;       // 3c
      uint16 mcr;       // 3e
  };
  union timers {
    uint8 memory[0x80];
    struct reg regs[2];
  } timer;
  struct {
    uint32 shift;       // 00 clocks for each count, as a power of 2
    uint32 mask;        // 04
    uint32 ticks;       // 08
    uint32 mode;        // 0c
    bool phase;         // 10 counting preload 2 in variable duty-cycle mode
    bool enabled;       // 11
    bool output;        // 12
    uint8 unk13;        // 13
    uint8 duty;         // 14 0 - 255
  } state[2];           // 80
  void write(uint32 offset, uint8 value);
  void write(uint32 offset, uint16 value);
  void write(uint32 offset, uint32 value);
  uint8 read8(uint32 offset);
  uint16 read16(uint32 offset);
  uint32 read32(uint32 offset);
  void reset(bool warm);
  void tick(int num_clks);
private:
  void update(uint32 base);
};

#endif
