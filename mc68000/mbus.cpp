//---------------------------------------------------------------------------

#include <stdio.h>
//#include "diag.h"
#include "m68kcpu.h"
#include "mbus.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

extern char buffer[];

void mbus_module::write(uint offset, uint8 value)
{
  switch ( offset ) {
    case 1:
//      sprintf(buffer, "MADR programmed with %02X @ %08x", value, parent->m68k_cpu.pc);
      madr = value;
      break;
    case 3:
//      sprintf(buffer, "MFDR programmed with %02X @ %08x", value, parent->m68k_cpu.pc);
      mfdr = value;
      break;
    case 5:
//      sprintf(buffer, "MBCR programmed with %02X @ %08x", value, parent->m68k_cpu.pc);
      if ( (mbcr ^ value) & MSTA ) {
        if ( value & MSTA )
          state = MBUS_DEVICE_ADDR;
        else {
          state = MBUS_STOPPED;
          mbsr &= ~MBB;
        }
      } else if ( value & RSTA )
        state = MBUS_DEVICE_ADDR;
      mbcr = value;
      if ( mbcr & MIEN ) {
//        sprintf(buffer, "MBUS interrupt enabled");
//        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
      break;
    case 7:
//      sprintf(buffer, "MBSR programmed with %02X @ %08x", value, parent->m68k_cpu.pc);
      if ( (value & MIF) == 0 )
        mbsr &= ~MIF;
      if ( (value & MAL) == 0 )
        mbsr &= ~MAL;
      break;
    case 9:
//      sprintf(buffer, "MBDR programmed with %02X @ %08x", value, parent->m68k_cpu.pc);
      mbdr = value;
      if ( mbcr & (MSTA + MTX) ) {
        mbsr &= ~MCF;// + RXAK);
        mbsr |= MBB;
        timer = 500;
        switch ( state ) {
          case MBUS_DEVICE_ADDR:
            calling = value & 0xf8;
            current_block = (value & 6) >> 1;
            rw = value & 1;
            if ( rw )
              state = MBUS_READ_DATA;
            else
              state = MBUS_MEM_ADDR;
            switch ( calling ) {
              case 0xA8: // EERAM
                rxack = true;
                break;
              case 0xA0: // RTC
                rxack = true;
                current_block = 0;
                break;
              default:
                rxack = false;
                break;
            }
            break;
          case MBUS_MEM_ADDR:
            current_addr = value;
            state = MBUS_WRITE_DATA;
            rxack = true;
            break;
          case MBUS_WRITE_DATA:
            data = value;
            state = MBUS__DATA_WRITTEN;
            break;
        }
      }
//      sprintf(buffer, "MBDR programmed with %02X @ %08x state %02x", value, parent->m68k_cpu.pc, state);
      break;
  }
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

//---------------------------------------------------------------------------

uint mbus_module::read8(uint offset)
{
uint value;

  switch ( offset ) {
    case 1:
//      sprintf(buffer, "read MADR @ %08x", parent->m68k_cpu.pc);
      value = madr;
      break;
    case 3:
//      sprintf(buffer, "read MFDR @ %08x", parent->m68k_cpu.pc);
      value = mfdr;
      break;
    case 5:
//      sprintf(buffer, "read MBCR @ %08x", parent->m68k_cpu.pc);
      value = mbcr & ~RSTA;
      break;
    case 7:
//      sprintf(buffer, "read MBSR @ %08x", parent->m68k_cpu.pc);
      value = mbsr;
      break;
    case 9:
//      sprintf(buffer, "read MBDR @ %08x", parent->m68k_cpu.pc);
      value = data;
      mbsr &= ~MCF;
      timer = 500;
      break;
  }
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  return value;
}

//---------------------------------------------------------------------------

void mbus_module::tick(uint num_clks)
{
  if ( timer ) {
    timer--;
    if ( !timer ) {
//      sprintf(buffer, "completed ack %d state %d", rxack, state);
//      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      mbsr |= (MCF + MIF);
      if ( state == MBUS_READ_DATA ) {
        data = parent->mbus_read(calling,current_addr+current_block*256);
        current_addr++;
      } else if ( state == MBUS__DATA_WRITTEN ) {
        parent->mbus_write(calling, current_addr+current_block*256, data);
        current_addr++;
      }
      if ( rxack ) {
        rxack = false;
        mbsr &= ~RXAK;
      } else
        mbsr |= RXAK;
    }
  }
}

//---------------------------------------------------------------------------

void mbus_module::reset(void)
{
  madr = 0;
  mfdr = 0;
  mbcr = 0;
  mbsr = 0;
  mbdr = 0;
  current_block = 0;
  current_addr = 0;
  state = MBUS_STOPPED;
}

//---------------------------------------------------------------------------

void mbus_module::ext_signal_interrupt(uint mask, uint vector)
{
/*  if ( sim.reg.avr & (1 << mask) )
    vector = 24 + mask;
  parent->signal_interrupt( mask, vector); */
}

//---------------------------------------------------------------------------

mbus_module::mbus_module(mc68000 *ptr)
{
  parent = ptr;
}

//---------------------------------------------------------------------------

