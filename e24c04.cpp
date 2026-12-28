//---------------------------------------------------------------------------
//	e24c04.cpp
//
//	Serial EEPROM 24C04
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <string.h>
#include "e24c04.h"

#define BYTE_TIME		1000		// cycles to program a byte

enum { IDLE, CONTROL, ACKNOWLEDGE, ADDRESS, WRITE_DATA, READ_DATA };
//---------------------------------------------------------------------------

e24c04::e24c04()
{
  memset(data, 0, sizeof(data));
  reset();
}
// 45baf8
//---------------------------------------------------------------------------

void e24c04::reset(void)
{
  scl = 0;
  sda = 0;
  out = 0;
  state = IDLE;
  address = 0;
  page_address = 0;
  bits = 0;
  page_count = 0;
  busy = false;
  write_time = 0;
}
// 45bb38
//---------------------------------------------------------------------------

void e24c04::tick(int cycles)
{
  if ( write_time ) {
    write_time -= cycles;
    if ( write_time <= 0 ) {
      write_time = 0;
      busy = false;
    }
  }
}
// 45bb70
//---------------------------------------------------------------------------

void e24c04::program(void)
{
  for ( int i = 0; i < page_count; i++ ) {
    data[page_address] = page[i];
    page_address = (page_address & (E24C04_SIZE - E24C04_PAGE)) +
                   ((page_address + 1) & (E24C04_PAGE - 1));
  }
  page_count = 0;
}
// 45bb98
//---------------------------------------------------------------------------

// Sets both lines, line is 0 or 1
void e24c04::write(Byte clock, Byte line)
{
  bool rising = clock && !scl;

  if ( scl && clock ) {
    if ( sda && !line ) {					// start condition
      bits = 0;
      state = CONTROL;
    } else if ( !sda && line ) {			// stop condition
      state = IDLE;
      if ( page_count ) {
        busy = true;
        write_time = page_count * BYTE_TIME;
        program();
      }
    }
  }
  if ( rising )
    switch ( state ) {
      case CONTROL:
        shift = (shift << 1) | line;
        bits++;
        if ( bits == 8 ) {
          control = shift;
          out = 0;
          if ( (control & 0xf0) != 0xa0 )
            state = IDLE;
          else if ( control & 1 ) {
            state = ACKNOWLEDGE;
            next_state = READ_DATA;
          } else if ( busy ) {
            state = IDLE;
            out = 1;
          } else {
            state = ACKNOWLEDGE;
            next_state = ADDRESS;
            out = 0;
          }
        }
        break;
      case ACKNOWLEDGE:
        // v20.1 wants to stop when the line is high while it sends, but
        // compares the wrong state: that never happens
        state = next_state;
        bits = 0;
        break;
      case ADDRESS:
        shift = (shift << 1) | line;
        bits++;
        if ( bits == 8 ) {
          address = ((control & 2) << 7) | shift;
          page_address = address;
          page_count = 0;
          out = 0;
          next_state = (control & 1) ? READ_DATA : WRITE_DATA;
          state = ACKNOWLEDGE;
        }
        break;
      case WRITE_DATA:
        shift = (shift << 1) | line;
        bits++;
        if ( bits == 8 ) {
          out = 0;
          page[page_count++] = shift;
          if ( page_count >= E24C04_PAGE )
            page_count = 0;
          address = (address & (E24C04_SIZE - E24C04_PAGE)) + ((address + 1) & (E24C04_PAGE - 1));
          state = ACKNOWLEDGE;
        }
        break;
      case READ_DATA:
        out = (data[address] & (1 << (7 - bits))) != 0;
        bits++;
        if ( bits == 8 ) {
          address = (address + 1) & (E24C04_SIZE - 1);
          state = ACKNOWLEDGE;
        }
        break;
    }
  scl = clock;
  sda = line;
}
// 45bbe4
//---------------------------------------------------------------------------
