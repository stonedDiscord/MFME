//
//
//	serialhopper.cpp
//
//	(C) C.J.Wren 2003
//
#include <classes.hpp>

#include <stdio.h>
#include "diag.h"
#include "serialhopper.h"

//#define LOG_ALPHA

#ifdef LOG_ALPHA
FILE *stream;
#endif

extern char buffer[];

SerialHopper::SerialHopper()
{
	reset();
}

void SerialHopper::reset(void)
{
    pos = 0;
    rx_length = 0;
    rx_pos = 0;
    address = 3;
    coins_remaining = 0;
    status = 0x80;
    enabled = false;
    bytes_left = 0;
    tx_delay = 0;
    payout_delay = 0;
}

void SerialHopper::tick(int cycles)
{
  if ( tx_delay ) {
    tx_delay--;
    if ( !tx_delay ) {
      if ( rx_length ) {
        data = true;
        txchar = response[rx_pos++];
        tx_delay = 800;
        rx_length--;
        sprintf(buffer, "SERHOP char %02x", txchar);
        DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      }
    }
  }
  if ( payout_delay > 0 ) {
    payout_delay -= cycles;
    if ( payout_delay <= 0 ) {
      sprintf(buffer, "SERHOP coin payed");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      coins_remaining--;
      if ( !coins_remaining )
        last_payout++;
      else
        payout_delay += 400000;
    }
  }
}

void SerialHopper::dochar(Byte x)
{
//  sprintf(buffer, "SEC %02x", x);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  command[pos++] = x;
  if ( bytes_left ) {
    bytes_left--;
    if ( !bytes_left ) {
      pos--;
      Processcommand();
      pos = 0;
    }
  }
  if ( pos == 2 )
    bytes_left = x + 3;
}

void SerialHopper::Processcommand(void)
{
Byte csum = 0;
Byte valbuf[10];
Byte val[4];

  if ( command[0] != address )
    return;

  for ( int i = 0; i < pos; i++ )
    csum += command[i];
  if ( (csum + command[pos]) != 0x100 ) {
    sprintf(buffer, "SERHOP Bad Checksum %02x v %02x", csum, command[pos]);
    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
  switch ( command[3] ) {
    case 0x01: // Reset
      sprintf(buffer, "SERHOP Reset");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      BuildResponse( ccACK, 0, NULL);
      break;
    case 0xa3: // Test Hopper
      sprintf(buffer, "SERHOP Test Hopper");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      BuildResponse( ccACK, 1, &status);
      break;
    case 0xa4: // Enable Hopper
      sprintf(buffer, "SERHOP Enable Hopper");
      enabled = command[4] == 0xa5 ? 1 : 0;
      status = (status & 0x7f) | ((1 - enabled) << 7);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      BuildResponse( ccACK, 0, NULL);
      break;
    case 0xa6: // Hopper Status
      sprintf(buffer, "SERHOP Hopper Status");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      valbuf[0] = event_counter;
      valbuf[1] = coins_remaining;
      valbuf[2] = last_payout;
      valbuf[3] = 0;
      BuildResponse( ccACK, 4, valbuf);
      break;
    case 0xa7: // Dispense Coins
      sprintf(buffer, "SERHOP Dispense Coins");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      if ( event_counter == 0xff )
        event_counter = 0;
      event_counter++;
      BuildResponse( ccACK, 1, &event_counter);
      coins_remaining = 1;
      last_payout = 0;
      payout_delay = 400000;
      break;
    case 0xac: // Emergency Stop
      sprintf(buffer, "SERHOP Emergency Stop");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      BuildResponse( ccACK, 1, &coins_remaining);
      break;
    case 0xf2: // Address Clash
      sprintf(buffer, "SERHOP Address Clash");
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
      BuildResponse( ccACK, 1, &address);
      break;
    default:
      sprintf(buffer, "SERHOP Unknown command %02x", command[3]);
      DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  }
}

void SerialHopper::BuildResponse(Byte code, Byte len, Byte *data)
{
Byte csum = 0;
char *p = buffer;

  response[0] = 1; // Destination address
  response[1] = len;
  response[2] = address;
  response[3] = code;
  if ( len )
    memcpy( &response[4], data, len);
  for ( int i = 0; i < 4 + len; i++ )
    csum += response[i];
  response[4+len] = 0x100 - (csum % 0x100);
  rx_pos = 0;
  rx_length = 5 + len;
  tx_delay = 800;
  p += sprintf(p,"SERHOP Response");
  for ( int i = 0; i < rx_length; i++ )
    p += sprintf(p," %02x", response[i]);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

void __fastcall SerialHopper::SaveToStream(Byte *&ptr)
{
/*  ptr->WriteBuffer(&clk, 1);
  ptr->WriteBuffer(&ch_pos, 1);
  ptr->WriteBuffer(&ch, 1);
  ptr->WriteBuffer(&clks, 1);
  ptr->WriteBuffer(&nbr_digits, 1);
  ptr->WriteBuffer(&chs, 32);
  ptr->WriteBuffer(&reversed, 1);
  ptr->WriteBuffer(&enabled, 1);
  ptr->WriteBuffer(&display, 33);
  ptr->WriteBuffer(&intensity, 1); */
}
void __fastcall SerialHopper::LoadFromStream(Byte *&ptr)
{
/*  ptr->ReadBuffer(&clk, 1);
  ptr->ReadBuffer(&ch_pos, 1);
  ptr->ReadBuffer(&ch, 1);
  ptr->ReadBuffer(&clks, 1);
  ptr->ReadBuffer(&nbr_digits, 1);
  ptr->ReadBuffer(&chs, 32);
  ptr->ReadBuffer(&reversed, 1);
  ptr->ReadBuffer(&enabled, 1);
  ptr->ReadBuffer(&display, 33);
  ptr->ReadBuffer(&intensity, 1); */
}

