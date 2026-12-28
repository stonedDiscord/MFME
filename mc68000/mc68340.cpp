//---------------------------------------------------------------------------
//  68340: 68020-like core with SIM40, DMA, serial and timer modules
//
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "typedefs.h"
#include "Diag.h"
#include "shared.h"
#include "mc68340.h"

//---------------------------------------------------------------------------

mc68340::mc68340() : mc68000(), sim40(this), serial(this), dma(this)
{
}
// 5acdc8
//---------------------------------------------------------------------------

void mc68340::reset(void)
{
  sim40.reset();
  timer.reset(false);
  serial.reset(false);
  dma.reset(false);
  mbar = 0;
  mbar_real = 0;
  mbar_valid = false;
  clock = MC68340_CLOCK;
  clock_changed = false;
  if ( !m68k_emulation_initialized ) {
    m68ki_build_opcode_table(m68340_opcode_handler_table);
    m68k_emulation_initialized = 1;
  }
  mc68000::reset(CPU_MODE_020);
}
// 5ace28
//---------------------------------------------------------------------------

int mc68340::execute(void)
{
int clks = mc68000::execute();

  if ( reset_pending ) {
    serial.reset(true);
    dma.reset(true);
    timer.reset(true);
    sim40.interrupt = false;
    sim40.sim40.reg.rsr = 2;
    reset_pending = 0;
  }

  timer.tick(clks);
  if ( timer.timer.regs[0].sr & SR_IRQ )
    signal_interrupt(timer.timer.regs[0].ir);
  if ( timer.timer.regs[1].sr & SR_IRQ )
    signal_interrupt(timer.timer.regs[1].ir);

  sim40.tick(clks);
  if ( sim40.interrupt )
    sim40.interrupt = signal_interrupt(sim40.sim40.reg.picr);

  if ( dma.active )
    dma.tick();

  if ( serial.active )
    serial.tick(clks);
  if ( serial.ier & serial.isr )
    signal_interrupt(serial.ilr, serial.ivr);

  if ( (dma.dma.regs[0].csr & 0x80) && (dma.dma.regs[0].ccr & 0x4000) )
    signal_interrupt(dma.dma.regs[0].intr);
  if ( (dma.dma.regs[1].csr & 0x80) && (dma.dma.regs[1].ccr & 0x4000) )
    signal_interrupt(dma.dma.regs[1].intr);

  return clks;
}
// 5aceb4
//---------------------------------------------------------------------------

/* Read memory from anywhere, the modules or a chip select */
uint8 mc68340::m68ki_read_8(uint address)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid )
    return m68k_read_memory_8(address, sim40.getcs(address, m68k_cpu.fc));

  offset = address - mbar;
  if ( offset < 0x60 )
    return sim40.read8(0x5f - offset);
  if ( offset >= 0x600 && offset < 0x680 )
    return timer.read8(0x7f - (offset - 0x600));
  if ( offset >= 0x700 && offset < 0x722 )
    return serial.read8(offset - 0x700);
  if ( offset >= 0x780 && offset < 0x7c0 )
    return dma.read8(0x3f - (offset - 0x780));
  sprintf(buffer, "Read8 from %08x @ %08x", address, m68k_cpu.pc);
  DataWindow->AddMessage(buffer, 0xb0);
  return 0;	// v20.1 has no defined result here
}
// 5ad018
//---------------------------------------------------------------------------

uint16 mc68340::m68ki_read_16(uint address)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid )
    return m68k_read_memory_16(address, sim40.getcs(address, m68k_cpu.fc));

  offset = address - mbar;
  if ( offset < 0x60 )
    return sim40.read16(0x5f - offset);
  if ( offset >= 0x600 && offset < 0x680 )
    return timer.read16(0x7f - (offset - 0x600));
  if ( offset >= 0x700 && offset < 0x722 ) {
    sprintf(buffer, "Read16 Serial Port @ %08x", m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
    return 0;
  }
  if ( offset >= 0x780 && offset < 0x7c0 )
    return dma.read16(0x3f - (offset - 0x780));
  sprintf(buffer, "Read16 from %08x @ %08x", address, m68k_cpu.pc);
  DataWindow->AddMessage(buffer, 0xb0);
  return 0;
}
// 5ad148
//---------------------------------------------------------------------------

