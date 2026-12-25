//
//
//	Ls138.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "ls138.h"

//---------------------------------------------------------------------------
void ls138::reset(int Atimeout)                                     // 52ad88
{
	column = 0;
    timer = 0;
    enabled = false;
    reserved8 = 0;
    timeout = Atimeout;
}
//---------------------------------------------------------------------------
void ls138::write_A0(Byte x)                                        // 52ad9c
{
    reserved8 = 0;
	if ( x ) {
        enabled = true;
		column |= 1;
        timer = timeout;
	} else
		column &= 6;
}
//---------------------------------------------------------------------------
void ls138::write_A1(Byte x)                                        // 52adb8
{
    reserved8 = 0;
	if ( x )
		column |= 2;
	else
		column &= 5;
}
//---------------------------------------------------------------------------
void ls138::write_A2(Byte x)                                        // 52adc8
{
    reserved8 = 0;
	if ( x )
		column |= 4;
	else
		column &= 3;
}
//---------------------------------------------------------------------------
