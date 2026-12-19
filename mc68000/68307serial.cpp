//---------------------------------------------------------------------------

#include "typedefs.h"
#include "68307serial.h"

//---------------------------------------------------------------------------

extern char buffer[];

void serial307::write(uint32 offset, uint8 value)
{
//  sprintf(buffer, "Serial write %02x to %02x", value, offset);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);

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
          }
          TxA = true;
          break;
        case 0x8: // Disable Tx
          TxA = false;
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
          usr &= ~(TxEMP + TxRDY);
          uisr &= ~TxRDYA;
          break;
        case 0x40: // Reset Error Status
          usr &= ~(OE + PE + FE + RB);
          break;
        case 0x50: // Reset Break/Change Interrupt
          break;
        case 0x60: // Start Break
          break;
        case 0x70: // Stop Break
          break;
      }
      break;
    case 0x7:
      utb = value;
      usr &= ~(TxRDY + TxEMP);
      uisr &= ~TxRDYA;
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
    case 0x1b:
      break;
    case 0x1d:
      op |= value;
      break;
    case 0x1f:
      op &= ~value;
      break;
  }
}

uint32 serial307::read8(uint32 offset)
{
uint8 value = 0;

//  sprintf(buffer, "Serial read from %02x", offset);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);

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
    case 0x5:
      break;
    case 0x7:
      value = urb;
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
    case 0x1d:
      break;
    case 0x1f:
      break;
    default:
//      printf("Illegal access\n");
      break;
  }
  return value;
}

void serial307::reset(void)
{
}

void serial307::tick(uint32 num_clks)
{
uint8 unit, flag;

  if ( txa ) {
    txa--;
    if ( !txa && (usr & TxRDY) ) {
      usr |= TxEMP; // TEmp
    }
  } else {
    if ( (usr & TxRDY) == 0 && TxA ) {
      bufferA[buffposA++] = utb;
      if ( buffposA >= 60 )
        buffposA = 0;
      txa = 100;  //100
      usr |= TxRDY;
      uisr |= TxRDYA;
    }
  }
}

