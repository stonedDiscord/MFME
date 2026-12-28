//---------------------------------------------------------------------------
//	mux5.cpp
//
//	MPU5 board for multiplexed lamps, leds and an alpha display
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mux5.h"
#include "alpha.h"
#include "led.h"
#include "lamp.h"
#include "systembase.h"
#include "diag.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define MUX5_DIGIT	8		// first digit, 8 for each board
//---------------------------------------------------------------------------

Mux5::Mux5(int Aunit, int type, int first, TSystem *Asystem, lamps *Alamp,
           led *Aled, alpha *Adisplay)
{
  unit = Aunit;
  system = Asystem;
  lamp = Alamp;
  seg7 = Aled;
  update_column = 0;
  display = Aunit < MUX5_DISPLAYS ? &Adisplay[Aunit] : NULL;	// v20.1 does not check it
  address = 0;
  extended = type != 0;
  lamp_banks = type ? 3 : 2;
  first_lamp = first;
  nbr_lamps = extended ? 0xc0 : 0x80;
  Reset();
}
// 5ce6a0
//---------------------------------------------------------------------------

// The times are exchanged in the columns, so that Update sets the levels

void Mux5::Reset(void)
{
  Barbusmux::Reset();
  for ( int i = 0; i < 8; i++ ) {
    column[i].period = 0x1f;
    column[i].on_time = 0xfa;
    on_time[i] = 0x1f;
    period[i] = 0xfa;
    column[i].level[0] = 0;
    column[i].level[1] = 0x55;
    column[i].level[2] = 0xaa;
    column[i].level[3] = 0xff;
  }
  unk5c = false;
}
// 5ce780
//---------------------------------------------------------------------------

void Mux5::HardReset(void)
{
  Reset();
  lamp_used = false;
}
// 5ce7d8
//---------------------------------------------------------------------------

void Mux5::Message(Byte command, Byte *data, int nbr, int size)
{
  int i, used;

  switch ( command >> 4 ) {

    case 8:			// Leds and lamps with overscan
      if ( data[0] != 1 || data[1] || data[2] || data[3] ) {
        sprintf(buffer, "Mux5: Overscan starts %02d %02d", data[0], data[1]);
        DataWindow->AddMessage(buffer, 0);
      }
      if ( size > 3 ) {
        size -= 4;
        data += 4;
      }
      for ( i = -1; size > 0 && i < lamp_banks; i++ ) {
        if ( *(Word *)data == 0 )
          used = 2;
        else if ( i < 0 )
          used = write_leds(data, MUX5_DIGIT);
        else
          used = write_lamps(data, i);
        data += used;
        size -= used;
      }
      reply[0] = 2;
      reply[1] = matrix[4 + nbr * 2];
      reply[2] = matrix[5 + nbr * 2];
      Reply(3);
      break;

    case 9:			// Alpha display on or off
      if ( !display ) {
        reply[0] = size == 1;
        reply[1] = 0;
        Reply(size == 1 ? 2 : 1);
      } else if ( size == 1 ) {
        if ( data[0] & 4 )
          display->enabled = true;
        else {
          display->enabled = false;
          display->reset(0);
          displays_changed++;
        }
        reply[0] = 1;
        reply[1] = 0;
        Reply(2);
      } else {
        display->reset(0);
        displays_changed++;
        reply[0] = 0;
        Reply(1);
      }
      break;

    case 0xa:		// Alpha display text
      if ( display && display->writebuf(data, size) )
        displays_changed++;
      reply[0] = 0;
      Reply(1);
      break;

    case 0xb:		// Leds and lamps, replies with the inputs
      if ( size )
        for ( i = -1; size > 0 && i < lamp_banks; i++ ) {
          if ( *(Word *)data == 0 )
            used = 2;
          else if ( i < 0 )
            used = write_leds(data, MUX5_DIGIT);
          else
            used = write_lamps(data, i);
          data += used;
          size -= used;
        }
      reply[0] = 2;
      reply[1] = matrix[4 + nbr * 2];
      reply[2] = matrix[5 + nbr * 2];
      Reply(3);
      break;

    case 0xc:
      unk5c = data[0] < 2;
      lamp_test = data[0] + 1;
      reply[0] = 0;
      Reply(1);
      break;

    case 0xd:		// Lamp current
      lamp_used = false;
      for ( i = first_lamp; i < first_lamp + nbr_lamps && i < NBR_LAMPS; i++ )
        if ( lamp->lamp[i].pulse ) {
          lamp_used = true;
          lamp->lamp[i].pulse = 0;
        }
      reply[0] = 1;
      if ( AutoLampTest == 0 && lamp_test == 0 )
        reply[1] = lamp_used ? 0x20 : 0;
      else
        reply[1] = 0;
      lamp_test = 0;
      Reply(2);
      break;

    case 0xe:
      set_times(size, data);
      reply[0] = 0;
      Reply(1);
      break;

    case 0xf:
      switch ( data[0] ) {
        case 0x12:	// Version
          reply[0] = 3;
          reply[1] = 1;
          reply[2] = 0;
          reply[3] = 3;
          Reply(4);
          break;
        case 0xfd:	// Type
          reply[0] = 1;
          reply[1] = extended ? 8 : 0;
          Reply(2);
          break;
        case 0xfe:
          reply[0] = 0;
          Reply(1);
          break;
        default:
          sprintf(buffer, "Mux5 unrecognised %02x", command);
          DataWindow->AddMessage(buffer, 0);
          break;
      }
      break;

    default:
      sprintf(buffer, "Mux5 unrecognised %02x", command);
      DataWindow->AddMessage(buffer, 0);
      break;
  }
}
// 5ce7e8
//---------------------------------------------------------------------------

