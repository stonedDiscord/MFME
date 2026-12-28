//---------------------------------------------------------------------------
//  68307: 68000 core with serial port, timers, M-Bus and chip selects
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef mc68307H
#define mc68307H
//---------------------------------------------------------------------------
#include "typedefs.h"
#include "m68kcpu.h"
#include "SIM.h"
#include "68307timer.h"
#include "68307serial.h"
#include "mbus.h"

class mc68307 : public mc68000 {
public:
  sim_module sim;           // 180164
  timer307 timer;           // 1801f8
  serial307 serial;         // 180240
  mbus_module mbus;         // 180318
  uint16 mbar_real;         // 180338
  uint32 mbar;              // 18033c Module Base Address Register
  uint32 scr;               // 180340 System Configuration Register
  bool mbar_valid;          // 180344
  uint32 amask;             // 180348

  mc68307();
  void reset(void);
  int getcs(uint address, uint fc);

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
  virtual bool signal_interrupt(uint mask, uint vector);    /* false when it was taken */
  virtual bool signal_interrupt(uint16 ilr);                /* not used by the 68307 */
};

#endif
