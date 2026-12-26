//
//
//	datapak.cpp
//
//	Datapak protocol
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "typedefs.h"
#include "datapak.h"
#include "shared.h"
#include "diag.h"

#define LOG_DATAPAK 2           // bit in DataWindow->Filter
#define REPLY_DELAY 50000       // cycles between two bytes

// Single byte messages
static const char *const messages[0x60] = {		// a557c8
  /* 00 */ NULL,
  /* 01 */ NULL,
  /* 02 */ NULL,
  /* 03 */ NULL,
  /* 04 */ NULL,
  /* 05 */ NULL,
  /* 06 */ NULL,
  /* 07 */ "Idle",
  /* 08 */ "£1 Change",
  /* 09 */ NULL,
  /* 0a */ NULL,
  /* 0b */ NULL,
  /* 0c */ NULL,
  /* 0d */ NULL,
  /* 0e */ NULL,
  /* 0f */ NULL,
  /* 10 */ "User Defined",
  /* 11 */ "User Defined",
  /* 12 */ "User Defined",
  /* 13 */ "User Defined",
  /* 14 */ "User Defined",
  /* 15 */ "User Defined",
  /* 16 */ "User Defined",
  /* 17 */ "User Defined",
  /* 18 */ "User Defined",
  /* 19 */ "User Defined",
  /* 1a */ "User Defined",
  /* 1b */ "User Defined",
  /* 1c */ "User Defined",
  /* 1d */ "User Defined",
  /* 1e */ "User Defined",
  /* 1f */ "User Defined",
  /* 20 */ "Token To Float",
  /* 21 */ "10p To Float",
  /* 22 */ "20p To Float",
  /* 23 */ "50p To Float",
  /* 24 */ "£1 To Float",
  /* 25 */ "£2 To Float",
  /* 26 */ "£5 To Float",
  /* 27 */ "£20 Cash In",
  /* 28 */ "£50 Cash In",
  /* 29 */ "2p Cash In",
  /* 2a */ "2p Cash Out",
  /* 2b */ "Cash Door Open",
  /* 2c */ "Cash Door Closed",
  /* 2d */ "Service Door Open",
  /* 2e */ "Service Door Closed",
  /* 2f */ "VTP",
  /* 30 */ "5p Cash In",
  /* 31 */ "10p Cash In",
  /* 32 */ "20p Cash In",
  /* 33 */ "50p Cash In",
  /* 34 */ "£1 Cash In",
  /* 35 */ "£2 Cash In",
  /* 36 */ "£5 Cash In",
  /* 37 */ "£10 Cash In",
  /* 38 */ "5p Token In",
  /* 39 */ "10p Token In",
  /* 3a */ "20p Token In",
  /* 3b */ "50p Token In",
  /* 3c */ "£1 Token In",
  /* 3d */ "£2 Token In",
  /* 3e */ "£10 Token In",
  /* 3f */ "£5 Token In",
  /* 40 */ "5p Cash Out",
  /* 41 */ "10p Cash Out",
  /* 42 */ "20p Cash Out",
  /* 43 */ "50p Cash Out",
  /* 44 */ "£1 Cash Out",
  /* 45 */ "£2 Cash Out",
  /* 46 */ "£5 Cash Out",
  /* 47 */ "£10 Cash Out",
  /* 48 */ "5p Token Out",
  /* 49 */ "10p Token Out",
  /* 4a */ "20p Token Out",
  /* 4b */ "50p Token Out",
  /* 4c */ "£1 Token Out",
  /* 4d */ "£2 Token Out",
  /* 4e */ "£5 Token Out",
  /* 4f */ "£10 Token Out",
  /* 50 */ "10p Cash Refill",
  /* 51 */ "20p Cash Refill",
  /* 52 */ "50p Cash Refill",
  /* 53 */ "£1 Cash Refill",
  /* 54 */ "£2 Cash Refill",
  /* 55 */ "£5 Cash Refill",
  /* 56 */ "£10 Cash Refill",
  /* 57 */ "5p Token Refill",
  /* 58 */ "10p Token Refill",
  /* 59 */ "20p Token Refill",
  /* 5a */ "50p Token Refill",
  /* 5b */ "£1 Token Refill",
  /* 5c */ "£2 Token Refill",
  /* 5d */ "£5 Token Refill",
  /* 5e */ "£10 Token Refill",
  /* 5f */ NULL,
};
//---------------------------------------------------------------------------

datapak::datapak()
{
  reset();
  OnTransmit = NULL;
  OnMessage = NULL;
}
// 42f0d8
//---------------------------------------------------------------------------

void datapak::reset(void)
{
  count = 0;
  checksum = 0;
  reply_length = 0;
  reply_pos = 0;
  unk118 = 0x28;
  unk117 = 0;
  timer = 0;
  last_time = 0;
  idle = true;
  replied = false;
  memset(msg, 0, sizeof msg);
  unk11c = 0;
  unk120 = 0;
}
// 42f124
//---------------------------------------------------------------------------

