//---------------------------------------------------------------------------
//	reel5.cpp
//
//	(C) C.J.Wren 2002
//
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "reel5.h"
#include "lamp.h"
#include "systembase.h"
#include "diag.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define REEL_LAMPS	0x1e0		// first lamp, 24 for each board
//---------------------------------------------------------------------------

Reel5::Reel5(Byte Aunit, TSystem *Asystem, lamps *Alamp)
{
  unit = Aunit;
  system = Asystem;
  lamp = Alamp;
  address = 1;
  count = 5;
  for ( int i = 0; i < count; i++ )
    reel[i] = new barbus_reel;
  Reset();
}
// 5ec66c
//---------------------------------------------------------------------------

void Reel5::Reset(void)
{
  int i;

  Barbusreel::Reset();
  for ( i = 0; i < 3; i++ )
    on_time[i] = 0x1f;
  for ( i = 0; i < 8; i++ ) {
    period[i] = 0xfa;
    level[i][0] = 0;
    level[i][1] = 0;
    level[i][2] = 0;
    level[i][3] = 0xff;
  }
}
// 5ec744
//---------------------------------------------------------------------------

void Reel5::HardReset(void)
{
  Reset();
  int base = unit * 24 + REEL_LAMPS;
  for ( int i = base; i < base + 24; i += 8 )
    lamp->clear(i, 8);
  system->do_lamp();
}
// 5ec79c
//---------------------------------------------------------------------------

