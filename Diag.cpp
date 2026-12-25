//---------------------------------------------------------------------------

//#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdarg.h>

#include "Diag.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TDataWindow *DataWindow;
//---------------------------------------------------------------------------
__fastcall TDataWindow::TDataWindow(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TDataWindow::SpeedButton1Click(TObject *Sender)
{
  Data->Clear();    
}
//---------------------------------------------------------------------------

// The check box for each group of 16 message numbers

static const unsigned int filter_bits[16] = {			// a6533c
  0x20, 0x40, 0x400, 0x800, 0x0, 0x0, 0x200, 0x0,
  0x80, 0x100, 0x4, 0x1, 0x2, 0x8, 0x0, 0x0
};

void __fastcall TDataWindow::AddMessage(const char *msg, int unit)
{
  if ( (filter_bits[(unit & 0xff) >> 4] & Filter) && Data )
    Data->Lines->Add(msg);
}
// 457304
//---------------------------------------------------------------------------

void __cdecl TDataWindow::AddMessage(int unit, const char *fmt, ...)
{
  char text[1024];
  va_list args;

  if ( filter_bits[(unit & 0xff) >> 4] & Filter ) {
    va_start(args, fmt);
    vsprintf(text, fmt, args);
    va_end(args);
    Data->Lines->Add(text);
  }
}
// 457398
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TDataWindow::ClearButtonClick(TObject *Sender)
{
  // V20TODO 457388 (15 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDataWindow::BoxClick(TObject *Sender)
{
  // V20TODO 4574c8 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDataWindow::FormShow(TObject *Sender)
{
  // V20TODO 4574f8 (8 bytes)
}
//---------------------------------------------------------------------------