// One on time, eight on times, or eight on times and eight periods

void Mux5::set_times(Byte size, Byte *data)
{
  switch ( size ) {
    case 1:
      memset(on_time, data[0], 8);
      break;
    case 8:
      memcpy(on_time, data, 8);
      break;
    case 16:
    case 17:
      memcpy(on_time, data, 16);		// and period
      break;
    default:
      sprintf(buffer, "Bad Mux change!!");
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 5ceba4
//---------------------------------------------------------------------------

// Works out the levels of a column again and shows its lamps and leds

void Mux5::set_level(Byte nbr)
{
  mux5_column *col = &column[nbr];
  int     value = col->on_time * 0xff / col->period;
  lamp_t *row = &lamp->lamp[first_lamp + nbr];
  led_t  *led_ptr = &seg7->leds[MUX5_DIGIT * 8 + unit * 64 + nbr];
  lamp_t *end = &lamp->lamp[NBR_LAMPS];
  led_t  *led_end = &seg7->leds[NBR_LEDS];

  col->level[1] = value;
  col->level[2] = 0xff - value;
  for ( int i = 0; i < 8; i++ ) {
    lamp_t *ptr = row;
    for ( int j = 0; j < lamp_banks; j++ ) {
      if ( ptr < end && ( ptr->lit == 1 || ptr->lit == 2 ) ) {
        ptr->brightness = col->level[ptr->lit];
        if ( lamp->show(ptr) )
          lamps_changed++;
      }
      ptr += 64;
    }
    if ( led_ptr < led_end && ( led_ptr->lit == 1 || led_ptr->lit == 2 ) ) {
      led_ptr->brightness = col->level[led_ptr->lit];
      seg7->show(led_ptr);
      leds_changed++;
    }
    row += 8;
    led_ptr += 8;
  }
}
// 5cec28
//---------------------------------------------------------------------------

// data: mask of the columns that follow, mask of the columns with two bytes
// (four levels), one or two bytes for each column. Returns the bytes used.

int Mux5::write_lamps(Byte *data, int bank)
{
  unsigned int mask = ( data[0] << 16 ) | data[1];
  int          used = 2;
  mux5_column *col = column;
  lamp_t      *row = &lamp->lamp[first_lamp + bank * 64];
  lamp_t      *end = &lamp->lamp[NBR_LAMPS];	// v20.1 does not check it

  data += 2;
  while ( mask & 0xff0000 ) {
    if ( mask & 0x800000 ) {
      lamp_t *ptr = row;
      Byte    bit = 1;
      if ( mask & 0x80 ) {
        do {
          int state = ( data[0] & bit ) != 0;
          if ( data[1] & bit )
            state |= 2;
          if ( ptr < end && state != ptr->lit ) {
            ptr->lit = state;
            ptr->pulse = state != 0;
            ptr->on = state != 0;
            ptr->brightness = col->level[state];
            if ( lamp->show(ptr) )
              lamps_changed++;
          }
          ptr += 8;
          bit <<= 1;
        } while ( bit );
        used += 2;
        data += 2;
      } else {
        do {
          int state = ( data[0] & bit ) ? 3 : 0;
          if ( ptr < end && state != ptr->lit ) {
            ptr->lit = state;
            ptr->pulse = state != 0;
            ptr->on = state != 0;
            ptr->brightness = col->level[state];
            if ( lamp->show(ptr) )
              lamps_changed++;
          }
          ptr += 8;
          bit <<= 1;
        } while ( bit );
        used++;
        data++;
      }
    }
    mask <<= 1;
    col++;
    row++;
  }
  return used;
}
// 5ced34
//---------------------------------------------------------------------------

// The same for the leds, which are also the segments of eight digits.
// v20.1 adds the board twice to the first led: 128 leds for each board here,
// but 64 in set_level. Only board 0 gets matching leds.

int Mux5::write_leds(Byte *data, int digit)
{
  unsigned int mask = ( data[0] << 16 ) | data[1];
  int          used = 2;
  mux5_column *col = column;
  led_t       *row;
  Word         old_digits[8];
  int          i, segment = 0;

  digit += unit * 8;
  row = &seg7->leds[digit * 8 + unit * 64];
  memcpy(old_digits, &seg7->digits[digit], sizeof(old_digits));
  data += 2;
  while ( mask & 0xff0000 ) {
    if ( mask & 0x800000 ) {
      led_t *ptr = row;
      led_t *end = &seg7->leds[NBR_LEDS];	// v20.1 does not check it
      Byte   bit = 1;
      bool   two = ( mask & 0x80 ) != 0;
      i = digit;
      do {
        Byte state;
        if ( two ) {
          state = ( data[0] & bit ) != 0;
          if ( data[1] & bit )
            state |= 2;
        } else
          state = ( data[0] & bit ) ? 3 : 0;
        if ( ptr < end && state != ptr->lit ) {
          ptr->lit = state;
          leds_changed++;
          if ( state ) {
            Byte level = col->level[state];
            seg7->digits[i] |= 1 << segment;
            ptr->on = true;
            seg7->levels[i][segment] = level;
            ptr->brightness = level;
          } else {
            seg7->digits[i] &= ~( 1 << segment );
            ptr->on = false;
            ptr->brightness = 0;
          }
          seg7->show(ptr);
        }
        i++;
        ptr += 8;
        bit <<= 1;
      } while ( bit );
      used += two ? 2 : 1;
      data += two ? 2 : 1;
    }
    mask <<= 1;
    col++;
    segment++;
    row++;
  }
  for ( i = 0; i < 8; i++ )
    if ( old_digits[i] != seg7->digits[digit + i] )
      seg7->show_digit(digit + i, seg7->levels[digit + i]);
  return used;
}
// 5cee88
//---------------------------------------------------------------------------

// One column for each call

void Mux5::Update(void)
{
  mux5_column *col = &column[update_column];

  if ( on_time[update_column] != col->on_time || period[update_column] != col->period ) {
    col->on_time = on_time[update_column];
    col->period = period[update_column];
    set_level(update_column);
  }
  if ( ++update_column > 7 )
    update_column = 0;
}
// 5cf13c
//---------------------------------------------------------------------------
