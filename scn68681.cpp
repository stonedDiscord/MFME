//
//
//	scn68681.cpp
//
//	C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "typedefs.h"
#include "scn68681.h"
#include "shared.h"
#include "diag.h"

#define X1_CLOCK 3686400

// Baud rates for ACR bit 7 = 0 and 1. The last two are the timer and IP pins.
static const int baud_rates[2][16] = {
  { 50, 110, 134, 200, 300, 600, 1200, 1050, 2400, 4800, 7200, 9600, 38400, 0, 16, 1 },	// adfe94
  { 75, 110, 134, 150, 300, 600, 1200, 2000, 2400, 4800, 1800, 9600, 19200, 0, 16, 1 }	// adfed4
};
//---------------------------------------------------------------------------

scn68681::scn68681()
{
  opr = 0;
  op = 0xff;
  op_changed = 0;
  reset(0);
  OnTransmit[0] = NULL;
  OnTransmit[1] = NULL;
}
// 6013a4
//---------------------------------------------------------------------------

void scn68681::set_clock(int clock)
{
  ratio = (__int64)clock * 64 / X1_CLOCK;
  set_baud();
}
// 601400
//---------------------------------------------------------------------------

void scn68681::reset(Byte Aid)
{
  ivr = 0xf;
  counter = 0;
  mr_pointer[0] = 0;
  mr_pointer[1] = 0;
  counter_running = false;
  imr = 0;
  isr = 0;
  acr = 0;
  op_changed = opr;
  opr = 0;
  op = 0xff;
  mr1[1] = mr1[0] = 0;
  mr2[1] = mr2[0] = 0;
  csr[1] = csr[0] = 0;
  sr[1] = sr[0] = 0;
  ip = 0x20;
  prescaler = 0;
  tx_timer[1] = tx_timer[0] = 0;
  tx_pending[1] = tx_pending[0] = -1;
  ctlr = 2;
  ctur = 0;
  rx_enabled[1] = rx_enabled[0] = false;
  tx_enabled[1] = tx_enabled[0] = false;
  tx_ready[1] = tx_ready[0] = false;
  rx_timer[1] = rx_timer[0] = 0;
  fifo_count[1] = fifo_count[0] = 0;
  tx_data[1] = tx_data[0] = 0;
  timer_out = false;
  old_ip = 0xf;
  active = 0;
  baud[0] = baud_rates[0][0];
  baud[1] = baud_rates[0][0];
  escaped = false;
  escape_done = false;
  id = Aid;
  opcr = 0;
  queue_pos[0].write = queue_pos[0].read = 0;
  queue_pos[1].write = queue_pos[1].read = 0;
}
// 601430
//---------------------------------------------------------------------------

void scn68681::count_down(int amount)
{
  counter -= amount;
  if ( counter <= 0 ) {
    if ( acr & 0x40 ) {
      // the timer gives a square wave, interrupt on its rising edge
      timer_out = !timer_out;
      if ( !timer_out )
        isr |= CNTRDY;
    } else
      isr |= CNTRDY;
    counter += ((ctur << 8) | ctlr) * ratio;
  }
}
//---------------------------------------------------------------------------

void scn68681::transmit(int channel, int amount)
{
  if ( active & (TX_SHIFTING << channel) ) {
    tx_timer[channel] -= amount;
    if ( tx_timer[channel] <= 0 ) {
      tx_timer[channel] = 0;
      active &= ~(TX_SHIFTING << channel);
      if ( tx_pending[channel] == -1 )
        sr[channel] |= TxEMT;
      if ( mr2[channel] & 0x80 )			// local loopback
        receive(channel, tx_shift[channel]);
      else {
        tx_data[channel] = tx_shift[channel];
        tx_ready[channel] = true;
        if ( OnTransmit[channel] ) {
          OnTransmit[channel](tx_shift[channel]);
          tx_ready[channel] = false;
        }
      }
      if ( mr2[channel] & 0x20 ) {		// RTS control
        tx_enabled[channel] = false;
        active &= ~(TX_LOADED << channel);
        unk14f[channel] = 0;
        isr &= ~(channel ? TxRDYB : TxRDYA);
        sr[channel] &= ~TxRDY;
      }
    }
  } else if ( active & (TX_LOADED << channel) ) {
    tx_shift[channel] = tx_hold[channel];
    tx_pending[channel] = -1;
    active &= ~(TX_LOADED << channel);
    tx_timer[channel] = char_time[channel];
    active |= TX_SHIFTING << channel;
    sr[channel] |= TxRDY;
    isr |= channel ? TxRDYB : TxRDYA;
  }
}
//---------------------------------------------------------------------------

