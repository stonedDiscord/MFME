//---------------------------------------------------------------------------
//  68340 DMA module
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef dmaH
#define dmaH
//---------------------------------------------------------------------------
#include "typedefs.h"

#define DMA_MCR 0
#define DMA_IR 4
#define DMA_CCR 8
#define DMA_CSR 0x0a
#define DMA_FCR 0x0b
#define DMA_SAR 0xc
#define DMA_DAR 0x10
#define DMA_BTC 0x14

class mc68340;

// The registers are kept in reverse order, so regs[0] is channel 1 here
// and regs[1] channel 0. All arrays below use the same index.

class dma_module {
public:

  struct reg {
    uint16 dummy1[4];
    uint32 btc;         // 08
    uint32 dar;         // 0c
    uint32 sar;         // 10
    uint8 fcr;          // 14
    uint8 csr;          // 15
    uint16 ccr;         // 16
    uint16 dummy2;
    uint16 intr;        // 1a
    uint16 dummy3;
    uint16 mcr;         // 1e
  };
  union {
    uint8 memory[0x40];
    struct reg regs[2];
  } dma;
  uint32 ssize[2];      // 40
  uint32 dsize[2];      // 48
  uint32 level[2];      // 50 interrupt mask the CPU has to be at or below
  uint32 active;        // 58 a bit for each running channel
  uint16 old_ccr[2];    // 5c
  mc68340 *parent;      // 60
  void write(uint32 offset, uint8 value);
  void write(uint32 offset, uint16 value);
  void write(uint32 offset, uint32 value);
  uint8 read8(uint32 offset);
  uint16 read16(uint32 offset);
  uint32 read32(uint32 offset);
  void reset(bool warm);
  void tick(void);
  dma_module(mc68340 *ptr);
private:
  void update(uint32 base);
};

#endif