void Reel5::Message(Byte command, Byte *data, int nbr, int size)
{
  barbus_reel *ptr;
  int  i, j, pos, start, amount, steps, value;
  int  total;
  Byte ch;
  Byte *entry;

  length = 0;
  switch ( command >> 4 ) {

    case 5:			// Add to a running program
      amount = size - 1;
      ptr = reel[data[0]];
      start = ptr->pos;
      pos = start;
      while ( pos < REEL_PROGRAM ) {
        ch = ptr->program[pos];
        if ( ch & 0x80 ) {
          if ( ( ch & 7 ) == 7 )
            break;
          if ( ( ch & 7 ) == 6 ) {
            pos -= ( ch >> 3 ) & 0x0f;		// keep the loop
            if ( pos < start )
              start = pos;
            break;
          }
          if ( ( ch & 7 ) == 5 )
            pos++;
        } else if ( ch & 0x40 )
          pos++;
        pos++;
      }
      reply[0] = 1;
      reply[1] = start;
      if ( start < amount )
        amount = start;
      ptr->pos -= amount;
      memmove(&ptr->program[start - amount], &ptr->program[start], REEL_PROGRAM - start);
      memcpy(&ptr->program[REEL_PROGRAM - amount], &data[1], amount);
      Reply(2);
      break;

    case 6:
      sprintf(buffer, "Reel5 %d Strobe %d", nbr, data[0] & 3);
      DataWindow->AddMessage(buffer, 0x10);
      strobe = data[0] & 3;
      reply[0] = 0;
      Reply(1);
      break;

    case 7:			// Optos
      reply[0] = 2;
      reply[1] = opto >> 3;
      reply[2] = last_opto >> 3;
      Reply(3);
      break;

    case 8:			// Shorten the repeat count of a running program
      ptr = reel[data[0]];
      pos = ptr->pos;
      total = 0;
      if ( pos != 0xff ) {
        ch = ptr->program[pos];
        while ( pos < REEL_PROGRAM ) {
          if ( ch & 0x80 ) {
            if ( ( ch & 7 ) >= 6 )
              break;
            if ( ( ch & 7 ) == 5 )
              pos++;
          } else if ( ch & 0x40 )
            pos++;
          pos++;
          ch = ptr->program[pos];
        }
        if ( pos < REEL_PROGRAM && ( ch & 7 ) != 7 ) {
          entry = &ptr->program[pos + 1];
          steps = data[1] * 256 + data[2];
          value = entry[0] * 256 + entry[1];
          while ( value > steps * 2 ) {
            value -= steps;
            total += steps;
            entry[1] = value;
            entry[0] = value >> 8;
          }
          for ( i = 3; i < size; i += 2 ) {
            value = entry[0] * 256 + entry[1];
            steps = data[i] * 256 + data[i + 1];
            if ( value > steps ) {
              value -= steps;
              entry[1] = value;
              entry[0] = value >> 8;
              total += steps;
              break;
            }
          }
        }
      }
      reply[0] = 2;
      reply[1] = total >> 8;
      reply[2] = total;
      Reply(3);
      break;

    case 9:			// Start a program, it is stored at the end of the buffer
      ptr = reel[data[0]];
      if ( ptr->pos == 0xff ) {
        amount = size - 1;
        memcpy(&ptr->program[REEL_PROGRAM - amount], &data[1], amount);
        ptr->pos = REEL_PROGRAM - amount;
        ptr->repeat_step = false;
        last_opto &= ~( 8 << data[0] );
        reply[0] = 0;
        Reply(1);
      } else {
        reply[0] = 0xf1;
        reply[1] = 0xf4;
        Reply(2);
      }
      break;

    case 0xa:		// Position
      ptr = reel[data[0]];
      reply[1] = ptr->pos;
      i = 2;
      if ( ptr->position < 0x7f ) {
        if ( ptr->opto_seen )
          reply[i++] = ptr->opto_seen;
      } else if ( ptr->opto_seen != 0xff )
        reply[i++] = ptr->opto_seen;
      reply[i++] = ptr->position;
      reply[0] = i - 1;
      Reply(i);
      break;

    case 0xb:
      set_lamps(data);
      reply[0] = 0;
      Reply(1);
      break;

    case 0xc:
      lamp_test = data[0] + 1;
      reply[0] = 0;
      Reply(1);
      break;

    case 0xd:		// Lamp current
      lamp_used = false;
      for ( i = 0; i < 5; i++ )
        for ( j = 0; j < 3; j++ )
          if ( reel[i]->lamp_used[j] ) {
            lamp_used = true;
            reel[i]->lamp_used[j] = false;
          }
      reply[0] = 1;
      if ( AutoLampTest == 0 && lamp_test == 0 )
        reply[1] = lamp_used ? 0x20 : 0;
      else
        reply[1] = 0;
      lamp_test = 0;
      Reply(2);
      break;

    case 0xe:		// Lamp on times and periods
      switch ( size ) {
        case 1:
        case 2:
          for ( i = 0; i < 3; i++ )
            if ( on_time[i] != data[0] ) {
              on_time[i] = data[0];
              set_level(i);
            }
          if ( size == 2 )
            for ( i = 0; i < 8; i++ )
              if ( period[i] != data[1] ) {
                period[i] = data[1];
                set_level(i);
              }
          break;
        case 3:
        case 11:
          for ( i = 0; i < 3; i++ )
            if ( on_time[i] != data[i] ) {
              on_time[i] = data[i];
              set_level(i);
            }
          if ( size == 11 )
            for ( i = 0; i < 8; i++ )
              if ( period[i] != data[3 + i] ) {
                period[i] = data[3 + i];
                set_level(i);
              }
          break;
      }
      reply[0] = 0;
      Reply(1);
      break;

    case 0xf:
      switch ( data[0] ) {
        case 0x12:	// Version
          reply[0] = 3;
          reply[1] = 1;
          reply[2] = ( nbr ? Reel5Version >> 1 : Reel5Version ) & 1;
          reply[3] = 3;
          Reply(4);
          break;
        case 0xfa:	// Jumpers
          reply[0] = 4;
          if ( nbr == 0 || nbr == 1 ) {
            reply[1] = Reel5Jumpers[nbr].value;
            reply[2] = Reel5Jumpers[nbr].value2;
            reply[3] = ~Reel5Jumpers[nbr].mask & 0xfa;
            reply[4] = ~Reel5Jumpers[nbr].mask2 & 0xf8;
          }
          sprintf(buffer, "Reel5 %d Jumpers %02x %02x", nbr, reply[1], reply[3]);
          DataWindow->AddMessage(buffer, 0x10);
          Reply(5);
          break;
        case 0xfb:	// Set position
          ptr = reel[data[1]];
          if ( ptr->pos == 0xff ) {
            ptr->opto_seen = data[2];
            ptr->position = data[3];
            reply[0] = 0;
            Reply(1);
          } else {
            reply[0] = 0xf1;
            reply[1] = 0xf4;
            Reply(2);
          }
          break;
        case 0xfc:	// Set up a reel
          ptr = reel[data[1]];
          sprintf(buffer, "Reel5 Reel %d Opt %02x Steps %d", data[1], data[4], data[2] * 256 + data[3]);
          DataWindow->AddMessage(buffer, 0x10);
          if ( data[4] & 1 ) {
            ptr->opto_enabled = true;
            opto_enabled |= 8 << data[1];
          } else {
            ptr->opto_enabled = false;
            opto_enabled &= ~( 8 << data[1] );
          }
          ptr->opto_middle = ( data[4] & 2 ) != 0;
          reply[0] = 0;
          Reply(1);
          break;
        case 0xfd:
          reply[0] = 2;
          reply[1] = 0;
          reply[2] = 0x12;
          Reply(3);
          break;
        case 0xfe:
          reply[0] = 0;
          Reply(1);
          break;
        default:
          sprintf(buffer, "Reel5 Unrecognised command %02x", data[1]);
          DataWindow->AddMessage(buffer, 0x10);
          break;
      }
      break;
  }
}
// 5ec7e8
//---------------------------------------------------------------------------