void datapak::set_clock(unsigned int clock)
{
  timeout = clock / 40;
}
// 42f194
//---------------------------------------------------------------------------

void datapak::tick(int cycles)
{
  if ( !timer )
    return;
  timer -= cycles;
  if ( timer > 0 )
    return;
  if ( reply_length ) {
    ready = true;
    out_data = reply[reply_pos++];
    if ( OnTransmit ) {
      OnTransmit(out_data);
      ready = false;
    }
    timer = delay;
    reply_length--;
  } else {
    timer = 0;
    idle = true;
  }
}
// 42f1ac
//---------------------------------------------------------------------------

void datapak::receive(Byte ch, int time)
{
  if ( count && (unsigned int)(time - last_time) > timeout ) {
    DataWindow->AddMessage(0xc0, "Timeout %d len %d", time - last_time, count);
    if ( DataWindow->Filter & LOG_DATAPAK ) {
      char *ptr = buffer + sprintf(buffer, "<- DataPak ");
      for ( int i = 0; i < count; i++ )
        ptr += sprintf(ptr, " %02X", msg[i]);
      DataWindow->AddMessage(0xc0, buffer);
    }
    count = 0;
    checksum = 0;
  }
  if ( !count )
    command = ch & 0x7f;
  msg[count++] = ch;
  if ( !ch && count == 1 ) {
    count = 0;
    checksum = 0;
  } else if ( count == 2 && command < 0x60 ) {
    process();
    count = 0;
    checksum = 0;
  } else if ( count && command >= 0x60 && command <= 0x7f && count == msg[1] + 3 ) {
    process();
    count = 0;
    checksum = 0;
  } else
    checksum += ch;
  last_time = time;
}
// 42f238
//---------------------------------------------------------------------------

// Decodes a complete message for the data window and acknowledges it
void datapak::process(void)
{
  int i;
  char *ptr;
  bool log = DataWindow->Filter & LOG_DATAPAK;

  if ( log ) {
    ptr = buffer + sprintf(buffer, "<- DataPak ");
    for ( i = 0; i < count - 1; i++ )
      ptr += sprintf(ptr, " %02X", msg[i]);
    sprintf(ptr, " cksum %02X", msg[i]);
    DataWindow->AddMessage(0xc0, buffer);
  }
  if ( msg[count - 1] != checksum ) {
    if ( log )
      DataWindow->AddMessage(0xc0, "Datapak Bad Checksum command %02x", msg[0]);
    replied = false;
    return;
  }
  if ( !(msg[0] & 0x80) || !replied ) {
    Byte cmd = msg[0] & 0x7f;
    if ( cmd < 0x60 ) {
      if ( log ) {
        if ( messages[cmd] )
          DataWindow->AddMessage(0xc0, messages[cmd]);
        else
          DataWindow->AddMessage(0xc0, "Datapak Unrecognised Command %02x len %d", msg[0], count);
      }
    } else if ( cmd < 0x70 ) {
      if ( log )
        log_header();
    } else {
      if ( OnMessage ) {
        reply_length = OnMessage(msg, count, reply);
        if ( reply_length ) {
          reply_pos = 0;
          delay = REPLY_DELAY;
          timer = REPLY_DELAY;
          log_reply();
          replied = true;
          return;
        }
      }
      DataWindow->AddMessage(0xc0, "Datapak Unrecognised Command %02x len %d", msg[0], count);
    }
  }
  send(6, 0, NULL);
}
// 42f3e0
//---------------------------------------------------------------------------

