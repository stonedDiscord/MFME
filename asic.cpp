//---------------------------------------------------------------------------
#include <classes.hpp>
#pragma hdrstop

#include <stdio.h>
#include "sample.h"
#include "diag.h"
#include "asic.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

extern char buffer[];

void asic_module::write(uint8 offset, uint8 value)
{
uint8 count;

  highside_changed = false;
  leds_changed = false;
  lowside_changed = false;
  coin_changed = false;
  meters_changed = false;

  switch ( offset ) {
    case 0x1:
      if ( highside != value )
        highside_changed = true;
      highside = value;
      break;
    case 0x3:
      if ( leds != value )
        leds_changed = true;
      leds = value;
      switch ( leds ) {
        case 0x00:
          ledselect = 0;
          break;
        case 0x01:
          ledselect = 1;
          break;
        case 0x02:
          ledselect = 2;
          break;
        case 0x04:
          ledselect = 3;
          break;
        case 0x08:
          ledselect = 4;
          break;
        case 0x10:
          ledselect = 5;
          break;
        case 0x20:
          ledselect = 6;
          break;
        case 0x40:
          ledselect = 7;
          break;
        case 0x80:
          ledselect = 8;
          break;
      }
      break;
    case 0x5:
      if ( lowside != value )
        lowside_changed = true;
      lowside = value;
      switch ( lowside ) {
        case 0xff:
          lowselect = 0;
          break;
        case 0xfe:
          lowselect = 1;
          break;
        case 0xfd:
          lowselect = 2;
          break;
        case 0xfb:
          lowselect = 3;
          break;
        case 0xf7:
          lowselect = 4;
          break;
        case 0xef:
          lowselect = 5;
          break;
        case 0xdf:
          lowselect = 6;
          break;
        case 0xbf:
          lowselect = 7;
          break;
        case 0x7f:
          lowselect = 8;
          break;
      }
      break;
    case 0x7:
      if ( coin != value )
        coin_changed = true;
      coin = value;
      break;
    case 0x9:
      if ( meters != value )
        meters_changed = true;
      meters = value;
      break;
    case 0xb:
      if ( (value & 0x30 ) != status_led ) {
        status_led = value & 0x30;
        status_led_changed = true;
      }
      if ( value & 0x40 ) { // Command !! @ vector ?
       // Get Command
       dsp_command = true;
      }
      break;
    case 0xd:
      for ( count = 0; count < 8; count++ ) {
        if ( ( total ^ value) & 0x1 )
          total = (total >> 1) ^ 0xa001;
        else
          total = total >> 1;
        value = value >> 1;
      }
      break;
    default:
      sprintf(buffer, "Write (BYTE) to %d %d\n", offset, value);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
  }
}

void asic_module::write16(uint8 offset, uint16 value)
{
  switch ( offset ) {
    default:
      sprintf(buffer, "Write (WORD) to %d %d\n", offset, value);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
  }
}
void asic_module::write32(uint8 offset, uint value)
{
  switch ( offset ) {
    default:
      sprintf(buffer, "Write (DWORD) to %d %d\n", offset, value);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
  }
}
uint8 asic_module::read(uint8 offset)
{
uint8 value;

  switch ( offset ) {
    case 0x1: // Result code from DSP
      value = dsp_result;
      break;
    case 0x2: // DSP status & type and Version number
      if ( init ) {
        dsp_status = 0x85;
      } else
        dsp_status = Sound->StatusMPU5();
      value = dsp_status;
      break;
    case 0x8:
      value = total & 0xff;
      break;
    case 0xb:  // Status 0x80 or 0x20
      value = 0x00;
      break;
    case 0xd:
      if ( lowselect >= 1 && lowselect <= 4 ) {
        value = (matrix[lowselect-1] & 0xf) << 4;
      } else
        value = 0x00;
      value += pin;
      break;
    case 0xe:
      value = 0xff;
      break;
    case 0xf:
      value = ~(matrix[10] | (4 * MechType));  // Coins !!!
      if ( cointimer ) {
        cointimer--;
        if ( cointimer == 1 ) {
          matrix[10] &= ~coinTag;
        }
      }
      break;
    case 0x0a:
      value = total & 0xff;
      break;
    default:
      value = 0x0;
      sprintf(buffer, "Read (BYTE) from %d\n", offset);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
  return value;
}
uint16 asic_module::read16(uint8 offset)
{
uint16 value;

  switch ( offset ) {
    default:
      value = 0;
      sprintf(buffer, "Read (WORD) from %d\n", offset);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
  return value;
}
uint asic_module::read32(uint8 offset)
{
uint value;

  switch ( offset ) {
    default:
      value = 0;
      sprintf(buffer, "Read (DWORD) from %d\n", offset);
      DataWindow->AddMessage(AnsiString(buffer), 0xb0);
      break;
  }
  return value;
}

void asic_module::reset(void)
{
  meters = 0;
  pin = 0;
  dsp_command = false;
  dsp_result = 0x99;
  dsp_status = 0x85;
  init = true;
}

