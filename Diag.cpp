//---------------------------------------------------------------------------

//#include <vcl.h>
#pragma hdrstop

#include "Diag.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TDataWindow *DataWindow;
//---------------------------------------------------------------------------
__fastcall TDataWindow::TDataWindow(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------

void __fastcall TDataWindow::SpeedButton1Click(TObject *Sender)
{
  Data->Clear();    
}
//---------------------------------------------------------------------------

void __fastcall TDataWindow::AddMessage(String Message,int unit)
{
  if ( (( unit & 0xf0 ) == 0x00 && Mux5->Checked ) ||
       (( unit & 0xf0 ) == 0x10 && Reel5->Checked ) ||
       (( unit & 0xf0 ) == 0xa0 && Pic->Checked ) ||
       (( unit & 0xf0 ) == 0xb0 && Misc->Checked) )
    Data->Lines->Add(Message);
}
//---------------------------------------------------------------------------


