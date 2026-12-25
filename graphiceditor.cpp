//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "graphiceditor.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TGraphicEditorForm *GraphicEditorForm;
//---------------------------------------------------------------------------
__fastcall TGraphicEditorForm::TGraphicEditorForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ScaleChange(TObject *Sender)
{
  // V20TODO 4c64ec (136 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LargeViewMouseLeave(TObject *Sender)
{
  // V20TODO 4c6b14 (194 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::BrightnessChange(TObject *Sender)
{
  // V20TODO 4c6bd8 (517 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LoadBitmapClick(TObject *Sender)
{
  // V20TODO 4c6de0 (862 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SaturationChange(TObject *Sender)
{
  // V20TODO 4c7140 (933 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SaveBitmapClick(TObject *Sender)
{
  // V20TODO 4c74e8 (157 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ApplyClick(TObject *Sender)
{
  // V20TODO 4c7614 (186 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ContrastChange(TObject *Sender)
{
  // V20TODO 4c83d8 (489 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ScrollClick(TObject *Sender)
{
  // V20TODO 4c85c4 (245 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ScrollSelection(TObject *Sender)
{
  // V20TODO 4c86bc (519 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::NewLayer1Click(TObject *Sender)
{
  // V20TODO 4c8ed4 (502 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::DeleteLayer1Click(TObject *Sender)
{
  // V20TODO 4c90cc (398 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LayerTabChange(TObject *Sender)
{
  // V20TODO 4c925c (167 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LoadBitmap1Click(TObject *Sender)
{
  // V20TODO 4c9304 (316 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LayerMenuPopup(TObject *Sender)
{
  // V20TODO 4c94ac (48 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LayerVisibleClick(TObject *Sender)
{
  // V20TODO 4c94dc (1 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::CollapseLayers1Click(TObject *Sender)
{
  // V20TODO 4c94e0 (164 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LayerClear1Click(TObject *Sender)
{
  // V20TODO 4c9598 (92 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::UndoClick(TObject *Sender)
{
  // V20TODO 4c987c (86 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::RedoClick(TObject *Sender)
{
  // V20TODO 4c98d4 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SetColour1Click(TObject *Sender)
{
  // V20TODO 4c9924 (43 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ModifyColour1Click(TObject *Sender)
{
  // V20TODO 4c9950 (66 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::UniqueColour1Click(TObject *Sender)
{
  // V20TODO 4c9994 (147 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Copy1Click(TObject *Sender)
{
  // V20TODO 4c9a28 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Paste1Click(TObject *Sender)
{
  // V20TODO 4c9a48 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::GrayScaleClick(TObject *Sender)
{
  // V20TODO 4c9a60 (58 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::DrawColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 4c9a9c (53 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 4c9ad4 (114 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ResizeBitmap1Click(TObject *Sender)
{
  // V20TODO 4c9b50 (719 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LampMask1Click(TObject *Sender)
{
  // V20TODO 4c9e20 (141 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::TransparencyChange(TObject *Sender)
{
  // V20TODO 4c9eb0 (223 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ShowCheckerBoardClick(TObject *Sender)
{
  // V20TODO 4c9f90 (32 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::DrawModeClick(TObject *Sender)
{
  // V20TODO 4c9fb0 (40 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::GradientMask1Click(TObject *Sender)
{
  // V20TODO 4c9fd8 (136 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::StretchClick(TObject *Sender)
{
  // V20TODO 4ca060 (465 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::StretchSelection(TObject *Sender)
{
  // V20TODO 4ca234 (501 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SetTransparencyClick(TObject *Sender)
{
  // V20TODO 4ca42c (139 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ClearTransparencyClick(TObject *Sender)
{
  // V20TODO 4ca4b8 (145 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ClearTransparentClick(TObject *Sender)
{
  // V20TODO 4ca54c (140 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::StatusBar1DrawPanel(TStatusBar *StatusBar, TStatusPanel *Panel, const TRect &Rect)
{
  // V20TODO 4ca5d8 (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::DiscReelEditorClick(TObject *Sender)
{
  // V20TODO 4ca60c (151 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::MaskColourClick(TObject *Sender)
{
  // V20TODO 4ca6e0 (11 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::FloodFillDiffChange(TObject *Sender)
{
  // V20TODO 4ca6ec (124 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::PerColourTransparencyChange(TObject *Sender)
{
  // V20TODO 4ca768 (219 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LargeViewMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 4ca844 (158 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LargeViewMouseMove(TObject *Sender, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 4ca8e4 (58 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::LargeViewMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 4ca920 (52 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SetBrightnessClick(TObject *Sender)
{
  // V20TODO 4ca954 (201 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SliderExit(TObject *Sender)
{
  // V20TODO 4cae3c (128 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SliderEnter(TObject *Sender)
{
  // V20TODO 4caebc (13 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 4caf90 (374 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::SaveSelectionClick(TObject *Sender)
{
  // V20TODO 4cb154 (162 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Copy2Click(TObject *Sender)
{
  // V20TODO 4cb1f8 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Delete1Click(TObject *Sender)
{
  // V20TODO 4cb214 (85 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Cut1Click(TObject *Sender)
{
  // V20TODO 4cb26c (194 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::Fill1Click(TObject *Sender)
{
  // V20TODO 4cb330 (330 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ShapeMenuPopup(TObject *Sender)
{
  // V20TODO 4cb47c (124 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::UndoMove1Click(TObject *Sender)
{
  // V20TODO 4cb4f8 (12 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::ModeClick(TObject *Sender)
{
  // V20TODO 4cb504 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::UndoStretchScroll1Click(TObject *Sender)
{
  // V20TODO 4cb520 (12 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGraphicEditorForm::MaskBackground1Click(TObject *Sender)
{
  // V20TODO 4cb57c (242 bytes)
}
//---------------------------------------------------------------------------