void datapak::log_header(void)
{
  int i, value;
  Byte length, *data;
  char *ptr;

  switch ( msg[0] & 0x7f ) {
    case 0x60:
      ptr = buffer + sprintf(buffer, "Machine Code manufacturer id=%c%c%c protocol=%c machine id=",
                             msg[2], msg[3], msg[4], msg[5]);
      for ( i = 6; i < count - 1; i++ )
        *ptr++ = msg[i];
      *ptr = 0;
      DataWindow->AddMessage(0xc0, "%s", buffer);	// v20.1 uses the text of the machine as format
      break;
    case 0x61:
      DataWindow->AddMessage(0xc0, "Tube Levels ");
      data = &msg[1];
      for ( length = msg[1]; length > 2; length -= 3 ) {
        value = (data[2] << 8) | data[3];
        switch ( data[1] ) {
          case 0x40:
            sprintf(buffer, "- 5p %d", value);
            break;
          case 0x41:
            sprintf(buffer, "- 10p %d", value);
            break;
          case 0x42:
            sprintf(buffer, "- 20p %d", value);
            break;
          case 0x43:
            sprintf(buffer, "- 50p %d", value);
            break;
          case 0x44:
            sprintf(buffer, "- £1 %d", value);
            break;
          case 0x45:
            sprintf(buffer, "- £2 %d", value);
            break;
          case 0x46:
            sprintf(buffer, "- £5 %d", value);
            break;
          case 0x47:
            sprintf(buffer, "- £10 %d", value);
            break;
          case 0x4a:
            sprintf(buffer, "- 20p Tok %d", value);
            break;
          default:
            sprintf(buffer, "- %d %d", data[1], value);
            break;
        }
        data += 3;
        DataWindow->AddMessage(0xc0, buffer);
      }
      break;
    case 0x62:
      DataWindow->AddMessage(0xc0, "Secondary Machine Code version=%c%c%c cash/token=%c percentage=%c%c%c machine type=%c stake=%dp coin system=%c",
                             msg[2], msg[3], msg[4], msg[5], msg[6], msg[7], msg[8], msg[9], msg[10], msg[11]);
      break;
    case 0x63:
    case 0x64:
      ptr = buffer + sprintf(buffer, "Fault/Status %02x %02x - ", msg[2], msg[3]);
      for ( i = 0; i < msg[1] - 2; i++ )
        ptr += sprintf(ptr, "%c", msg[4 + i]);
      DataWindow->AddMessage(0xc0, "%s", buffer);
      break;
    case 0x65:
      ptr = buffer + sprintf(buffer, "Manufacturer Msg");
      for ( i = 0; i < msg[1]; i++ )
        ptr += sprintf(ptr, " %02x", msg[2 + i]);
      DataWindow->AddMessage(0xc0, buffer);
      break;
    case 0x66:
      DataWindow->AddMessage(0xc0, "Parameter Request Msg %02x", msg[2]);
      switch ( msg[2] ) {
        case 0x01:
          DataWindow->AddMessage(0xc0, "Target Percentage");
          break;
        case 0x02:
          DataWindow->AddMessage(0xc0, "Target Token Percentage");
          break;
        case 0x03:
          DataWindow->AddMessage(0xc0, "Volume Setting");
          break;
        case 0x04:
          DataWindow->AddMessage(0xc0, "Maximum Prize");
          break;
        case 0x05:
          DataWindow->AddMessage(0xc0, "Price of Play");
          break;
        case 0x06:
          DataWindow->AddMessage(0xc0, "Arcade/Single Site Version");
          break;
        case 0x07:
          DataWindow->AddMessage(0xc0, "Single Coin Entry Option");
          break;
        case 0x08:
          DataWindow->AddMessage(0xc0, "Attract Mode Options");
          break;
        case 0x09:
          DataWindow->AddMessage(0xc0, "Set Machine Mode");
          break;
        case 0x0a:
          DataWindow->AddMessage(0xc0, "Cash Float Diversion Level");
          break;
        case 0x0b:
          DataWindow->AddMessage(0xc0, "Bank Options");
          break;
        case 0x0c:
          DataWindow->AddMessage(0xc0, "Maximum Bank Value");
          break;
        case 0x0d:
          DataWindow->AddMessage(0xc0, "Maximum Credit Limit");
          break;
        case 0x0e:
          DataWindow->AddMessage(0xc0, "Time/Data");
          break;
        case 0x0f:
          DataWindow->AddMessage(0xc0, "Request Output of Parameter Settings");
          break;
        case 0x23:
          DataWindow->AddMessage(0xc0, "Coin Inhibit");
          break;
        case 0x24:
          DataWindow->AddMessage(0xc0, "Note Inhibit");
          break;
        case 0x9e:
          DataWindow->AddMessage(0xc0, "Gateway");
          break;
        case 0x9f:
          DataWindow->AddMessage(0xc0, "Machine Settings");
          break;
      }
      break;
    case 0x67:
      DataWindow->AddMessage(0xc0, "Parameter Report Msg %02x", msg[2]);
      if ( msg[2] == 0x9f ) {
        DataWindow->AddMessage(0xc0, "Dataport Version %c Revision %c", msg[3], msg[4]);
        if ( msg[1] == 7 )
          DataWindow->AddMessage(0xc0, "Settings Max Baud1 %c Max Baud2 %c", msg[5], msg[6]);
      }
      break;
    case 0x68:
      DataWindow->AddMessage(0xc0, "Multi-Stake Multi-Game Msg %02x", msg[2]);
      break;
    case 0x69:
      DataWindow->AddMessage(0xc0, "Cashless Source Msg %02x", msg[2]);
      break;
    default:
      DataWindow->AddMessage(0xc0, "Reserved Msg %02x", msg[2]);
      break;
  }
}
//---------------------------------------------------------------------------

void datapak::log_reply(void)
{
  char *ptr = buffer + sprintf(buffer, "-> DataPak ");

  for ( int i = 0; i < reply_length; i++ )
    ptr += sprintf(ptr, " %02X", reply[i]);
  DataWindow->AddMessage(0xc0, buffer);
}
//---------------------------------------------------------------------------

void datapak::send(Byte cmd, Byte length, Byte *data)
{
  idle = false;
  reply_length = 1;
  reply[0] = cmd;
  if ( length && data ) {
    reply[1] = length;
    memcpy(&reply[2], data, length);
    reply_length += length + 1;
  }
  reply_pos = 0;
  delay = REPLY_DELAY;
  timer = REPLY_DELAY;
  log_reply();
  replied = true;
}
// 42fe18
//---------------------------------------------------------------------------
