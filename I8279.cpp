//---------------------------------------------------------------------------
//  Intel 8279 keyboard and display interface
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <string.h>
#include "I8279.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

I8279::I8279()
{
  OnKeys = NULL;
}
// 4d5b5c

void I8279::write(Byte offset, Byte value)
{
  if (offset == 0) {
    lamps_changed = false;
    column = display_address;
    if (display_ram[display_address] != value) {
      display_ram[display_address] = value;
      lamps_changed = true;
      changed = display_address;
    }
    if (display_auto_inc)
      display_address = (Byte)((display_address + 1) & 0x0f);
    return;
  }

  column = 0;
  switch (value & 0xe0) {
    case 0x00 :							// keyboard and display mode
      mode = (Byte)(value & 0x1f);
      break;
    case 0x20 :							// clock
      clock = (Byte)(value & 0x1f);
      break;
    case 0x40 :							// read the sensors
      sense_address  = (Byte)(value & 7);
      sense_auto_inc = (Byte)(value & 0x10);
      read_sensor    = true;
      break;
    case 0x60 :							// read the display RAM
      display_address  = (Byte)(value & 0x0f);
      display_auto_inc = (Byte)(value & 0x10);
      read_sensor      = false;
      break;
    case 0x80 :							// write to the display RAM
      display_address  = (Byte)(value & 0x0f);
      display_auto_inc = (Byte)(value & 0x10);
      break;
    case 0xc0 :							// clear
      if (value == 0xc1) {
        memset(display_ram, 0, sizeof(display_ram));
        lamps_changed = true;
        column        = 0x10;
        changed       = 0x10;
      }
      break;
  }
}
// 4d5b8c

Byte I8279::read(Byte offset, bool keys)
{
  Byte value = 0;

  if (offset)							// status
    return 0;
  if (read_sensor && keys) {
    if (OnKeys)
      value = OnKeys(sense_address);
    if (sense_auto_inc)
      sense_address = (Byte)((sense_address + 1) & 7);
  }
  else {
    value = display_ram[display_address];
    if (display_auto_inc)
      display_address = (Byte)((display_address + 1) & 0x0f);
  }
  return value;
}
// 4d5c8c

void I8279::reset(void)
{
  scan = 0;
  sense_auto_inc   = 0;
  display_auto_inc = 0;
  sense_address    = 0;
  display_address  = 0;
  memset(display_ram, 0, sizeof(display_ram));
}
// 4d5ce4