void scn68681::tick(int cycles)
{
  int amount = cycles * 64;
  int i;

  if ( active & TIMER_ON ) {
    if ( acr & 0x10 ) {			// clock divided by 16
      prescaler += cycles;
      if ( prescaler > 15 ) {
        i = (prescaler >> 4) * 64;
        prescaler &= 0xf;
        count_down(i);
      }
    } else
      count_down(amount);
  }
  if ( !(active & 0x3f) )
    return;
  transmit(0, amount);
  transmit(1, amount);
  for ( i = 0; i < 2; i++ )
    if ( active & (RX_QUEUED << i) ) {
      rx_timer[i] -= amount;
      if ( rx_timer[i] <= 0 ) {
        if ( queue_pos[i].read != queue_pos[i].write ) {
          Byte ch = queue[i][queue_pos[i].read];
          if ( i && ch == 0x7f && escaped && escape_done ) {
            receive(1, 0x7f);
            escape_done = false;
          } else {
            queue_pos[i].read++;
            receive(i, ch);
            if ( queue_pos[i].read >= DUART_QUEUE )
              queue_pos[i].read = 0;
            if ( i )
              escape_done = true;
          }
        }
        if ( queue_pos[i].read == queue_pos[i].write ) {
          active &= ~(RX_QUEUED << i);
          rx_timer[i] = 0;
        } else
          rx_timer[i] = char_time[i];
      }
    }
}
// 601550
//---------------------------------------------------------------------------

void scn68681::disable_tx(int channel)
{
  tx_enabled[channel] = false;
  active &= ~(TX_LOADED << channel);
  isr &= ~(channel ? TxRDYB : TxRDYA);
  sr[channel] &= ~(TxRDY | TxEMT);
}
//---------------------------------------------------------------------------

