//---------------------------------------------------------------------------
//	ssp.cpp
//
//	Note acceptor with the SSP protocol (Innovative Technology NV series)
//	Addresses in comments refer to MFME v20.1.
//
//	A message is STX, sequence bit and address, length, data, CRC. An STX in
//	the data is sent twice.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "ssp.h"
#include "diag.h"

#define SSP_STX				0x7f
#define SSP_WINDOW			0xd0	// messages in the data window

// Commands
#define SSP_RESET			0x01
#define SSP_SET_INHIBITS	0x02
#define SSP_DISPLAY_ON		0x03
#define SSP_DISPLAY_OFF		0x04
#define SSP_SETUP			0x05
#define SSP_HOST_PROTOCOL	0x06
#define SSP_POLL			0x07
#define SSP_REJECT_NOTE		0x08
#define SSP_DISABLE			0x09
#define SSP_ENABLE			0x0a
#define SSP_GET_SERIAL		0x0c
#define SSP_SYNC			0x11
#define SSP_LAST_REJECT		0x17

// Replies and events
#define SSP_OK				0xf0
#define SSP_SLAVE_RESET		0xf1
#define SSP_UNKNOWN			0xf2
#define SSP_DISABLED		0xe8
#define SSP_NOTE_STACKED	0xeb
#define SSP_NOTE_REJECTED	0xec
#define SSP_REJECTING		0xed
#define SSP_CREDIT			0xee
#define SSP_READ			0xef
#define SSP_STACKING		0xcc

// Firmware 0110, GBP, 3 channels of 5, 10 and 20 pounds	// ae5564
static const Byte setup[46] = {
  0x00, '0', '1', '1', '0', 'G', 'B', 'P', 0x00, 0x00, 0x01, 3, 5, 10, 20, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2
};
//---------------------------------------------------------------------------

ssp::ssp()
{
  unk00 = 0;
  length = 0;
  reply_length = 0;
  channel = 0;
  reset();
  unk174 = 0;
  OnTransmit = NULL;
}
// 61ac54
//---------------------------------------------------------------------------

void ssp::reset(void)
{
  count = 0;
  length = 0;
  address = 0;
  last_time = 0;
  stuffed = false;
  crc_error = false;
  last_sequence = 1;
  serial = 0x78563412;
  was_reset = true;
  enabled = false;
  display_on = false;
  inhibits = 0;
  reject_code = 0x10;
  inserted = false;
  changed = true;
  state = SSP_IDLE;
  memset(msg, 0, sizeof(msg));
}
// 61ac90
//---------------------------------------------------------------------------

void ssp::receive(Byte ch, int now)
{
  if ( ch == SSP_STX && count ) {
    if ( !stuffed ) {
      stuffed = true;
      return;
    }
    stuffed = false;
  }
  if ( stuffed ) {				// a single STX: another message starts
    count = 0;
    stuffed = false;
  }
  switch ( count ) {
    case 0:
      if ( ch == SSP_STX ) {
        msg[count++] = ch;
        clear_crc();
      }
      break;
    case 1:
      sequence = ch >> 7;
      msg_address = ch & 0x7f;
      msg[count++] = ch;
      add_crc(ch);
      break;
    case 2:
      length = ch + 2;
      msg[count++] = ch;
      add_crc(ch);
      break;
    default:
      msg[count++] = ch;
      if ( length > 2 )
        add_crc(ch);
      else if ( ch != crc[length == 2 ? 0 : 1] )
        crc_error = true;
      length--;
      if ( !length ) {
        if ( msg_address == address && !crc_error )
          process();
        count = 0;
        crc_error = false;
      }
      break;
  }
  last_time = now;
}
// 61ad18
//---------------------------------------------------------------------------

void ssp::log(const char *text, const Byte *data, int size)
{
  char line[800], *ptr = line;

  ptr += sprintf(ptr, text);
  while ( size-- > 0 )
    ptr += sprintf(ptr, " %02X", *data++);
  DataWindow->AddMessage(line, SSP_WINDOW);
}
//---------------------------------------------------------------------------