uint mc68340::m68ki_read_32(uint address)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid )
    return m68k_read_memory_32(address, sim40.getcs(address, m68k_cpu.fc));

  offset = address - mbar;
  if ( offset < 0x60 )
    return sim40.read32(0x5f - offset);
  if ( offset >= 0x600 && offset < 0x680 )
    return timer.read32(0x7f - (offset - 0x600));
  if ( offset >= 0x700 && offset < 0x722 ) {
    sprintf(buffer, "Read32 Serial Port @ %08x", m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
    return 0;
  }
  if ( offset >= 0x780 && offset < 0x7c0 )
    return dma.read32(0x3f - (offset - 0x780));
  sprintf(buffer, "Read32 from %08x @ %08x", address, m68k_cpu.pc);
  DataWindow->AddMessage(buffer, 0xb0);
  return 0;
}
// 5ad288
//---------------------------------------------------------------------------

/* Write memory to anywhere. */
void mc68340::m68ki_write_8(uint address, uint8 value)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid ) {
    m68k_write_memory_8(address, value, sim40.getcs_write(address, m68k_cpu.fc));
    return;
  }

  offset = address - mbar;
  if ( offset < 0x60 )
    sim40.write(0x5f - offset, value);
  else if ( offset >= 0x600 && offset < 0x680 )
    timer.write(0x7f - (offset - 0x600), value);
  else if ( offset >= 0x700 && offset < 0x722 )
    serial.write(offset - 0x700, value);
  else if ( offset >= 0x780 && offset < 0x7c0 )
    dma.write(0x3f - (offset - 0x780), value);
  else {
    sprintf(buffer, "Write8 to %08x @ %08x", address, m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 5ad3bc
//---------------------------------------------------------------------------

void mc68340::m68ki_write_16(uint address, uint16 value)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid ) {
    m68k_write_memory_16(address, value, sim40.getcs_write(address, m68k_cpu.fc));
    return;
  }

  offset = address - mbar;
  if ( offset < 0x60 )
    sim40.write(0x5f - offset, value);
  else if ( offset >= 0x600 && offset < 0x680 )
    timer.write(0x7f - (offset - 0x600), value);
  else if ( offset >= 0x700 && offset < 0x722 ) {
    sprintf(buffer, "Write16 %04x Serial Port %04x @ %08x", offset, value, m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
  } else if ( offset >= 0x780 && offset < 0x7c0 )
    dma.write(0x3f - (offset - 0x780), value);
  else {
    sprintf(buffer, "Write16 to %08x @ %08x", address, m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 5ad4dc
//---------------------------------------------------------------------------

void mc68340::m68ki_write_32(uint address, uint value)
{
uint offset;

  if ( (address & 0xfffff000) != mbar || !mbar_valid ) {
    m68k_write_memory_32(address, value, sim40.getcs_write(address, m68k_cpu.fc));
    return;
  }

  offset = address - mbar;
  if ( offset < 0x60 )
    sim40.write(0x5f - offset, value);
  else if ( offset >= 0x600 && offset < 0x680 )
    timer.write(0x7f - (offset - 0x600), value);
  else if ( offset >= 0x780 && offset < 0x7c0 )
    dma.write(0x3f - (offset - 0x780), value);
  else {
    sprintf(buffer, "Write32 to %08x @ %08x", address, m68k_cpu.pc);
    DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 5ad618
//---------------------------------------------------------------------------

/* Read memory immediately following the PC. */
uint8 mc68340::m68ki_read_imm_8(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_immediate_8(m68k_cpu.pc - 1, sim40.getcs(m68k_cpu.pc - 1, m68k_cpu.fc));
}
// 5ad710
//---------------------------------------------------------------------------

uint16 mc68340::m68ki_read_imm_16(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_immediate_16(m68k_cpu.pc - 2, sim40.getcs(m68k_cpu.pc - 2, m68k_cpu.fc));
}
// 5ad748
//---------------------------------------------------------------------------

uint mc68340::m68ki_read_imm_32(void)
{
  m68k_cpu.pc += 4;
  return m68k_read_immediate_32(m68k_cpu.pc - 4, sim40.getcs(m68k_cpu.pc - 4, m68k_cpu.fc));
}
// 5ad784
//---------------------------------------------------------------------------

/* Read an instruction immediately following the PC. */
uint16 mc68340::m68ki_read_instruction(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_instruction(m68k_cpu.pc - 2, sim40.getcs(m68k_cpu.pc - 2, m68k_cpu.fc));
}
// 5ad7c0
//---------------------------------------------------------------------------

/* Read/Write data with a specific function code (used by MOVES) */
uint mc68340::m68ki_read_8_fc(uint address, uint fc)
{
  return m68k_read_memory_8(address, sim40.getcs(address, fc & 7));
}
// 5ad7fc
//---------------------------------------------------------------------------

uint mc68340::m68ki_read_16_fc(uint address, uint fc)
{
  return m68k_read_memory_16(address, sim40.getcs(address, fc & 7));
}
// 5ad82c
//---------------------------------------------------------------------------

uint mc68340::m68ki_read_32_fc(uint address, uint fc)
{
  if ( address == 0x3ff00 && m68k_cpu.sfc == FUNCTION_CODE_CPU_SPACE )
    return mbar_real;
  return m68k_read_memory_32(address, sim40.getcs(address, fc & 7));
}
// 5ad85c
//---------------------------------------------------------------------------

void mc68340::m68ki_write_8_fc(uint address, uint fc, uint value)
{
  m68k_write_memory_8(address, value, sim40.getcs_write(address, fc & 7));
}
// 5ad8a0
//---------------------------------------------------------------------------

void mc68340::m68ki_write_16_fc(uint address, uint fc, uint value)
{
  m68k_write_memory_16(address, value, sim40.getcs_write(address, fc & 7));
}
// 5ad8d0
//---------------------------------------------------------------------------

void mc68340::m68ki_write_32_fc(uint address, uint fc, uint value)
{
  if ( address == 0x3ff00 && m68k_cpu.dfc == FUNCTION_CODE_CPU_SPACE ) {
    mbar_real = value;
    mbar = value & 0xfffff000;
    mbar_valid = value & 1;
    amask = (value & 0x3fe) >> 1;
    if ( value & 0x200 )
      amask |= 0xff00;
  } else
    m68k_write_memory_32(address, value, sim40.getcs_write(address, fc & 7));
}
// 5ad900
//---------------------------------------------------------------------------

bool mc68340::dma_busy(int channel)
{
  return true;
}
// 5ad998
//---------------------------------------------------------------------------

uint8 mc68340::porta_read(void)
{
  return sim40.porta_in;
}
// 5ad99c
//---------------------------------------------------------------------------

uint8 mc68340::portb_read(void)
{
  return sim40.portb_in;
}
// 5ad9a4
//---------------------------------------------------------------------------

void mc68340::porta_write(uint8 value)
{
  sprintf(buffer, "Write PortA %02x", value);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 5ad9ac
//---------------------------------------------------------------------------

void mc68340::portb_write(uint8 value)
{
  sprintf(buffer, "Write PortB %02x", value);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 5ad9d8
//---------------------------------------------------------------------------

uint8 mc68340::ip_read(void)
{
  return 0;
}
// 5ada04
//---------------------------------------------------------------------------

void mc68340::dma_start(int channel, uint32 source, uint32 dest, uint32 count, uint32 size)
{
}
// 5ada08
//---------------------------------------------------------------------------

void mc68340::dma_end(int channel, uint32 remaining)
{
}
// 5ada10
//---------------------------------------------------------------------------

/* The same as in the 68000, without the CPU type checks */
void mc68340::m68010_movec_rc(void)
{
uint next_word, value;

  if ( !m68k_cpu.s_flag ) {
    m68ki_exception(EXCEPTION_PRIVILEGE_VIOLATION);
    return;
  }

  next_word = m68ki_read_imm_16();
  num_clks += 10;
  value = m68k_cpu_dar[next_word >> 15][(next_word >> 12) & 7];
  switch ( next_word & 0xfff ) {
    case 0x000:
      m68k_cpu.sfc = value & 7;
      break;
    case 0x001:
      m68k_cpu.dfc = value & 7;
      break;
    case 0x002:
      m68k_cpu.cacr = value & 7;
      break;
    case 0x800:
      m68k_cpu.sp[0] = value;
      break;
    case 0x801:
      m68k_cpu.vbr = value;
      break;
    case 0x802:
      m68k_cpu.caar = value & 7;
      break;
    case 0x803:
      m68k_cpu.sp[3] = value & 7;
      break;
    case 0x804:
      m68k_cpu.sp[1] = value & 7;
      break;
    default:
      m68000_illegal();
      break;
  }
}
// 5ada14
//---------------------------------------------------------------------------

void mc68340::m68ki_set_pc(uint address)
{
  m68k_cpu.pc = address;
}
// 5adbc0
//---------------------------------------------------------------------------
