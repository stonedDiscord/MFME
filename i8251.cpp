//---------------------------------------------------------------------------
//	i8251.cpp
//
//	Intel 8251 USART
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "i8251.h"
#include "Diag.h"
#include "shared.h"

#define BAUD_CLOCK	2457600
#define BAUD_SELECT	3				// jumper on the board

enum { MODE, SYNC1, SYNC2, COMMAND };	// expects

static const int clock_factor[4] = { 0, 1, 16, 64 };							// a9ae50
static const int divisors[8] = { 16, 32, 64, 128, 256, 512, 1024, 2048 };		// a9ae60
//---------------------------------------------------------------------------

void i8251::reset(int Aclock)
{
  expects = MODE;
  command = 0;
  rx_timer = 0;
  tx_timer = 0;
  status = 0;
  changed = 0;
  unk26 = 0;
  sent = false;
  queue_in = 0;
  queue_out = 0;
  tx_enable = false;
  rx_enable = false;
  clock = Aclock;
}
// 52eea0
//---------------------------------------------------------------------------

void i8251::write(Byte address, Byte value)
{
  if ( !(address & 1) ) {
    if ( status & USART_TXRDY ) {
      tx_data = value;
      status &= (Byte)~(USART_TXRDY | USART_TXEMPTY);
    }
    else {
      sprintf(buffer, "Uart char lost!!");
      DataWindow->AddMessage(buffer, 0xb0);
    }
    return;
  }

  switch ( expects ) {
    case MODE :
      mode = value;
      if ( value & 3 ) {
        async = true;
        expects = COMMAND;
        factor = (Byte)clock_factor[mode & 3];
        bits = (Byte)(((mode >> 6) & 1) + (mode >> 7) + ((mode & 0x10) >> 4) + ((mode & 0x0c) >> 2) + 6);
        baud = BAUD_CLOCK / factor / divisors[BAUD_SELECT];
        char_time = clock / baud * bits;
      }
      else {
        async = false;
        expects = SYNC1;
      }
      break;
    case SYNC1 :
      sync1 = value;
      expects = (Byte)((mode & 0x80) ? COMMAND : SYNC2);
      break;
    case SYNC2 :
      sync2 = value;
      expects = COMMAND;
      break;
    case COMMAND :
      changed = (Byte)(command ^ value);
      if ( changed & 1 )
        tx_enable = (value & 1) != 0;
      if ( changed & 4 )
        rx_enable = (value & 4) != 0;
      if ( changed & value & 0x10 )
        status &= 0xc7;							// error flags
      command = value;
      if ( value & 0x40 )
        reset(clock);
      else if ( tx_timer == 0 && (command & 1) )
        status |= USART_TXRDY;
      else if ( !(command & 1) )
        status &= (Byte)~USART_TXRDY;
      break;
  }
}
// 52eed4
//---------------------------------------------------------------------------

Byte i8251::read(Byte address)
{
  if ( address & 1 )
    return status;
  status &= (Byte)~USART_RXRDY;
  return rx_data;
}
// 52f078
//---------------------------------------------------------------------------

void i8251::set_dsr(void)
{
  status |= USART_DSR;
}
// 52f08c
//---------------------------------------------------------------------------

Byte i8251::get_status(void)
{
  return status;
}
// 52f094
//---------------------------------------------------------------------------

void i8251::receive(Byte value)
{
  if ( !rx_enable )
    return;
  queue[queue_in++] = value;
  queue_in &= sizeof(queue) - 1;
  if ( rx_timer == 0 )
    rx_timer = char_time;
  DataWindow->AddMessage(0xb0, "UART Rx %02x", value);
}
// 52f098
//---------------------------------------------------------------------------

void i8251::tick(int cycles)
{
  if ( tx_timer > 0 ) {
    tx_timer -= cycles;
    if ( tx_timer <= 0 ) {
      tx_timer = 0;
      if ( command & status & 1 )
        status |= USART_TXEMPTY;
      sent = true;
    }
  }
  else if ( tx_enable && !(status & USART_TXRDY) ) {
    tx_timer = char_time;
    sent_data = tx_data;
    status |= USART_TXRDY;
  }

  if ( rx_timer > 0 ) {
    rx_timer -= cycles;
    if ( rx_timer <= 0 ) {
      if ( status & USART_RXRDY )
        status |= USART_OVERRUN;
      status |= USART_RXRDY;
      rx_data = queue[queue_out++];
      queue_out &= sizeof(queue) - 1;
      if ( queue_out == queue_in ) {
        rx_timer = 0;
        status &= (Byte)~USART_DSR;
      }
      else
        rx_timer += char_time;
    }
  }
}
// 52f0e0
//---------------------------------------------------------------------------

i8251::i8251()
{
  reset(0);
}
// 52f174
//---------------------------------------------------------------------------
