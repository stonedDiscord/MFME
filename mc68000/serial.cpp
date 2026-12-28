//---------------------------------------------------------------------------
//  68340 serial module
//
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "typedefs.h"
#include "Diag.h"
#include "shared.h"
#include "mc68340.h"

// Status Register

#define RxRDY 0x1
#define FFULL 0x2
#define TxRDY 0x4
#define TxEMP 0x8
#define OE    0x10
#define PE    0x20
#define FE    0x40
#define RB    0x80

// IER Register

#define TxRDYA 0x1
#define RxRDYA 0x2
#define DBA    0x4
#define TxRDYB 0x10
#define RxRDYB 0x20
#define DBB    0x40
#define COS    0x80

// Baud rates for ACR bit 7 = 0 and 1
static const int baud_rates[2][16] = {
  { 50, 110, 134, 200, 300, 600, 1200, 1050, 2400, 4800, 7200, 9600, 38400, 76800, 62500, 1000000 },	// aa450c
  { 75, 110, 134, 150, 300, 600, 1200, 2000, 2400, 4800, 1800, 9600, 19200, 38400, 62500, 1000000 }	// aa454c
};

//---------------------------------------------------------------------------

serial_module::serial_module(mc68340 *ptr)
{
  parent = ptr;
  OnTransmitA = NULL;
  OnTransmitB = NULL;
  OnOutput = NULL;
}
// 54cd40
//---------------------------------------------------------------------------

void serial_module::clock_changed(void)
{
  set_baud(3);
}
// 54cda0
//---------------------------------------------------------------------------

void serial_module::reset(bool warm)
{
  mr1a = mr1b = 0;
  csra = csrb = 0;
  sra = srb = 0;
  cra = crb = 0;
  tx_shiftA = tx_shiftB = 0;
  rba = rbb = 0;
  if ( !warm )
    mcr = 0;
  ilr = 0;
  ivr = 0;
  acr = 0;
  ipcr = 0;
  ier = 0;
  isr = 0;
  opcr = 0;
  op = 0;
  ip = 0;
  mr2a = mr2b = 0;
  tx_timerA = tx_timerB = 0;
  send_countA = send_countB = 0;
  TxA = RxA = false;
  TxB = RxB = false;
  fifo_countA = fifo_countB = 0;
  rtsa = rtsb = 0;
  ctsa = ctsb = 1;
  tba = tbb = -1;
  escaped = false;
  escape = false;
  overrunA = overrunB = false;
  active = 0;
}
// 54cdac
//---------------------------------------------------------------------------

