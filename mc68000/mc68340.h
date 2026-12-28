//---------------------------------------------------------------------------
//  68340: 68020-like core with SIM40, DMA, serial and timer modules
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef mc68340H
#define mc68340H
//---------------------------------------------------------------------------
#include "typedefs.h"
#include "m68kcpu.h"
#include "sim40.h"
#include "timer.h"
#include "serial.h"
#include "dma.h"

#define MC68340_CLOCK 0x86df58  // 8.8 MHz until the program sets SYNCR

class mc68340 : public mc68000 {
public:
  sim40_module sim40;       // 180164
  timer_module timer;       // 18029c
  serial_module serial;     // 18034c
  dma_module dma;           // 180458
  uint32 mbar;              // 1804bc Module Base Address Register, address only
  uint32 mbar_real;         // 1804c0 the same as it was written
  bool mbar_valid;          // 1804c4
  uint32 amask;             // 1804c8
  int clock;                // 1804cc
  bool clock_changed;       // 1804d0 set by SYNCR, for the board to notice

  static opcode_handler_struct m68340_opcode_handler_table[];

  mc68340();
  void reset(void);

// Memory access. All of these add the chip select to the ones of the 68000,
// which are not used here.

  virtual uint8  m68k_read_immediate_8(uint address) { return 0; }
  virtual uint16 m68k_read_immediate_16(uint address) { return 0; }
  virtual uint   m68k_read_immediate_32(uint address) { return 0; }
  virtual uint16 m68k_read_instruction(uint address) { return 0; }
  virtual void m68k_write_memory_8(uint address, uint8 value) {}
  virtual void m68k_write_memory_16(uint address, uint16 value) {}
  virtual void m68k_write_memory_32(uint address, uint value) {}
  virtual uint8  m68k_read_memory_8(uint address) { return 0; }
  virtual uint16 m68k_read_memory_16(uint address) { return 0; }
  virtual uint   m68k_read_memory_32(uint address) { return 0; }

  virtual uint8  m68k_read_immediate_8(uint address, int cs) = 0;
  virtual uint16 m68k_read_immediate_16(uint address, int cs) = 0;
  virtual uint   m68k_read_immediate_32(uint address, int cs) = 0;
  virtual uint16 m68k_read_instruction(uint address, int cs) = 0;
  virtual void m68k_write_memory_8(uint address, uint8 value, int cs) = 0;
  virtual void m68k_write_memory_16(uint address, uint16 value, int cs) = 0;
  virtual void m68k_write_memory_32(uint address, uint value, int cs) = 0;
  virtual uint8  m68k_read_memory_8(uint address, int cs) = 0;
  virtual uint16 m68k_read_memory_16(uint address, int cs) = 0;
  virtual uint   m68k_read_memory_32(uint address, int cs) = 0;

// Pins

  virtual bool dma_busy(int channel);   // DREQ of a cycle steal transfer is not active
  virtual void dma_start(int channel, uint32 source, uint32 dest, uint32 count, uint32 size);
  virtual void dma_end(int channel, uint32 remaining);
  virtual uint8 porta_read(void);
  virtual uint8 portb_read(void);
  virtual uint8 ip_read(void);
  virtual void porta_write(uint8 value);
  virtual void portb_write(uint8 value);

  virtual int execute(void);

  virtual uint8  m68ki_read_8  (uint address);
  virtual uint16 m68ki_read_16 (uint address);
  virtual uint   m68ki_read_32 (uint address);
  virtual void m68ki_write_8 (uint address, uint8 value);
  virtual void m68ki_write_16(uint address, uint16 value);
  virtual void m68ki_write_32(uint address, uint value);
  virtual uint8  m68ki_read_imm_8(void);
  virtual uint16 m68ki_read_imm_16(void);
  virtual uint   m68ki_read_imm_32(void);
  virtual uint16 m68ki_read_instruction(void);
  virtual uint m68ki_read_8_fc  (uint address, uint fc);
  virtual uint m68ki_read_16_fc (uint address, uint fc);
  virtual uint m68ki_read_32_fc (uint address, uint fc);
  virtual void m68ki_write_8_fc (uint address, uint fc, uint value);
  virtual void m68ki_write_16_fc(uint address, uint fc, uint value);
  virtual void m68ki_write_32_fc(uint address, uint fc, uint value);
  virtual void m68010_movec_rc(void);
  virtual void m68ki_set_pc(uint address);
};

#endif
