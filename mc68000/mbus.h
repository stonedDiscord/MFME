//---------------------------------------------------------------------------
//  68307 M-Bus (I2C) module, master only
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef mbusH
#define mbusH
//---------------------------------------------------------------------------
#include "typedefs.h"

// MBCR values

#define MBUS_MEN 0x80
#define MBUS_MIEN 0x40
#define MBUS_MSTA 0x20
#define MBUS_MTX 0x10
#define MBUS_RSTA 0x4

// MBSR values

#define MBUS_MCF 0x80
#define MBUS_MBB 0x20
#define MBUS_MAL 0x10
#define MBUS_MIF 0x2
#define MBUS_RXAK 0x1

class mc68000;

class mbus_module {
public:

  uint8 madr;           // 00
  uint8 mfdr;           // 01
  uint8 mbcr;           // 02
  uint8 mbsr;           // 03
  uint8 mbdr;           // 04
  uint32 ticks;         // 08
  int timer;            // 0c clocks until the current byte is finished
  mc68000 *parent;      // 10
  bool interrupt;       // 14
  bool start;           // 15
  bool rxack;           // 16
  bool enabled;         // 17
  uint8 calling;        // 18 device address
  uint8 rw;             // 19
  uint8 data;           // 1a
  uint8 state;          // 1b MBUS_STOPPED...
  int current_addr;     // 1c counts the bytes, starts at the device address
  void write(uint32 offset, uint8 value);
  uint8 read8(uint32 offset);
  void tick(int num_clks);
  void reset(void);
  mbus_module(mc68000 *ptr);
};

#endif
