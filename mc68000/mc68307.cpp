//---------------------------------------------------------------------------
//  68307: 68000 core with serial port, timers, M-Bus and chip selects
//
//  Addresses in comments refer to MFME v20.1
//
#include "typedefs.h"
#include "mc68307.h"

extern uint8 m68k_int_masks[];

//---------------------------------------------------------------------------

mc68307::mc68307() : mc68000(), sim(this), mbus(this)
{
}
// 5ac1ec
//---------------------------------------------------------------------------

void mc68307::reset(void)
{
  sim.reset();
  timer.reset();
  serial.reset();
  mbus.reset();
  mbar_real = 0xbfff;
  scr = 0x0007F010;
  mc68000::reset(CPU_MODE_000);
}
// 5ac250
//---------------------------------------------------------------------------

bool mc68307::signal_interrupt(uint mask, uint vector)
{
  if ( !(m68k_int_masks[m68k_cpu.int_mask] & (1 << mask)) )
    return true;
  if ( mask >= 7 && nmi_active )
    return true;
  m68ki_interrupt(vector);
  m68k_cpu.int_mask = mask;
  if ( mask == 7 )
    nmi_active = true;
  return false;
}
// 5ac2a4
//---------------------------------------------------------------------------

bool mc68307::signal_interrupt(uint16 ilr)
{
  return true;
}
// 5ac300
//---------------------------------------------------------------------------

int mc68307::execute(void)
{
int clks = mc68000::execute();

  timer.tick(clks);
  if ( (timer.timer.regs[1].ter & 2) && (timer.timer.regs[1].tmr & 0x10) && sim.vector_set )
    signal_interrupt((sim.sim.reg.picr & 0x7000) >> 12, (sim.sim.reg.pivr & 0xf0) | 0x0a);
  if ( (timer.timer.regs[0].ter & 2) && (timer.timer.regs[0].tmr & 0x10) && sim.vector_set )
    signal_interrupt((sim.sim.reg.picr & 0x0700) >> 8, (sim.sim.reg.pivr & 0xf0) | 0x0b);

  if ( serial.active )
    serial.tick(clks);
  if ( (serial.uisr & serial.uimr) && sim.vector_set )
    signal_interrupt((sim.sim.reg.picr & 0x0070) >> 4, serial.uivr);

  if ( mbus.timer ) {
    mbus.tick(clks);
    if ( (mbus.mbcr & MBUS_MIEN) && (mbus.mbsr & MBUS_MIF) && sim.vector_set )
      signal_interrupt(sim.sim.reg.picr & 0x0007, (sim.sim.reg.pivr & 0xf0) | 0x0d);
  }

  return clks;
}
// 5ac304
//---------------------------------------------------------------------------

/* The function code is not compared */
int mc68307::getcs(uint address, uint fc)
{
  if ( (address & sim.cs_mask[0]) == sim.cs_base[0] && (sim.sim.reg.br0 & 1) )
    return 1;
  if ( (address & sim.cs_mask[1]) == sim.cs_base[1] && (sim.sim.reg.br1 & 1) )
    return 2;
  if ( (address & sim.cs_mask[2]) == sim.cs_base[2] && (sim.sim.reg.br2 & 1) )
    return 3;
  if ( (address & sim.cs_mask[3]) == sim.cs_base[3] && (sim.sim.reg.br3 & 1) )
    return 4;
  return 0;
}
// 5ac454
//---------------------------------------------------------------------------

/* Read memory from anywhere, the modules or a chip select */
uint8 mc68307::m68ki_read_8(uint address)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      return sim.read8(0x4f - offset);
    if ( offset >= 0x100 && offset < 0x120 )
      return serial.read8(offset - 0x100);
    if ( offset >= 0x120 && offset < 0x140 )
      return timer.read8(0x1f - (offset - 0x120));
    if ( offset >= 0x140 && offset < 0x14a )
      return mbus.read8(offset - 0x140);
    return 0;
  }
  if ( address >= 0xf0 && address < 0x100 )
    return 0;
  return m68k_read_memory_8(address, getcs(address, m68k_cpu.fc));
}
// 5ac4bc
//---------------------------------------------------------------------------

uint16 mc68307::m68ki_read_16(uint address)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      return sim.read16(0x4f - offset);
    if ( offset >= 0x120 && offset < 0x140 )
      return timer.read16(0x1f - (offset - 0x120));
    return 0;
  }
  if ( address >= 0xf0 && address < 0x100 ) {
    switch ( address ) {
      case 0xf2:
        return mbar_real;
      case 0xf4:
        return scr >> 16;
      case 0xf6:
        return scr & 0xffff;
    }
    return 0;
  }
  return m68k_read_memory_16(address, getcs(address, m68k_cpu.fc));
}
// 5ac5bc
//---------------------------------------------------------------------------

uint mc68307::m68ki_read_32(uint address)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      return sim.read32(0x4f - offset);
    if ( offset >= 0x120 && offset < 0x140 )
      return timer.read32(0x1f - (offset - 0x120));
    return 0;
  }
  if ( address >= 0xf0 && address < 0x100 )
    return 0;
  return m68k_read_memory_32(address, getcs(address, m68k_cpu.fc));
}
// 5ac6cc
//---------------------------------------------------------------------------

