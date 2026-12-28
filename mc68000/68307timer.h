//---------------------------------------------------------------------------
//  68307 timers and watchdog
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef timer307H
#define timer307H
//---------------------------------------------------------------------------
#include "typedefs.h"

class timer307 {
public:

  struct reg {
      uint16 dummy;
      uint16 wcr;       // 02
      uint16 wrr;       // 04
      uint16 ter;       // 06
      uint16 tcn;       // 08
      uint16 tcr;       // 0a
      uint16 trr;       // 0c
      uint16 tmr;       // 0e
  };
  union timers {
    uint8 memory[0x20];
    struct reg regs[2];
  } timer;
  struct {
    uint32 ticks;       // 00
    uint32 divider;     // 04 clocks for each count
    bool enabled;       // 08
  } state[2];           // 20
  uint32 wdogticks;     // 38
  uint32 clocks;        // 3c rest of the clock divided by 16
  uint32 wdogcount;     // 40
  bool wdog_expired;    // 44 for the board to notice
  void write(uint32 offset, uint8 value);
  void write(uint32 offset, uint16 value);
  void write(uint32 offset, uint32 value);
  uint8 read8(uint32 offset);
  uint16 read16(uint32 offset);
  uint32 read32(uint32 offset);
  void reset(void);
  void tick(int clks);

private:
  void update(uint32 base, uint32 value);
};

#endif
