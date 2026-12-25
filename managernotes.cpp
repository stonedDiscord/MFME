//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "interface.h"
#include "managernotes.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TGameNotes *GameNotes;
//---------------------------------------------------------------------------
__fastcall TGameNotes::TGameNotes(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TGameNotes::SpeedButton1Click(TObject *Sender)
{
  ModalResult = mrOk;
}
//---------------------------------------------------------------------------
void __fastcall TGameNotes::SpeedButton2Click(TObject *Sender)
{
  ModalResult = mrCancel;
}
//---------------------------------------------------------------------------
void __fastcall TGameNotes::FormShow(TObject *Sender)
{
  Name->Text = MainForm->Name->Caption;
  Manufacturer->Text = MainForm->Manufacturer->Caption;
  ReleaseDate->Text = MainForm->ReleaseDate->Caption;
  MachineType->Text = MainForm->MachineType->Caption;
  Technology->Text = MainForm->Technology->Caption;
  Stakes->Text = MainForm->Stakes->Caption;
  Prizes->Text = MainForm->Prizes->Caption;
  Notes->Text = MainForm->Notes->Text;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TGameNotes::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 54365c (11 bytes)
}
//---------------------------------------------------------------------------
