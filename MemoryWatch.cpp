//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "MemoryWatch.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TWatchForm *WatchForm;
//---------------------------------------------------------------------------
__fastcall TWatchForm::TWatchForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5bc43c (81 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::TypeChange(TObject *Sender)
{
  // V20TODO 5bc77c (51 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::ResetClick(TObject *Sender)
{
  // V20TODO 5bc7b0 (183 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::ColumnsChange(TObject *Sender)
{
  // V20TODO 5bc868 (51 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::DataMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 5bd884 (41 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::LabelClick(TObject *Sender)
{
  // V20TODO 5bd8b0 (266 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TWatchForm::FormShow(TObject *Sender)
{
  // V20TODO 5bd9bc (12 bytes)
}
//---------------------------------------------------------------------------
