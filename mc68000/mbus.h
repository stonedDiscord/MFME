//---------------------------------------------------------------------------
#ifndef mbusH
#define mbusH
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

// MBCR values

#define MEN 0x80
#define MIEN 0x40
#define MSTA 0x20
#define MTX 0x10
#define TXAK 0x8
#define RSTA 0x4

// MMSR values

#define MCF 0x80
#define MAAS 0x40
#define MBB 0x20
#define MAL 0x10
#define SRW 0x4
#define MIF 0x2
#define RXAK 0x1

enum State {
  MBUS_STOPPED,
  MBUS_DEVICE_ADDR,
  MBUS_MEM_ADDR,
  MBUS_WRITE_DATA,
  MBUS__DATA_WRITTEN,
  MBUS_READ_DATA
};

class mc68000;

class mbus_module {
public:

  uint8 madr;
  uint8 mfdr;
  uint8 mbcr;
  uint8 mbsr;
  uint8 mbdr;
  uint ticks;
  int timer;
  mc68000 *parent;
  bool interrupt;
  bool start;
  bool rxack;
  uint8 calling;
  uint8 rw;
  uint8 data;
  enum State state;
  uint8 current_block;
  uint8 current_addr;
  void write(uint offset, uint8 value);
  uint read8(uint offset);
  void ext_signal_interrupt(uint mask, uint vector);
  void tick(uint num_clks);
  void reset(void);
  mbus_module(mc68000 *ptr);
private:
  void update(uint base);
};

