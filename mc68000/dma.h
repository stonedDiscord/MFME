//---------------------------------------------------------------------------
#ifndef dmaH
#define dmaH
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

#define DMA_MCR 0
#define DMA_IR 4
#define DMA_CCR 8
#define DMA_CSR 0x0a
#define DMA_FCR 0x0b
#define DMA_SAR 0xc
#define DMA_DAR 0x10
#define DMA_BTC 0x14

class mc68340;

class dma_module {
public:

  struct reg {
    uint16 dummy1[4];
    uint btc;
    uint dar;
    uint sar;
    uint8 fcr;
    uint8 csr;
    uint16 ccr;
    uint16 dummy2;
    uint16 intr;
    uint16 dummy3;
    uint16 mcr;
  };
  union {
    uint8 memory[0x40];
    struct reg regs[2];
  } dma;
  mc68340 *parent;
  void write(uint offset, uint8 value);
  void write(uint offset, uint16 value);
  void write(uint offset, uint value);
  uint read8(uint offset);
  uint read16(uint offset);
  uint read32(uint offset);
  void reset(void);
  void tick(uint num_clks);
  dma_module(mc68340 *ptr);
private:
  void update(uint base,uint value);
};

