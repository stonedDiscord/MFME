//---------------------------------------------------------------------------

#include <vcl.h>
//#include <registry.hpp>
#pragma hdrstop

#include "prefs.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TGeneralConfig *GeneralConfig;
//---------------------------------------------------------------------------
__fastcall TGeneralConfig::TGeneralConfig(TComponent* Owner)
    : TForm(Owner)
{
  loaded = false;
  RegFile = new TRegIniFile("SOFTWARE\\CJW");
  Draggablereels->Checked = ReadBool("DragReels");
  ConvertReel->Checked = ReadBool("ConvertReel");
  MeterPanelResize->Checked = ReadBool("MeterPanelResize");
  NoAboutBox->Checked = ReadBool("NoAboutBox");
  StartInGameManager->Checked = ReadBool("GameManager");
  MeterPanelOff->Checked = ReadBool("MeterPanelOff");
  LongTermMeters->Checked = ReadBool("LongTermMeters");
  FileNames->Checked = ReadBool("UseFileNames");
  ActiveInEdit->Checked = ReadBool("ActiveInEdit");
  EscQuitsProgram->Checked = ReadBool("ESCQuitsProgram");
  HighPriority->Checked = ReadBool("HighPriority");
  RegFile->Free();
  loaded = true;
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::DraggablereelsClick(TObject *Sender)
{
  SaveBool("DragReels", Draggablereels->Checked);
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::ConvertReelClick(TObject *Sender)
{
  SaveBool("ConvertReel", ConvertReel->Checked);
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::MeterPanelResizeClick(TObject *Sender)
{
  SaveBool("MeterPanelResize", MeterPanelResize->Checked);
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::SaveBool(String name, bool value)
{
  if ( loaded ) {
    RegFile = new TRegIniFile("SOFTWARE\\CJW");
    RegFile->WriteBool("MFME",name,value);
    RegFile->Free();
  }
}
//---------------------------------------------------------------------------
bool __fastcall TGeneralConfig::ReadBool(String name)
{
bool result;

  result = RegFile->ReadBool("MFME",name,false);
  return result;
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::NoAboutBoxClick(TObject *Sender)
{
  SaveBool("NoAboutBox", NoAboutBox->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::StartInGameManagerClick(TObject *Sender)
{
  SaveBool("GameManager", StartInGameManager->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::MeterPanelOffClick(TObject *Sender)
{
  SaveBool("MeterPanelOff", MeterPanelOff->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::LongTermMetersClick(TObject *Sender)
{
  SaveBool("LongTermMeters", LongTermMeters->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::FileNamesClick(TObject *Sender)
{
  SaveBool("UseFileNames", FileNames->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::ActiveInEditClick(TObject *Sender)
{
  SaveBool("ActiveInEdit", ActiveInEdit->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::EscQuitsProgramClick(TObject *Sender)
{
  SaveBool("EscQuitsProgram", EscQuitsProgram->Checked);
}
//---------------------------------------------------------------------------

void __fastcall TGeneralConfig::HighPriorityClick(TObject *Sender)
{
  SaveBool("HighPriority", HighPriority->Checked);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::startInGameManagerClick(TObject *Sender)
{
  // V20TODO 5d7834 (20 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::FormShow(TObject *Sender)
{
  // V20TODO 5d7848 (184 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5d7900 (148 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::DefaultScreenModeChange(TObject *Sender)
{
  // V20TODO 5d7994 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::TrackBallResChange(TObject *Sender)
{
  // V20TODO 5d79b4 (126 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::NativeMonitorChange(TObject *Sender)
{
  // V20TODO 5d7a34 (131 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::SlideShowChange(TObject *Sender)
{
  // V20TODO 5d7ab8 (102 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::CheckboxClick(TObject *Sender)
{
  // V20TODO 5d7b20 (42 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::ClearHistoryClick(TObject *Sender)
{
  // V20TODO 5d7dd8 (11 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::EffectsSliderChange(TObject *Sender)
{
  // V20TODO 5d7de4 (114 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::ResetPositionInfoClick(TObject *Sender)
{
  // V20TODO 5d7e58 (181 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::NativeAudioChange(TObject *Sender)
{
  // V20TODO 5d7f10 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::ResetManagerClick(TObject *Sender)
{
  // V20TODO 5d8054 (177 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TGeneralConfig::DragLimitChange(TObject *Sender)
{
  // V20TODO 5d8108 (102 bytes)
}
//---------------------------------------------------------------------------
