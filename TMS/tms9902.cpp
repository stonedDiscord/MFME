//---------------------------------------------------------------------------
//	tms9902.cpp
//
//	Texas Instruments TMS9902 serial port
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "tms9902.h"
#include "Diag.h"

// Interrupts: mask and pending

#define RX_INT					1
#define TX_INT					2
#define TIM_INT					4
#define DSR_CTS_INT				8

// Events

#define PARITY_ERROR			0x1
#define OVERRUN_ERROR			0x2
#define FRAMING_ERROR			0x4
#define FIRST_DATA_BIT			0x8
#define START_BIT				0x10
#define RECEIVE_BUFFER_LOADED	0x20
#define TRANSMIT_BUFFER_EMPTY	0x40
#define TRANSMIT_SHIFT_REG_EMPTY	0x80
#define TIMER_OVERRUN			0x100
#define TIMER_TIMEOUT			0x200
#define DSR_CTS_CHANGED			0x400

// Bits of value that select the register to be loaded

#define LOAD_TX_RATE			0x0800
#define LOAD_RX_RATE			0x1000
#define LOAD_INTERVAL			0x2000
#define LOAD_CONTROL			0x4000

static char buffer[256];						// b5a5b0
//---------------------------------------------------------------------------

TMS9902::TMS9902()
{
  OnTransmit = NULL;
  OnReplySent = NULL;
}
// 628604
//---------------------------------------------------------------------------

// Parts of 628648

int TMS9902::baud(Word rate, bool slow)
{
  return clock / divider / (slow ? rate << 4 : rate + rate);
}
//---------------------------------------------------------------------------

int TMS9902::char_time(int rate)
{
  return clock / rate * (((control & 0x20) ? 1 : 0) + (control & 3) + 6);
}
//---------------------------------------------------------------------------

void TMS9902::write(int offset, int x)
{
  if ( x )
    value |= 1 << (offset & 0x1f);
  else
    value &= ~(1 << (offset & 0x1f));

  switch ( offset ) {
    case 7:
      if ( value & LOAD_CONTROL ) {
        control = value;
        value &= ~LOAD_CONTROL;
        divider = (control & 8) ? 4 : 3;
        timer_period = (test_mode ? 2 : 64) * divider;
      } else if ( value & LOAD_INTERVAL ) {
        timer_interval = value;
        value &= ~LOAD_INTERVAL;
        timer = timer_interval;
      } else if ( !(value & (LOAD_RX_RATE | LOAD_TX_RATE)) ) {
        tx_char = value;
        pending &= ~TX_INT;
        event &= ~TRANSMIT_BUFFER_EMPTY;
        if ( rts_on && tx_delay <= 0 )
          tx_delay = tx_speed;
      }
      break;
    case 10:
      if ( value & LOAD_RX_RATE ) {
        rx_control = value & 0x7ff;
        value &= ~LOAD_RX_RATE;
        rx_rate = rx_control & 0x3ff;
        if ( rx_rate ) {
          rx_baud = baud(rx_rate, (rx_control & 0x400) != 0);
          rx_speed = char_time(rx_baud);
        }
      }
      if ( value & LOAD_TX_RATE ) {
        tx_control = value & 0x7ff;
        value &= ~LOAD_TX_RATE;
        tx_rate = tx_control & 0x3ff;
        if ( tx_rate ) {
          tx_baud = baud(tx_rate, (tx_control & 0x400) != 0);
          tx_speed = char_time(tx_baud);
        }
      }
      break;
    case 15:
      test_mode = x;
      timer_period = (test_mode ? 2 : 64) * divider;
      break;
    case 16:
      rts_on = x;
      if ( rts_on )
        rts = 1;
      else {
        if ( (event & (TRANSMIT_SHIFT_REG_EMPTY | TRANSMIT_BUFFER_EMPTY)) ==
             (TRANSMIT_SHIFT_REG_EMPTY | TRANSMIT_BUFFER_EMPTY) )
          rts = 0;
        mask &= ~TX_INT;
        pending &= ~TX_INT;
      }
      if ( loop_rts )
        cts = rts;
      if ( rts && !(event & TRANSMIT_BUFFER_EMPTY) && tx_delay <= 0 )
        tx_delay = tx_speed;
      break;
    case 17:
      tx_break = x;
      break;
    case 18:
      pending &= ~RX_INT;
      if ( x )
        mask |= RX_INT;
      else
        mask &= ~RX_INT;
      event &= ~RECEIVE_BUFFER_LOADED;
      break;
    case 19:
      pending &= ~TX_INT;
      if ( x ) {
        mask |= TX_INT;
        if ( event & TRANSMIT_BUFFER_EMPTY )
          pending |= TX_INT;
      } else
        mask &= ~TX_INT;
      break;
    case 20:
      pending &= ~TIM_INT;
      if ( x )
        mask |= TIM_INT;
      else
        mask &= ~TIM_INT;
      event &= ~(TIMER_TIMEOUT | TIMER_OVERRUN);
      break;
    case 21:
      pending &= ~DSR_CTS_INT;
      if ( x )
        mask |= DSR_CTS_INT;
      else
        mask &= ~DSR_CTS_INT;
      event &= ~DSR_CTS_CHANGED;
      break;
    case 31:
      reset(nbr, clock);
      break;
  }
}
// 628648
//---------------------------------------------------------------------------

