//
//
//	sec.cpp
//
//	(C) C.J.Wren 2003
//
//	Starpoint Electronic Counter
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "typedefs.h"
#include "diag.h"
#include "sec.h"
#include "shared.h"

static const char version[] = "02E";

//---------------------------------------------------------------------------

SEC::SEC()
{
  timeout = 2000000;
  fingerprint = 0x11010000;
  reset(0);
}
// 60f814
//---------------------------------------------------------------------------

void SEC::reset(Byte Aclk)
{
  clk = Aclk;
  clks = 0;
  ch = 0;
  pos = 0;
  status = 32;
  rx_clk = 0;
  rx_length = 0;
  rx_pos = 0;
  rx_data = 1;
  last_id = 0xff;
  bytes_left = 0;
  checksum = 0;
  SEC_ShowText = 0;
  SEC_ShowCounter = 1;
}
// 60f858
//---------------------------------------------------------------------------

void SEC::enable(Byte e)
{
  if ( e ) {
    if ( !enabled ) {
      enabled = true;
      rx_data = 0;
      sprintf(buffer, "SEC enabled");
      DataWindow->AddMessage(buffer, 0xb0);
    }
  } else {
    if ( enabled ) {
      sprintf(buffer, "SEC reset");
      DataWindow->AddMessage(buffer, 0xb0);
      rx_data = 1;
    }
    enabled = false;
    reset(clk);
  }
}
// 60f8a8
//---------------------------------------------------------------------------

void SEC::setdata(Byte d)
{
  data1 = d ? 1 : 0;
}
// 60f930
//---------------------------------------------------------------------------

Byte SEC::readdata(Byte bit)
{
  return rx_data << bit;
}
// 60f944
//---------------------------------------------------------------------------

// Falling clock. Returns true after the last bit of a received byte.

bool SEC::shift(void)
{
  clks++;
  if ( rx_length ) {
    rx_data = response[rx_pos] >> 7;
    response[rx_pos] <<= 1;
  }
  ch = (ch << 1) | data1;
  if ( clks == 8 ) {
    clks = 0;
    if ( !rx_length ) {
      do_char(ch);
      rx_pos = 0;
      return true;
    }
    rx_pos++;
    rx_length--;
  }
  return false;
}
//---------------------------------------------------------------------------

void SEC::write(Byte Adata, Byte Aclk, int now)
{
  data1 = Adata ? 1 : 0;
  Aclk = Aclk ? 1 : 0;

  if ( pos && now - last_clock > timeout ) {
    reset(0);
    sprintf(buffer, "SEC Timeout clk %d c %d", clk, Aclk);
    DataWindow->AddMessage(buffer, 0xb0);
    clk = 1;
  }
  if ( clk ^ Aclk ) {
    if ( !Aclk )
      shift();
    clk = Aclk;
  }
  last_clock = now;
}
// 60f94c
//---------------------------------------------------------------------------

void SEC::setclock(Byte c, int now)
{
  c = c ? 1 : 0;

  if ( pos && now - last_clock > timeout ) {
    sprintf(buffer, "SEC Timeout len %d clk %d c %d", pos, clk, c);
    DataWindow->AddMessage(buffer, 0xb0);
    reset(0);
    clk = 1;
  }
  if ( clk != c ) {
    if ( !c && shift() )
      ch = 0;
    clk = c;
  }
  last_clock = now;
}
// 60fa48
//---------------------------------------------------------------------------

void SEC::do_char(Byte x)
{
  if ( pos >= sizeof(command) ) {
    pos = 0;
    checksum = 0;
    bytes_left = 0;
    return;
  }
  command[pos] = x;
  if ( bytes_left ) {
    bytes_left--;
    if ( !bytes_left ) {
      Processcommand();
      checksum = 0;
      pos = 0;
      return;
    }
  }
  checksum += x;
  pos++;
  if ( !bytes_left && pos == 3 )
    bytes_left = x + 1;
}
// 60fb34
//---------------------------------------------------------------------------

// v20.1 does not check the counter number and writes over other variables

