//
//
//	pic.cpp
//
//	(C) C.J.Wren 2001
//

#include <stdio.h>
#include "typedefs.h"
//#include "Diag.h"
#include "pic.h"
#include "shared.h"

static const Byte rev[16] = {
  0, 8, 4, 12, 2, 10, 6, 15, 1, 9, 5, 13, 3, 11, 7, 15
};

void pic_module::reset()
{
  clock = 0;
  bit = 0;
  clocks = 0;
  data = 0;
  buffer[0] = 0x57;//0x57;
  buffer[1] = 0x1;//0x1;
  buffer[2] = 0x52;//0xa5;
  buffer[3] = 0;
  ptr = &buffer[0];
  in = *ptr;
  start = false;
      key_map[0] = (key_map[0] & 0xF8) | STkey;
      key_map[1] = rev[DIP2 >> 4];
      key_map[2] = rev[DIP2 & 0x0f];
      key_map[3] = rev[PCkey];
      key_map[4] = JPkey;
}

void pic_module::tick(int num_clks)
{
}

void pic_module::write(int offset, int value)
{
//char buffer[30];

  switch ( offset ) {
    case 0xd5:
      key_map[0] = (key_map[0] & 0xF8) | STkey;
      key_map[1] = rev[DIP2 >> 4];
      key_map[2] = rev[DIP2 & 0x0f];
      key_map[3] = rev[PCkey];
      key_map[4] = JPkey;
      ptr = key_map;
      map_count = 0;
      in = *ptr;
//      sprintf(buffer, "Write PIC at %02x (%02x)\n", offset, value);
//      DataWindow->AddMessage(AnsiString(buffer), 0xa0);
    case 0xd4:
//      sprintf(buffer, "Write PIC at %02x (%02x)\n", offset, value);
//      DataWindow->AddMessage(AnsiString(buffer), 0xa0);
      if ( clock ) {
        start = true;
      }
      bit = value & 1;
      break;
    case 0xd6:
    case 0xd7:
//      sprintf(buffer, "Write PIC at %02x (%02x)\n", offset, value);
//      DataWindow->AddMessage(AnsiString(buffer), 0xa0);
      if ( value == 0 && clock && !start ) {
        data = (data << 1) + bit;
        in = in << 1;
        clocks++;
        if ( clocks == 8 ) {
/*          if ( DataWindow->Pic->Checked ) {
            sprintf(buffer, "PIC data -> %02x\n", data);
            DataWindow->AddMessage(AnsiString(buffer), 0xa0);
            sprintf(buffer, "PIC data <- %02x\n", *ptr);
            DataWindow->AddMessage(AnsiString(buffer), 0xa0);
          }      */
          ptr++;
          data = 0;
          clocks = 0;
          in = *ptr;
        }
      } else {
        if ( value && !clock )
          in_bit = (in & 0x80) >> 7;
      }
      start = false;
      clock = value;
      break;
    default:
      break;
//      sprintf(buffer, "Write PIC at %02xx (%02x)\n", offset, value);
//      DataWindow->AddMessage(AnsiString(buffer), 0xa0);
  }
}

int pic_module::read(uint8 addr)
{
//  char buffer[30];
//  sprintf(buffer, "Read PIC at %02x (%02x)\n", addr, in_bit);
//  DataWindow->AddMessage(AnsiString(buffer), 0xa0);
  return in_bit;
}

