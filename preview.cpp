//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "preview.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TPreviewForm *PreviewForm;
//---------------------------------------------------------------------------
__fastcall TPreviewForm::TPreviewForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TPreviewForm::Print1Click(TObject *Sender)
{
  // V20TODO 5d85cc (440 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPreviewForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 5d8788 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPreviewForm::FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize)
{
  // V20TODO 5d87d8 (109 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPreviewForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5d8848 (17 bytes)
}
//---------------------------------------------------------------------------
