//---------------------------------------------------------------------------
//  68307 serial port
//
//  Addresses in comments refer to MFME v20.1
//
#include "typedefs.h"
#include "68307serial.h"

//---------------------------------------------------------------------------

// Status Register

#define RxRDY 0x1
#define FFULL 0x2
#define TxRDY 0x4
#define TxEMP 0x8

// UISR Register

#define TxRDYA 0x1
#define RxRDYA 0x2

serial307::serial307()
{
  OnTransmit = 0;
}
// 54c190
//---------------------------------------------------------------------------

void serial307::write(uint32 offset, uint8 value)
{
  switch ( offset ) {
    case 0x1:
      if ( !ptr )
        umr1 = value;
      else
        umr2 = value;
      ptr = true;
      break;
    case 0x3:
      ucsr = value;
      break;
    case 0x5:
      ucr = value;
      switch ( ucr & 0x3 ) {
        case 0x1: // Enable Rx
          RxA = true;
          break;
        case 0x2: // Disable Rx
          RxA = false;
          break;
      }
      switch ( ucr & 0xc ) {
        case 0x4: // Enable Tx
          if ( !TxA ) {
            usr |= (TxEMP + TxRDY);
            uisr |= TxRDYA;
            TxA = true;
          }
          break;
        case 0x8: // Disable Tx
          TxA = false;
          active &= ~2;
          usr &= ~(TxEMP + TxRDY);
          uisr &= ~TxRDYA;
          break;
      }
      switch ( ucr & 0x70 ) {
        case 0x0: // NOP
          break;
        case 0x10:  // Reset ptr
          ptr = false;
          break;
        case 0x20: // Reset receiver
          RxA = false;
          usr &= ~(FFULL + RxRDY);
          break;
        case 0x30: // Reset Transmitter
          TxA = false;
          active &= ~2;
          usr &= ~(TxEMP + TxRDY);
          uisr &= ~TxRDYA;
          break;
        case 0x40: // Reset Error Status
          usr &= 0xf;
          break;
      }
      break;
    case 0x7:
      if ( TxA ) {
        utb = value;
        usr &= ~(TxRDY + TxEMP);
        uisr &= ~TxRDYA;
        active |= 2;
      }
      break;
    case 0x9:
      uacr = value;
      break;
    case 0xb:
      uimr = value;
      break;
    case 0xd:
      ubg1 = value;
      break;
    case 0xf:
      ubg2 = value;
      break;
    case 0x19:
      uivr = value;
      break;
    case 0x1d:
      op |= value;
      break;
    case 0x1f:
      op &= ~value;
      break;
  }
}
// 54c1c4
//---------------------------------------------------------------------------

uint8 serial307::read8(uint32 offset)
{
uint8 value = 0;

  switch ( offset ) {
    case 0x1:
      if ( !ptr )
        value = umr1;
      else
        value = umr2;
      ptr = true;
      break;
    case 0x3:
      value = usr;
      break;
    case 0x7:
      value = fifoA[0];
      if ( fifo_countA ) {
        fifoA[0] = fifoA[1];
        fifoA[1] = fifoA[2];
        fifo_countA--;
      }
      if ( !fifo_countA ) {
        usr &= ~RxRDY;
        uisr &= ~RxRDYA;
      }
      break;
    case 0x9:
      value = uipcr;
      break;
    case 0xb:
      value = uisr;
      break;
    case 0xd:
      value = ubg1;
      break;
    case 0xf:
      value = ubg2;
      break;
    case 0x19:
      value = uivr;
      break;
    case 0x1b:
      value = uip;
      break;
  }
  return value;
}
// 54c348
//---------------------------------------------------------------------------

void serial307::reset(void)
{
  umr1 = umr2 = 0;
  usr = ucsr = 0;
  ucr = 0;
  urb = utb = 0;
  uipcr = uacr = 0;
  uisr = uimr = 0;
  ubg1 = ubg2 = 0;
  uivr = 0;
  uip = 0;
  op = 0;
  txa = 0;
  buffposA = 0;
  active = 0;
}
// 54c430
//---------------------------------------------------------------------------

void serial307::tick(int num_clks)
{
  if ( txa ) {
    txa--;
    if ( !txa ) {
      if ( usr & TxRDY )
        usr |= TxEMP;
      if ( OnTransmit )
        OnTransmit(utb);
      active &= ~1;
    }
  } else if ( (usr & TxRDY) == 0 && TxA ) {
    bufferA[buffposA++] = utb;
    if ( buffposA >= sizeof(bufferA) )
      buffposA = 0;
    active &= ~2;
    txa = 16;
    active |= 1;
    usr |= TxRDY;
    uisr |= TxRDYA;
  }
}
// 54c484
//---------------------------------------------------------------------------

void serial307::ReceiveChar(uint8 chr)
{
  if ( fifo_countA < 3 ) {
    fifoA[fifo_countA++] = chr;
    usr |= RxRDY;
    usr &= ~FFULL;
  } else
    usr |= FFULL;
  uisr |= RxRDYA;
}
// 54c520
//---------------------------------------------------------------------------