void SEC::AddToCounter(void)
{
  if ( meter < SEC_COUNTERS )
    SEC_Counters[meter] += value;
  Acknowledge();
  updated = true;
}
//---------------------------------------------------------------------------

void SEC::Processcommand(void)
{
  char valbuf[16];
  Byte val[4];
  int count;

  if ( command[pos] != checksum ) {
    sprintf(buffer, "SEC Bad Checksum %02x v %02x", checksum, command[pos]);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( last_id == command[1] ) {
    sprintf(buffer, "SEC Retransmitted msg %d %d", command[1], last_id);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  last_id = command[1];
  value = 0;

  switch ( command[0] ) {
    case 0x20: // Request Status
      Buildresponse(SEC_DATA, last_id, &status, 1);
      break;
    case 0x21: // Request Market Type
      Buildresponse(SEC_DATA, last_id, &market_type, 1);
      break;
    case 0x22: // Request Last Error
      Buildresponse(SEC_DATA, last_id, &last_error, 1);
      break;
    case 0x23: // Request Version
      Buildresponse(SEC_DATA, last_id, version, 3);
      break;
    case 0x24: // Request Counter Value
      sprintf(valbuf, "%07d0", command[3] < SEC_COUNTERS ? SEC_Counters[command[3]] : 0);
      for ( count = 0; count < 4; count++ )
        val[count] = ((valbuf[count * 2] - '0') << 4) | (Byte)(valbuf[1 + count * 2] - '0');
      Buildresponse(SEC_DATA, last_id, val, 4);
      break;
    case 0x25: // Request Last Command ID, followed by the next three variables
      Buildresponse(SEC_DATA, last_id, &last_id, 4);
      break;
    case 0x26: // Request Fingerprint
      Buildresponse(SEC_DATA, last_id, &fingerprint, 4);
      break;
    case 0x30: // Set Number of Counters
      nbr_of_counters = command[3];
      Acknowledge();
      break;
    case 0x31: // Set Market Type
      market_type = command[3];
      Acknowledge();
      break;
    case 0x32: // Set Counter Text
      meter = command[3];
      memcpy(valbuf, &command[4], 7);
      valbuf[7] = 0;
      Acknowledge();
      if ( meter < SEC_COUNTERS )
        strcpy(SEC_Strings[meter], valbuf);
      updated = true;
      break;
    case 0x40: // Show Text
      Acknowledge();
      updated = true;
      break;
    case 0x41: // Show Counter Value
      SEC_ShowCounter = command[3] + 1;
      SEC_ShowText = 0;
      Acknowledge();
      updated = true;
      break;
    case 0x42: // Show Counter Text
      SEC_ShowText = command[3] + 1;
      SEC_ShowCounter = 0;
      Acknowledge();
      updated = true;
      break;
    case 0x43: // Show Bit Pattern
    case 0x54: // Cycle Counter Display
    case 0x55: // Stop Cycle
    case 0x5c: // Self Test
      Acknowledge();
      break;
    case 0x50: // Counter Increment (Small)
      meter = command[3];
      value = command[4] & 0xf;
      AddToCounter();
      break;
    case 0x51: // Counter Increment (Medium)
      meter = command[3];
      value = command[4];
      AddToCounter();
      break;
    case 0x52: // Counter Increment (Large)
      meter = command[3];
      value = command[4] + 256 * command[5];
      AddToCounter();
      break;
    default:
      sprintf(buffer, "SEC unrecognised command %x", command[0]);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 60fbb4
//---------------------------------------------------------------------------

void SEC::Buildresponse(Byte code, Byte id, const void *data, Byte len)
{
  Byte csum = 0;
  int count;

  response[0] = code;
  response[1] = id;
  response[2] = len;
  if ( len )
    memcpy(&response[3], data, len);
  rx_length = 4 + len;
  for ( count = 0; count < 3 + len; count++ )
    csum += response[count];
  response[3 + len] = csum;
  rx_pos = 0;
  rx_clk = 0;
}
// 610084
//---------------------------------------------------------------------------
