//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "backup.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TBackupForm *BackupForm;
//---------------------------------------------------------------------------
__fastcall TBackupForm::TBackupForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TBackupForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 4101e4 (11 bytes)
}
//---------------------------------------------------------------------------
