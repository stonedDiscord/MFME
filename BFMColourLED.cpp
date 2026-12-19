//
//
//	BFMalpha.cpp
//
//	(C) C.J.Wren 2003
//
#include "typedefs.h"
//#include "diag.h"
#include "BFMColourLED.h"

extern char buffer[];

BFMColourLED::BFMColourLED()
{
	reset();
}

BFMColourLED::~BFMColourLED()
{
}

void BFMColourLED::reset(void)
{
	Byte	count;

	clk = 0;		// Clear Clk bit
	ch_pos = 0;
    scroll_pos = 0;
	clks = 0;
    nbr_digits = 16;

  // Reset display RAM
	for ( count = 0; count < 16; count++ )
		chs[count] = 0x20;

    intensity = 31;
    ch = 0;
    intensity_next = false;
    window_start = 0;
    window_end = 15;
    mode = 0;
}

void BFMColourLED::enable(Byte e)
{
   if ( e ) {
    enabled = true;
   } else {
    enabled = false;
	reset();
//    sprintf(buffer, "LED Reset");
//    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
    display_changed++;
    intensity_changed++;
   }
}

void BFMColourLED::write_all(int Reset, int Clock, int Data)
{
  Data = Data ? 0 : 1;
  Clock = Clock ? 1 : 0;
  Reset = Reset ? 1 : 0;

//  sprintf(buffer, "Alpha Write %d %d %d ", Reset, Clock, Data);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);

  if ( Reset ) {
    if ( !enabled ) {
      enabled = true;
    }
  } else {
//    sprintf(buffer, "**** Alpha Reset %d", enabled);
//    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
    if ( enabled ) {
      reset();
      display_changed++;
      intensity_changed++;
    }
    enabled = false;
    clk = Clock;
    return;
  }
  if ( Clock != clk ) {
    write_clock(Clock, Data);
    clk = Clock;
  }
}

void BFMColourLED::write_clock(int c, int data)
{

  if ( clk != c ) {
    if ( !c ) {
      ch = ( ch << 1 ) | data;
      clks++;
      if ( clks == 8 ) {
        clks = 0;
        do_char((int)ch);
      }
    }
    clk = c;
  }
}

void BFMColourLED::do_char(int x)
{
//  sprintf(buffer, "Colour LED %02X", x);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);

}

void __fastcall BFMColourLED::SaveToStream(Byte *&ptr)
{
  savestate(ptr,clk);
  savestate(ptr,ch_pos);
  savestate(ptr,ch);
  savestate(ptr,clks);
  savestate(ptr,nbr_digits);
  savestate(ptr,chs);
  savestate(ptr,enabled);
  savestate(ptr,intensity);
}
void __fastcall BFMColourLED::LoadFromStream(Byte *&ptr)
{
  readstate(ptr,clk);
  readstate(ptr,ch_pos);
  readstate(ptr,ch);
  readstate(ptr,clks);
  readstate(ptr,nbr_digits);
  readstate(ptr,chs);
  readstate(ptr,enabled);
  readstate(ptr,intensity);
  display_changed++;
  intensity_changed++;
//  Fruit->do_display();
}