bool TMS9902::read(int offset)
{
  int ret = 0;

  if ( offset < 8 )
    ret = receive_buffer & (1 << (offset & 0x1f));
  else
    switch ( offset ) {
      case 9:
        ret = event & (PARITY_ERROR | OVERRUN_ERROR | FRAMING_ERROR);
        break;
      case 10:
        ret = event & PARITY_ERROR;
        break;
      case 11:
        ret = event & OVERRUN_ERROR;
        break;
      case 12:
        ret = event & FRAMING_ERROR;
        break;
      case 13:
        ret = event & FIRST_DATA_BIT;
        break;
      case 14:
        ret = event & START_BIT;
        break;
      case 15:
        ret = rxd;
        break;
      case 16:
        ret = pending & mask & RX_INT;
        break;
      case 17:
        ret = pending & mask & TX_INT;
        break;
      case 19:
        ret = pending & mask & TIM_INT;
        break;
      case 20:
        ret = pending & mask & DSR_CTS_INT;
        break;
      case 21:
        ret = event & RECEIVE_BUFFER_LOADED;
        break;
      case 22:
        ret = event & TRANSMIT_BUFFER_EMPTY;
        break;
      case 23:
        ret = event & TRANSMIT_SHIFT_REG_EMPTY;
        break;
      case 24:
        ret = event & TIMER_OVERRUN;
        break;
      case 25:
        ret = event & TIMER_TIMEOUT;
        break;
      case 26:
        ret = rts;
        break;
      case 27:
        ret = !dsr;
        break;
      case 28:
        ret = cts;
        sprintf(buffer, "*********** Reading CTS %02X", ret);
        DataWindow->AddMessage(buffer, 0xb0);
        break;
      case 29:
        ret = event & DSR_CTS_CHANGED;
        break;
      case 30:
        ret = (value & (LOAD_CONTROL | LOAD_INTERVAL | LOAD_RX_RATE | LOAD_TX_RATE)) | tx_break;
        break;
      case 31:
        ret = pending;
        break;
    }
  return ret != 0;
}
// 6289d8
//---------------------------------------------------------------------------

void TMS9902::receive(Byte data)
{
  event &= ~(PARITY_ERROR | FRAMING_ERROR | FIRST_DATA_BIT | START_BIT | OVERRUN_ERROR);
  if ( event & RECEIVE_BUFFER_LOADED )
    event |= OVERRUN_ERROR;
  receive_buffer = data;
  event |= RECEIVE_BUFFER_LOADED;
  if ( mask & RX_INT )
    pending |= RX_INT;
}
// 628bb0
//---------------------------------------------------------------------------

void TMS9902::reset(int Anbr, int Aclock)
{
  nbr = Anbr;
  clock = Aclock;
  value = LOAD_CONTROL | LOAD_INTERVAL | LOAD_RX_RATE | LOAD_TX_RATE;
  pending = 0;
  mask = 0;
  test_mode = 0;
  divider = 3;
  event = TRANSMIT_BUFFER_EMPTY;
  timer_interval = 0;
  timer = 0;
  prescaler = 0;
  timer_period = 0;
  rts = 0;
  rts_on = 0;
  cts = 1;
  tx_delay = 0;
  tx_break = 0;
  receive_buffer = 0;
  rx_buffer[0] = 0x76;
  rx_count = 0;
  loop_rts = false;
}
// 628bd0
//---------------------------------------------------------------------------

void TMS9902::tick(int cycles)
{
  if ( timer && timer_period ) {		// v20.1 hangs when no control word was written
    prescaler += cycles;
    while ( prescaler >= timer_period ) {
      prescaler -= timer_period;
      if ( !--timer ) {
        if ( event & TIMER_TIMEOUT )
          event |= TIMER_OVERRUN;
        event |= TIMER_TIMEOUT;
        if ( mask & TIM_INT )
          pending |= TIM_INT;
        timer = timer_interval;
      }
    }
  }
  if ( tx_delay > 0 ) {
    if ( tx_delay == tx_speed ) {
      if ( cts ) {
        tx_register = tx_char;
        event |= TRANSMIT_BUFFER_EMPTY;
        event &= ~TRANSMIT_SHIFT_REG_EMPTY;
        if ( mask & TX_INT )
          pending |= TX_INT;
        tx_delay--;
      }
    } else {
      tx_delay -= cycles;
      if ( tx_delay <= 0 ) {
        if ( OnTransmit )
          OnTransmit(tx_register);
        else {
          sprintf(buffer, "TMS9902 Tx(%d) %02x", nbr, tx_register);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        if ( event & TRANSMIT_BUFFER_EMPTY ) {
          event |= TRANSMIT_SHIFT_REG_EMPTY;
          if ( !rts_on ) {
            rts = 0;
            if ( loop_rts )
              cts = 0;
          }
        } else if ( rts )
          tx_delay = tx_speed;
      }
    }
  }
  if ( rx_delay > 0 )
    rx_delay -= cycles;
  if ( rx_count && rx_delay <= 0 ) {
    rx_count--;
    receive(*rx_ptr++);
    rx_delay = rx_speed;
    if ( !rx_count && OnReplySent )
      OnReplySent();
  }
}
// 628c34
//---------------------------------------------------------------------------

void TMS9902::TxReply(const void *data, Byte length)
{
  memcpy(rx_buffer, data, length);
  rx_ptr = rx_buffer;
  rx_count = length;
  rx_delay = rx_speed;
}
// 628d90
//---------------------------------------------------------------------------
