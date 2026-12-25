//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "interface.h"
#include "notes.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TLayoutNotes *LayoutNotes;
//---------------------------------------------------------------------------
__fastcall TLayoutNotes::TLayoutNotes(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TLayoutNotes::NotesChange(TObject *Sender)
{
    MainForm->LayoutChanged();
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize)
{
  // V20TODO 5cf768 (63 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::FormResize(TObject *Sender)
{
  // V20TODO 5cf7a8 (87 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5cf800 (82 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
  // V20TODO 5cf854 (62 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::LoadNotes1Click(TObject *Sender)
{
  // V20TODO 5cf894 (654 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::LoadImage1Click(TObject *Sender)
{
  // V20TODO 5cfb24 (211 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::ClearNotesClick(TObject *Sender)
{
  // V20TODO 5cfbf8 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::ToggleClick(TObject *Sender)
{
  // V20TODO 5cfc48 (65 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::ClearImageClick(TObject *Sender)
{
  // V20TODO 5cfc8c (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::Exit1Click(TObject *Sender)
{
  // V20TODO 5cfe54 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TLayoutNotes::FormKeyPress(TObject *Sender, System::WideChar &Key)
{
  // V20TODO 5cfe5c (114 bytes)
}
//---------------------------------------------------------------------------
