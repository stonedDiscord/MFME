//
//
//	serlatch.cpp
//
//	Collects bytes from a clock and a data line
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "serlatch.h"

//---------------------------------------------------------------------------

serial_latch::serial_latch()
{
  reset(0);
}
// 40ff0c
//---------------------------------------------------------------------------

void serial_latch::reset(int Aclock)
{
  clock = Aclock ? 1 : 0;
  count = 0;
  shift = 0;
  ready = false;
  unk0c = true;
}
// 40ff3c
//---------------------------------------------------------------------------

void serial_latch::shift_in(Byte bit)
{
  shift = (shift << 1) | bit;
  if ( ++count == 8 ) {
    count = 0;
    data = shift;
    ready = true;
  }
}
//---------------------------------------------------------------------------

// Inverted data is taken on the falling clock while selected
void serial_latch::write(int select, int Aclock, int Adata)
{
  Aclock = Aclock ? 1 : 0;
  if ( !select ) {
    if ( selected )
      reset(0);
    selected = 0;
    clock = Aclock;
    return;
  }
  selected = 1;
  if ( Aclock != clock ) {
    clock = Aclock;
    if ( !clock )
      shift_in(!Adata);
  }
}
// 40ff5c
//---------------------------------------------------------------------------

void serial_latch::write(int Aclock, int Adata)
{
  if ( Aclock > 1 )
    Aclock = 1;
  if ( Aclock != clock ) {
    clock = Aclock;
    if ( !clock )
      shift_in(Adata != 0);
  }
}
// 40ffd4
//---------------------------------------------------------------------------