void scn68681::write(Byte offset, int value, int)
{
  Byte old;
  int i = offset >> 3;

  op_changed = 0;
  switch ( offset ) {
    case 0:
    case 8:
      if ( !mr_pointer[i] )
        mr1[i] = value;
      else
        mr2[i] = value;
      set_baud();
      mr_pointer[i] = 1;
      break;
    case 1:
    case 9:
      csr[i] = value;
      baud[i] = baud_rates[acr >> 7][value & 0xf];
      set_baud();
      break;
    case 2:
      cr[0] = value;
      if ( value & 1 )
        rx_enabled[0] = true;
      if ( value & 2 )
        rx_enabled[0] = false;
      if ( (value & 4) && !tx_enabled[0] ) {
        tx_enabled[0] = true;
        isr |= TxRDYA;
        sr[0] |= TxRDY | TxEMT;
      }
      if ( value & 8 )
        disable_tx(0);
      switch ( (value & 0x70) >> 4 ) {
        case 1:
          mr_pointer[0] = 0;
          break;
        case 2:
          rx_enabled[0] = false;
          break;
        case 3:
          disable_tx(0);
          break;
        case 4:
          sr[0] &= 0xf;
          break;
        case 5:
          isr &= ~DBA;
          break;
        case 6:
          sprintf(buffer, "68681 TxA Start Break");
          DataWindow->AddMessage(buffer, 0xb0);
          break;
        case 7:
          sprintf(buffer, "68681 TxA Stop Break");
          DataWindow->AddMessage(buffer, 0xb0);
          break;
      }
      break;
    case 10:
      cr[1] = value;
      if ( value & 1 )
        rx_enabled[1] = true;
      if ( value & 2 )
        rx_enabled[1] = false;
      if ( (value & 4) && !tx_enabled[1] ) {
        tx_enabled[1] = true;
        isr |= TxRDYB;
        sr[1] |= TxRDY | TxEMT;
      }
      if ( value & 8 )
        disable_tx(1);
      switch ( (value & 0x70) >> 4 ) {
        case 1:
          mr_pointer[1] = 0;
          break;
        case 2:
          rx_enabled[1] = false;
          break;
        case 3:
          disable_tx(1);
          break;
        case 4:
          sr[1] &= 0xf;
          break;
        case 5:
          isr &= ~DBB;
          break;
        case 6:
          sprintf(buffer, "68681 TxB Start Break");
          DataWindow->AddMessage(buffer, 0xb0);
          break;
        case 7:
          sprintf(buffer, "68681 TxB Stop Break");
          DataWindow->AddMessage(buffer, 0xb0);
          break;
      }
      break;
    case 3:
    case 11:
      if ( tx_enabled[i] && (sr[i] & TxRDY) ) {
        tx_hold[i] = value;
        tx_pending[i] = (Byte)value;
        active |= TX_LOADED << i;
        sr[i] &= ~(TxRDY | TxEMT);
        isr &= ~(i ? TxRDYB : TxRDYA);
      }
      break;
    case 4:
      if ( (acr ^ value) & 0xf ) {
        sprintf(buffer, "duart %d COS %02x", id, acr & 0xf);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      acr = value;
      if ( (acr & 0x60) == 0x60 || ((acr & 0x70) == 0x30 && counter_running) )
        active |= TIMER_ON;
      else
        active &= ~TIMER_ON;
      baud[0] = baud_rates[acr >> 7][csr[0] & 0xf];
      baud[1] = baud_rates[acr >> 7][csr[1] & 0xf];
      set_baud();
      break;
    case 5:
      imr = value;
      break;
    case 6:
      ctur = value;
      break;
    case 7:
      ctlr = value;
      break;
    case 12:
      ivr = value;
      break;
    case 13:
      opcr = value;
      break;
    case 14:
      old = opr;
      opr |= value;
      op = ~opr;
      op_changed = old ^ opr;
      break;
    case 15:
      old = opr;
      opr &= ~value;
      op = ~opr;
      op_changed = old ^ opr;
      break;
  }
}
// 601934
//---------------------------------------------------------------------------

int scn68681::read(Byte addr)
{
  int ret = 0;
  int i = addr >> 3;

  switch ( addr ) {
    case 0:
    case 8:
      ret = mr_pointer[i] ? mr2[i] : mr1[i];
      mr_pointer[i] = 1;
      break;
    case 1:
    case 9:
      ret = sr[i];
      break;
    case 3:
    case 11:
      ret = fifo[i][0];
      if ( fifo_count[i] ) {
        fifo[i][0] = fifo[i][1];
        fifo[i][1] = fifo[i][2];
        fifo_count[i]--;
      }
      if ( !fifo_count[i] ) {
        isr &= ~(i ? RxRDYB : RxRDYA);
        sr[i] &= ~(RxRDY | FFULL);
      } else
        sr[i] &= ~FFULL;
      break;
    case 4:
      ret = (ipcr & 0xf0) | (ip & 0xf);
      ipcr &= 0xf;
      isr &= ~IPC;
      break;
    case 5:
      ret = isr;
      break;
    case 6:
      ret = (unsigned int)counter / (unsigned int)ratio >> 8;
      break;
    case 7:
      ret = (unsigned int)counter / (unsigned int)ratio;
      break;
    case 12:
      ret = ivr;
      break;
    case 13:
      ret = (ip & 0x3f) | 0x80;
      if ( id == 2 ) {
        sprintf(buffer, "duart %d Read IP %02x", id, ip);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    case 14:
      if ( id == 2 ) {
        sprintf(buffer, "duart %d counter running", id);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      counter_running = true;
      if ( (acr & 0x70) == 0x30 )
        active |= TIMER_ON;
      counter = ((ctur << 8) | ctlr) * ratio;
      break;
    case 15:
      if ( id == 2 ) {
        sprintf(buffer, "duart %d counter stopped", id);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      counter_running = false;
      if ( (acr & 0x70) == 0x30 )
        active &= ~TIMER_ON;
      isr &= ~CNTRDY;
      break;
  }
  return ret;
}
// 601e54
//---------------------------------------------------------------------------

void scn68681::write_ip(Byte value)
{
  ip = value;
  value ^= old_ip;
  if ( acr & value & 0xf )
    isr |= IPC;
  ipcr = value << 4;
  old_ip = ip;
}
// 6020cc
//---------------------------------------------------------------------------

void scn68681::set_ip(Byte bits)
{
  write_ip(bits | ip);
}
// 6020f4
//---------------------------------------------------------------------------

void scn68681::clear_ip(Byte bits)
{
  write_ip(bits & ip);
}
// 602100
//---------------------------------------------------------------------------

void scn68681::receive(int channel, Byte ch)
{
  if ( rx_enabled[channel] ) {
    isr |= channel ? RxRDYB : RxRDYA;
    sr[channel] |= RxRDY;
    if ( fifo_count[channel] < 3 )
      fifo[channel][fifo_count[channel]++] = ch;
    else
      sr[channel] |= FFULL;
  }
}
//---------------------------------------------------------------------------

void scn68681::ReceiveCharA(Byte ch)
{
  receive(0, ch);
}
// 60210c
//---------------------------------------------------------------------------

void scn68681::ReceiveCharB(Byte ch)
{
  receive(1, ch);
}
// 602140
//---------------------------------------------------------------------------

// Holds back what is queued for a number of characters
void scn68681::DelayA(int chars)
{
  rx_timer[0] = chars * char_time[0];
  active |= RX_QUEUED;
}
// 602174
//---------------------------------------------------------------------------

void scn68681::DelayB(int chars)
{
  rx_timer[1] = chars * char_time[1];
  active |= RX_QUEUED << 1;
}
// 602198
//---------------------------------------------------------------------------

void scn68681::queue_bytes(int channel, const Byte *data, Byte length)
{
  Byte *dest = queue[channel];
  unsigned int &pos = queue_pos[channel].write;
  int room = DUART_QUEUE - pos;

  if ( length > room ) {
    memcpy(dest + pos, data, room);
    memcpy(dest, data + room, length - room);
    pos = length - room;
  } else if ( length < 2 )
    dest[pos++] = *data;
  else {
    memcpy(dest + pos, data, length);
    pos += length;
  }
  if ( pos >= DUART_QUEUE )
    pos = 0;
  active |= RX_QUEUED << channel;
  rx_timer[channel] = 0;
}
//---------------------------------------------------------------------------

void scn68681::queue_byte(int channel, Byte ch)
{
  unsigned int &pos = queue_pos[channel].write;

  queue[channel][pos++] = ch;
  if ( pos >= DUART_QUEUE )
    pos = 0;
  rx_timer[channel] = char_time[channel];
  active |= RX_QUEUED << channel;
}
//---------------------------------------------------------------------------

void scn68681::QueueA(const Byte *data, Byte length)
{
  if ( rx_enabled[0] )
    queue_bytes(0, data, length);
}
// 6021bc
//---------------------------------------------------------------------------

void scn68681::QueueA(Byte ch)
{
  queue_byte(0, ch);
}
// 602298
//---------------------------------------------------------------------------

void scn68681::QueueB(const Byte *data, Byte length, Byte escape)
{
  if ( rx_enabled[1] ) {
    escaped = escape;
    escape_done = false;
    queue_bytes(1, data, length);
  }
}
// 6022d0
//---------------------------------------------------------------------------

void scn68681::QueueB(Byte ch)
{
  queue_byte(1, ch);
}
// 6023d0
//---------------------------------------------------------------------------

void scn68681::set_baud(void)
{
  for ( int i = 0; i < 2; i++ )
    if ( baud[i] )
      // start bit, data bits, parity and stop bits
      char_time[i] = X1_CLOCK / baud[i] *
                     ((mr1[i] & 3) + ((~mr1[i] >> 4) & 1) + ((mr2[i] >> 3) & 1) + 7) * ratio;
}
// 602408
//---------------------------------------------------------------------------
