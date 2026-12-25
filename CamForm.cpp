//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "CamForm.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TDisplayCamsForm *DisplayCamsForm;
//---------------------------------------------------------------------------
__fastcall TDisplayCamsForm::TDisplayCamsForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TDisplayCamsForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 419040 (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDisplayCamsForm::FormDestroy(TObject *Sender)
{
  // V20TODO 419470 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDisplayCamsForm::PositionMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 419518 (45 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDisplayCamsForm::PositionMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 419548 (14 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDisplayCamsForm::PositionMouseMove(TObject *Sender, TShiftState Shift, int X, int Y)
{
  // V20TODO 419558 (240 bytes)
}
//---------------------------------------------------------------------------