void serial_module::write(uint32 offset, uint8 value)
{
  switch ( offset ) {
    case 0x0:
      mcr = ( value << 8 ) | ( mcr & 0xff);
      break;
    case 0x1:
      mcr = ( mcr & 0xff00 )  | value;
      break;
    case 0x4:
      ilr = value;
      break;
    case 0x5:
      ivr = value;
      break;
    case 0x10:
      if ( value != mr1a ) {
        mr1a = value;
        set_baud(1);
      }
      break;
    case 0x11:
      if ( value != csra ) {
        csra = value;
        set_baud(1);
      }
      break;
    case 0x12:
      cra = value;
      if ( value & 1 )
        RxA = true;
      if ( value & 2 )
        RxA = false;
      if ( (value & 4) && !TxA ) {
        TxA = true;
        isr |= TxRDYA;
        sra |= (TxRDY | TxEMP);
        if ( opcr & 0x40 )
          set_op(op & ~0x40);
      }
      if ( (value & 8) && TxA ) {
        TxA = false;
        isr &= ~TxRDYA;
        sra &= ~(TxRDY | TxEMP);
        if ( opcr & 0xbf )	// v20.1 tests every bit but the right one
          set_op(op | 0x40);
        if ( tba == -1 )
          rtsa = 0;
      }
      switch ( value >> 4 ) {
        case 2:
          sra &= ~(RxRDY | FFULL);
          fifo_countA = 0;
          overrunA = false;
          RxA = false;
          break;
        case 3:
          TxA = false;
          active &= ~SER_TXA_LOADED;
          sra &= ~(TxRDY | TxEMP);
          isr &= ~TxRDYA;
          if ( opcr & 0x40 )
            set_op(op | 0x40);
          break;
        case 4:
          sra &= 0x0f; // Reset Error Status
          break;
        case 5:
          isr &= ~(DBA | DBB);
          break;
        case 6:
          // Start Break;
          break;
        case 7:
          // Stop Break
          break;
        case 8:
          rtsa = 1; // Assert RTS
          active &= ~SER_RXA_MESSAGE;
          break;
        case 9:
          rtsa = 0;
          if ( send_countA )
            active |= SER_RXA_MESSAGE;
          break;
      }
      break;
    case 0x13:
      if ( TxA && (sra & TxRDY) ) {
        tba = value;
        active |= SER_TXA_LOADED;
        sra &= ~(TxRDY | TxEMP);
        set_op(op | 0x40);  // T-RDYa
        isr &= ~TxRDYA;
      } else {
        sprintf(buffer, "Txa %d sra %d op %02x", TxA, sra, op);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    case 0x14:
      if ( (acr ^ value) & 0x80 ) {
        acr = value;
        set_baud(3);
      } else
        acr = value;
      break;
    case 0x15:
      if ( (ier ^ value) & COS ) {
        sprintf(buffer, "68340 IER COS %02x", value & COS);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      ier = value & 0xf7;
      break;
    case 0x18:
      if ( value != mr1b ) {
        mr1b = value;
        set_baud(2);
      }
      break;
    case 0x19:
      if ( value != csrb ) {
        csrb = value;
        set_baud(2);
      }
      break;
    case 0x1a:
      crb = value;
      if ( value & 1 )
        RxB = true;
      if ( value & 2 )
        RxB = false;
      if ( (value & 4) && !TxB ) {
        TxB = true;
        isr |= TxRDYB;
        srb |= (TxRDY | TxEMP);
        if ( opcr & 0x80 )
          set_op(op & ~0x80);
      }
      if ( (value & 8) && TxB ) {
        TxB = false;
        active &= ~SER_TXB_LOADED;
        isr &= ~TxRDYB;
        srb &= ~(TxRDY | TxEMP);
        if ( opcr & 0x80 )
          set_op(op | 0x80);
      }
      switch ( value >> 4 ) {
        case 2:
          RxB = false;
          srb &= ~(RxRDY | FFULL);
          fifo_countB = 0;
          overrunB = false;
          break;
        case 3:
          TxB = false;
          active &= ~SER_TXB_LOADED;
          srb &= ~(TxRDY | TxEMP);
          isr &= ~TxRDYB;
          if ( opcr & 0x80 )
            set_op(op | 0x80);
          break;
        case 4:
          srb &= 0x0f; // Reset Error Status
          break;
        case 5:
          isr &= ~(DBA | DBB);
          break;
        case 6:
          // Start Break;
          break;
        case 7:
          // Stop Break
          break;
        case 8:
          rtsb = 1; // Assert RTS
          break;
        case 9:
          rtsb = 0;
          break;
      }
      break;
    case 0x1b:
      if ( TxB && (srb & TxRDY) ) {
        tbb = value;
        active |= SER_TXB_LOADED;
        srb &= ~(TxRDY | TxEMP);
        if ( opcr & 0x80 )
          set_op(op | 0x80);  // T-RDYb
        isr &= ~TxRDYB;
      } else {
        sprintf(buffer, "sent char when not active");
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    case 0x1d:
      opcr = value;
      new_op = op;
      if ( opcr & 0x40 ) {
        if ( sra & TxRDY )
          new_op &= ~0x40;
        else
          new_op |= 0x40;
      }
      if ( opcr & 0x10 ) {
        if ( sra & FFULL )
          new_op &= ~0x10;
        else
          new_op |= 0x10;
      }
      if ( opcr & 0x02 ) {
        if ( rtsb )
          new_op &= ~0x02;
        else
          new_op |= 0x02;
      }
      set_op(new_op);
      break;
    case 0x1e:
      set_op(op | value);
      break;
    case 0x1f:
      set_op(op & ~value);
      break;
    case 0x20:
      if ( value != mr2a ) {
        mr2a = value;
        set_baud(1);
      }
      break;
    case 0x21:
      if ( value != mr2b ) {
        mr2b = value;
        set_baud(2);
      }
      break;
    default:
      sprintf(buffer, "68340Ser Write to %02x\n", offset);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 54ce80
//---------------------------------------------------------------------------

uint8 serial_module::read8(uint32 offset)
{
uint8 value;

  switch ( offset ) {
    case 0x0:
      value = mcr >> 8;
      break;
    case 0x1:
      value = mcr & 0xff;
      break;
    case 0x4:
      value = ilr;
      break;
    case 0x5:
      value = ivr;
      break;
    case 0x10:
      value = mr1a;
      break;
    case 0x11:
      value = sra;
      break;
    case 0x13:
      value = fifoA[0];
      if ( fifo_countA ) {
        fifo_countA--;
        fifoA[0] = fifoA[1];
        fifoA[1] = fifoA[2];
        fifoA[2] = fifoA[3];
        overrunA = false;
      }
      if ( !fifo_countA ) {
        sra &= ~RxRDY;
        isr &= ~RxRDYA;
        if ( opcr & 0x10 )
          set_op(op | 0x10);
      } else if ( mr1a & 0x40 )
        isr &= ~RxRDYA;		// Interrupt on FIFO full
      sra &= ~FFULL;
      break;
    case 0x14:
      value = parent->ip_read();
      ipcr = value & 3;
      break;
    case 0x15:
      value = isr;
      break;
    case 0x18:
      value = mr1b;
      break;
    case 0x19:
      value = srb;
      break;
    case 0x1b:
      value = fifoB[0];
      if ( fifo_countB ) {
        fifo_countB--;
        fifoB[0] = fifoB[1];
        fifoB[1] = fifoB[2];
        fifoB[2] = fifoB[3];
        overrunB = false;
      }
      if ( !fifo_countB ) {
        srb &= ~RxRDY;
        isr &= ~RxRDYB;
        if ( opcr & 0x20 )
          set_op(op | 0x20);
        if ( (mr2b & 0x80) == 0x80 && (opcr & 0x80) )
          set_op(op & ~0x80);
      } else if ( mr1b & 0x40 )
        isr &= ~RxRDYB;
      srb &= ~FFULL;
      break;
    case 0x1d:
      value = parent->ip_read();
      break;
    case 0x20:
      value = mr2a;
      break;
    case 0x21:
      value = mr2b;
      break;
    default:
      value = 0;
      break;
  }
  return value;
}
// 54d488
//---------------------------------------------------------------------------

void serial_module::tick(int num_clks)
{
  // Transmitters

  if ( active & SER_TXA_SHIFT ) {
    tx_timerA -= num_clks;
    if ( tx_timerA < 0 )
      tx_timerA = 0;
    if ( !tx_timerA ) {
      active &= ~SER_TXA_SHIFT;
      if ( TxA && (sra & TxRDY) )
        sra |= TxEMP;
      if ( (mr2a & 0x80) == 0x80 ) { // Local Loopback
        fifoA[fifo_countA++] = tx_shiftA;
        sra |= RxRDY;
        if ( !(mr1a & 0x40) )
          isr |= RxRDYA;
        if ( fifo_countA > 2 ) {
          sra |= FFULL;
          isr |= RxRDYA;
          if ( fifo_countA > 3 )
            fifo_countA = 3;
        }
      } else if ( OnTransmitA )
        OnTransmitA(tx_shiftA);
      if ( tba == -1 && !TxA && (mr2a & 0x20) )
        rtsa = 0;
    }
  } else if ( active & SER_TXA_LOADED ) {
    tx_shiftA = tba;
    tba = -1;
    active &= ~SER_TXA_LOADED;
    tx_timerA = tx_timeA;
    active |= SER_TXA_SHIFT;
    if ( TxA ) {
      sra |= TxRDY;
      set_op(op & ~0x40);
      isr |= TxRDYA;
    }
  }

  if ( active & SER_TXB_SHIFT ) {
    tx_timerB -= num_clks;
    if ( tx_timerB <= 0 ) {
      tx_timerB = 0;
      active &= ~SER_TXB_SHIFT;
      if ( TxB && (srb & TxRDY) )
        srb |= TxEMP;
      if ( (mr2b & 0x80) == 0x80 ) { // Local Loopback
        fifoB[fifo_countB++] = tx_shiftB;
        srb |= RxRDY;
        if ( !(mr1b & 0x40) )
          isr |= RxRDYB;
        if ( opcr & 0x80 )
          set_op(op | 0x80);
        if ( opcr & 0x20 )
          set_op(op & ~0x20);
        if ( fifo_countB > 2 ) {
          srb |= FFULL;
          isr |= RxRDYB;
          if ( fifo_countB > 3 ) {
            fifo_countB = 3;
            srb |= OE;
          }
        }
      } else if ( OnTransmitB )
        OnTransmitB(tx_shiftB);
      if ( tbb == -1 ) {
        active &= ~SER_TXB_LOADED;
        if ( !TxB && (mr2b & 0x20) ) {
          rtsb = 0;
          if ( opcr & 0x80 )
            set_op(op | 0x80);
        }
      }
    }
  } else if ( (active & SER_TXB_LOADED) && (ctsb || !(mr2b & 0x10)) ) {
    tx_shiftB = tbb;
    tbb = -1;
    active &= ~SER_TXB_LOADED;
    tx_timerB = tx_timeB;
    active |= SER_TXB_SHIFT;
    srb |= TxRDY;
    set_op(op & ~0x80);
    isr |= TxRDYB;
  }

  // Data on its way to the receivers

  if ( active & SER_RXA_MESSAGE ) {
    if ( send_delayA > 0 )
      send_delayA -= num_clks;
    else if ( !rtsa ) {
      send_delayA += rx_timeA;
      if ( send_buffA[send_posA] == 0x7f && escape && escaped ) {
        receiveA(0x7f);
        escaped = false;
      } else {
        receiveA(send_buffA[send_posA++]);
        if ( !--send_countA )
          active &= ~SER_RXA_MESSAGE;
        escaped = true;
      }
    }
  }

  if ( active & SER_RXB_QUEUE ) {
    if ( send_delayB > 0 )
      send_delayB -= num_clks;
    else {
      send_delayB += rx_timeB;
      receiveB(send_buffB[send_posB++]);
      if ( send_posB >= SERIAL_QUEUE )
        send_posB = 0;
      if ( send_posB == send_countB )
        active &= ~SER_RXB_QUEUE;
    }
  }

  if ( active & SER_RXA_QUEUE ) {
    if ( send_delayA > 0 )
      send_delayA -= num_clks;
    else {
      send_delayA += rx_timeA;
      receiveA(send_buffA[send_posA++]);
      if ( send_posA >= SERIAL_QUEUE )
        send_posA = 0;
      if ( send_posA == send_countA )
        active &= ~SER_RXA_QUEUE;
    }
  }
}
// 54d6ac
//---------------------------------------------------------------------------

void serial_module::SendMessageA(const uint8 *message, int length, bool aescape)
{
  if ( RxA && (mr2a & 0x80) != 0x80 ) {
    if ( send_countA ) {
      sprintf(buffer, "ReceiveBufferA rtsa %d delay %d not empty! %d %d %02x active %d Send Delay %d",
              rtsa, send_delayA, send_countA, send_posA, send_buffA[send_posA], active, send_delayA);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    escaped = false;
    escape = aescape;
    send_countA = length;
    memcpy(send_buffA, message, length);
    send_posA = 0;
    active |= SER_RXA_MESSAGE;
    send_delayA = 0;
  }
}
// 54da78
//---------------------------------------------------------------------------

void serial_module::QueueB(const uint8 *message, int length)
{
int room;

  if ( RxB && (mr2b & 0x80) != 0x80 ) {
    room = SERIAL_QUEUE - send_countB;
    if ( room < length ) {
      memcpy(&send_buffB[send_countB], message, room);
      send_countB = 0;
      memcpy(send_buffB, message + room, length - room);
      send_countB = length - room;
    } else if ( length > 1 ) {
      memcpy(&send_buffB[send_countB], message, length);
      send_countB += length;
    } else {
      send_buffB[send_countB] = *message;
      send_countB++;
    }
    if ( send_countB >= SERIAL_QUEUE )
      send_countB = 0;
    active |= SER_RXB_QUEUE;
  }
}
// 54db50
//---------------------------------------------------------------------------

void serial_module::receiveA(uint8 ch)
{
  if ( overrunA ) {
    sprintf(buffer, "RxA Fifo Full %02x Count %d", fifoA[3], fifo_countA);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  fifoA[fifo_countA++] = ch;
  sra |= RxRDY;
  if ( !(mr1a & 0x40) )
    isr |= RxRDYA;
  if ( opcr & 0x10 )
    set_op(op & 0x10);	// as in v20.1, this clears the other pins
  if ( fifo_countA > 2 ) {
    sra |= FFULL;
    isr |= RxRDYA;
    if ( fifo_countA > 3 ) {
      sra |= OE;
      fifo_countA = 3;
      overrunA = true;
    }
  }
}
// 54dc40
//---------------------------------------------------------------------------

void serial_module::receiveB(uint8 ch)
{
  if ( RxB && (mr2b & 0x80) != 0x80 ) {
    fifoB[fifo_countB++] = ch;
    srb |= RxRDY;
    if ( !(mr1b & 0x40) )
      isr |= RxRDYB;
    if ( fifo_countB > 2 ) {
      srb |= FFULL;
      isr |= RxRDYB;
      if ( fifo_countB > 3 ) {
        srb |= OE;
        fifo_countB = 3;
        overrunB = true;
      }
    }
  }
}
// 54dcf4
//---------------------------------------------------------------------------

// Both channels are set, whatever the parameter
void serial_module::set_baud(int channels)
{
const int *rates = baud_rates[acr >> 7];
int bits;

  tx_baudB = rates[csrb & 0xf];
  rx_baudB = rates[csrb >> 4];
  tx_baudA = rates[csra & 0xf];
  rx_baudA = rates[csra >> 4];

  // start + data + parity + stop
  bits = ((mr2a >> 3) & 1) + (mr1a & 3) + ((~mr1a >> 4) & 1) + 7;
  tx_timeA = parent->clock * bits / tx_baudA;
  rx_timeA = parent->clock * bits / rx_baudA;
  bits = ((mr2b >> 3) & 1) + (mr1b & 3) + ((~mr1b >> 4) & 1) + 7;
  tx_timeB = parent->clock * bits / tx_baudB;
  rx_timeB = parent->clock * bits / rx_baudB;
}
// 54dd68
//---------------------------------------------------------------------------

void serial_module::set_op(uint8 value)
{
  if ( OnOutput && op != value )
    OnOutput(~value, op ^ value);
  op = value;
}
// 54dec8
//---------------------------------------------------------------------------

void serial_module::QueueA(const uint8 *message, int length)
{
int room;

  if ( RxA && (mr2a & 0x80) != 0x80 ) {
    room = SERIAL_QUEUE - send_countA;
    if ( room < length ) {
      memcpy(&send_buffA[send_countA], message, room);
      send_countA = 0;
      memcpy(send_buffA, message + room, length - room);
      send_countA = length - room;
    } else if ( length > 1 ) {
      memcpy(&send_buffA[send_countA], message, length);
      send_countA += length;
    } else
      send_buffA[send_countA++] = *message;
    if ( send_countA >= SERIAL_QUEUE )
      send_countA = 0;
    active |= SER_RXA_QUEUE;
  }
}
// 54df04
//---------------------------------------------------------------------------