void mc68307::m68ki_write_8(uint address, uint8 value)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      sim.write(0x4f - offset, value);
    else if ( offset >= 0x100 && offset < 0x120 )
      serial.write(offset - 0x100, value);
    else if ( offset >= 0x120 && offset < 0x140 )
      timer.write(0x1f - (offset - 0x120), value);
    else if ( offset >= 0x140 && offset < 0x14a )
      mbus.write(offset - 0x140, value);
    return;
  }
  if ( address >= 0xf0 && address < 0x100 )
    return;
  m68k_write_memory_8(address, value, getcs(address, m68k_cpu.fc));
}
// 5ac79c
//---------------------------------------------------------------------------

void mc68307::m68ki_write_16(uint address, uint16 value)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      sim.write(0x4f - offset, value);
    else if ( offset >= 0x120 && offset < 0x140 )
      timer.write(0x1f - (offset - 0x120), value);
    return;
  }
  if ( address >= 0xf0 && address < 0x100 ) {
    switch ( address ) {
      case 0xf2:
        mbar_real = value;
        mbar = (value & 0xfff) << 12;
        mbar_valid = true;
        amask = (value & 0xe000) >> 13;
        if ( value & 0x1000 )
          amask |= 7;
        break;
      case 0xf4:
        scr = (scr & 0xffff) | (value << 16);
        break;
      case 0xf6:
        scr = (scr & 0xffff0000) | value;
        break;
    }
    return;
  }
  m68k_write_memory_16(address, value, getcs(address, m68k_cpu.fc));
}
// 5ac89c
//---------------------------------------------------------------------------

void mc68307::m68ki_write_32(uint address, uint value)
{
uint offset;

  if ( (address & 0xfffff000) == mbar && mbar_valid ) {
    offset = address - mbar;
    if ( offset < 0x50 )
      sim.write(0x4f - offset, value);
    else if ( offset >= 0x120 && offset < 0x140 )
      timer.write(0x1f - (offset - 0x120), value);
    return;
  }
  if ( address >= 0xf0 && address < 0x100 ) {
    switch ( address ) {
      case 0xf2:	// v20.1 takes both from the lower word
        mbar = (value & 0xfff) << 12;
        mbar_valid = true;
        amask = (value & 0xe000) >> 13;
        if ( value & 0x1000 )
          amask |= 7;
        scr = (scr & 0xffff0000) | (value & 0xffff);
        break;
      case 0xf4:
        scr = value;
        break;
    }
    return;
  }
  m68k_write_memory_32(address, value, getcs(address, m68k_cpu.fc));
}
// 5aca08
//---------------------------------------------------------------------------

/* Read the words after the PC */
uint8 mc68307::m68ki_read_imm_8(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_immediate_8(m68k_cpu.pc - 1, getcs(m68k_cpu.pc - 1, m68k_cpu.fc));
}
// 5acb48
//---------------------------------------------------------------------------

uint16 mc68307::m68ki_read_imm_16(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_immediate_16(m68k_cpu.pc - 2, getcs(m68k_cpu.pc - 2, m68k_cpu.fc));
}
// 5acb7c
//---------------------------------------------------------------------------

uint mc68307::m68ki_read_imm_32(void)
{
  m68k_cpu.pc += 4;
  return m68k_read_immediate_32(m68k_cpu.pc - 4, getcs(m68k_cpu.pc - 4, m68k_cpu.fc));
}
// 5acbb4
//---------------------------------------------------------------------------

uint16 mc68307::m68ki_read_instruction(void)
{
  m68k_cpu.pc += 2;
  return m68k_read_instruction(m68k_cpu.pc - 2, getcs(m68k_cpu.pc - 2, m68k_cpu.fc));
}
// 5acbec
//---------------------------------------------------------------------------

/* Read/Write data with a specific function code (used by MOVES) */
uint mc68307::m68ki_read_8_fc(uint address, uint fc)
{
  return m68k_read_memory_8(address, getcs(address, fc & 7));
}
// 5acc24
//---------------------------------------------------------------------------

uint mc68307::m68ki_read_16_fc(uint address, uint fc)
{
  return m68k_read_memory_16(address, getcs(address, fc & 7));
}
// 5acc50
//---------------------------------------------------------------------------

uint mc68307::m68ki_read_32_fc(uint address, uint fc)
{
  return m68k_read_memory_32(address, getcs(address, fc & 7));
}
// 5acc7c
//---------------------------------------------------------------------------

void mc68307::m68ki_write_8_fc(uint address, uint fc, uint value)
{
  m68k_write_memory_8(address, value, getcs(address, fc & 7));
}
// 5acca0
//---------------------------------------------------------------------------

void mc68307::m68ki_write_16_fc(uint address, uint fc, uint value)
{
  m68k_write_memory_16(address, value, getcs(address, fc & 7));
}
// 5acccc
//---------------------------------------------------------------------------

void mc68307::m68ki_write_32_fc(uint address, uint fc, uint value)
{
  m68k_write_memory_32(address, value, getcs(address, fc & 7));
}
// 5accf8
//---------------------------------------------------------------------------
