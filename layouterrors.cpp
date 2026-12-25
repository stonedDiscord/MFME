//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "layouterrors.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TErrorsForm *ErrorsForm;
//---------------------------------------------------------------------------
__fastcall TErrorsForm::TErrorsForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TErrorsForm::TreeView1Click(TObject *Sender)
{
  // V20TODO 527760 (65 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TErrorsForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5277a4 (19 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TErrorsForm::TreeView1Editing(TObject *Sender, TTreeNode *Node, bool &AllowEdit)
{
  // V20TODO 5290d0 (13 bytes)
}
//---------------------------------------------------------------------------
