//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "hexview.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
THexViewerForm *HexViewerForm;
//---------------------------------------------------------------------------
__fastcall THexViewerForm::THexViewerForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::FormShow(TObject *Sender)
{
  // V20TODO 4d4bf8 (12 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::SearchClick(TObject *Sender)
{
  // V20TODO 4d4c04 (1153 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 4d512c (70 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 4d5174 (41 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::SearchTypeClick(TObject *Sender)
{
  // V20TODO 4d51a0 (216 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::ResetClick(TObject *Sender)
{
  // V20TODO 4d5278 (47 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::DisplayCode1Click(TObject *Sender)
{
  // V20TODO 4d52a8 (136 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::DisplayMemory1Click(TObject *Sender)
{
  // V20TODO 4d5330 (136 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::AddReadBP1Click(TObject *Sender)
{
  // V20TODO 4d53b8 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall THexViewerForm::AddWriteBP1Click(TObject *Sender)
{
  // V20TODO 4d53e4 (44 bytes)
}
//---------------------------------------------------------------------------
