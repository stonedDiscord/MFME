//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "grbase.h"
#include "comps.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TComponentsForm *ComponentsForm;
//---------------------------------------------------------------------------
__fastcall TComponentsForm::TComponentsForm(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TComponentsForm::CompView(void)
{
TGRBase *comp;
TListItem * item;

  ListView1->Items->Clear();
  ListView1->Items->BeginUpdate();

  for ( int i = 0; i < TGRBase::List.Count; i++ ) {
    comp = TGRBase::List[i];
    item = ListView1->Items->Add();
    item->Caption = IntToStr(comp->Number);
    item->SubItems->Add(comp->Name);
    item->SubItems->Add(IntToStr(comp->X));
    item->SubItems->Add(IntToStr(comp->Y));
    item->SubItems->Add(IntToStr(comp->Width));
    item->SubItems->Add(IntToStr(comp->Height));
    item->SubItems->Add(IntToStr(comp->Button));
    item->SubItems->Add(IntToStr(comp->Shortcut));
  }
  ListView1->Items->EndUpdate();
  ComponentsForm->Caption = IntToStr(TGRBase::List.Count) + " Components";
  Show();
}
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::Visible1Click(TObject *Sender)
{
  // V20TODO 42087c (398 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::PropertiesClick(TObject *Sender)
{
  // V20TODO 420ab0 (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::DeleteClick(TObject *Sender)
{
  // V20TODO 420b18 (218 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::AddToGroup1Click(TObject *Sender)
{
  // V20TODO 420efc (326 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::PopupMenuPopup(TObject *Sender)
{
  // V20TODO 421044 (445 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::SendToBack1Click(TObject *Sender)
{
  // V20TODO 421204 (67 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::BringToFront1Click(TObject *Sender)
{
  // V20TODO 421248 (67 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::DeleteNotInViewClick(TObject *Sender)
{
  // V20TODO 42128c (984 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TComponentsForm::ListViewColumnClick(TObject *Sender, TListColumn *Column)
{
  // V20TODO 4216b8 (149 bytes)
}
//---------------------------------------------------------------------------
