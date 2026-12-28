//
//
//	pic.cpp
//
//	(C) C.J.Wren 2001
//
//	MPU5 security PIC. PICType 0 is the simple one that only sends the keys,
//	1 and 2 are the ones that answer commands.
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <time.h>
#include "typedefs.h"
#include "diag.h"
#include "pic.h"
#include "shared.h"

static const Byte rev[16] = {
  0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15
};
// ae31fc
//---------------------------------------------------------------------------

pic_module::pic_module()
{
  memset(ram, 0, sizeof(ram));
  time_offset = 0x83aa7e80;
  last_clock = 0;
}
// 5d3504
//---------------------------------------------------------------------------

void pic_module::set_key_map(void)
{
  key_map[0] = (key_map[0] & 0xf8) | STkey;
  key_map[1] = rev[DIP2 >> 4];
  key_map[2] = rev[DIP2 & 0x0f];
  key_map[3] = rev[PCkey];
  key_map[4] = JPkey;
  ptr = key_map;
  in = *ptr;
}
//---------------------------------------------------------------------------

void pic_module::reset(void)
{
  clock = 1;
  bit = 0;
  clocks = 0;
  data = 0;
  start = true;
  bytes_left = 0;
  reply[0] = 0;
  set_key_map();
  started = false;
  finished = true;
  changed = false;
  old_DIP2 = DIP2;
  old_PCkey = PCkey;
  old_STkey = STkey;
  old_JPkey = JPkey;
  code_reads = 0;
  timed_out = false;
}
// 5d3544
//---------------------------------------------------------------------------

void pic_module::write(int offset, int value, int now)
{
  if ( value > 1 )
    value = 1;

  switch ( offset ) {
    case 0xd4:
    case 0xd5:
      if ( clock ) {
        start = true;
        started = true;
        finished = false;
        if ( DataWindow->Filter & 4 ) {
          sprintf(buffer, "\r\nPIC Start");
          DataWindow->AddMessage(buffer, 0xa0);
        }
        if ( PICType ) {
          bytes_left = 0;
          reply[0] = (STkey << 4) | JPkey | ((key_map[0] & 8) ? 0x80 : 0);
          ptr = reply;
          data = 0;
          clocks = 0;
          in = *ptr;
        } else
          set_key_map();
      }
      bit = value & 1;
      break;
    case 0xd6:
    case 0xd7:
      if ( clock != value ) {
        last_clock = now;
        timed_out = false;
      }
      if ( value == 0 && clock && !start ) {
        data = (data << 1) + bit;
        in <<= 1;
        if ( ++clocks == 8 ) {
          if ( DataWindow->Filter & 4 ) {
            sprintf(buffer, "PIC data -> %02x", data);
            DataWindow->AddMessage(buffer, 0xa0);
            sprintf(buffer, "PIC data <- %02x", *ptr);
            DataWindow->AddMessage(buffer, 0xa0);
          }
          if ( PICType )
            receive(data);
          else
            ptr++;
          data = 0;
          clocks = 0;
          in = *ptr;
        }
      } else if ( value && !clock ) {
        if ( finished && started ) {
          started = false;
          if ( DataWindow->Filter & 4 ) {
            sprintf(buffer, "PIC finished");
            DataWindow->AddMessage(buffer, 0xa0);
          }
          release(false);
        }
        in_bit = (in & 0x80) >> 7;
      }
      start = false;
      clock = value;
      break;
    default:
      sprintf(buffer, "Write PIC at %02x (%02x)\n", offset, value);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 5d35f4
//---------------------------------------------------------------------------

Byte pic_module::read(int)
{
  return in_bit;
}
// 5d38a4
//---------------------------------------------------------------------------

void pic_module::send(Byte value)
{
  bytes_left = 1;
  reply[0] = value;
  ptr = reply;
}
//---------------------------------------------------------------------------

void pic_module::receive(Byte value)
{
  int code;

  if ( !bytes_left ) {
    command = value;
    switch ( value ) {
      case 0:	// Keys
        bytes_left = 2;
        reply[0] = rev[PCkey];
        reply[1] = (rev[DIP2 >> 4] << 4) | rev[DIP2 & 0x0f];
        ptr = reply;
        break;
      case 1:	// Read the code
      case 2:	// Read the memory and the clock
      case 3:	// Write the memory
        bytes_left = 2;
        reply[0] = 0;
        reply[1] = 0;
        ptr = reply;
        break;
      case 4:
        send(0);
        break;
      default:
        sprintf(buffer, "PIC command ?? %02x", data);
        DataWindow->AddMessage(buffer, 0xa0);
        break;
    }
    return;
  }

  bytes_left--;
  ptr++;
  if ( !bytes_left ) {
    finished = true;
    if ( command == 3 ) {
      if ( address < sizeof(ram) )
        ram[address] = value;
      else if ( address == sizeof(ram) )
        old_DIP2 = value;	// v20.1 writes past the end, update() then releases the line
      if ( address >= 0x16 && address <= 0x19 ) {
        code = PICCode[address - 0x16];
        if ( code != value ) {
          sprintf(buffer, "data != pic code %02x v %02x", value, code);
          DataWindow->AddMessage(buffer, 0xa0);
        }
      }
    }
    return;
  }

  address = value;
  switch ( command ) {
    case 0:
      break;
    case 1:
      if ( value < 4 )
        send(PICCode[value]);
      else {
        sprintf(buffer, "PIC Bad %d command %d", command, value);
        DataWindow->AddMessage(buffer, 0xa0);
      }
      break;
    case 2:
      time_now = time(NULL) + time_offset;
      switch ( value ) {
        case 0x16:
          send(code_reads++ == 0 && PICType == 2 ? 0x5a : 0xa5);
          break;
        case 0x1c:
          send((unsigned int)time_now >> 24);
          break;
        case 0x1d:
          send((unsigned int)time_now >> 16);
          break;
        case 0x1e:
          send((unsigned int)time_now >> 8);
          break;
        case 0x1f:
          send(time_now);
          break;
        default:
          sprintf(buffer, "PIC Bad %d command %d", command, value);
          DataWindow->AddMessage(buffer, 0xa0);
          break;
      }
      break;
    case 3:
      if ( value < 0x16 || value > 0x1f ) {
        sprintf(buffer, "PIC Bad %d command %d", command, value);
        DataWindow->AddMessage(buffer, 0xa0);
      }
      break;
    default:
      sprintf(buffer, "PIC unknown command %d", command);
      DataWindow->AddMessage(buffer, 0xa0);
      break;
  }
}
// 5d38ac
//---------------------------------------------------------------------------

// Set the data line high after a transfer, so that the game reads the keys
// again. Waits for the end of the transfer when one is active.

void pic_module::release(bool force)
{
  if ( started )
    changed = true;
  else if ( force || changed ) {
    in = 0xff;
    in_bit = 1;
    changed = false;
  }
}
// 5d3c94
//---------------------------------------------------------------------------

void pic_module::update(int now)
{
  if ( DIP2 != old_DIP2 || PCkey != old_PCkey ||
       STkey != old_STkey || JPkey != old_JPkey ) {
    release(true);
    old_DIP2 = DIP2;
    old_PCkey = PCkey;
    old_STkey = STkey;
    old_JPkey = JPkey;
  }
  if ( now - last_clock > 500000 && !clock && !timed_out ) {
    sprintf(buffer, "PIC Reset");
    DataWindow->AddMessage(buffer, 0xa0);
    timed_out = true;
  }
}
// 5d3cb8
//---------------------------------------------------------------------------
