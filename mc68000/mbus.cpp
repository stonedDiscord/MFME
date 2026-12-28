//---------------------------------------------------------------------------
//  68307 M-Bus (I2C) module, master only
//
//  Addresses in comments refer to MFME v20.1
//
#include "typedefs.h"
#include "m68kcpu.h"
#include "mbus.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

enum {
  MBUS_STOPPED = 0,
  MBUS_DEVICE_ADDR = 2,
  MBUS_WRITE_DATA = 3,
  MBUS_READ_DATA = 4
};

#define MBUS_BYTE_TIME 5000

void mbus_module::write(uint32 offset, uint8 value)
{
  switch ( offset ) {
    case 1:
      madr = value;
      break;
    case 3:
      mfdr = value;
      break;
    case 5:
      if ( value & MBUS_MEN )
        enabled = true;
      else
        enabled = false;
      if ( (mbcr ^ value) & MBUS_MSTA ) {
        if ( value & MBUS_MSTA )
          state = MBUS_DEVICE_ADDR;
        else {
          state = MBUS_STOPPED;
          mbsr &= ~MBUS_MBB;
          timer = 0;
        }
      } else if ( value & MBUS_RSTA )
        state = MBUS_DEVICE_ADDR;
      mbcr = value;
      break;
    case 7:
      if ( (value & MBUS_MIF) == 0 )
        mbsr &= ~MBUS_MIF;
      if ( (value & MBUS_MAL) == 0 )
        mbsr &= ~MBUS_MAL;
      break;
    case 9:
      mbdr = value;
      if ( mbcr & (MBUS_MSTA + MBUS_MTX) ) {
        mbsr &= ~MBUS_MCF;
        mbsr |= MBUS_MBB + MBUS_RXAK;
        timer = MBUS_BYTE_TIME;
        switch ( state ) {
          case MBUS_DEVICE_ADDR:
            calling = value & 0xfe;
            current_addr = calling;
            rw = value & 1;
            break;
          case MBUS_WRITE_DATA:
            data = value;
            break;
        }
      }
      break;
  }
}
// 5abf50
//---------------------------------------------------------------------------

uint8 mbus_module::read8(uint32 offset)
{
uint8 value = 0;	// v20.1 has no defined result for the even addresses

  switch ( offset ) {
    case 1:
      value = madr;
      break;
    case 3:
      value = mfdr;
      break;
    case 5:
      value = mbcr & ~MBUS_RSTA;
      break;
    case 7:
      value = mbsr;
      break;
    case 9:
      value = data;
      mbsr &= ~MBUS_MCF;
      if ( state != MBUS_STOPPED )
        timer = MBUS_BYTE_TIME;
      break;
  }
  return value;
}
// 5ac044
//---------------------------------------------------------------------------

void mbus_module::tick(int num_clks)
{
bool ack = true;

  if ( timer > 0 ) {
    timer -= num_clks;
    if ( timer <= 0 ) {
      mbsr |= (MBUS_MCF + MBUS_MIF);
      switch ( state ) {
        case MBUS_DEVICE_ADDR:
          mbsr &= ~MBUS_RXAK;
          if ( rw )
            state = MBUS_READ_DATA;
          else
            state = MBUS_WRITE_DATA;
          // the answer is not used, unknown devices acknowledge as well
          parent->mbus_start(calling, rw, &ack);
          break;
        case MBUS_READ_DATA:
          parent->mbus_read(calling, current_addr, &data);
          current_addr++;
          mbsr &= ~MBUS_RXAK;
          break;
        case MBUS_WRITE_DATA:
          parent->mbus_write(calling, current_addr, data);
          current_addr++;
          mbsr &= ~MBUS_RXAK;
          break;
      }
    }
  }
}
// 5ac0bc
//---------------------------------------------------------------------------

void mbus_module::reset(void)
{
  madr = 0;
  mfdr = 0;
  mbcr = 0;
  mbsr = 0;
  mbdr = 0;
  current_addr = 0;
  state = MBUS_STOPPED;
  enabled = false;
  timer = 0;
  rw = 0;
}
// 5ac16c
//---------------------------------------------------------------------------

mbus_module::mbus_module(mc68000 *ptr)
{
  parent = ptr;
}
// 5ac1a0
//---------------------------------------------------------------------------
