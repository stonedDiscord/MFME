//---------------------------------------------------------------------------

#include <classes.hpp>
#pragma hdrstop

#include <stdio.h>
#include "samples.h"
#include "shared.h"
#include "sample.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TSampler *Sampler;
TSampler *SampleWindow;
TSampler *EffectWindow;

//---------------------------------------------------------------------------
__fastcall TSampler::TSampler(TComponent* Owner)
    : TForm(Owner)
{
String line;
int Length;
char buffer[30];

  if ( Sound ) {
    for ( int i = 0; i < 200; i++ ) {
      Length = Sound->RealDetails(i);
      if ( Length > 8) {
        sprintf(buffer,"%03d %X", i, Length);
        ListBox1->Items->Add(AnsiString(buffer));
      }
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SpeedButton1Click(TObject *Sender)
{
String item;
int nbr;

  if ( ListBox1->ItemIndex != -1 ) {
    item = ListBox1->Items->Strings[ListBox1->ItemIndex];
    nbr = item.SubString(1,3).ToIntDef(0);
    Sound->PlaySample(nbr);
  }
}
//---------------------------------------------------------------------------
void __fastcall TSampler::FormClose(TObject *Sender, TCloseAction &Action)
{
  Release();
  Sampler = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SaveClick(TObject *Sender)
{
String item;
int nbr;

  if ( ListBox1->ItemIndex != -1 ) {
    item = ListBox1->Items->Strings[ListBox1->ItemIndex];
    nbr = item.SubString(1,3).ToIntDef(0);
    Sound->SaveToFile(nbr,IntToStr(nbr) + ".wav");
  }
}
//---------------------------------------------------------------------------

void __fastcall TSampler::ApplyClick(TObject *Sender)
{
   Sound->AdjustRate( Rate->Text.ToIntDef(16000) );
   Apply->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TSampler::FormShow(TObject *Sender)
{
  Rate->Text = IntToStr(SampleFreq);
}
//---------------------------------------------------------------------------

void __fastcall TSampler::RateChange(TObject *Sender)
{
  Apply->Enabled = true;    
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TSampler::SaveClickAllClick(TObject *Sender)
{
  // V20TODO 5fd9d4 (665 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::StopClick(TObject *Sender)
{
  // V20TODO 5fdc70 (128 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SampleListSelectItem(TObject *Sender, TListItem *Item, bool Selected)
{
  // V20TODO 5fdcf0 (393 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::VolumeChange(TObject *Sender)
{
  // V20TODO 5fde98 (180 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SampleListClick(TObject *Sender)
{
  // V20TODO 5fdf4c (389 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::AllClick(TObject *Sender)
{
  // V20TODO 5fe0d4 (451 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::Timer1Timer(TObject *Sender)
{
  // V20TODO 5fe298 (244 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SampleListColumnClick(TObject *Sender, TListColumn *Column)
{
  // V20TODO 5fe38c (106 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::SampleListKeyUp(TObject *Sender, WORD &Key, TShiftState Shift)
{
  // V20TODO 5fe3f8 (14 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::RefreshClick(TObject *Sender)
{
  // V20TODO 5fe810 (41 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::LoopClick(TObject *Sender)
{
  // V20TODO 5fe83c (373 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSampler::GetTune(TObject *Sender)
{
  // V20TODO 5fe9b4 (675 bytes) signature assumed
}
//---------------------------------------------------------------------------
