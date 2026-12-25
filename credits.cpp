//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "credits.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "zPanel2"
#pragma resource "*.dfm"
TCredit *Credit;

//---------------------------------------------------------------------------
__fastcall TCredit::TCredit(TComponent* Owner)
    : TForm(Owner)
{
int count;
char *chr_ptr;
int sum = 0;

  for ( count = 0; count < scroll->Lines->Count; count++ ) {
    chr_ptr = scroll->Lines->Strings[count].c_str();
    for ( ; *chr_ptr ; chr_ptr++)
      sum += *chr_ptr;
  }
  if ( sum != 71110 )
    ;
}
//---------------------------------------------------------------------------

void __fastcall TCredit::FormClose(TObject *Sender, TCloseAction &Action)
{
  Release();
  Credit = NULL;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TCredit::scrollMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 42e1e0 (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TCredit::scrollMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 42e1f4 (23 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TCredit::FormShow(TObject *Sender)
{
  // V20TODO 42e238 (348 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TCredit::scrollCompleted(TObject *Sender)
{
  // V20TODO 42e4a0 (17 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TCredit::CloseButtonClick(TObject *Sender)
{
  // V20TODO 42e4b4 (161 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TCredit::LogoClick(TObject *Sender)
{
  // V20TODO 42e558 (291 bytes)
}
//---------------------------------------------------------------------------
