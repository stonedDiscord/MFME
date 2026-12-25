//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "browser.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TGroupBrowser *GroupBrowser;
//---------------------------------------------------------------------------
__fastcall TGroupBrowser::TGroupBrowser(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::DirectoryListBox1Change(TObject *Sender)
{
  // V20TODO 417730 (119 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::FileListBox1Click(TObject *Sender)
{
  // V20TODO 4177a8 (419 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::ViewerResize(TObject *Sender)
{
  // V20TODO 417960 (102 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::LoadtoClip1Click(TObject *Sender)
{
  // V20TODO 4179c8 (180 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::FormShow(TObject *Sender)
{
  // V20TODO 417a7c (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::ViewerMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 417aa8 (235 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::ResetClick(TObject *Sender)
{
  // V20TODO 417d30 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::BrowseClick(TObject *Sender)
{
  // V20TODO 417d4c (426 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::Delete1Click(TObject *Sender)
{
  // V20TODO 417fb0 (206 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::ViewerEndDrag(TObject *Sender, TObject *Target, int X, int Y)
{
  // V20TODO 418080 (21 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGroupBrowser::ViewerDragOver(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept)
{
  // V20TODO 418098 (13 bytes)
}
//---------------------------------------------------------------------------