// The three lamps of a reel have different on times

void Reel5::set_level(Byte nbr)
{
  if ( nbr < 3 ) {
    int     value = on_time[nbr] * 0xff / period[nbr];
    lamp_t *ptr;

    level[nbr][1] = value;
    level[nbr][2] = 0xff - value;
    ptr = &lamp->lamp[REEL_LAMPS + unit * 24 + nbr * 8];
    for ( int i = 0; i < 5; i++, ptr++ )
      if ( reel[i]->lamp_state[nbr] == 1 || reel[i]->lamp_state[nbr] == 2 ) {
        ptr->brightness = reel[i]->level[nbr] = level[nbr][reel[i]->lamp_state[nbr]];
        if ( lamp->show(ptr) )
          lamps_changed++;
      }
  }
}
// 5ed10c
//---------------------------------------------------------------------------

// Two bytes for each row of lamps, bit 3 is the first reel

void Reel5::set_lamps(Byte *data)
{
  lamp_t *row = &lamp->lamp[REEL_LAMPS + unit * 24];

  for ( int i = 0; i < 3; i++ ) {
    lamp_t *ptr = row;
    Byte    mask = 8;
    for ( int j = 0; j < 5; j++ ) {
      int state = ( data[0] & mask ) != 0;
      if ( data[1] & mask )
        state |= 2;
      if ( state != reel[j]->lamp_state[i] ) {
        ptr->lit = state;
        reel[j]->lamp_state[i] = state;
        reel[j]->lamp_used[i] = state != 0;
        ptr->on = state != 0;
        reel[j]->lamps = ( reel[j]->lamps & ~( 1 << i ) ) | ( ( state != 0 ) << i );
        reel[j]->level[i] = level[i][state];
        ptr->brightness = level[i][state];
        if ( lamp->show(ptr) )
          lamps_changed++;
      }
      mask <<= 1;
      ptr++;
    }
    data += 2;
    row += 8;
  }
}
// 5ed1dc
//---------------------------------------------------------------------------
