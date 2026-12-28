//
//
//	ppi8255.cpp
//
//	(C) C.J.Wren 2000
//
//	Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "ppi8255.h"
//---------------------------------------------------------------------------

PPI8255::PPI8255()
{
  reset();
}
// 5d6b90
//---------------------------------------------------------------------------

void PPI8255::reset()
{
  groupA_mode = 0;
  groupB_mode = 0;
  for ( int i = 0; i < 3; i++ ) {
    io[i] = 0xff;
    io_changed[i] = 0xff;
    latch[i] = 0;
  }
  porta = portb = portc = 0;
}
// 5d6bbc
//---------------------------------------------------------------------------

Byte PPI8255::read(Word offset)
{
  switch ( offset & 3 ) {
    case 0: /* Port A read */
      return io[0] ? porta_in : latch[0];
    case 1: /* Port B read */
      return io[1] ? portb_in : latch[1];
    case 2: /* Port C read */
      return ( latch[2] & ~io[2] ) | ( portc_in & io[2] );
  }
  return 0xff; /* Control Word */
}
// 5d6be8
//---------------------------------------------------------------------------

void PPI8255::writea(void)
{
Byte temp;

  temp = porta;
  porta = latch[0] & ~io[0];
  porta_changed = (temp ^ porta) | io_changed[0];
  io_changed[0] = 0;
  porta_updated = true;
}
// 5d6c3c
//---------------------------------------------------------------------------

void PPI8255::writeb(void)
{
Byte temp;

  temp = portb;
  portb = latch[1] & ~io[1];
  portb_changed = (temp ^ portb) | io_changed[1];
  io_changed[1] = 0;
  portb_updated = true;
}
// 5d6c5c
//---------------------------------------------------------------------------

void PPI8255::writec(void)
{
Byte temp;

  temp = portc;
  portc = latch[2] & ~io[2];
  portc_changed = (temp ^ portc) | io_changed[2];
  io_changed[2] = 0;
  portc_updated = true;
}
// 5d6c7c
//---------------------------------------------------------------------------

void PPI8255::write(Word offset, Byte data)
{
Byte temp;
int bit;

  porta_changed = portb_changed = portc_changed = 0;
  porta_updated = portb_updated = portc_updated = false;
  switch ( offset & 3 ) {
    case 0: /* Port A write */
      latch[0] = data;
      writea();
      break;
    case 1: /* Port B write */
      latch[1] = data;
      writeb();
      break;
    case 2: /* Port C write */
      latch[2] = data;
      writec();
      break;
    case 3: /* Control Word */
      if ( data & 0x80 ) {
        groupA_mode = (data >> 5) & 3;
        groupB_mode = (data >> 2) & 1;
        if ( groupA_mode || groupB_mode )
          return;

        temp = io[0];
        io[0] = data & 0x10 ? 0xff : 0x00;
        io_changed[0] = temp ^ io[0];

        /* Port B direction */
        temp = io[1];
        io[1] = data & 0x02 ? 0xff : 0x00;
        io_changed[1] = temp ^ io[1];

        /* Port C upper and lower direction */
        temp = io[2];
        io[2] = (data & 0x08 ? 0xf0 : 0x00) | (data & 0x01 ? 0x0f : 0x00);
        io_changed[2] = temp ^ io[2];

        writea();
        writeb();
        writec();
      } else {
        /* bit set/reset */
        bit = (data >> 1) & 7;
        if ( data & 1 )
          latch[2] |= 1 << bit;
        else
          latch[2] &= ~(1 << bit);
        writec();
      }
      break;
  }
}
// 5d6c9c
//---------------------------------------------------------------------------
