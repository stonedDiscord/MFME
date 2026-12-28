//---------------------------------------------------------------------------
//	vsdd.cpp
//
//	Video chip of the Maygay M1 video board
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "vsdd.h"
#include "Diag.h"
#include "shared.h"

#define BACKGROUND	0x22

static const int segments[4] = { 0, 0x20000, 0x10000, 0x30000 };	// a9a81c
//---------------------------------------------------------------------------

vsdd::vsdd()
{
  reset();
}
// 52e744
//---------------------------------------------------------------------------

void vsdd::reset(void)
{
  for ( int i = 0; i < 16; i++ )
    reg[i] = 0;
  reg[VSDD_REG_WINDOW] = 0x200;
  reg[VSDD_DATA_WINDOW] = 0x8000;
}
// 52e770
//---------------------------------------------------------------------------

bool vsdd::in_registers(unsigned int address)
{
  return (reg[VSDD_REG_WINDOW] & 0xfff0) == (address & 0xfff0);
}
//---------------------------------------------------------------------------

bool vsdd::in_window(unsigned int address)
{
  return address >= (unsigned int)(reg[VSDD_DATA_WINDOW] & 0xf800);
}
//---------------------------------------------------------------------------

unsigned int vsdd::map(unsigned int address)
{
  address -= reg[VSDD_DATA_WINDOW] & 0xf800;
  address += segments[(reg[VSDD_SEGMENT] >> 7) & 3] + (reg[VSDD_SEGMENT] & reg[VSDD_DATA_MASK] & 0xf800);
  return address & (VSDD_RAM - 1);			// v20.1 writes behind the memory
}
//---------------------------------------------------------------------------

void vsdd_display::draw_4bit(const Byte *data, int x, int end, bool transparent)
{
  for ( ; x < end; x++, data++ ) {
    if ( x < 0 || x >= (int)sizeof(line) )	// upper limit not checked in v20.1
      continue;
    if ( transparent ) {
      if ( *data & 0x0f )
        line[x] = (Byte)((line[x] & 0xf0) | (*data & 0x0f));
      if ( *data & 0xf0 )
        line[x] = (Byte)((line[x] & 0x0f) | (*data & 0xf0));
    }
    else
      line[x] = *data;
  }
}
//---------------------------------------------------------------------------

// bank gives the upper two bits of the colours
void vsdd_display::draw_2bit(const Byte *data, int x, int end, bool transparent, Byte bank)
{
  int  pos = x;
  Byte low = (Byte)(bank << 2);
  Byte high = (Byte)(bank << 6);
  Byte value;
  int  i;

  for ( ; x < end; x++, data++ ) {
    if ( x < 0 )
      continue;
    value = *data;
    for ( i = 0; i < 2; i++, pos++, value >>= 4 ) {
      if ( pos < 0 || pos >= (int)sizeof(line) )	// not checked in v20.1
        continue;
      if ( transparent ) {
        if ( value & 0x03 )
          line[pos] = (Byte)((line[pos] & 0xf0) | (value & 0x03) | low);
        if ( value & 0x0c )
          line[pos] = (Byte)((line[pos] & 0x0f) | ((value & 0x0c) << 2) | high);
      }
      else
        line[pos] = (Byte)((value & 0x03) | low | ((value & 0x0c) << 2) | high);
    }
  }
}
//---------------------------------------------------------------------------

// Each object has four words: attributes, position and width, address of the
// data at the top and of the current line
void vsdd_display::draw_line(Word *objects, const Word *ram, Word hidden, int limit, bool blink)
{
  Word *object = objects;
  Word  attributes;
  const Byte *data;
  int   x, end, width;

  memset(line, BACKGROUND, sizeof(line));
  for ( int i = 0; i < 16; i++, object += 4 ) {
    if ( hidden & (1 << i) )
      continue;
    attributes = object[0];
    if ( attributes & 0x800 ) {
      sprintf(buffer, "Character!");
      DataWindow->AddMessage(buffer, 0xb0);
      continue;
    }
    if ( (attributes & 0x10) || ((attributes & 0x20) && !blink) )
      continue;
    x = object[1] & 0x3ff;
    if ( x & 0x200 )
      x -= 0x400;
    width = object[1] >> 10;
    data = (const Byte *)&ram[((attributes & 0xc0) << 10) | object[3]];
    end = x + width * 8;
    if ( end > limit )
      end = limit;
    object[3] = (Word)(object[3] + width * 4);
    switch ( (attributes & 0x600) >> 9 ) {
      case 3 :
        draw_4bit(data, x, end, (attributes & 4) != 0);
        break;
      case 2 :
        draw_2bit(data, x, end, (attributes & 4) != 0, (Byte)(attributes & 3));
        break;
    }
  }
}
//---------------------------------------------------------------------------

void vsdd_display::draw(const Word *reg, Word *ram, bool blink, unsigned int *bits)
{
  const Word *access = ram + reg[VSDD_ACCESS];
  const Word *colours = ram + reg[VSDD_COLOURS];
  Word *objects = ram + (reg[VSDD_OBJECTS] & 0xffc0);
  int   limit = (reg[VSDD_DATA_WINDOW] & 0x3f8) | 7;
  Word  hidden = 0xffff;
  int   i, y, step, next;
  Word  colour;

  if ( !(reg[VSDD_CONTROL] & 8) ) {
    for ( i = 0; i < VSDD_WIDTH * VSDD_HEIGHT; i++ )
      bits[i] = 0xff000000;
    return;
  }

  for ( i = 0; i < 16; i++ ) {
    colour = colours[i];
    palette[colour & 0x0f] = 0xff000000 | ((colour & 0xf000) << 8) | ((colour & 0x0f00) << 4) | (colour & 0xf0);
    objects[i * 4 + 3] = objects[i * 4 + 2];
  }

  if ( rotated ) {				// starts in the upper right corner
    bits += VSDD_HEIGHT - 1;
    step = VSDD_HEIGHT;
    next = -VSDD_WIDTH * VSDD_HEIGHT - 1;
  }
  else {
    step = 1;
    next = 0;
  }
  for ( y = 0; y < VSDD_HEIGHT; y++ ) {
    hidden ^= (Word)~access[y];
    draw_line(objects, ram, hidden, limit, blink);
    for ( i = 0; i < VSDD_WIDTH / 2; i++ ) {
      *bits = palette[line[i] & 0x0f];
      bits += step;
      *bits = palette[line[i] >> 4];
      bits += step;
    }
    bits += next;
  }
}
// 4b041c
//---------------------------------------------------------------------------