void ssp::process(void)
{
  if ( DataWindow->Filter & 8 )
    log("<- SSP ", msg, count);
  if ( sequence == last_sequence && msg[3] != SSP_SYNC ) {
    length = reply_length;
    if ( OnTransmit )
      OnTransmit(reply, reply_length);
    log("-> SSP ", reply, length);
    return;
  }
  last_sequence = sequence;
  switch ( msg[3] ) {
    case SSP_RESET:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Reset");
      was_reset = true;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_SET_INHIBITS:
      inhibits = msg[4] | (msg[5] << 8);
      DataWindow->AddMessage(SSP_WINDOW, "SSP Set Inhibits %04x", inhibits);
      changed = true;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_DISPLAY_ON:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Display On");
      changed = true;
      display_on = true;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_DISPLAY_OFF:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Display Off");
      changed = true;
      display_on = false;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_SETUP:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Set-up Request");
      send(SSP_OK, sizeof(setup), setup);
      break;
    case SSP_HOST_PROTOCOL:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Host Protocol Version");
      send(SSP_OK, 0, NULL);
      break;
    case SSP_POLL:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Poll");
      poll();
      break;
    case SSP_REJECT_NOTE:		// no reply when there is nothing to reject
      DataWindow->AddMessage(SSP_WINDOW, "SSP Reject");
      if ( state == SSP_ACCEPT ) {
        state = SSP_REJECT;
        send(SSP_OK, 0, NULL);
      }
      break;
    case SSP_DISABLE:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Disable");
      enabled = false;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_ENABLE:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Enable");
      enabled = true;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_GET_SERIAL:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Get Serial Number");
      send(SSP_OK, sizeof(serial), &serial);
      break;
    case SSP_SYNC:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Sync");
      last_sequence = 1;
      send(SSP_OK, 0, NULL);
      break;
    case SSP_LAST_REJECT:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Last Reject Code");
      send(SSP_OK, 1, &reject_code);
      break;
    default:
      DataWindow->AddMessage(SSP_WINDOW, "SSP Unrecognised Command %02x len %d", msg[3], count);
      send(SSP_UNKNOWN, 0, NULL);
      break;
  }
}
// 61aea4
//---------------------------------------------------------------------------

// Part of 61aea4

void ssp::poll(void)
{
  int size = 0;

  if ( was_reset ) {
    events[size++] = SSP_SLAVE_RESET;
    was_reset = false;
  }
  if ( !enabled )
    events[size++] = SSP_DISABLED;
  switch ( state ) {
    case SSP_ACCEPT:
      events[size++] = SSP_CREDIT;
      events[size++] = channel;
      events[size++] = SSP_STACKING;
      reject_code = 0;
      state = SSP_STACKED;
      break;
    case SSP_STACKED:
      events[size++] = SSP_NOTE_STACKED;
      state = SSP_IDLE;
      break;
    case SSP_REJECT:
      events[size++] = SSP_REJECTING;
      state = SSP_REJECTED;
      break;
    case SSP_REJECTED:
      events[size++] = SSP_NOTE_REJECTED;
      events[size++] = SSP_DISABLED;
      state = SSP_IDLE;
      break;
    case 6:						// never set
      events[size++] = SSP_DISABLED;
      state = SSP_IDLE;
      break;
  }
  if ( inserted ) {
    events[size++] = SSP_READ;
    events[size++] = channel;
    if ( (1 << (channel - 1)) & inhibits )
      state = SSP_ACCEPT;
    else
      state = SSP_REJECT;
    inserted = false;
  }
  send(SSP_OK, size, events);
}
//---------------------------------------------------------------------------

void ssp::send(Byte code, Byte size, const void *data)
{
  Byte *ptr = reply;
  int i;

  *ptr++ = SSP_STX;
  *ptr++ = (sequence << 7) | msg_address;
  *ptr++ = size + 1;
  *ptr++ = code;
  if ( data ) {
    memcpy(ptr, data, size);
    ptr += size;
  }
  clear_crc();
  length = size + 4;
  for ( i = 1; i < length; i++ )
    add_crc(reply[i]);
  *ptr++ = crc[0];
  *ptr++ = crc[1];
  length += 2;
  reply_length = length;
  log("-> SSP ", reply, length);
  if ( OnTransmit )
    OnTransmit(reply, length);
}
// 61b4b0
//---------------------------------------------------------------------------

// A note in the coin codes of the layout: 80 = 5, 40 = 10 and 20 = 20 pounds

void ssp::insert(Byte value)
{
  int nbr;

  switch ( value ) {
    case 0x20:
      nbr = 2;
      break;
    case 0x40:
      nbr = 1;
      break;
    case 0x80:
      nbr = 0;
      break;
    default:
      return;
  }
  if ( state == SSP_IDLE ) {
    inserted = true;
    channel = nbr + 1;
  }
}
// 61b5e8
//---------------------------------------------------------------------------

// CRC-16 with the polynomial 8005, v20.1 has a table at ae5594

void ssp::add_crc(Byte ch)
{
  Word value = (crc[1] ^ ch) << 8;
  int i;

  for ( i = 0; i < 8; i++ )
    value = value & 0x8000 ? (value << 1) ^ 0x8005 : value << 1;
  crc[1] = (value >> 8) ^ crc[0];
  crc[0] = value;
}
// 61b624
//---------------------------------------------------------------------------
