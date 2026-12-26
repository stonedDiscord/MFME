//---------------------------------------------------------------------------
#include <vcl.h>
#include <regstr.h>
#include <registry.hpp>
#pragma hdrstop

#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <filectrl.hpp>
#include <io.h>
#include <dir.h>
#include <sys\stat.h>
#include "easycompression.hpp"

#include "shared.h"
#include "interface.h"
#include "debug.h"
#include "secmeter.h"
#include "diag.h"
#include "iomonitor.h"
#include "reeleditor.h"
#include "properties.h"
#include "credits.h"
#include "Configuration.h"
#include "chredit.h"
#include "mpu3.h"
#include "mpu4.h"
#include "mpu5.h"
#include "impact.h"
#include "scorpion2.h"
#include "dotmatrix.h"
#include "scorpion4.h"
#include "sys80.h"
#include "m1a.h"
#include "mps2.h"
#include "ace1.h"
#include "sys80.h"
#include "space.h"
#include "ecoinsnd.h"
#include "electrocoin.h"
#include "proconn.h"
#include "samples.h"
#include "snap.h"

//---------------------------------------------------------------------------
#pragma link "Lamps"
#pragma link "Seven"
#pragma link "Std2"
#pragma link "zBtn2"
#pragma link "zLed"
#pragma link "Gpshape"
#pragma link "Lamp2"
#pragma link "CanvasPanel"
#pragma link "Reel"
#pragma link "Frame2"
//#pragma link "Ledgadgt"
#pragma link "GR32_Image"
#pragma resource "*.dfm"
#pragma resource "alpha.res"

#pragma package(smart_init)
TMainForm *MainForm;
TSystem *Fruit;
TSystem *Display;
Sample *Sound;
#define UNLOCKED

const char *arch_types[] = {
  "Unknown",
  "MPU3",
  "MPU4",
  "MPU5",
  "IMPACT",
  "SCORPION4",
  "M1AB",
  "MPS2",
  "ACE1",
  "SCORPION2",
  "DOTMATRIX",
  "SYSTEM80",
  "spACE",
  "ECOINSND",
  "ELECTROCOIN"
};

static int coinmasks[] = { 0x08, 0x0c, 0x0b, 0x0e, 0x0d, 0x1a, 0x1f,
                           0x10, 0x38, 0xd0, 0xb0, 0x58, 0xf8,
                           0x58, 0xf8,
                           0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80};

//char buffer[30000];

void LayoutChanged(void)
{
  MainForm->LayoutChanged();
}
void UpdateMeters(void)
{
  MainForm->UpdateMeters();
}
void LoadMPU5Sound(int length)
{
  MainForm->LoadMPU5Sound(length);
}
//---------------------------------------------------------------------------
__fastcall TMainForm::TMainForm(TComponent* Owner)
	: TForm(Owner)
{
unsigned long a, b;
int loop;
char buffer[10];
bool result;

  TRegIniFile *RegFile = new TRegIniFile("SOFTWARE\\CJW");
  KeyPreview = TRUE;
  State = 0;

  RegisterClass(__classid(TLamp));
  RegisterClass(__classid(TLamp2));
  RegisterClass(__classid(TImage));
  RegisterClass(__classid(TSevenSegment));
//  RegisterClass(__classid(TLEDLabel));
  RegisterClass(__classid(TzNWColorBtn));
  RegisterClass(__classid(TzcShapeBitColBtn));
  RegisterClass(__classid(TCheckBox));
  RegisterClass(__classid(TLabel));
  RegisterClass(__classid(TzLed));
  RegisterClass(__classid(TReel));
  RegisterClass(__classid(TFrame2));
  RegisterClass(__classid(TAlpha));
  RegisterClass(__classid(TDiscReel));
  RegisterClass(__classid(TBandReel));
  RegisterClass(__classid(TFancyReel));
  RegisterClass(__classid(TDotmatrix));
  RegisterClass(__classid(TDotAlpha));
  RegisterClass(__classid(TBFMLED));
  ResName = "";
  GameName[0] = 0;
  CharLoaded = false;
  MonitorActive = false;
  SampleFreq = 16000;
  PathName = ExtractFilePath(Application->ExeName);
  ROMList = new TStringList();
  DOTROMList = new TStringList();
  GetVolumeInformation("c:\\", NULL, 0, &sn, &a, &b, NULL, 0);
  layoutsn = sn;
  SoundList = new TStringList();
  Sound = new Sample();
  SampleRate = SAMPLERATE;
  if ( Sound->Init(Handle, &SampleRate) == false )
  {
    Application->MessageBox("DirectSound initialisation failed.", "Error", MB_OK | MB_ICONWARNING);
    delete Sound;
    Sound = NULL;
    NoSound = true;
  } else {
    NoSound = false;
    if ( SampleRate != SAMPLERATE ) {
      sprintf(buffer,"Sampling rate reduced to %dbps", SampleRate);
      Application->MessageBox(buffer, "Warning", MB_OK | MB_ICONWARNING);
    }
  }
  ReleaseGroup();
  VTP = RegFile->ReadInteger("MFME","VTP",0);
  ScanDir = RegFile->ReadString("MFME","BrowseDir", PathName);
  for ( loop = 0; loop < 10; loop++ ) {
    sprintf(buffer,"history%d", loop);
    history[loop] = RegFile->ReadString("MFME", AnsiString(buffer), "");
  }
  UpdateHistory();
  RegFile->RootKey = HKEY_LOCAL_MACHINE;
  result = RegFile->OpenKey("Software\\Microsoft\\Windows",false);
  if ( !result )
    result = RegFile->OpenKey("Software\\Microsoft\\Windows NT",false);
  if ( !result ) {
    Application->MessageBox("Registry read failed", "Error", MB_OK | MB_ICONWARNING);
  } else {
    ID = RegFile->ReadString("CurrentVersion","ProductID", PathName);
    User = RegFile->ReadString("CurrentVersion","RegisteredOwner", PathName);
  }
  RootDir->Text = ScanDir;
  CurrGamePath = ScanDir;
  SetCurrentDirectory(ScanDir.c_str());
  ForceCurrentDirectory = true;
  sprintf( buffer, "%8d", VTP);
  VTPmeter->Text = AnsiString(buffer);
  RegFile->Free();
  for ( loop = 0; loop < 8; loop++ )
    sortstat[loop] = 1;
  DoorSwitch = 0;
  CashSwitch = 0;
  done = true;
  MainPanel = new TCanvasPanel(this);
  MainPanel->Parent = this;
  MainPanel->Align = alClient;
  MainPanel->OnMouseDown = MainPanelMouseDown;
  MainPanel->OnMouseMove = MainPanelMouseMove;
  MainPanel->OnMouseUp = MainPanelMouseUp;
  MainPanel->OnDragOver = MainPanelDragOver;
  MainPanel->OnDragDrop = MainPanelDragDrop;
  MainPanel->SendToBack();
  MainCanvas = new TCanvas();
  MainDebug = new TDebugForm(this);
  MatrixDebug = new TDebugForm(this);
  Screen->Cursor = crDefault;

  //if(Config) // if this exists, SAVE_MAME_LAYOUT flag is set to 1 in MFME.cpp
  {
    mSaveMAMELayoutFlagEnabled = true;
    SaveMAMELayout();
  }

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CheckBoxClick(TObject *Sender)
{

  if ( ((TCheckBox *)Sender)->Checked ) {
    MatrixChange( Sender, true);
  } else {
    MatrixChange( Sender, false);
  }
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadMPU3ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "MPU3 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = BARCREST_MPU3;
      Sound->SetSampleRate(64000);
      Fruit = new TMPU3(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadMPU4ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "MPU4 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = BARCREST_MPU4;
      Sound->SetSampleRate(16000);
      Fruit = new TMPU4(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ShapeMouseDown(TObject *Sender,

      TMouseButton Button, TShiftState Shift, int X, int Y)
{
tagPOINT tp, P;
String type;
int TX,TY;

  if ( EditMode ) {
    P = Classes::Point(X,Y);
    tp = MainPanel->ScreenToClient(((TControl *)Sender)->ClientToScreen(P));
    TX = tp.x;
    TY = tp.y;
    if ( Button == mbLeft ) {
      if ( Shift.Contains(ssShift) ) {
        if ( IsInGroup(Sender) )
          RemoveFromGroup(Sender);
        else
          AddToGroup(Sender);
      } else {
        if ( Shift.Contains(ssCtrl) ) {
          if ( Sender->ClassNameIs("TLamp2") ||
               ( Sender->ClassNameIs("TzcShapeBitColBtn") &&
                 _HasLamp(((TControl *)Sender)->Tag)) )
            ((TControl *)Sender)->BeginDrag(TRUE,0);
        } else {
          FMove = true;
          BiasX = X;
          BiasY = Y;
          if ( IsInGroup(Sender) ) {
            if ( FResize ) {
              FResizing = true;
              FMove = false;
            } else {
              BiasX = TX - group.left;
              BiasY = TY - group.top;
            }
          } else if ( PropertiesForm->Visible && Sender != PropertiesForm->sel_ptr ) {
            menu_ptr = (TControl *)Sender;
            PropertiesForm->Update();
          }
        }
      }
    } else if ( Button == mbRight && !Shift.Contains(ssLeft) ) {
      tp = MainPanel->ClientOrigin;
      if ( IsInGroup( Sender ) ) {
        Apply1->Enabled = true;
        switch ( CopyType ) {
          case 0:
            Apply1->Caption = "Apply";
            Apply1->Enabled = false;
            break;
          case 1:
            Apply1->Caption = "Apply Text";
            break;
          case 2:
            Apply1->Caption = "Apply Font";
            break;
          case 4:
            Apply1->Caption = "Apply Size";
            break;
          case 8:
            Apply1->Caption = "Apply Shape";
            break;
          case 16:
            Apply1->Caption = "Apply Colour";
            break;
          case 31:
            Apply1->Caption = "Apply All";
            break;
        }
        if ( group.items == 2 )
          Swap->Enabled = true;
        else
          Swap->Enabled = false;
        AlignmentMenu->Popup(tp.x + TX, tp.y + TY);
      } else {
        menu_ptr = (TControl *)Sender;
        type = menu_ptr->ClassName();
        Apply2->Enabled = true;
        switch ( CopyType ) {
          case 0:
            Apply2->Caption = "Apply";
            Apply2->Enabled = false;
            break;
          case 1:
            Apply2->Caption = "Apply Text";
            break;
          case 2:
            Apply2->Caption = "Apply Font";
            break;
          case 4:
            Apply2->Caption = "Apply Size";
            break;
          case 8:
            Apply2->Caption = "Apply Shape";
            break;
          case 16:
            Apply2->Caption = "Apply Colour";
            break;
          case 31:
            Apply2->Caption = "Apply All";
            break;
        }
        PropertiesMenu->Popup(tp.x + TX, tp.y + TY);
      }
    }
  } else
    if ( Button == mbLeft )
      if ( Sender->ClassNameIs("TzcShapeBitColBtn") ||
           (Sender->ClassNameIs("TLamp2") && (((TControl *)Sender)->Tag & (_ButtonMask | _CoinMask))) )
        MatrixChange( Sender, true);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ShapeMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
struct Points *pptr;

  if ( EditMode ) {
    if ( FResizing ) {
      pptr = group.ptr;
      DrawFrame(pptr->TheRect);
      Application->ProcessMessages();
      pptr->comp->SetBounds( pptr->TheRect.Left + 2,
                             pptr->TheRect.Top + 2,
                             pptr->TheRect.Right - pptr->TheRect.Left - 3,
                             pptr->TheRect.Bottom - pptr->TheRect.Top - 3);
      FResizing = false;
//      MainPanel->Repaint();
      Application->ProcessMessages();
      DrawFrame(pptr->TheRect);
      CalculateGroupSize();
    } else {
      if ( group.ptr != NULL ) {
        for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
          DrawFrame(pptr->TheRect);
        Application->ProcessMessages();
        for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
          pptr->comp->SetBounds( pptr->TheRect.Left + 2,
                                 pptr->TheRect.Top + 2,
                                 pptr->comp->Width,
                                 pptr->comp->Height);
          if ( !pptr->comp->ClassNameIs("TFrame2") )
            pptr->comp->BringToFront();
        }
        Application->ProcessMessages();
        for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
          DrawFrame(pptr->TheRect);
//        MainPanel->Repaint();
      }// else {
//        if ( FMove && Sender->ClassNameIs("TLamp2") && LampMode ) {
//          ExtractBitmapClick((TLamp2 *)Sender);
//        }
//      }
      FMove = false;
    }
  } else
    if ( Button == mbLeft )
      if ( Sender->ClassNameIs("TzcShapeBitColBtn") ||
           (Sender->ClassNameIs("TLamp2") && (((TControl *)Sender)->Tag & (_ButtonMask | _CoinMask))) )
        MatrixChange( Sender, false);
}

//---------------------------------------------------------------------------
void __fastcall TMainForm::ShapeMouseMove(TObject *Sender, TShiftState Shift, int X, int Y)

{
struct Points *pptr;
TCursor Resize_cursors[16] = {
  crArrow, crSizeWE, crSizeWE, crArrow,
  crSizeNS, crSizeNWSE, crSizeNESW, crArrow,
  crSizeNS, crSizeNESW, crSizeNWSE, crArrow,
  crArrow, crArrow, crArrow, crArrow
};
tagPOINT tp, P;
int new_edge;
int Xshift, Yshift;
TControl *ptr = (TControl *)Sender;
int new_top, new_left;

  P = Mouse->CursorPos;
  tp = MainPanel->ScreenToClient(P);
  X = tp.x;
  Y = tp.y;
  if (  Shift.Contains(ssLeft) ) {
    if ( !FResizing ) {
      if ( FMove ) {
        LayoutChanged();
        if ( group.ptr != NULL && IsInGroup(Sender) ) {
          new_top = Y - BiasY;
          if ( YGrid )
            new_top = (( new_top / YGrid) * YGrid) - 2;
          new_left = X - BiasX;
          if ( XGrid )
            new_left = (( new_left / XGrid ) * XGrid) - 2;
          if ( new_left < 2 )
            new_left = 2;
          if ( new_left + group.right - group.left > MainPanel->Width - 2 )
            new_left = MainPanel->Width - 2 - (group.right - group.left);
          if ( new_top < 2 )
            new_top = 2;
          if ( new_top + group.bottom - group.top > MainPanel->Height - 2 )
            new_top = MainPanel->Height - 2 - (group.bottom - group.top);
          Yshift = new_top - group.top;
          Xshift = new_left - group.left;

          group.top += Yshift;
          group.left += Xshift;
          group.bottom += Yshift;
          group.right += Xshift;
          for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
            DrawFrame(pptr->TheRect);
            pptr->TheRect.Top += Yshift;
            pptr->TheRect.Left += Xshift;
            pptr->TheRect.Bottom += Yshift;
            pptr->TheRect.Right += Xshift;
            DrawFrame(pptr->TheRect);
            if ( PropertiesForm->Visible && pptr->comp == PropertiesForm->sel_ptr ) {
              PropertiesForm->Updateposition(Rect(pptr->TheRect.Left + 3,pptr->TheRect.Top + 3,
                                             pptr->TheRect.Right,pptr->TheRect.Bottom));
            }
          }
        } else {
          new_top = Y - BiasY;
          new_left = X - BiasX;
          if ( YGrid )
            new_top = (new_top / YGrid) * YGrid;
          if ( XGrid )
            new_left = (new_left / XGrid) * XGrid;
          if ( new_left < 2 )
            new_left = 2;
          if ( new_left + ptr->Width > MainPanel->Width - 1 )
            new_left = MainPanel->Width - 1 - ptr->Width;
          if ( new_top < 2 )
            new_top = 2;
          if ( new_top + ptr->Height > MainPanel->Height - 1 )
            new_top = MainPanel->Height - 1 - ptr->Height;
          ptr->Top = new_top;
          ptr->Left = new_left;
          if ( PropertiesForm->Visible && ptr == PropertiesForm->sel_ptr )
            PropertiesForm->Updateposition(ptr->BoundsRect);
        }
      }
    } else  {
      pptr = group.ptr;
      if ( FResize & 1 ) {
        if ( pptr->TheRect.Right - X < 15 )
          new_edge = pptr->TheRect.Right - 15;
        else
          new_edge = X;
        if ( new_edge < 0 )
          new_edge = 0;
        DrawFrame(pptr->TheRect);
        pptr->TheRect.Left = new_edge;
        DrawFrame(pptr->TheRect);
      } else if ( FResize & 2 ) {
        if ( X - pptr->TheRect.Left < 15 )
          new_edge = pptr->TheRect.Left + 15;
        else
          new_edge = X;
        if ( new_edge > MainPanel->Width )
          new_edge = MainPanel->Width;
        DrawFrame(pptr->TheRect);
        pptr->TheRect.Right = new_edge;
        DrawFrame(pptr->TheRect);
      }
      if ( FResize & 4 ) {
        if ( pptr->TheRect.Bottom - Y < 15 )
          new_edge = pptr->TheRect.Bottom - 15;
        else
          new_edge = Y;
        if ( new_edge < 0 )
          new_edge = 0;
        DrawFrame(pptr->TheRect);
        pptr->TheRect.Top = new_edge;
        DrawFrame(pptr->TheRect);
      } else if ( FResize & 8 ) {
        if ( Y - pptr->TheRect.Top < 15 )
          new_edge = pptr->TheRect.Top + 15;
        else
          new_edge = Y;
        if ( new_edge > MainPanel->Height )
          new_edge = MainPanel->Height;
        DrawFrame(pptr->TheRect);
        pptr->TheRect.Bottom = new_edge;
        DrawFrame(pptr->TheRect);
      }
      if ( PropertiesForm->Visible && pptr->comp == PropertiesForm->sel_ptr )
        PropertiesForm->Updateposition(Rect(pptr->TheRect.Left + 3,pptr->TheRect.Top + 3,
                                             pptr->TheRect.Right,pptr->TheRect.Bottom));
    }
  } else {
    FResize = 0;
    pptr = group.ptr;
    if ( EditMode && pptr != NULL )
      if ( pptr->next_ptr == NULL && pptr->Resizable ) {
        if ( IsInGroup(Sender) ) {
          if ( X - pptr->TheRect.Left < 5 )
            FResize |= 1;
          else if ( pptr->TheRect.Right - X < 5 )
            FResize |= 2;
          if ( Y - pptr->TheRect.Top < 5 )
            FResize |= 4;
          else if ( pptr->TheRect.Bottom - Y < 5 )
            FResize |= 8;
        }
      }
    if ( FResize )
      Screen->Cursor = Resize_cursors[FResize];
    else
      Screen->Cursor = crDefault;
  }
}

//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveGameClick(TObject *Sender)
{

  SaveDialog1->Filter = "MFME Game (*.gam)|*.gam";
  SaveDialog1->DefaultExt = String("gam");
  SaveDialog1->Options << ofOverwritePrompt;
  SaveDialog1->FileName = "";

  if ( Fruit )
    Fruit->Suspend();
  if ( Display )
    Display->Suspend();

  if ( SaveDialog1->Execute() ) {
    Game = ExtractFileName(SaveDialog1->FileName);
    SaveGameFile(SaveDialog1->FileName);
    CurrGamePath = ExtractFilePath(SaveDialog1->FileName);
//    if ( CharName != "" && !FileExists(CharName) ) {
//      fd = open( CharName.c_str(), O_WRONLY | O_CREAT | O_BINARY);
//      write( fd, Form1->Character, 72);
//      close(fd);
//    }
//    if ( ROMname != "" && !FileExists(ROMname) ) {
//      fd = open( ROMname.c_str(), O_WRONLY | O_CREAT | O_BINARY);
//      write( fd, &Fruit->board.memory[0], ROMsize);
//      close(fd);
//    }
  }
  if ( Fruit )
    Fruit->Resume();
  if ( Display )
    Display->Resume();

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveGameFile(String name)
{
int count;
FILE *fp;
Char buffer[9];

  SetVTP();
  chmod(name.c_str(),S_IWRITE);
  fp = fopen( name.c_str(), "w");
  if ( fp != NULL ) {
    fprintf( fp, "System %s\n", arch_types[Arch]);
    BinToStr(DIP1, buffer);
    fprintf( fp, "DIP 1 %s\n", buffer);
    if ( Arch != JPM_IMPACT ) {
      BinToStr(DIP2, buffer);
      fprintf( fp, "DIP 2 %s\n", buffer);
    }
    if ( Arch == JPM_SYS80 ) {
      BinToStr(DIP3, buffer);
      fprintf( fp, "DIP 3 %s\n", buffer);
    }
    fprintf( fp, "Delay %d\n", Speed);
    if ( Arch == BFM_SCORPION2 )
      fprintf( fp, "DMDelay %d\n", Speed2);
    if ( Arch == BARCREST_MPU4 ) {
      if ( !DatFormat ) {
        fprintf( fp, "Hopper %d\n", Hopper_Type);
        fprintf( fp, "Extender %d\n", Extender_Type);
        fprintf( fp, "DataType %d\n", Program_Type);
        fprintf( fp, "Reel %d\n", Reel_Type);
        fprintf( fp, "AudioType %d\n", Sound_Type);
      }
      fprintf( fp, "Volume %d\n", Volume_Type);
    }
    if ( !DatFormat ) {
      fprintf( fp, "LED %d\n", LED_Type);
      if ( MeterSense != -1 )
        fprintf( fp, "MeterSense %d\n", MeterSense);
      if ( TriacSense != -1 )
        fprintf( fp, "TriacSense %d\n", TriacSense);
      fprintf( fp, "CharAddr %d\n", CharAddr);
    }
    if ( Arch == BARCREST_MPU4 || Arch == BARCREST_MPU5 ||
         Arch == JPM_IMPACT || Arch == BFM_SCORPION4 ||
         Arch == MAYGAY_M1A ) {
      if ( Stake )
        fprintf( fp, "Stake %d\n", Stake - 1);
      if ( Jackpot )
        fprintf( fp, "Jackpot %d\n", Jackpot - 1);
      if ( Percent )
        fprintf( fp, "Percentage %d\n", Percent - 1);
    }
    if ( !DatFormat ) {
      fprintf( fp, "InMeter %d %d %d %d %d %d %d %d\n", TotalInMeterMult[0], TotalInMeterMult[1],
                                                      TotalInMeterMult[2], TotalInMeterMult[3],
                                                      TotalInMeterMult[4], TotalInMeterMult[5],
                                                      TotalInMeterMult[6], TotalInMeterMult[7]);
      fprintf( fp, "OutMeter %d %d %d %d %d %d %d %d\n", TotalOutMeterMult[0], TotalOutMeterMult[1],
                                                      TotalOutMeterMult[2], TotalOutMeterMult[3],
                                                      TotalOutMeterMult[4], TotalOutMeterMult[5],
                                                      TotalOutMeterMult[6], TotalOutMeterMult[7]);
      fprintf( fp, "InTriac %d %d %d %d %d %d %d %d\n", TotalInTriacMult[0], TotalInTriacMult[1],
                                                      TotalInTriacMult[2], TotalInTriacMult[3],
                                                      TotalInTriacMult[4], TotalInTriacMult[5],
                                                      TotalInTriacMult[6], TotalInTriacMult[7]);
      fprintf( fp, "OutTriac %d %d %d %d %d %d %d %d\n", TotalOutTriacMult[0], TotalOutTriacMult[1],
                                                      TotalOutTriacMult[2], TotalOutTriacMult[3],
                                                      TotalOutTriacMult[4], TotalOutTriacMult[5],
                                                      TotalOutTriacMult[6], TotalOutTriacMult[7]);
      fprintf( fp, "InSEC %d %d %d %d %d %d %d %d\n", TotalInSECMult[0], TotalInSECMult[1],
                                                      TotalInSECMult[2], TotalInSECMult[3],
                                                      TotalInSECMult[4], TotalInSECMult[5],
                                                      TotalInSECMult[6], TotalInSECMult[7]);
      fprintf( fp, "OutSEC %d %d %d %d %d %d %d %d\n", TotalOutSECMult[0], TotalOutSECMult[1],
                                                      TotalOutSECMult[2], TotalOutSECMult[3],
                                                      TotalOutSECMult[4], TotalOutSECMult[5],
                                                      TotalOutSECMult[6], TotalOutSECMult[7]);
    }
    fprintf( fp, "SetPercent %d\n", Percentage);
    fprintf( fp, "TotalIn %d\n", TotalIn);
    fprintf( fp, "TotalOut %d\n", TotalOut);
    for ( int i = 0; i < 31; i++ ) {
      if ( SEC_Strings[i][0]  )
        fprintf( fp, "SEC%d \"%s\" %d\n", i+1, SEC_Strings[i], SEC_Counters[i]);
    }
    fprintf( fp, "Played %d\n", TimesPlayed);
    if ( !DatFormat ) {
      if ( Config->TGameName->Text != "" )
        fprintf( fp, "Game %s\n", Config->TGameName->Text.c_str());
      if ( Config->TGameVersion->Text != "" )
        fprintf( fp, "Version %s\n", Config->TGameVersion->Text.c_str());
      if ( CharName != "" )
        fprintf( fp, "Character %s\n", CharName.c_str());
    }
    if ( ResName != "" ) {
        fprintf( fp, "Layout %s\n", ResName.c_str());
    }
    if ( SoundList != NULL )
      for ( count = 0; count < SoundList->Count; count++ )
        fprintf( fp, "Sound %s\n", ExtractFileName(SoundList->Strings[count]).c_str());
    for ( count = 0; count < DOTROMList->Count; count++ )
      fprintf( fp, "DOTROM %s\n", ExtractFileName(DOTROMList->Strings[count].c_str()));
    for ( count = 0; count < ROMList->Count; count++ )
      fprintf( fp, "ROM %s\n", ExtractFileName(ROMList->Strings[count].c_str()));
    if ( RAMname != "" )
      fprintf( fp, "RAM %s\n", ExtractFileName(RAMname));
    fclose(fp);
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteItem(TObject *Item)
{
String type;
int nbr, X, Y;
int tag;

  tag = ((TComponent *)Item)->Tag;
  type = String(((TControl *)Item)->ClassName());
  if ( type == "TLamp2" ) {
    RemoveLamp( _LampFromTag(tag), Item);
    if ( _HasLamp2(tag) )
      RemoveLamp( _Lamp2FromTag(tag), Item);
    shortcuts[_ShortcutFromTag(tag)] = NULL;
  } else if ( type == "TLabel" ) {
    RemoveLamp( _LampFromTag(tag), Item);
  } else if ( type == "TAlpha" ) {
    display[tag] = NULL;
  } else if ( type == "TDotAlpha" ) {
    dotalpha = NULL;
  } else if ( type == "TDotmatrix" ) {
    dotmatrix = NULL;
  } else if ( type == "TBFMLED" ) {
    bfmled = NULL;
  } else if ( type == "TReel" ) {
    nbr = _ReelFromTag(tag);
    if ( ((TReel *)Item)->CustomLamps ) {
      for ( int i = 0; i < 3; i++ )
        RemoveLamp( ((TReel *)Item)->GetLampNumber(i), Item);
    }
    Reels[nbr] = NULL;
    ReelType[nbr] = RT_NONE;
  } else if ( type == "TFancyReel" ) {
    nbr = _ReelFromTag(tag);
    for ( int i = 0; i < 5; i++ )
      RemoveLamp( ((TFancyReel *)Item)->GetLampNumber(i), Item);
    Reels[nbr] = NULL;
    ReelType[nbr] = RT_NONE;
  } else if ( type == "TBandReel" ) {
    nbr = _ReelFromTag(tag);
    for ( int i = 0; i < 5; i++ )
      RemoveLamp( ((TBandReel *)Item)->GetLampNumber(i), Item);
    Reels[nbr] = NULL;
    ReelType[nbr] = RT_NONE;
  } else if ( type == "TSevenSegment" ) {
    TSevenSegment *ptr = (TSevenSegment *)Item;
    if ( ptr->Programmable ) {
      for ( int i = 0; i < 16; i++ ) {
        if ( ptr->GetMasks(i) < NBR_LAMPS )
          RemoveLamp( ptr->GetMasks(i), ptr);
      }
    }
    led_display[tag].digit = NULL;
  } else if ( type == "TCheckBox" || type == "TzcShapeBitColBtn") {
    if ( type == "TCheckBox" )
      MatrixChange( Item, false);
    nbr = _ButtonFromTag(tag);
    Buttons[nbr] = NULL;
    shortcuts[_ShortcutFromTag(tag)] = NULL;
    if ( _HasLamp(tag) )
      RemoveLamp( _LampFromTag(tag), Item);
    if ( _HasLamp2(tag) )
      RemoveLamp( _Lamp2FromTag(tag), Item);
    if ( type == "TzcShapeBitColBtn" ) {
      if ( ((TzcShapeBitColBtn *)Item)->Lamp2 )
        RemoveLamp( ((TzcShapeBitColBtn *)Item)->Lamp2 - 1, Item);
    }
  } else if ( type == "TzLed" ) {
    if ( tag & _LEDLampMask ) {
      RemoveLamp( _LampFromTag(tag), Item);
    } else {
      X = _DigitMask(tag);
      if ( X < 32 ) {
        Y = _SegmentMask(tag);
        led_display[X].led[Y] = NULL;
      }
    }
  }
  if ( Item == menu_ptr && PropertiesForm->Visible )
    PropertiesForm->Hide();
  if ( IsInGroup(Item) )
    RemoveFromGroup(Item);
  delete Item;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Delete1Click(TObject *Item)
{
  LayoutChanged();
  DeleteItem(menu_ptr);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::PropertiesClick(TObject *Sender)
{
  PropertiesForm->Update();
  PropertiesForm->Visible = TRUE;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::EditModeClick(TObject *Sender)
{
  if ( EditMode )
    SetEditMode(false);
  else if ( NotLocked(true) )
    SetEditMode(true);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetEditMode(bool state)
{
bool Hints;

  if ( state ) {
    EditMenu->Checked = true;
    EditMode = true;
    MeterPanel->Color = clRed;
    Hints = true;
    SetOutlines(true);
  } else {
    EditMenu->Checked = false;
    EditMode = false;
    LampMode = false;
    MeterPanel->Color = clBtnFace;
    Hints = false;
    ReleaseGroup();
    SetOutlines(false);
    PropertiesForm->Hide();
  }
  ShowHint = Hints;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::NewLampMatrixExt1Click(TObject *Sender)
{
int X, Y;

  for ( X = 16; X < 24; X++ ) {
    for ( Y = 0; Y < 5; Y++ ) {
      if ( Lamps[Y + X * 8] == NULL )
        CreateNewLamp(Y + X * 8,32 + Y + X * 6,BiasX + (X - 16) * 20,BiasY + Y * 20);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::NewLabelClick(TObject *Sender)
{
TLabel *new_ptr;

  LayoutChanged();
  new_ptr = new TLabel(MainPanel);
  new_ptr->Top = BiasY;
  new_ptr->Left = BiasX;
  new_ptr->AutoSize = true;
  new_ptr->WordWrap = true;
  new_ptr->Layout = tlCenter;
  new_ptr->Alignment = taCenter;
  new_ptr->Caption = "Label";
  new_ptr->Transparent = true;
  new_ptr->OnMouseDown = ShapeMouseDown;
  new_ptr->OnMouseMove = ShapeMouseMove;
  new_ptr->OnMouseUp = ShapeMouseUp;
  new_ptr->Parent = MainPanel;
}
//---------------------------------------------------------------------------



void __fastcall TMainForm::NewCheckBoxClick(TObject *Sender)
{
int count;

  LayoutChanged();
  for ( count = 0; count < 48; count++ )
    if ( Buttons[count] == NULL ) {
      CreateCheckBox(count, BiasX, BiasY, "");
      break;
    }
}

//---------------------------------------------------------------------------
TControl * __fastcall TMainForm::CreateCheckBox(int nbr, int left, int top, String caption)

{
TCheckBox *new_ptr;

  LayoutChanged();
  new_ptr = new TCheckBox(MainPanel);
  if ( caption == "" )
    new_ptr->Caption = IntToStr(nbr);
  else
    new_ptr->Caption = caption;
  new_ptr->SetBounds( left, top, 20 + 8 * new_ptr->Caption.Length(), 25);
  new_ptr->Color = clBtnFace;
  new_ptr->OnClick = CheckBoxClick;
  new_ptr->OnMouseDown = ShapeMouseDown;
  new_ptr->OnMouseMove = ShapeMouseMove;
  new_ptr->OnMouseUp = ShapeMouseUp;
  new_ptr->Parent = MainPanel;
  new_ptr->Tag = nbr << 8;
  if ( nbr > 31 )
    new_ptr->Hint = "AUX" + IntToStr((nbr-32)/8) + " , " + IntToStr(nbr%8);
  else
    new_ptr->Hint = IntToStr(nbr);
  if ( Buttons[nbr] != NULL ) {
    DeleteItem(Buttons[nbr]);
  }
  Buttons[nbr] = new_ptr;

  return new_ptr;
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::NewDisplayClick(TObject *Sender)
{
Graphics::TBitmap *ptr;
TAlpha *new_ptr;
int i;

  for ( i = 0; i < 3; i++ ) {
    if ( display[i] == NULL ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromResourceName((int)HInstance,"ALPHA");
      new_ptr = new TAlpha(MainPanel);
      new_ptr->Tag = i;
      new_ptr->Top = BiasY;
      new_ptr->Left = BiasX;
      new_ptr->SetBitmap(ptr);
      new_ptr->OnMouseDown = TImageMouseDown;
      new_ptr->OnMouseMove = TImageMouseMove;
      new_ptr->OnMouseUp   = TImageMouseUp;
      new_ptr->Parent = MainPanel;
      LayoutChanged();
      display[i] = new_ptr;
      break;
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLEDClick(TObject *Sender)
{
int count, loop, X;
TSevenSegment *led_ptr;

  for ( count = 0; count < 40; count+= 8 ) {
    if ( led_display[count].digit == NULL ) {
      for ( loop = 0; loop < 8; loop++ ) {
        if ( led_display[count+loop].digit == NULL ) {
          X = 24 * loop;
          if ( IsInside( Rect(BiasX + X, BiasY, BiasX + X + 24, BiasY + 32),
                         Rect(0,0,MainPanel->Width,MainPanel->Height) ) ) {
            led_ptr = new TSevenSegment(MainPanel);
            LayoutChanged();
            led_ptr->SetBounds( BiasX + X, BiasY, 24, 32);
            led_ptr->Space = 1;
            led_ptr->Thickness = 3;
            led_ptr->HorzSpace = 10;
            led_ptr->VertSpace = 6;
            led_ptr->Value = 0xffff;
            led_ptr->OnMouseDown = ShapeMouseDown;
            led_ptr->OnMouseMove = ShapeMouseMove;
            led_ptr->OnMouseUp = ShapeMouseUp;
            led_ptr->Parent = MainPanel;
            led_ptr->Hint = IntToStr(count+loop);
            led_ptr->Tag = count+loop;
            led_display[count+loop].digit = led_ptr;
          }
        }
      }
      break;
    }
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::NewLampMatrixStdClick(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 16; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[Y + X * 8] == NULL )
        CreateNewLamp(Y + X * 8,Y + X * 8,BiasX + X * 20,BiasY + Y * 20);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::NewButtonMatrix1Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 6; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Buttons[Y+X*8] == NULL )
        CreateBitmapButton(Y+X*8, BiasX + Y * 80, BiasY + X * 30, "");
    }
  }
}
//---------------------------------------------------------------------------
TControl * __fastcall TMainForm::ButtonCheckBox(TControl *ptr)
{
String caption;
int left, top;
int Tag;
int nbr;

  LayoutChanged();
  Tag = ptr->Tag;
  top = ptr->Top;
  left = ptr->Left;
  if ( ptr->ClassNameIs("TzcShapeBitColBtn") ) {
    caption = ((TzcShapeBitColBtn *)ptr)->Caption;
    DeleteItem(ptr);
    return CreateCheckBox(_ButtonFromTag(Tag),left,top,caption);
  } else if ( ptr->ClassNameIs("TCheckBox") ) {
    nbr = _ButtonFromTag(Tag);
    caption = ((TCheckBox *)ptr)->Caption;
    return CreateBitmapButton(nbr,left,top,caption);
  }
  return NULL; // shouldn't reach this
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ReelEditorClick(TObject *Sender)
{
  if ( NotLocked() )
    if ( Editor == NULL )
      ReelEditorForm = new TReelEditorForm(this);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampToButton(TObject *Sender, TObject *Source, int X, int Y)
{
int lamp;
TColor colour;

  lamp = _LampFromTag(((TComponent *)Source)->Tag);
  if ( Source->ClassNameIs("TLamp2") ) {
    colour = ((TLamp2 *)Source)->Colour1;
    if ( _HasLamp2(((TComponent *)Source)->Tag) )
      RemoveLamp(_Lamp2FromTag(((TComponent *)Source)->Tag), Source);
  } else if ( Source->ClassNameIs("TzcShapeBitColBtn") ) {
    colour = ((TzcShapeBitColBtn *)Source)->OnColor;
    ((TComponent *)Source)->Tag &= ~_LampMask;
  }
  RemoveLamp( lamp, Source);
  if ( _HasLamp(((TComponent *)Sender)->Tag) )
    RemoveLamp(_LampFromTag(((TComponent *)Sender)->Tag), Sender);
  ((TComponent *)Sender)->Tag &= 0xefffff00;
  ((TComponent *)Sender)->Tag |= _LampMask + _LampTag(lamp);
  InsertLamp(lamp, Sender, colour,1);
  ((TzcShapeBitColBtn *)Sender)->OnColor = colour;
  ((TControl *)Source)->EndDrag(TRUE);
  LayoutChanged();
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::CheckLampToButton(TObject *Sender, TObject *Source,
      int X, int Y, TDragState State, bool &Accept)
{
  if ( Source->ClassNameIs("TLamp2") || Source->ClassNameIs("TzcShapeBitColBtn") )
    Accept = TRUE;
  else
    Accept = FALSE;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::LampEndDrag(TObject *Sender, TObject *Target,
      int X, int Y)
{
  if ( Target != NULL )
    delete Sender;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::CheckLampToGraphic(TObject *Sender, TObject *Source,
      int X, int Y, TDragState State, bool &Accept)
{
  if ( Source->ClassNameIs("TLamp2") && Sender != Source )
    Accept = TRUE;
  else
    Accept = FALSE;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GraphicDragDrop(TObject *Sender, TObject *Source,
      int X, int Y)
{
TLamp2 *ptr = (TLamp2 *)Source;
TLamp2 *target = (TLamp2 *)Sender;
int lamp;
int lamp2;

  lamp = _LampFromTag(ptr->Tag);
  RemoveLamp(lamp, Source);
  lamp2 = _Lamp2FromTag(ptr->Tag);
  if ( _HasLamp2(ptr->Tag) )
    RemoveLamp( lamp2, Source);
  lamp2 = _LampFromTag(target->Tag);
  RemoveLamp(lamp2, Sender);
  target->Tag &= 0xEFFFFF00;
  target->Tag |= _LampTag(lamp);
  target->Colour1 = ptr->Colour1;
  InsertLamp( lamp, target, ptr->Colour1, 1);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MainPanelDragDrop(TObject *Sender, TObject *Source,
      int X, int Y)
{
int Lamp;
TColor Colour;

  if ( Source->ClassNameIs("TzcShapeBitColBtn") ) {
    Colour = ((TzcShapeBitColBtn *)Source)->OnColor;
    ((TzcShapeBitColBtn *)Source)->OnColor = clBtnFace;
    Lamp = _LampFromTag(((TComponent *)Source)->Tag);
    ((TComponent *)Source)->Tag &= ~_LampMask;
    RemoveLamp(Lamp, Source);
    CreateNewLamp( Lamp, Lamp, X, Y, Colour);
    ((TControl *)Source)->EndDrag(TRUE);
  }

}
//---------------------------------------------------------------------------
bool __fastcall TMainForm::IsInside(TRect A, TRect B)
{

  if ( A.Top > B.Top && A.Bottom < B.Bottom &&
       A.Left > B.Left && A.Right < B.Right )
    return true;
  else
    return false;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DrawFrame(TRect TheRect)
{
Windows::TPoint pt, pt2;
HDC hand = GetWindowDC(Handle);

  MainCanvas->Handle = hand;

  pt2.x = TheRect.Left;
  pt2.y = TheRect.Top;

  pt = MainPanel->ClientToScreen(pt2);
  pt.x -= Left;
  pt.y -= Top;

  MainCanvas->Pen->Mode = pmNotXor;
  MainCanvas->Pen->Style = psDot;
  MainCanvas->Pen->Color = clBlack;
  MainCanvas->MoveTo( pt.x, pt.y );
  MainCanvas->LineTo( pt.x + TheRect.Right - TheRect.Left , pt.y);
  MainCanvas->LineTo( pt.x + TheRect.Right - TheRect.Left, pt.y + TheRect.Bottom - TheRect.Top);
  MainCanvas->LineTo( pt.x, pt.y + TheRect.Bottom - TheRect.Top);
  MainCanvas->LineTo( pt.x, pt.y);
  MainCanvas->Pen->Mode = pmCopy;
  MainCanvas->Pen->Style = psSolid;
  ReleaseDC(Handle, hand);
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::DeleteBlockClick(TObject *Sender)
{
  if ( group.ptr ) {
    LayoutChanged();
    while ( group.ptr ) {
      DeleteItem(group.ptr->comp);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AlignTClick(TObject *Sender)
{
struct Points *pptr;
int Highest;

  Highest = 65535;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Top < Highest )
      Highest = pptr->comp->Top;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Top != Highest ) {
      LayoutChanged();
      pptr->TheRect.Top -= (pptr->comp->Top - Highest);
      pptr->TheRect.Bottom -= (pptr->comp->Top - Highest);
      pptr->comp->Top = Highest;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AlignLClick(TObject *Sender)
{
struct Points *pptr;
int LeftMost;

  LeftMost = 65535;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left < LeftMost )
      LeftMost = pptr->comp->Left;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left != LeftMost ) {
      LayoutChanged();
      pptr->TheRect.Left -= (pptr->comp->Left - LeftMost);
      pptr->TheRect.Right -= (pptr->comp->Left - LeftMost);
      pptr->comp->Left = LeftMost;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AlignRClick(TObject *Sender)
{
struct Points *pptr;
int RightMost;

  RightMost = 0;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left + pptr->comp->Width > RightMost )
      RightMost = pptr->comp->Left + pptr->comp->Width;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left + pptr->comp->Width != RightMost ) {
      LayoutChanged();
      pptr->TheRect.Left += RightMost - (pptr->comp->Left + pptr->comp->Width);
      pptr->TheRect.Right += RightMost - (pptr->comp->Left + pptr->comp->Width);
      pptr->comp->Left = RightMost - pptr->comp->Width;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AlignBClick(TObject *Sender)
{
struct Points *pptr;
int BottomMost;

  BottomMost = 0;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Top + pptr->comp->Height > BottomMost )
      BottomMost = pptr->comp->Top + pptr->comp->Height;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Top + pptr->comp->Height != BottomMost ) {
      LayoutChanged();
      pptr->TheRect.Top += BottomMost - (pptr->comp->Top + pptr->comp->Height);
      pptr->TheRect.Bottom += BottomMost - (pptr->comp->Top + pptr->comp->Height);
      pptr->comp->Top = BottomMost - pptr->comp->Height;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AddToGroup(TObject *Sender)
{
TRect R;
struct Points *new_ptr;

  R = ((TControl *)Sender)->BoundsRect;
  new_ptr = new struct Points;
  new_ptr->TheRect = Rect( R.Left - 2, R.Top - 2, R.Right + 1, R.Bottom + 1);
  if ( new_ptr->TheRect.Top < group.top )
    group.top = new_ptr->TheRect.Top;
  if ( new_ptr->TheRect.Left < group.left )
    group.left = new_ptr->TheRect.Left;
  if ( new_ptr->TheRect.Right > group.right )
    group.right = new_ptr->TheRect.Right;
  if ( new_ptr->TheRect.Bottom > group.bottom )
    group.bottom = new_ptr->TheRect.Bottom;
  new_ptr->next_ptr = group.ptr;
  new_ptr->comp = (TControl *)Sender;
  if ( Sender->ClassNameIs("TzcShapeBitColBtn") ||
       Sender->ClassNameIs("TLamp2") ||
       Sender->ClassNameIs("TzLed") ||
       Sender->ClassNameIs("TReel") ||
       Sender->ClassNameIs("TFancyReel") ||
       Sender->ClassNameIs("TFrame2") ||
       Sender->ClassNameIs("TSevenSegment") ||
       Sender->ClassNameIs("TDiscReel") ||
       Sender->ClassNameIs("TBandReel") ||
       Sender->ClassNameIs("TAlpha") ||
       Sender->ClassNameIs("TDotmatrix") ||
       Sender->ClassNameIs("TImage") )
    new_ptr->Resizable = true;
  else
    new_ptr->Resizable = false;
  DrawFrame(new_ptr->TheRect);
  group.items++;
  group.ptr = new_ptr;

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ReleaseGroup()
{
struct Points *pptr, *old_ptr;

  for ( pptr = group.ptr; pptr != NULL; ) {
    DrawFrame(pptr->TheRect);
    old_ptr = pptr;
    pptr = pptr->next_ptr;
    delete old_ptr;
  }
  group.ptr = NULL;
  group.top = group.left = 65535;
  group.right = group.bottom = 0;
  group.items = 0;
}
//---------------------------------------------------------------------------
bool __fastcall TMainForm::IsInGroup(TObject *Sender)
{
struct Points *pptr;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr)
    if ( Sender == pptr->comp )
      break;

  if ( pptr != NULL )
    return true;
  else
    return false;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RemoveFromGroup(TObject *Sender)
{
struct Points **prev_ptr, *pptr;

  for ( prev_ptr = &group.ptr, pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr) {
    if ( Sender == pptr->comp )
      break;
    prev_ptr = &pptr->next_ptr;
  }

  if ( pptr != NULL ) {
    DrawFrame(pptr->TheRect);
    *prev_ptr = pptr->next_ptr;
    delete pptr;
    group.items--;
  }

  CalculateGroupSize();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::AlColorClick(TObject *Sender)
{
struct Points *pptr;
int lamp;

  if ( ColorDialog1->Execute() )
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
      lamp = _LampFromTag(((TComponent *)pptr->comp)->Tag);
      if ( pptr->comp->ClassNameIs("TLamp2") ) {
        LayoutChanged();
        LampColour(lamp, pptr->comp, ColorDialog1->Color);
        ((TLamp2 *)pptr->comp)->Colour1 = ColorDialog1->Color;
      } else if ( pptr->comp->ClassNameIs("TzcShapeBitColBtn") ) {
        if ( _HasLamp(((TComponent *)pptr->comp)->Tag) ) {
          LayoutChanged();
          LampColour(lamp, pptr->comp, ColorDialog1->Color);
          ((TzcShapeBitColBtn *)pptr->comp)->OnColor = ColorDialog1->Color;
        }
      }
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ResizeLeftClick(TObject *Sender)
{
struct Points *pptr;
int LeftMost;
int delta;

  LeftMost = 65535;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left < LeftMost )
      LeftMost = pptr->comp->Left;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left != LeftMost ) {
      LayoutChanged();
      delta = (pptr->comp->Left - LeftMost);
      pptr->TheRect.Left -= delta;
      pptr->comp->Left = LeftMost;
      pptr->comp->Width += delta;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ResizeRightClick(TObject *Sender)
{
struct Points *pptr;
int RightMost;
int delta;

  RightMost = 0;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left + pptr->comp->Width > RightMost )
      RightMost = pptr->comp->Left + pptr->comp->Width;
  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
    if ( pptr->comp->Left + pptr->comp->Width != RightMost ) {
      LayoutChanged();
      delta = RightMost - (pptr->comp->Left + pptr->comp->Width);
      pptr->TheRect.Right += delta;
      pptr->comp->Width += delta;
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadCharacteriserClick(TObject *Sender)
{
int fd;
struct stat statbuf;

  if ( NotLocked() ) {
    OpenDialog1->Filter = "MPU4 Characteriser (*.chr)|*.chr";
    OpenDialog1->DefaultExt = AnsiString("chr");
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->FileName = "";

    if ( OpenDialog1->Execute() ) {
      CharLoaded = true;
      CharName = ExtractFileName(OpenDialog1->FileName);
      fd = open( OpenDialog1->FileName.c_str(), O_RDONLY);
      fstat( fd, &statbuf);
      if ( statbuf.st_size == 72 ) {
        read( fd, Character, 72);
      }
      close(fd);
      if ( DatFormat )
        LayoutChanged();
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveCharacteriserClick(TObject *Sender)
{
int fd;
String CharName;

  if ( NotLocked() ) {
    SaveDialog1->Filter = "MPU4 Characteriser (*.chr)|*.chr";
    SaveDialog1->DefaultExt = AnsiString("chr");
    SaveDialog1->Options << ofOverwritePrompt;
    SaveDialog1->FileName = "";

    if ( SaveDialog1->Execute() ) {
      CharName = ExtractFileName(SaveDialog1->FileName);
      fd = open( CharName.c_str(), O_WRONLY | O_CREAT | O_BINARY);
      if ( fd == -1 )
        Application->MessageBox("Cannot open file", "Error", MB_OK | MB_ICONWARNING);
      else {
        write( fd, Character, 72);
        close(fd);
      }
    }
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::UnusedLampsClick(TObject *Sender)
{
int nbr,X,Y;

  for ( nbr = 0; nbr < 128; nbr++ ) {
    if ( Lamps[nbr] == NULL )
        CreateNewLamp(nbr,nbr,BiasX + (nbr / 8) * 20,BiasY + (nbr % 8) * 20, clYellow);
  }
  if ( Extender_Type == 1 ) {
    for ( X = 16; X < 24; X++ ) {
      for ( Y = 0; Y < 5; Y++ ) {
        if ( Lamps[Y + X * 8] == NULL )
          CreateNewLamp(Y + X * 8,32 + Y + X * 6,BiasX + X * 20,BiasY + Y * 20,clYellow);
      }
    }
  } else if ( Extender_Type > 1 ) {
    for ( X = 16; X < 32; X++ ) {
      for ( Y = 0; Y < 6; Y++ ) {
        if ( Lamps[Y + X * 8] == NULL )
          CreateNewLamp(Y + X * 8,32 + Y + X * 6,BiasX + X * 20,BiasY + Y * 20,clYellow);
      }
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLayoutClick(TObject *Sender)
{
  if ( Fruit != NULL ) {
    if ( ExitGameBox(true) == IDCANCEL )
      return;
  }
  HaltFruit(2);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MainPanelDragOver(TObject *Sender, TObject *Source,
      int X, int Y, TDragState State, bool &Accept)
{
  if ( Source->ClassNameIs("TzcShapeBitColBtn") )
    Accept = TRUE;
  else
    Accept = FALSE;

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadLayoutClick(TObject *Sender)
{
  OpenDialog1->Filter = "MFME Layout (*.dat *.res)|*.dat;*.res";
  OpenDialog1->DefaultExt = AnsiString("dat");
  OpenDialog1->Options << ofFileMustExist;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    DoNewLayout();
    loading = true;
    LoadResourceFile(OpenDialog1->FileName);
    loading = false;
  }

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveDatLayout(TObject *Sender)
{
int locked = ((TControl *)Sender)->Tag;

  if ( locked )
    layoutsn = sn;
  else
    layoutsn = UNLOCKEDSN;
  SaveDat(true);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SaveDat(bool prompt)
{
TECLFileStream *save_ptr;
TMemoryStream *ptr;
int j;
String key;
unsigned long number, length;
bool dosave = true;

  if ( NotLocked() ) {
    if ( Fruit )
      Fruit->Suspend();
    if ( Display )
      Display->Suspend();
    if ( prompt || ResName == "" ) {
      SaveDialog1->Filter = "MFME Layout (*.dat)|*.dat";
      SaveDialog1->DefaultExt = String("dat");
      SaveDialog1->Options << ofOverwritePrompt;
      SaveDialog1->FileName = ResName.SubString(1, ResName.Length()- 4);
      SetCurrentDirectory(CurrGamePath.c_str());
      if ( SaveDialog1->Execute() )
        ResName = ExtractFileName(SaveDialog1->FileName);
      else
        dosave = false;
    } else if ( Layout_Changed == false )
      dosave = false;
    if ( dosave ) {
      ptr = new TMemoryStream();
      ptr->SetSize(7000000);
      for ( number = 0; number < 38; number++ ) {
        ptr->Write(&number, 4);
        switch ( number ) {
          case 0:  // sn or Auth sn !
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&sn, 4);
            break;
          case 1:  // Createdbysn
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&createdbysn, 4);
            break;
          case 2:  // layoutsn
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&layoutsn, 4);
            break;
          case 3:  // Product ID
            length = ID.Length();
            ptr->Write(&length,4);
            ptr->Write(ID.c_str(), length);
            break;
          case 4:  // User
            length = User.Length();
            ptr->Write(&length,4);
            ptr->Write(User.c_str(), length);
            break;
          case 5:  // Character
            length = 72;
            ptr->Write(&length,4);
            ptr->Write(&Character, length);
            break;
          case 6:  // Reels
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Reel_Type, 4);
            break;
          case 7:  // Payout
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Hopper_Type, 4);
            break;
          case 8:  // Program
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Program_Type, 4);
            break;
          case 9:  // 7Seg
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&LED_Type, 4);
            break;
          case 10:  // Extender
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Extender_Type, 4);
            break;
          case 11:  // Meters
            length = 128;
            ptr->Write(&length,4);
            for ( j = 0; j < 8; j++ ) {
              ptr->Write(&TotalInMeterMult[j], 4);
              ptr->Write(&TotalOutMeterMult[j], 4);
              ptr->Write(&TotalInTriacMult[j], 4);
              ptr->Write(&TotalOutTriacMult[j], 4);
            }
            break;
          case 12:  // name
            length = 101;
            ptr->Write(&length,4);
            ptr->Write(GameName,101);
            break;
          case 13:  // version
            length = 8;
            ptr->Write(&length,4);
            ptr->Write(GameVersion,8);
            break;
          case 14:  // Sound
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Sound_Type, 4);
            break;
          case 15:  // Char
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Char_Type, 4);
            break;
          case 16:  // MeterSense
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&MeterSense, 4);
            break;
          case 17:  // TriacSense
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&TriacSense, 4);
            break;
          case 18:  // Char Address
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&CharAddr, 4);
            break;
          case 19:  // Volume
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Volume_Type, 4);
            break;
          case 20:  // Reel Lamp X & Y
            length = 8;
            ptr->Write(&length,4);
            ptr->Write(&ReelLampX, 4);
            ptr->Write(&ReelLampY, 4);
            break;
          case 21:  // Meter/Triac Masks
            length = 8;
            ptr->Write(&length,4);
            ptr->Write(&MeterMask, 4);
            ptr->Write(&TriacMask, 4);
            break;
          case 22:  // LVD
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&LVD_Type, 4);
            break;
          case 23:  // AUX 2 inv
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Auxinvert, 4);
            break;
          case 24:  // Hoppers
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Hoppers, 4);
            break;
          case 25:  // Mech Type
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&MechType, 4);
            break;
          case 26:  // Door inv
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&DoorInvert, 4);
            break;
          case 27:  // 2 Win Lines
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&ReelLamp2, 4);
            break;
          case 28:  // Hopper Type
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&HopperMPU5, 4);
            break;
          case 29:  // SampleFreq
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&SampleFreq, 4);
            break;
          case 30:  // SEC Fitted
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&SECFitted, 4);
            break;
          case 31:  // Door Switch
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&DoorSwitch, 4);
            break;
          case 32:  // CashBox Switch
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&CashSwitch, 4);
            break;
          case 33:  // MPU3 Aux
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&MPU3_AUX, 4);
            break;
          case 34:  // SEC
            length = 240;
            ptr->Write(&length,4);
            for ( j = 0; j < 10; j++ ) {
              ptr->Write(&TotalInMeterMult[j], 4);
              ptr->Write(&TotalOutMeterMult[j], 4);
              ptr->Write(&TotalInTriacMult[j], 4);
              ptr->Write(&TotalOutTriacMult[j], 4);
              ptr->Write(&TotalInSECMult[j], 4);
              ptr->Write(&TotalOutSECMult[j], 4);
            }
            break;
          case 35:  // Stereo
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&Stereo, 4);
            break;
          case 36:  // Rotary Switch
            length = 4;
            ptr->Write(&length,4);
            ptr->Write(&RotaryMPS2, 4);
            break;
          case 37:  // sys80 io map
            length = sizeof(sys80io);
            ptr->Write(&length,4);
            ptr->Write(&sys80io, length);
            break;
        }
      }
      number = 0xffffffff;
      ptr->Write(&number, 4);
      number = 0x0;
      ptr->Write(&number, 4);
      ptr->WriteComponentRes("Layout", MainPanel);
      ptr->SetSize(ptr->Position);
      save_ptr = new TECLFileStream(ResName, fmCreate, "", eclNormal);
      save_ptr->LoadFromStream(ptr);
      delete save_ptr;
      delete ptr;
      if ( Layout_Changed )
        Caption = Caption.SubString(1,Caption.Length() - 9);
      Layout_Changed = false;
    }
    if ( Fruit )
      Fruit->Resume();
    if ( Display )
      Display->Resume();
  }
}

void __fastcall TMainForm::Text1Click(TObject *Sender)
{
String type;

  source_ptr = menu_ptr;
  CopyType = 1;
  type = String(((TControl *)menu_ptr)->ClassName());
  if ( type == "TLamp2" ||
       type == "TzcShapeBitColBtn" ||
       type == "TCheckBox" ) {
    ;
  } else {
    CopyType = 0;
    source_ptr = NULL;
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Apply1Click(TObject *Sender)
{
struct Points *pptr;

  if ( CopyType ) {
    LayoutChanged();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
      DoApply(pptr->comp, true);
      if ( CopyType & 4 ) {
        pptr->TheRect.Right = pptr->TheRect.Left + source_ptr->Width + 2;
        pptr->TheRect.Bottom = pptr->TheRect.Top + source_ptr->Height + 2;
      }
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Size1Click(TObject *Sender)
{
  CopyType = 4;
  source_ptr = menu_ptr;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Shape1Click(TObject *Sender)
{
  source_ptr = menu_ptr;
  CopyType = 8;
  if ( menu_ptr->ClassNameIs("TLamp2") ) {
    ;
  } else {
    CopyType = 0;
    source_ptr = NULL;
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Font1Click(TObject *Sender)
{
String type;

  source_ptr = menu_ptr;
  CopyType = 2;
  type = String(menu_ptr->ClassName());
  if ( type == "TLamp2" ||
       type == "TzcShapeBitColBtn" ||
       type == "TCheckBox" ||
       type == "TLabel" ) {
    ;
  } else {
    CopyType = 0;
    source_ptr = NULL;
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Colour1Click(TObject *Sender)
{
String type;

  source_ptr = menu_ptr;
  CopyType = 16;
  type = menu_ptr->ClassName();
  if ( type == "TLamp2" ||
       type == "TzcShapeBitColBtn" ) {
    ;
  } else {
    CopyType = 0;
    source_ptr = NULL;
  }

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DoApply(TControl *ptr, bool group)
{
int lamp;

  if ( ptr->ClassNameIs("TLamp2") ) {
    TLamp2 *lamp2_ptr = (TLamp2 *)ptr;
    if ( CopyType & 1 )
      lamp2_ptr->Caption = ((TLamp2 *)source_ptr)->Caption;
    if ( CopyType & 2 )
      lamp2_ptr->Font = ((TLamp2 *)source_ptr)->Font;
    if ( CopyType & 4) {
      lamp2_ptr->Width = ((TLamp2 *)source_ptr)->Width;
      lamp2_ptr->Height = ((TLamp2 *)source_ptr)->Height;
    }
    if ( CopyType & 8) {
      lamp2_ptr->Shape = ((TLamp2 *)source_ptr)->Shape;
      lamp2_ptr->RoundPerc = ((TLamp2 *)source_ptr)->RoundPerc;
      lamp2_ptr->Vectors = ((TLamp2 *)source_ptr)->Vectors;
      lamp2_ptr->StartingAngle = ((TLamp2 *)source_ptr)->StartingAngle;
    }
    if ( CopyType & 16 )
      lamp2_ptr->Colour1 = ((TLamp2 *)source_ptr)->Colour1;
  } else if ( ptr->ClassNameIs("TzcShapeBitColBtn") ) {
    TzcShapeBitColBtn *button_ptr = (TzcShapeBitColBtn *)ptr;
    if ( CopyType & 1 ) {
      button_ptr->Caption = ((TzcShapeBitColBtn *)source_ptr)->Caption;
      button_ptr->MultipleLines = ((TzcShapeBitColBtn *)source_ptr)->MultipleLines;
    }
    if ( CopyType & 2 )
      button_ptr->Font = ((TzcShapeBitColBtn *)source_ptr)->Font;
    if ( CopyType & 4 ) {
      button_ptr->Width = source_ptr->Width;
      button_ptr->Height = source_ptr->Height;
    }
    if ( CopyType & 16 ) {
      if ( _HasLamp(((TComponent *)ptr)->Tag) ) {
        lamp = _LampFromTag(ptr->Tag);
        LampColour(lamp, ptr, ((TzcShapeBitColBtn *)source_ptr)->OnColor);
        button_ptr->OnColor = ((TzcShapeBitColBtn *)source_ptr)->OnColor;
      }
    }
  } else if (ptr->ClassNameIs("TCheckBox") ) {
    TCheckBox *checkbox_ptr = (TCheckBox *)ptr;
    if ( CopyType & 1 )
      checkbox_ptr->Caption = ((TCheckBox *)source_ptr)->Caption;
    if ( CopyType & 2 )
      checkbox_ptr->Font = ((TCheckBox *)source_ptr)->Font;
  } else if ( ptr->ClassNameIs("TImage") ) {
    TImage *image_ptr = (TImage *)ptr;
    if ( CopyType & 4 ) {
      image_ptr->Width = source_ptr->Width;
      image_ptr->Height = source_ptr->Height;
      image_ptr->Picture->Bitmap->Width = source_ptr->Width;
      image_ptr->Picture->Bitmap->Height = source_ptr->Height;
    }
  } else if ( ptr->ClassNameIs("TReel") ) {
    TReel *reel_ptr = (TReel *)ptr;
    if ( CopyType == 31 ) {
      reel_ptr->WinLines = ((TReel *)source_ptr)->WinLines;
      reel_ptr->Flag = ((TReel *)source_ptr)->Flag;
      reel_ptr->Offset = ((TReel *)source_ptr)->Offset;
      reel_ptr->Stops = ((TReel *)source_ptr)->Stops;
      reel_ptr->RHeight = ((TReel *)source_ptr)->RHeight;
      reel_ptr->Toggle = ((TReel *)source_ptr)->Toggle;
      reel_ptr->WinLine = ((TReel *)source_ptr)->WinLine;
      reel_ptr->WinLineWidth = ((TReel *)source_ptr)->WinLineWidth;
      reel_ptr->Coverage = ((TReel *)source_ptr)->Coverage;
      reel_ptr->BorderWidth = ((TReel *)source_ptr)->BorderWidth;
      reel_ptr->BorderColor = ((TReel *)source_ptr)->BorderColor;
      reel_ptr->Inverted = ((TReel *)source_ptr)->Inverted;
      reel_ptr->SetMask(((TReel *)source_ptr)->GetMask());
      reel_ptr->ReelLamps = ((TReel *)source_ptr)->ReelLamps;
    }
    if ( CopyType & 4 ) {
      reel_ptr->Width = ((TReel *)source_ptr)->Width;
      reel_ptr->Height = ((TReel *)source_ptr)->Height;
      reel_ptr->DrawReels();
      reel_ptr->Draw();
    }
  } else if ( ptr->ClassNameIs("TSevenSegment") ) {
    TSevenSegment *led_ptr = (TSevenSegment *)ptr;
    if ( CopyType == 31 ) {
      led_ptr->OnColor = ((TSevenSegment *)source_ptr)->OnColor;
      led_ptr->Thickness = ((TSevenSegment *)source_ptr)->Thickness;
      led_ptr->HorzSpace = ((TSevenSegment *)source_ptr)->HorzSpace;
      led_ptr->VertSpace = ((TSevenSegment *)source_ptr)->VertSpace;
    }
    if ( CopyType & 4 ) {
      led_ptr->Width = ((TSevenSegment *)source_ptr)->Width;
      led_ptr->Height = ((TSevenSegment *)source_ptr)->Height;
    }
  } else if ( ptr->ClassNameIs("TLabel") ) {
    TLabel *label_ptr = (TLabel *)ptr;
    if ( CopyType & 2)
      label_ptr->Font = ((TLabel *)source_ptr)->Font;
    if ( CopyType & 4) {
      label_ptr->Width = source_ptr->Width;
      label_ptr->Height = source_ptr->Height;
    }
  }
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Apply2Click(TObject *Sender)
{
  DoApply((TControl *)menu_ptr, false);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadSoundClick(TObject *Sender)
{
int count;

  OpenDialog1->Filter = "MPU4 Sound (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( SoundList->Count ) {
      Sound->DeleteTunes();
      SoundList->Clear();
    }
    for ( count = 0; count < OpenDialog1->Files->Count; count++ )
      SoundList->Add(OpenDialog1->Files->Strings[count]);
    SoundList->Sort();
    if ( !NoSound ) {
      LoadSound();
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadJPMSoundClick(TObject *Sender)
{
int count;

  OpenDialog1->Filter = "IMPACT Sound (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( SoundList->Count ) {
      Sound->DeleteTunes();
      SoundList->Clear();
    }
    for ( count = 0; count < OpenDialog1->Files->Count; count++ )
      SoundList->Add(OpenDialog1->Files->Strings[count]);
    SoundList->Sort();
    if ( !NoSound ) {
      LoadJPMSound(8000);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::NewLampMatrixExt2Click(TObject *Sender)
{
int X, Y;

  for ( X = 16; X < 32; X++ ) {
    for ( Y = 0; Y < 6; Y++ ) {
      if ( Lamps[Y + X * 8] == NULL )
        CreateNewLamp(Y + X * 8,32 + Y + X * 6,BiasX + (X - 16) * 20,BiasY + Y * 20,clYellow);
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LEDClick(TObject *Sender)
{
TzLed *led_ptr;

    led_ptr = new TzLed(MainPanel);
    led_ptr->Parent = MainPanel;
    led_ptr->SetBounds( BiasX, BiasY, 17, 17);
    led_ptr->OnMouseDown = ShapeMouseDown;
    led_ptr->OnMouseMove = ShapeMouseMove;
    led_ptr->OnMouseUp   = ShapeMouseUp;
    led_ptr->LedStyle    = lstSimpleRound;
    led_ptr->Tag = 0xfff;
    LayoutChanged();
}
//---------------------------------------------------------------------------



void __fastcall TMainForm::ExtractBitmapClick(TLamp2 *ptr, bool both)
{
Graphics::TBitmap *bmp;
TRect src_rect, dst_rect;

  if ( (ptr->Top + ptr->Height) <= MainPanel->Background->Height &&
       (ptr->Left + ptr->Width) <= MainPanel->Background->Width ) {
    src_rect = ptr->BoundsRect;
    bmp = new Graphics::TBitmap();
    bmp->Height = ptr->Height;
    bmp->Width = ptr->Width;
    bmp->Canvas->CopyRect(
    Rect(0,0,ptr->Width,ptr->Height), MainPanel->Background->Canvas, src_rect);
    if ( both )
      ptr->OnImage1->Assign(bmp);
    else
      ptr->OffImage->Assign(bmp);
    delete bmp;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetOutlines(bool value)
{
int count;

  for ( count = 0; count < MainPanel->ControlCount; count++ ) {
    if ( MainPanel->Controls[count]->ClassNameIs("TLamp2") ) {
      if ( value )
        ((TLamp2 *)MainPanel->Controls[count])->OutlineStyle = psSolid;
      else if ( (((TLamp2 *)MainPanel->Controls[count])->Tag & _NoOutLineMask) )
        ((TLamp2 *)MainPanel->Controls[count])->OutlineStyle = psClear;
    }
    if ( MainPanel->Controls[count]->ClassNameIs("TzcShapeBitColBtn") ) {
      if ( value )
        ((TzcShapeBitColBtn *)MainPanel->Controls[count])->Enabled = true;
      else if ( ((TzcShapeBitColBtn *)MainPanel->Controls[count])->Tag & _LockMask ) {
        if ( ((TzcShapeBitColBtn *)MainPanel->Controls[count])->OnColor == clBtnFace )
          ((TzcShapeBitColBtn *)MainPanel->Controls[count])->Enabled = false;
      }
    }
    if ( MainPanel->Controls[count]->ClassNameIs("TCheckBox") ) {
      if ( value )
        ((TCheckBox *)MainPanel->Controls[count])->Visible = true;
      else
        ((TCheckBox *)MainPanel->Controls[count])->Visible = false;
    }
    if ( MainPanel->Controls[count]->ClassNameIs("TLabel") ) {
      if ( value )
        ((TLabel *)MainPanel->Controls[count])->Visible = true;
//      else
//        ((TLabel *)MainPanel->Controls[count])->Visible = false;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SwapClick(TObject *Sender)
{
int left, top;
TControl *ptr1, *ptr2;

  ptr1 = group.ptr->comp;
  ptr2 = group.ptr->next_ptr->comp;
  ReleaseGroup();
  left = ptr1->Left;
  top = ptr1->Top;
  ptr1->SetBounds(ptr2->Left, ptr2->Top, ptr1->Width, ptr1->Height);
  ptr2->SetBounds(left, top, ptr2->Width, ptr2->Height);
  MainPanel->Repaint();
  AddToGroup(ptr1);
  AddToGroup(ptr2);
  LayoutChanged();
}







//---------------------------------------------------------------------------
// Save MAME Layout
//---------------------------------------------------------------------------

bool SaveMAMELayoutShapeIsRectangle[13] =
{
    true, // Rectangle(Square)
    true, // Square
    true, // Rectangle (Round)
    true, // Square (Round)
    false, // Ellipse
    false, // Circle
    false, // Diamond
    false, // Star
    true, // Polygon
    false, // Triangle Left
    false, // Triangle Right
    false, // Triangle Up
    false, // Triangle Down
};

static const int    SAVE_MAME_LAYOUT_ALPHA_CELL_COUNT = 16; // TODO there was something to read in re: size

static const int    SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT = 8;

static const int    SAVE_MAME_LAYOUT_TRANSPARENT_GREEN = 0x00FF00;

static const int    SAVE_MAME_LAYOUT_NO_GRAPHICS_REEL_LAMP_LAYER_COUNT = 6;

void __fastcall TMainForm::SaveMAMELayout()
{
    SaveMAMELayoutReadCommandLineParameters();

    SaveMAMELayoutShowGamFileDialog();
    if(mSaveMAMELayoutGamFilename == "")
    {
        Application->Terminate();
        return;
    }

    SaveMAMELayoutReadGamFileData();

    SaveMAMELayoutReadDatFile();

    ReelEditorForm = new TReelEditorForm(this);
    ReelEditorForm->Visible = false;

    SaveMAMELayoutStoreButtonNumbers();

    SaveMAMELayoutCreateDirectory();

//SaveMAMELayoutIsAnyReelAreaTransparent();
    SaveMAMELayoutImages();
    SaveMAMELayoutXML();

//    SaveMAMELayoutXMLConfig();  TODO - work in progress!  Currently works for some techs

    Application->Terminate();
}

void __fastcall TMainForm::SaveMAMELayoutReadCommandLineParameters()
{
    if(ParamCount() > 0)
    {
        mSaveMAMELayoutGamFilename = ParamStr(1);
    }

    if(ParamCount() > 1)
    {
        mSaveMAMELayoutOutputFilepath = ParamStr(2);
    }
    else
    {
        mSaveMAMELayoutOutputFilepath = "_MAME_LAYOUT";
    }

    mSaveMAMELayoutOutputFilepathSlashesPrefix = "\\" + mSaveMAMELayoutOutputFilepath;
    mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix = mSaveMAMELayoutOutputFilepathSlashesPrefix + "\\";

    mSaveMAMELayoutClassicOriginalColours = false; // TODO from Param?
    
    mSaveMAMELayoutNoGraphics = true; // TODO from Param?


}

void __fastcall TMainForm::SaveMAMELayoutShowGamFileDialog()
{
    if(mSaveMAMELayoutGamFilename != "")
    {
        return;
    }

    SetCurrentDirectory(ScanDir.c_str());
    OpenDialog1->Filter = "MFME Game (*.gam)|*.gam";
    OpenDialog1->DefaultExt = AnsiString("gam");
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->FileName = "";

    if(OpenDialog1->Execute())
    {
        mSaveMAMELayoutGamFilename = OpenDialog1->FileName;
    }
}

void __fastcall TMainForm::SaveMAMELayoutReadGamFileData()
{
    CurrGamePath = ExtractFilePath(mSaveMAMELayoutGamFilename);

    static const int BUFFER_SIZE = 128;
    char classnameBuffer[BUFFER_SIZE];
    char captionBuffer[BUFFER_SIZE]; // TOIMPROVE not sure about his variable name?

    bool foundSystem = false;
    bool foundLayout = false;
    String gameFilenameString = mSaveMAMELayoutGamFilename;
    FILE *file = fopen(gameFilenameString.c_str(), "r");
    if(file != NULL)
    {
        while(!feof(file))
        {
            fscanf(file, "%s", classnameBuffer);
            if(feof(file))
            {
                break;
            }

            if(!strcmp(classnameBuffer,"System"))
            {
                fscanf(file, "%s\n", captionBuffer);
                String systemString = AnsiString(captionBuffer);
                mSaveMAMELayoutSystemType = SystemType(systemString.c_str());
                foundSystem = true;
            }

            if(!strcmp(classnameBuffer,"Layout"))
            {
                fscanf(file, "%s\n", captionBuffer);
                mSaveMAMELayoutDatFilename = AnsiString(captionBuffer);
                foundLayout = true;
            }

            if(foundSystem && foundLayout)
            {
                break;
            }
        }
        fclose(file);
    }
}

void __fastcall TMainForm::SaveMAMELayoutReadDatFile()
{
    DoNewLayout();
    loading = true;
    LoadResourceFile(CurrGamePath + mSaveMAMELayoutDatFilename);
    loading = false;
}

void __fastcall TMainForm::SaveMAMELayoutStoreButtonNumbers()
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if
        (
            control->ClassNameIs("TLamp2")
            &&
            (_HasButton(control->Tag) || _HasCoin(control->Tag))
        )
        {
            SaveMAMELayoutStoreButtonNumber(control, controlIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutStoreButtonNumber(TControl *control, int controlIndex)
{
    mSaveMAMELayoutStoreNumber = true;
    mSaveMAMELayoutStoreControlIndex = controlIndex;

    int x = control->Left + (control->Width / 2);
    int y = control->Top + (control->Height / 2);
    LPARAM lParamCoords = x | (y << 16);
    SendMessage(MainPanel->Handle, WM_LBUTTONDOWN, MK_LBUTTON, lParamCoords);
    SendMessage(MainPanel->Handle, WM_LBUTTONUP, 0, lParamCoords);

    mSaveMAMELayoutStoreNumber = false;
}

void __fastcall TMainForm::SaveMAMELayoutCreateDirectory()
{
    // TOIMPROVE delete/empty out the non-empty directory before creating this
    CreateDir(ScanDir + mSaveMAMELayoutOutputFilepathSlashesPrefix.c_str());
}

void __fastcall TMainForm::SaveMAMELayoutImages()
{
    SaveMAMELayoutImagesBackground();
    SaveMAMELayoutImagesLamps();
    SaveMAMELayoutImagesReels();
}

void __fastcall TMainForm::SaveMAMELayoutImagesBackground()
{
    if(!SaveMAMELayoutIsBitmapBlank(MainPanel->Background))
    {
        SaveMAMELayoutImagesBackgroundFillInPanels();
        SaveMAMELayoutImagesBackgroundResized();
    }
}

void __fastcall TMainForm::SaveMAMELayoutImagesBackgroundResized()
{
    // resize
    int originalBackgroundWidth = MainPanel->Background->Width;
    int originalBackgroundHeight = MainPanel->Background->Height;
    MainPanel->Background->Width = mSaveMAMELayoutWidth;
    MainPanel->Background->Height = mSaveMAMELayoutHeight;
    for(int x = 0; x < MainPanel->Background->Width; x++)
    {
        for(int y = 0; y < MainPanel->Background->Height; y++)
        {
            if(x >= originalBackgroundWidth || y >= originalBackgroundHeight)
            {
                MainPanel->Background->Canvas->Pixels[x][y] = MainPanel->Color;
            }
        }
    }

    String filename = ScanDir
        + mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix.c_str()
        + "backdrop.bmp";
    MainPanel->Background->SaveToFile(filename);
}

void __fastcall TMainForm::SaveMAMELayoutImagesBackgroundFillInPanels()
{
    SaveMAMELayoutImagesBackgroundFillInPanelsReels();
}

void __fastcall TMainForm::SaveMAMELayoutImagesBackgroundFillInPanelsReels()
{
    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if(SaveMAMELayoutIsReel(reelIndex))
        {
            SaveMAMELayoutImagesBackgroundFillInPanelsReel(reelIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutImagesBackgroundFillInPanelsReel(int reelIndex)
{
    if(!SaveMAMELayoutReelHasOverlay(reelIndex))
    {
        return;
    }

    // close enough to pure black, but much less likely to occur
    static const int TRANSPARENT_OUTPUT_COLOUR = 0x020103;

    int reelX = Reels[reelIndex]->Left;
    int reelY = Reels[reelIndex]->Top;
    int reelWidth = Reels[reelIndex]->Width;
    int reelHeight = Reels[reelIndex]->Height;

    TBitmap32 *overlayBitmap32;
    TColor32 transparentColour;
    if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        overlayBitmap32 = ((TFancyReel *)Reels[reelIndex])->FOverlay;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        overlayBitmap32 = ((TDiscReel *)Reels[reelIndex])->FOverlay;
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        overlayBitmap32 = ((TBandReel *)Reels[reelIndex])->FOverlay;
    }

    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        int reelCentreX = reelX + (reelWidth / 2);
        int reelCentreY = reelY + (reelHeight / 2);
        transparentColour = MainPanel->Background->Canvas->Pixels[reelCentreX][reelCentreY];
        transparentColour = transparentColour & 0x00FFFFFF;
    }
    else
    {
        transparentColour =
            *overlayBitmap32->PixelPtr
            [overlayBitmap32->Width/2][overlayBitmap32->Height/2];
        transparentColour = transparentColour & 0x00FFFFFF;
    }

    PColor32 pixelColour;
    TColor32 pixelColour2;
    for(int y = 0; y < reelHeight; y++)
    {
        for(int x = 0; x < reelWidth; x++)
        {
            if(SaveMAMELayoutReelIsReel(reelIndex))
            {
                pixelColour2 = MainPanel->Background->Canvas->Pixels[reelX + x][reelY + y];
            }
            else
            {
                pixelColour = overlayBitmap32->PixelPtr[x][y];
                pixelColour2 = *pixelColour & 0x00FFFFFF;
            }
            if(pixelColour2 == transparentColour)
            {
                MainPanel->Background->Canvas->Pixels[reelX + x][reelY + y]
                    = TRANSPARENT_OUTPUT_COLOUR;
            }
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutImagesLamps()
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if
        (
            control->ClassNameIs("TLamp2")
//            &&
//            ((TLamp2 *)control)->SurfaceType == stBrushImage
        )
        {
            SaveMAMELayoutImagesLamp(control, controlIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutImagesLamp(TControl *control, int controlIndex)
{
    String fullFilename;
    String localFilename;
    String partialFilename = "lamp_" + IntToStr(_LampTag(control->Tag) & (_LampMask - 1));
    int fileNumber = 1;
    do
    {
        localFilename = partialFilename + "_" + IntToStr(fileNumber);
        fullFilename = ScanDir + mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix.c_str() + localFilename;
        fileNumber++;
    }
    while(FileExists(fullFilename + "_on.bmp"));

    Graphics::TBitmap *targetBitmapOn = new Graphics::TBitmap();
    SaveMAMELayoutFixTransparentPixels(((TLamp2 *)control)->OnImage1, targetBitmapOn);
    targetBitmapOn->SaveToFile(fullFilename + "_on.bmp");
    delete targetBitmapOn;

    // TODO CHECK - no off image required if control doesn't have Trans set true
    Graphics::TBitmap *targetBitmapOff = new Graphics::TBitmap();
    SaveMAMELayoutFixTransparentPixels(((TLamp2 *)control)->OffImage, targetBitmapOff);
    targetBitmapOff->SaveToFile(fullFilename + "_off.bmp");
    delete targetBitmapOff;

    // TODO - maybe no masks if Trans is false
    SaveMAMELayoutImagesLampMask(
        ((TLamp2 *)control)->OnImage1, fullFilename + "_on_mask.bmp");
    SaveMAMELayoutImagesLampMask(
        ((TLamp2 *)control)->OffImage, fullFilename + "_off_mask.bmp");

    mSaveMAMELayoutLampLocalFilename[controlIndex] = localFilename;
}

void __fastcall TMainForm::SaveMAMELayoutImagesLampMask(Graphics::TBitmap *bitmap, String fullFilename)
{
    Graphics::TBitmap *mask = new Graphics::TBitmap();
    SaveMAMELayoutCreateMask(bitmap, mask);
    mask->SaveToFile(fullFilename);
    delete mask;
}

void __fastcall TMainForm::SaveMAMELayoutImagesReels()
{
    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if(SaveMAMELayoutIsReel(reelIndex))
        {
            SaveMAMELayoutImagesReel(reelIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutImagesReel(int reelIndex)
{
    static const int FILENAME_BUFFER_SIZE = 128;
    char filename[FILENAME_BUFFER_SIZE];
    Graphics::TBitmap *bitmap;
    int rowCount = SaveMAMELayoutGetReelRowCount(reelIndex);
    for(int reelRow = 0; reelRow < rowCount; reelRow++)
    {
        if(SaveMAMELayoutReelIsHorizontal(reelIndex))
        {
            bitmap = new Graphics::TBitmap();
            SaveMAMELayoutCreateRotated(
                ReelEditorForm->GetSymbol(reelRow, ReelEditorForm->Reels[reelIndex]), bitmap);
        }
        else
        {
            bitmap = ReelEditorForm->GetSymbol(reelRow, ReelEditorForm->Reels[reelIndex]);
        }
        sprintf(filename, "reel_image_%d_%02d.bmp", reelIndex, reelRow);
        bitmap->SaveToFile(
            ScanDir + mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix.c_str() + AnsiString(filename));
        delete bitmap;
    }
}

void __fastcall TMainForm::SaveMAMELayoutXML()
{
    string filename = ScanDir.c_str();
    filename.append(mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix.c_str());
    filename.append("default.lay");
    XMLWriter xmlWriter(filename);

    SaveMAMELayoutXMLInitialise(xmlWriter);

    SaveMAMELayoutXMLElements(xmlWriter);

    SaveMAMELayoutXMLView(xmlWriter);

    xmlWriter.closeAllTags();
}

void __fastcall TMainForm::SaveMAMELayoutXMLInitialise(XMLWriter &xmlWriter)
{
    xmlWriter.addCarriageReturn();
    xmlWriter.addComment("  ****************************************************  ");
    xmlWriter.addComment("  * This MAME layout file was generated by MFME2MAME *  ");
    xmlWriter.addComment("  * Please visit mfme2mame.org for more information. *  ");
    xmlWriter.addComment("  ****************************************************  ");
    xmlWriter.addCarriageReturn();
    xmlWriter.addAttribute("version", "2");
    xmlWriter.createTag("mamelayout");
}

void __fastcall TMainForm::SaveMAMELayoutXMLElements(XMLWriter &xmlWriter)
{
    SaveMAMELayoutXMLElementBackdrop(xmlWriter);
    SaveMAMELayoutXMLElementLamps(xmlWriter);
    SaveMAMELayoutXMLElementLampsNoGraphics(xmlWriter);
    SaveMAMELayoutXMLElementColourButtons(xmlWriter);
    SaveMAMELayoutXMLElementReels(xmlWriter);
    SaveMAMELayoutXMLElementLEDLamps(xmlWriter);
    SaveMAMELayoutXMLElementLEDLampsNoGraphics(xmlWriter);
    SaveMAMELayoutXMLElementLEDDigit(xmlWriter);
    SaveMAMELayoutXMLElementAlphas(xmlWriter);
    SaveMAMELayoutXMLElementDMD(xmlWriter);
    SaveMAMELayoutXMLElementAlphasBackground(xmlWriter);
    SaveMAMELayoutXMLElementDMDBackground(xmlWriter);
    SaveMAMELayoutXMLElementReelLamp(xmlWriter);
    SaveMAMELayoutXMLElementReelLampNoGraphicsLayers(xmlWriter);    
    SaveMAMELayoutXMLElementLabels(xmlWriter);
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementBackdrop(XMLWriter &xmlWriter)
{
    if(SaveMAMELayoutIsBitmapBlank(MainPanel->Background))
    {
        int colour;
        if(mSaveMAMELayoutClassicOriginalColours)
        {
            colour = MainPanel->Color;
            if(colour < 0)
            {
                colour = 0xF0F0F0;
            }
        }
        else
        {
            colour = 0x000000;
        }

        int red     = ((colour >> 0) & 255);
        int green   = ((colour >> 8) & 255);
        int blue    = ((colour >> 16) & 255);

        float redFloat      = red / 255.0f;
        float greenFloat    = green / 255.0f;
        float blueFloat     = blue / 255.0f;
        xmlWriter.addAttribute("name", "backdrop_colour");
        xmlWriter.createTag("element");

        xmlWriter.createTag("rect");
        xmlWriter.addAttribute("blue", FloatToStrF(blueFloat, ffFixed, 12, 2).c_str());
        xmlWriter.addAttribute("green", FloatToStrF(greenFloat, ffFixed, 12, 2).c_str());
        xmlWriter.addAttribute("red", FloatToStrF(redFloat, ffFixed, 12, 2).c_str());
        xmlWriter.createTag("color");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
    else
    {
        xmlWriter.addAttribute("name", "backdrop");
        xmlWriter.createTag("element");

        xmlWriter.addAttribute("file", "backdrop.png");
        xmlWriter.createTag("image");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLamps(XMLWriter &xmlWriter)
{
    if(mSaveMAMELayoutNoGraphics)
    {
        return; // TODO could experiment with coloured ellipses/rcts based on most common colour
    }

    TControl *control;
    String elementName;
    String filenameOn;
    String filenameOnMask;
    String filenameOff;
    String filenameOffMask;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if
        (!
            (
                control->ClassNameIs("TLamp2")
                &&
                ((TLamp2 *)control)->SurfaceType == stBrushImage
            )
        )
        {
            continue;
        }

        elementName = mSaveMAMELayoutLampLocalFilename[controlIndex];

        filenameOn = mSaveMAMELayoutLampLocalFilename[controlIndex] + "_on.png";
        filenameOnMask = mSaveMAMELayoutLampLocalFilename[controlIndex] + "_on_mask.png";
        filenameOff = mSaveMAMELayoutLampLocalFilename[controlIndex] + "_off.png";
        filenameOffMask = mSaveMAMELayoutLampLocalFilename[controlIndex] + "_off_mask.png";
        SaveMAMELayoutXMLElementLamp(xmlWriter,
            elementName, filenameOn, filenameOnMask, filenameOff, filenameOffMask);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLamp(XMLWriter &xmlWriter,
    String elementName, String filenameOn, String filenameOnMask,
    String filenameOff, String filenameOffMask)
{
    xmlWriter.addAttribute("defstate", "0");
    xmlWriter.addAttribute("name", elementName.c_str());
    xmlWriter.createTag("element");

    xmlWriter.addAttribute("alphafile", filenameOnMask.c_str());
    xmlWriter.addAttribute("file", filenameOn.c_str());
    xmlWriter.addAttribute("state", "1");
    xmlWriter.createTag("image");
    xmlWriter.closeLastTag();

    xmlWriter.addAttribute("alphafile", filenameOffMask.c_str());
    xmlWriter.addAttribute("file", filenameOff.c_str());
    xmlWriter.addAttribute("state", "0");
    xmlWriter.createTag("image");
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLampsNoGraphics(XMLWriter &xmlWriter)
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if
        (
            !control->ClassNameIs("TLamp2")
            ||
            ((TLamp2 *)control)->SurfaceType == stBrushImage
        )
        {
            continue;
        }

        SaveMAMELayoutXMLElementLampNoGraphics(xmlWriter, controlIndex, true);
        SaveMAMELayoutXMLElementLampNoGraphics(xmlWriter, controlIndex, false);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLampNoGraphics(XMLWriter &xmlWriter,
    int controlIndex, bool border)
{
    String elementName = mSaveMAMELayoutLampLocalFilename[controlIndex];
    if(border)
    {
        elementName += "_border";
    }

    xmlWriter.addAttribute("defstate", "0");
    xmlWriter.addAttribute("name", elementName.c_str());
    xmlWriter.createTag("element");

    TControl *control = MainPanel->Controls[controlIndex];

    TGPShapeType shape = ((TLamp2 *)control)->Shape;
    bool rectangle = SaveMAMELayoutShapeIsRectangle[(int)shape];

    int colour1;
    int colour2;
    if(mSaveMAMELayoutClassicOriginalColours)
    {
        if(border)
        {
            colour1 = 0x000000;
            colour2 = 0x000000;
        }
        else
        {
            colour1 = ((TLamp2 *)control)->Colour1;
            colour2 = 0xF0F0F0;
        }
    }
    else
    {
        colour1 = ((TLamp2 *)control)->Colour1;
        colour2 = SaveMAMELayoutGetDarkerColour(colour1, false);
        if(border)
        {
            colour1 = SaveMAMELayoutGetDarkerColour(colour1, true);
            colour2 = SaveMAMELayoutGetDarkerColour(colour2, true);
        }
    }

    SaveMAMELayoutXMLElementLampNoGraphicsShape(xmlWriter,
        1, colour1, rectangle);

    SaveMAMELayoutXMLElementLampNoGraphicsShape(xmlWriter,
        0, colour2, rectangle);

    if(!border)
    {
        SaveMAMELayoutXMLElementLampNoGraphicsStrings(xmlWriter, controlIndex);
    }

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLampNoGraphicsShape(XMLWriter &xmlWriter,
    int state, int colour, bool rectangle)
{
    int red     = ((colour >> 0) & 255);
    int green   = ((colour >> 8) & 255);
    int blue    = ((colour >> 16) & 255);

    float redFloat      = red / 255.0f;
    float greenFloat    = green / 255.0f;
    float blueFloat     = blue / 255.0f;

    xmlWriter.addAttribute("state", IntToStr(state).c_str());
    if(rectangle)
    {
        xmlWriter.createTag("rect");
    }
    else
    {
        xmlWriter.createTag("disk");
    }

    xmlWriter.addAttribute("blue", FloatToStrF(blueFloat, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("green", FloatToStrF(greenFloat, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("red", FloatToStrF(redFloat, ffFixed, 12, 2).c_str());
    xmlWriter.createTag("color");
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLampNoGraphicsStrings(XMLWriter &xmlWriter,
    int controlIndex)
{
    TControl *control = MainPanel->Controls[controlIndex];

    String text = ((TLamp2 *)control)->Caption;
    TGPShapeType shape = ((TLamp2 *)control)->Shape;
    bool isRectangle = SaveMAMELayoutShapeIsRectangle[(int)shape];
    SaveMAMELayoutXMLElementString(xmlWriter, text, isRectangle, false);
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementString(XMLWriter &xmlWriter,
    String text, bool rect, bool forceWhite)
{
    int rowCount = SaveMAMELayoutGetRowCount(text);
    String rowText;
    for(int row = 0; row < rowCount; row++)
    {
        rowText = SaveMAMELayoutGetRowString(text, row);
        SaveMAMELayoutXMLElementStringRow(xmlWriter, rowText, row, rowCount, rect, forceWhite);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementStringRow(XMLWriter &xmlWriter,
    String text, int row, int rowCount, bool rect, bool forceWhite)
{

    static const float RECT_BORDER = 0.05f;
    static const float DISK_BORDER = 0.1f;
    float border;
    if(rect)
    {
        border = RECT_BORDER;
    }
    else
    {
        border = DISK_BORDER;
    }

    float height = 1.0f - (border * 2);
    height /= rowCount;
    float y = border + (height * row);

    float width = 1.0f - (border * 2); // could make width/height different if improves appearance
    float x = border;

    xmlWriter.addAttribute("string", text.c_str());
    xmlWriter.createTag("text");

    // TODO text colour may not always be black - check
    if(forceWhite)
    {
        xmlWriter.addAttribute("blue", "1.0");
        xmlWriter.addAttribute("green", "1.0");
        xmlWriter.addAttribute("red", "1.0");
    }
    else
    {
        xmlWriter.addAttribute("blue", "0.0");
        xmlWriter.addAttribute("green", "0.0");
        xmlWriter.addAttribute("red", "0.0");
    }

    xmlWriter.createTag("color");
    xmlWriter.closeLastTag();

    xmlWriter.addAttribute("height", FloatToStrF(height, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("width", FloatToStrF(width, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("y", FloatToStrF(y, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("x", FloatToStrF(x, ffFixed, 12, 2).c_str());
    xmlWriter.createTag("bounds");
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

int __fastcall  TMainForm::SaveMAMELayoutGetRowCount(const String &string)
{
    int rowCount = 1;

    for(int offset = 0; offset < string.Length() - 1; offset++)
    {
        if(string.SubString(offset + 1, 2) == "\r\n")
        {
            rowCount++;
        }
    }

    return rowCount;
}

String __fastcall TMainForm::SaveMAMELayoutGetRowString(const String &string, const int row)
{
    int startIndex = 1;
    if(row > 0)
    {
        int currentRow = 0;
        for(int offset = 0; offset < string.Length() - 1; offset++)
        {
            if(string.SubString(offset + 1, 2) == "\r\n")
            {
                currentRow++;
                if(currentRow == row)
                {
                    startIndex = offset + 1 + 2;
                }
            }
        }
    }
    int count = startIndex;
    for(int offset = startIndex; offset < string.Length(); offset++)
    {
        if(string.SubString(offset - 1, 2) == "\r\n")
        {
            count = offset - startIndex - 1;
            break;
        }
    }

    if(count == startIndex && string.SubString(startIndex + 1, 2) == "\r\n")
    {
        count = 1;
    }

    if(SaveMAMELayoutGetRowCount(string) == 1)
    {
        count = string.Length();
    }

    String rowString = string.SubString(startIndex, count);

    // TOIMPROVE - make this check for >128 extended ASCII and convert automatically
    SaveMAMELayoutReplaceCharacter(rowString, "&", "&#x26;"); // this one first otherwise we replace the & that are part of the code for other chars
    SaveMAMELayoutReplaceCharacter(rowString, "£", "&#xA3;");
    SaveMAMELayoutReplaceCharacter(rowString, "<", "&#x3C;");
    SaveMAMELayoutReplaceCharacter(rowString, ">", "&#x3E;");

    return rowString;
}

void __fastcall TMainForm::SaveMAMELayoutReplaceCharacter(
    String &string, const String findCharacter, const String replaceCharacter)
{
    for(int offset = 1; offset <= string.Length(); offset++)
    {
        if(string.SubString(offset, 1) == findCharacter)
        {
            string = string.SubString(1, offset - 1) + replaceCharacter + string.SubString(offset + 1, string.Length() - offset);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementColourButtons(XMLWriter &xmlWriter)
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TzcShapeBitColBtn"))
        {
            continue;
        }

        SaveMAMELayoutXMLElementColourButton(xmlWriter, controlIndex, true);
        SaveMAMELayoutXMLElementColourButton(xmlWriter, controlIndex, false);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementColourButton(XMLWriter &xmlWriter,
    int controlIndex, bool border)
{
    TControl *control = MainPanel->Controls[controlIndex];

    String name = "colour_button_" + IntToStr(controlIndex);
    if(border)
    {
        name += "_border";
    }
    xmlWriter.addAttribute("name", name.c_str());
    xmlWriter.createTag("element");

    int onColour;
    int offColour;
    if(mSaveMAMELayoutClassicOriginalColours)
    {
        if(border)
        {
            onColour = 0x000000;
            offColour = 0x000000;
        }
        else
        {
            onColour = ((TzcShapeBitColBtn *)control)->OnColor;
            offColour = ((TzcShapeBitColBtn *)control)->OffColor;
            if(offColour < 0)
            {
                offColour = 0xF0F0F0;
            }
        }
    }
    else
    {
        onColour = ((TzcShapeBitColBtn *)control)->OnColor;
        offColour = SaveMAMELayoutGetDarkerColour(onColour, false);
        if(border)
        {
            onColour = SaveMAMELayoutGetDarkerColour(onColour, true);
            offColour = SaveMAMELayoutGetDarkerColour(offColour, true);
        }
    }

    SaveMAMELayoutXMLElementColourButtonRect(xmlWriter, 1, onColour);
    SaveMAMELayoutXMLElementColourButtonRect(xmlWriter, 0, offColour);

    if(!border)
    {
        SaveMAMELayoutXMLElementColourButtonStrings(xmlWriter, controlIndex);
    }

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementColourButtonRect(XMLWriter &xmlWriter,
    int state, int colour)
{
    int red     = ((colour >> 0) & 255);
    int green   = ((colour >> 8) & 255);
    int blue    = ((colour >> 16) & 255);

    float redFloat      = red / 255.0f;
    float greenFloat    = green / 255.0f;
    float blueFloat     = blue / 255.0f;

    xmlWriter.addAttribute("state", IntToStr(state).c_str());
    xmlWriter.createTag("rect");

    xmlWriter.addAttribute("blue", FloatToStrF(blueFloat, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("green", FloatToStrF(greenFloat, ffFixed, 12, 2).c_str());
    xmlWriter.addAttribute("red", FloatToStrF(redFloat, ffFixed, 12, 2).c_str());
    xmlWriter.createTag("color");
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}


void __fastcall TMainForm::SaveMAMELayoutXMLElementColourButtonStrings(XMLWriter &xmlWriter,
        int controlIndex)
{
    TControl *control = MainPanel->Controls[controlIndex];

    String text = ((TzcShapeBitColBtn *)control)->Caption;

    TGPShapeType shape = ((TzcShapeBitColBtn *)control)->Shape;
    bool isRectangle = SaveMAMELayoutShapeIsRectangle[(int)shape];

    SaveMAMELayoutXMLElementString(xmlWriter, text, isRectangle, false);
}





void __fastcall TMainForm::SaveMAMELayoutXMLElementLabels(XMLWriter &xmlWriter)
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TLabel"))
        {
            continue;
        }

        SaveMAMELayoutXMLElementLabel(xmlWriter, controlIndex);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLabel(XMLWriter &xmlWriter,
        int controlIndex)
{
    TControl *control = MainPanel->Controls[controlIndex];

    String name = "label_" + IntToStr(controlIndex);
    xmlWriter.addAttribute("name", name.c_str());
    xmlWriter.createTag("element");

/*   int onColour;
    int offColour;
    if(mSaveMAMELayoutClassicOriginalColours)
    {

        onColour = ((TzcShapeBitColBtn *)control)->OnColor;
        offColour = ((TzcShapeBitColBtn *)control)->OffColor;
        if(offColour < 0)
        {
            offColour = 0xF0F0F0;
        }

    }
    else
    {
        onColour = ((TzcShapeBitColBtn *)control)->OnColor;
        offColour = SaveMAMELayoutGetDarkerColour(onColour, false);
        if(border)
        {
            onColour = SaveMAMELayoutGetDarkerColour(onColour, true);
            offColour = SaveMAMELayoutGetDarkerColour(offColour, true);
        }
    }

    SaveMAMELayoutXMLElementColourButtonRect(xmlWriter, 1, onColour);
    SaveMAMELayoutXMLElementColourButtonRect(xmlWriter, 0, offColour);
*/

    SaveMAMELayoutXMLElementLabelStrings(xmlWriter, controlIndex);

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLabelRect(XMLWriter &xmlWriter,
    int colour)
{
//
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLabelStrings(XMLWriter &xmlWriter,
    int controlIndex)
{
    TControl *control = MainPanel->Controls[controlIndex];

    String text = ((TLabel *)control)->Caption;

    SaveMAMELayoutXMLElementString(xmlWriter, text, true, true);
}






int __fastcall TMainForm::SaveMAMELayoutGetDarkerColour(int brightColour, bool border)
{
    int red     = ((brightColour >> 0) & 255);
    int green   = ((brightColour >> 8) & 255);
    int blue    = ((brightColour >> 16) & 255);

    float multiplier;
    if(border)
    {
        multiplier = 0.5f;
    }
    else
    {
        multiplier = 0.25f;
    }

    int darkerRed = red * multiplier;
    int darkerGreen = green * multiplier;
    int darkerBlue = blue * multiplier;
    int darkerColour =
        (darkerRed << 0) | (darkerGreen << 8) | (darkerBlue << 16);

    return darkerColour;
}


void __fastcall TMainForm::SaveMAMELayoutXMLElementReelsNoGraphicsBackground(XMLWriter &xmlWriter)
{
    if(!mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    xmlWriter.addAttribute("name", "reel_background");
    xmlWriter.createTag("element");

    xmlWriter.createTag("rect");
    xmlWriter.addAttribute("blue", "1.0");
    xmlWriter.addAttribute("green", "1.0");
    xmlWriter.addAttribute("red", "1.0");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookup()
{
    if(!mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReadFiles();
    SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReplaceChars();
    SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupStripUnderscores();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReadFiles()
{
    static const String LOOKUP_PATH =
        ScanDir + "\\_SystemFiles\\_ReelImageNameLookup\\" + mSaveMAMELayoutOutputFilepath;

    TSearchRec searchRec;
    mSaveMAMELayoutReelLookupFileCount = 0;
    done = FindFirst(LOOKUP_PATH + "\\*.bmp", faDirectory, searchRec);
    while(!done)
    {
        mSaveMAMELayoutReelLookupName[mSaveMAMELayoutReelLookupFileCount] = searchRec.Name;
        mSaveMAMELayoutReelLookupName[mSaveMAMELayoutReelLookupFileCount].SetLength(
            mSaveMAMELayoutReelLookupName[mSaveMAMELayoutReelLookupFileCount].Length() - 4);

        mSaveMAMELayoutReelLookupBitmap[mSaveMAMELayoutReelLookupFileCount] =
            new Graphics::TBitmap();
        mSaveMAMELayoutReelLookupBitmap[mSaveMAMELayoutReelLookupFileCount]->LoadFromFile(
            LOOKUP_PATH + "\\" + searchRec.Name);

        mSaveMAMELayoutReelLookupFileCount++;

        done = FindNext(searchRec);
    }
    FindClose(searchRec);
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReplaceChars()
{
    for(int lookupIndex = 0; lookupIndex < mSaveMAMELayoutReelLookupFileCount; lookupIndex++)
    {
        SaveMAMELayoutReplaceCharacter(mSaveMAMELayoutReelLookupName[lookupIndex], "@", "*");
        SaveMAMELayoutReplaceCharacter(mSaveMAMELayoutReelLookupName[lookupIndex], "#", "?");
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupStripUnderscores()
{
    int underscorePosition;
    for(int lookupIndex = 0; lookupIndex < mSaveMAMELayoutReelLookupFileCount; lookupIndex++)
    {
        underscorePosition = mSaveMAMELayoutReelLookupName[lookupIndex].Pos("_");
        if(underscorePosition > 0)
        {
            mSaveMAMELayoutReelLookupName[lookupIndex].SetLength(underscorePosition - 1);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReels(XMLWriter &xmlWriter)
{
    SaveMAMELayoutXMLElementReelsNoGraphicsBackground(xmlWriter);
    SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookup();
    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if(SaveMAMELayoutIsReel(reelIndex))
        {
            SaveMAMELayoutXMLElementReel(xmlWriter, reelIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReel(XMLWriter &xmlWriter, int reelIndex)
{
    xmlWriter.addAttribute("defstate", "0");
    String elementName = "reel" + IntToStr(reelIndex);
    xmlWriter.addAttribute("name", elementName.c_str());
    xmlWriter.createTag("element");

    static const int SYMBOL_LIST_BUFFER_SIZE = 128 * NBR_STOPS;
    char symbolListEntry[SYMBOL_LIST_BUFFER_SIZE];
    strcpy(symbolListEntry, "");
    char symbolEntry[128];

    int rowCount = SaveMAMELayoutGetReelRowCount(reelIndex);
    for(int reelRow = 0; reelRow < rowCount; reelRow++)
    {
        SaveMAMELayoutXMLElementReelGetSymbolListEntry(reelIndex, reelRow, symbolEntry);
        if(reelRow < rowCount - 1)
        {
            strcat(symbolEntry, ",");
        }
        strcat(symbolListEntry, symbolEntry);
    }
    xmlWriter.addAttribute("symbollist", symbolListEntry);

    xmlWriter.addAttribute("numsymbolsvisible",
        IntToStr(SaveMAMELayoutGetVisibleSymbolCount(reelIndex)).c_str());

    int offset = SaveMAMELayoutGetStateOffset(reelIndex);
    xmlWriter.addAttribute("stateoffset", IntToStr(offset).c_str());

    int reversed = (int)SaveMAMELayoutReelIsReversedForMAME(reelIndex);
    xmlWriter.addAttribute("reelreversed", IntToStr(reversed).c_str());

    xmlWriter.createTag("reel");

    char *colour;
    if(mSaveMAMELayoutNoGraphics)
    {
        colour = "0.0";
    }
    else
    {
        colour = "1.0";
    }
    xmlWriter.addAttribute("blue", colour);
    xmlWriter.addAttribute("green", colour);
    xmlWriter.addAttribute("red", colour);
    xmlWriter.createTag("color");
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelGetSymbolListEntry(
    int reelIndex, int reelRow, char *symbolEntry)
{
    if(mSaveMAMELayoutNoGraphics)
    {
        SaveMAMELayoutXMLElementReelGetSymbolListEntryNoGraphics(
            reelIndex, reelRow, symbolEntry);
    }
    else
    {
        SaveMAMELayoutXMLElementReelGetSymbolListEntryGraphics(
            reelIndex, reelRow, symbolEntry);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelGetSymbolListEntryGraphics(
    int reelIndex, int reelRow, char *symbolEntry)
{
    sprintf(symbolEntry, "reel_image_%d_%02d:reel_image_%d_%02d.png",
        reelIndex, reelRow, reelIndex, reelRow);
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelGetSymbolListEntryNoGraphics(
    int reelIndex, int reelRow, char *symbolEntry)
{
    int lookupIndex = SaveMAMELayoutXMLElementReelGetSymbolListIndex(reelIndex, reelRow);
    sprintf(symbolEntry, mSaveMAMELayoutReelLookupName[lookupIndex].c_str());
}

int __fastcall TMainForm::SaveMAMELayoutXMLElementReelGetSymbolListIndex(
    int reelIndex, int reelRow)
{
    Graphics::TBitmap *sourceBitmap = ReelEditorForm->GetSymbol(reelRow, ReelEditorForm->Reels[reelIndex]);
    Graphics::TBitmap *lookupBitmap;
    int lookupIndex;
    for(lookupIndex = 0; lookupIndex < mSaveMAMELayoutReelLookupFileCount; lookupIndex++)
    {
        lookupBitmap = mSaveMAMELayoutReelLookupBitmap[lookupIndex];
        if(SaveMAMELayoutIsBitmapMatching(sourceBitmap, lookupBitmap))
        {
            break;
        }
    }

    return lookupIndex;
}

bool __fastcall TMainForm::SaveMAMELayoutIsBitmapMatching(
    Graphics::TBitmap *bitmap1, Graphics::TBitmap *bitmap2)
{
    int width = bitmap1->Width;
    int height = bitmap1->Height;

    if(bitmap2->Width != width || bitmap2->Height != height)
    {
        return false;
    }

    for(int x = 0; x < width; x++)
    {
        for(int y = 0; y < height; y++)
        {
            if(bitmap1->Canvas->Pixels[x][y] != bitmap2->Canvas->Pixels[x][y])
            {
                return false;
            }
        }
    }

    return true;
}


void __fastcall TMainForm::SaveMAMELayoutXMLElementLEDLamps(XMLWriter &xmlWriter)
{
    if(mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    // TOIMPROVE - don't write this if no TzLED present
    SaveMAMELayoutXMLElementLEDLamp(xmlWriter, "led_background", 0, "segment_background.png");

    for(int segmentIndex = 0; segmentIndex < SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT; segmentIndex++)
    {
        SaveMAMELayoutXMLElementLEDLamp(xmlWriter,
            "led_" + IntToStr(segmentIndex),
            1,
            "segment_" + IntToStr(segmentIndex) + ".png");
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLEDLamp(XMLWriter &xmlWriter,
        String elementName, int imageState, String imageFile)
{
    xmlWriter.addAttribute("defstate", "0");
    xmlWriter.addAttribute("name", elementName.c_str());
    xmlWriter.createTag("element");

    xmlWriter.addAttribute("file", imageFile.c_str());
    xmlWriter.addAttribute("state", IntToStr(imageState).c_str());
    xmlWriter.createTag("image");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}


void __fastcall TMainForm::SaveMAMELayoutXMLElementLEDLampsNoGraphics(XMLWriter &xmlWriter)
{
    if(!mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    xmlWriter.addAttribute("name", "led_background");
    xmlWriter.createTag("element");

    xmlWriter.createTag("rect");
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "0.4");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();


    xmlWriter.addAttribute("name", "led_on");
    xmlWriter.createTag("element");
    xmlWriter.addAttribute("state", "1");
    xmlWriter.createTag("rect");
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "1.0");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();


    xmlWriter.addAttribute("name", "led_dot_on");
    xmlWriter.createTag("element");
    xmlWriter.addAttribute("state", "1");
    xmlWriter.createTag("disk");
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "1.0");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();


    xmlWriter.addAttribute("name", "led_off");
    xmlWriter.createTag("element");
    xmlWriter.addAttribute("state", "0");
    xmlWriter.createTag("rect");
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "0.5");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();


    xmlWriter.addAttribute("name", "led_dot_off");
    xmlWriter.createTag("element");
    xmlWriter.addAttribute("state", "0");
    xmlWriter.createTag("disk");
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "0.5");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementLEDDigit(XMLWriter &xmlWriter)
{
    xmlWriter.addAttribute("name", "led_digit");
    xmlWriter.createTag("element");

    xmlWriter.createTag("led7seg");

    // TOIMPROVE read all variations from controls, then create element per colour
    xmlWriter.addAttribute("blue", "0.0");
    xmlWriter.addAttribute("green", "0.0");
    xmlWriter.addAttribute("red", "1.0");
    xmlWriter.createTag("color");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementAlphas(XMLWriter &xmlWriter)
{
    TControl *control;
    int vfdIndex = 0;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!(control->ClassNameIs("TAlpha") || control->ClassNameIs("TDotAlpha")))
        {
            continue;
        }

        String elementName = "vfd" + IntToStr(vfdIndex);
        vfdIndex++;
        xmlWriter.addAttribute("name", elementName.c_str());
        xmlWriter.createTag("element");

        if(SaveMAMELayoutIsVfd16Segment())
        {
            xmlWriter.createTag("led16segsc");
        }
        else
        {
            xmlWriter.createTag("led14segsc");
        }

        // TOIMPROVE - scrape this colour from the Alpha font bitmap
        xmlWriter.addAttribute("blue", "1.0");
        xmlWriter.addAttribute("green", "1.0");
        xmlWriter.addAttribute("red", "0.0");
        xmlWriter.createTag("color");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementDMD(XMLWriter &xmlWriter)
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TDotmatrix"))
        {
            continue;
        }
        xmlWriter.addAttribute("defstate", "0");
        xmlWriter.addAttribute("name", "dmd_dot");
        xmlWriter.createTag("element");

        xmlWriter.addAttribute("file", "dmd_pixel_on.png");
        xmlWriter.addAttribute("state", "1");
        xmlWriter.createTag("image");
        xmlWriter.closeLastTag();

        xmlWriter.addAttribute("file", "dmd_pixel_off.png");
        xmlWriter.addAttribute("state", "0");
        xmlWriter.createTag("image");
        xmlWriter.closeLastTag();

        xmlWriter.closeLastTag();

        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementAlphasBackground(XMLWriter &xmlWriter)
{
    TControl *control;
    int vfdIndex = 0;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!(control->ClassNameIs("TAlpha") || control->ClassNameIs("TDotAlpha")))
        {
            continue;
        }

        String elementName = "vfd" + IntToStr(vfdIndex) + "_background";
        vfdIndex++;
        xmlWriter.addAttribute("name", elementName.c_str());
        xmlWriter.createTag("element");

        xmlWriter.createTag("rect");
        xmlWriter.addAttribute("blue", "0.0");
        xmlWriter.addAttribute("green", "0.0");
        xmlWriter.addAttribute("red", "0.0");
        xmlWriter.createTag("color");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementDMDBackground(XMLWriter &xmlWriter)
{
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TDotmatrix"))
        {
            continue;
        }

        xmlWriter.addAttribute("name", "dmd_background");
        xmlWriter.createTag("element");

        xmlWriter.createTag("rect");
        xmlWriter.addAttribute("blue", "0.0");
        xmlWriter.addAttribute("green", "0.0");
        xmlWriter.addAttribute("red", "0.0");
        xmlWriter.createTag("color");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelLamp(XMLWriter &xmlWriter)
{
    if(mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if( !SaveMAMELayoutIsReel(reelIndex)
            || SaveMAMELayoutIsControlOutOfBounds(Reels[reelIndex]))
        {
            continue;
        }

        xmlWriter.addAttribute("defstate", "0");
        xmlWriter.addAttribute("name", "reel_lamp");
        xmlWriter.createTag("element");

        xmlWriter.addAttribute("file", "reel_lamp_on.png");
        xmlWriter.addAttribute("state", "1");
        xmlWriter.createTag("image");
        xmlWriter.closeLastTag();

        xmlWriter.addAttribute("file", "reel_lamp_off.png");
        xmlWriter.addAttribute("state", "0");
        xmlWriter.createTag("image");
        xmlWriter.closeLastTag();

        xmlWriter.closeLastTag();

        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelLampNoGraphicsLayers(XMLWriter &xmlWriter)
{
    if(!mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    static const int LAYER_COUNT = SAVE_MAME_LAYOUT_NO_GRAPHICS_REEL_LAMP_LAYER_COUNT;
    for(int layer = 0; layer < LAYER_COUNT; layer++)
    {
        SaveMAMELayoutXMLElementReelLampNoGraphicsLayer(xmlWriter, layer);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLElementReelLampNoGraphicsLayer(
    XMLWriter &xmlWriter, int layer)
{
    String elementName = "reel_lamp_layer_" + IntToStr(layer);
    xmlWriter.addAttribute("defstate", "0");
    xmlWriter.addAttribute("name", elementName.c_str());
    xmlWriter.createTag("element");

    static const float OFF_VALUE = 0.4f;
    static const float ON_VALUE = 1.0f;
    static const float RANGE_VALUE = ON_VALUE - OFF_VALUE;
    static const int LAYER_COUNT = SAVE_MAME_LAYOUT_NO_GRAPHICS_REEL_LAMP_LAYER_COUNT;
    static const float LAYER_DELTA_VALUE = RANGE_VALUE / LAYER_COUNT;

    String valueString = FloatToStrF(OFF_VALUE, ffFixed, 12, 2);
    if(layer == 0)
    {
        xmlWriter.createTag("rect");
        xmlWriter.addAttribute("blue", valueString.c_str());
        xmlWriter.addAttribute("green", valueString.c_str());
        xmlWriter.addAttribute("red", valueString.c_str());
        xmlWriter.createTag("color");
        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }

    valueString = FloatToStrF(OFF_VALUE + ((layer + 1) * LAYER_DELTA_VALUE), ffFixed, 12, 2);
    xmlWriter.addAttribute("state", "1");
    xmlWriter.createTag("disk");
    xmlWriter.addAttribute("blue", valueString.c_str());
    xmlWriter.addAttribute("green", valueString.c_str());
    xmlWriter.addAttribute("red", valueString.c_str());
    xmlWriter.createTag("color");
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLView(XMLWriter &xmlWriter)
{
    xmlWriter.addCarriageReturn();
    xmlWriter.addAttribute("name", "AWP Simulated Video");
    xmlWriter.createTag("view");
// TODO - temp hack until figure out reel window transparency for all layouts
//SaveMAMELayoutXMLViewBackdrop(xmlWriter);

    SaveMAMELayoutXMLViewReels(xmlWriter, true);
    SaveMAMELayoutXMLViewBackdrop(xmlWriter);
    SaveMAMELayoutXMLViewReels(xmlWriter, false);
    SaveMAMELayoutXMLViewLamps(xmlWriter);
    SaveMAMELayoutXMLViewColourButtons(xmlWriter);
    SaveMAMELayoutXMLViewLEDLamps(xmlWriter);
    SaveMAMELayoutXMLViewLEDDigits(xmlWriter);
    SaveMAMELayoutXMLViewAlphasBackground(xmlWriter);
    SaveMAMELayoutXMLViewAlphas(xmlWriter);
    SaveMAMELayoutXMLViewDMDsBackground(xmlWriter);
    SaveMAMELayoutXMLViewDMDs(xmlWriter);
    SaveMAMELayoutXMLViewLabels(xmlWriter);
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewBackdrop(XMLWriter &xmlWriter)
{
    int width;
    int height;
    if(SaveMAMELayoutIsBitmapBlank(MainPanel->Background))
    {
        xmlWriter.addAttribute("element", "backdrop_colour");
        width = mSaveMAMELayoutWidth;
        height = mSaveMAMELayoutHeight;
    }
    else
    {
        xmlWriter.addAttribute("element", "backdrop");
        width = MainPanel->Background->Width;
        height = MainPanel->Background->Height;
    }
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", "0");
    xmlWriter.addAttribute("x", "0");
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLamps(XMLWriter &xmlWriter)
{
    TControl *control;
    int controlTag;
    String backdropName;
    String backdropElementName;
    bool inputCoin;
    String inputCoinMaskText;
    String inputCoinTagText;
    bool inputButton;
    String inputButtonMaskText;
    String inputButtonTagText;
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TLamp2"))
        {
            continue;
        }

        if(mSaveMAMELayoutNoGraphics && ((TLamp2 *)control)->SurfaceType == stBrushImage)
        {
            continue;
        }

        backdropName = "lamp" + IntToStr(_LampTag(control->Tag) & (_LampMask - 1));
        backdropElementName = mSaveMAMELayoutLampLocalFilename[controlIndex];

        controlTag = ((TComponent *)control)->Tag;
        inputCoin = false;
        if(_HasCoin(controlTag))
        {
            inputCoin = true;
            SaveMAMELayoutGetCoinInputMaskText(
                mSaveMAMELayoutCoinNumbers[controlIndex], inputCoinMaskText);
            SaveMAMELayoutGetCoinInputTagText(
                mSaveMAMELayoutCoinNumbers[controlIndex], inputCoinTagText);
        }
        inputButton = false;
        if(_HasButton(controlTag))
        {
            inputButton = true;
            SaveMAMELayoutGetButtonInputMaskText(
                mSaveMAMELayoutButtonNumbers[controlIndex], inputButtonMaskText);
            SaveMAMELayoutGetButtonInputTagText(
                mSaveMAMELayoutButtonNumbers[controlIndex], inputButtonTagText);
        }

        x = control->Left;
        y = control->Top;
        width = control->Width;
        height = control->Height;

        if(((TLamp2 *)control)->SurfaceType == stBrushImage)
        {
            SaveMAMELayoutXMLViewLamp(xmlWriter,
                backdropName,
                backdropElementName,
                inputCoin, inputCoinMaskText, inputCoinTagText,
                inputButton, inputButtonMaskText, inputButtonTagText,
                x, y, width, height);
        }
        else
        {
            static const int HALF_BORDER_SIZE = 1;
            SaveMAMELayoutXMLViewLamp(xmlWriter,
                backdropName,
                backdropElementName + "_border",
                inputCoin, inputCoinMaskText, inputCoinTagText,
                inputButton, inputButtonMaskText, inputButtonTagText,
                x - HALF_BORDER_SIZE, y - HALF_BORDER_SIZE,
                width + (HALF_BORDER_SIZE * 2), height + (HALF_BORDER_SIZE * 2));
            SaveMAMELayoutXMLViewLamp(xmlWriter,
                backdropName,
                backdropElementName,
                inputCoin, inputCoinMaskText, inputCoinTagText,
                inputButton, inputButtonMaskText, inputButtonTagText,
                x + HALF_BORDER_SIZE, y + HALF_BORDER_SIZE,
                width - (HALF_BORDER_SIZE * 2), height - (HALF_BORDER_SIZE * 2));
        }

    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLamp(
    XMLWriter &xmlWriter, String backdropName, String backdropElementName,
    bool inputCoin, String &inputCoinMaskText, String &inputCoinTagText,
    bool inputButton, String &inputButtonMaskText, String &inputButtonTagText,
    int x,
    int y,
    int width,
    int height)
{
    if(inputCoin)
    {
        xmlWriter.addAttribute("inputmask", inputCoinMaskText.c_str());
        xmlWriter.addAttribute("inputtag", inputCoinTagText.c_str());
    }
    if(inputButton)
    {
        xmlWriter.addAttribute("inputmask", inputButtonMaskText.c_str());
        xmlWriter.addAttribute("inputtag", inputButtonTagText.c_str());
    }
    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", backdropElementName.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewColourButtons(XMLWriter &xmlWriter)
{
    TControl *control;
    int controlTag;
    String backdropName;
    String backdropElementName;
    String inputButtonMaskText;
    String inputButtonTagText;
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TzcShapeBitColBtn"))
        {
            continue;
        }

        int tag = ((TzcShapeBitColBtn *)control)->Tag;
        int lampNumber = _LampTag(tag) & (_LampMask - 1);
        if(!_HasLamp(tag))
        {
            lampNumber = -1;
        }

        int buttonNumber = _ButtonFromTag(tag);
        if(mSaveMAMELayoutSystemType == BARCREST_MPU4)
        {
            SaveMAMELayoutCorrectMPU4ButtonNumber(buttonNumber);
        }

        backdropName = "lamp" + IntToStr(lampNumber);
        backdropElementName = "colour_button_" + IntToStr(controlIndex);

        controlTag = ((TComponent *)control)->Tag;

        x = control->Left;
        y = control->Top;
        width = control->Width;
        height = control->Height;

        SaveMAMELayoutGetButtonInputMaskText(buttonNumber, inputButtonMaskText);
        SaveMAMELayoutGetButtonInputTagText(buttonNumber, inputButtonTagText);

        static const int HALF_BORDER_SIZE = 1;
        SaveMAMELayoutXMLViewColourButton(xmlWriter,
            backdropName,
            backdropElementName + "_border",
            inputButtonMaskText, inputButtonTagText,
            x - HALF_BORDER_SIZE, y - HALF_BORDER_SIZE,
            width + (HALF_BORDER_SIZE * 2), height + (HALF_BORDER_SIZE * 2));
        SaveMAMELayoutXMLViewColourButton(xmlWriter,
            backdropName,
            backdropElementName,
            inputButtonMaskText, inputButtonTagText,
            x + HALF_BORDER_SIZE, y + HALF_BORDER_SIZE,
            width - (HALF_BORDER_SIZE * 2), height - (HALF_BORDER_SIZE * 2));
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewColourButton(XMLWriter &xmlWriter,
    String backdropName, String backdropElementName,
    String &inputButtonMaskText, String &inputButtonTagText,
    int x,
    int y,
    int width,
    int height)
{
    xmlWriter.addAttribute("inputmask", inputButtonMaskText.c_str());
    xmlWriter.addAttribute("inputtag", inputButtonTagText.c_str());

    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", backdropElementName.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLabels(XMLWriter &xmlWriter)
{
    TControl *control;
    String backdropName;
    String backdropElementName;
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TLabel"))
        {
            continue;
        }

        backdropName = "label" + IntToStr(controlIndex);
        backdropElementName = "label_" + IntToStr(controlIndex);

        x = control->Left;
        y = control->Top;
        width = control->Width;
        height = control->Height;

        SaveMAMELayoutXMLViewLabel(xmlWriter,
            backdropName,
            backdropElementName,
            x, y, width, height);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLabel(XMLWriter &xmlWriter,
        String backdropName, String backdropElementName,
        int x,
        int y,
        int width,
        int height)
{
    xmlWriter.addAttribute("element", backdropElementName.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}




void __fastcall TMainForm::SaveMAMELayoutXMLViewReelNoGraphicsBackground(XMLWriter &xmlWriter,
    int x, int y, int width, int height)
{
    if(!mSaveMAMELayoutNoGraphics)
    {
        return;
    }

    xmlWriter.addAttribute("element", "reel_background");
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReels(
    XMLWriter &xmlWriter, bool behindBackdrop)
{
    if(mSaveMAMELayoutNoGraphics && behindBackdrop)
    {
        return;
    }

    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if
        (
            SaveMAMELayoutIsReel(reelIndex)
            &&
            (
                SaveMAMELayoutReelHasOverlay(reelIndex) == behindBackdrop
                ||
                mSaveMAMELayoutNoGraphics
            )
        )
        {
            SaveMAMELayoutXMLViewReel(xmlWriter, reelIndex);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReel(XMLWriter &xmlWriter, int reelIndex)
{
    String backdropElement = "reel" + IntToStr(reelIndex);
    String backdropName = "sreel" + IntToStr(reelIndex + 1);

    int x = ((TReel *)Reels[reelIndex])->Left;
    int y = ((TReel *)Reels[reelIndex])->Top;
    int width = ((TReel *)Reels[reelIndex])->Width;
    int height = ((TReel *)Reels[reelIndex])->Height;

    SaveMAMELayoutXMLViewReelNoGraphicsBackground(xmlWriter, x, y, width, height);
    if(mSaveMAMELayoutNoGraphics)
    {
        SaveMAMELayoutXMLViewReelLamps(xmlWriter, reelIndex);
    }    

    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", backdropElement.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    if(SaveMAMELayoutReelIsHorizontal(reelIndex))
    {
        xmlWriter.addAttribute("rotate", "90");
        xmlWriter.createTag("orientation");
        xmlWriter.closeLastTag();
    }

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();

    if(!mSaveMAMELayoutNoGraphics)
    {
        SaveMAMELayoutXMLViewReelLamps(xmlWriter, reelIndex);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReelLamps(
    XMLWriter &xmlWriter, int reelIndex)
{
    if(!SaveMAMELayoutReelHasLamps(reelIndex))
    {
        return;
    }

    int lampCount = SaveMAMELayoutGetVisibleSymbolCount(reelIndex);
    int lampNumber;
    for(int lampIndex = 0; lampIndex < lampCount; lampIndex++)
    {
        lampNumber = SaveMAMELayoutGetReelLampNumber(reelIndex, lampIndex);
        if(mSaveMAMELayoutNoGraphics)
        {
            SaveMAMELayoutXMLViewReelLampNoGraphics(xmlWriter,
                reelIndex, lampIndex, lampNumber);
        }
        else
        {
            SaveMAMELayoutXMLViewReelLamp(xmlWriter,
                reelIndex, lampIndex, lampNumber);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReelLamp(
    XMLWriter &xmlWriter, int reelIndex, int lampIndex, int lampNumber)
{
    int reelX = Reels[reelIndex]->Left;
    int reelY = Reels[reelIndex]->Top;
    int reelWidth = Reels[reelIndex]->Width;
    int reelHeight = Reels[reelIndex]->Height;

    int lampCount = SaveMAMELayoutGetVisibleSymbolCount(reelIndex);
    float lampWidth = (float)reelWidth; // TODO more work required for horizontal/band reels
    float lampHeight = (float)reelHeight / lampCount;
    float lampX = reelX; // TODO more work required for horizontal/band reels
    float lampY = reelY + (lampIndex * lampHeight); // TODO may end up with a missing pixel row at bottom

    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", "reel_lamp");
    String backdropName = "lamp" + IntToStr(lampNumber);
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height",
        FloatToStrF(lampHeight, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("width",
        FloatToStrF(lampWidth, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("y",
        FloatToStrF(lampY, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("x",
        FloatToStrF(lampX, ffFixed, 12, 4).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReelLampNoGraphics(
    XMLWriter &xmlWriter, int reelIndex, int lampIndex, int lampNumber)
{
    int reelX = Reels[reelIndex]->Left;
    int reelY = Reels[reelIndex]->Top;
    int reelWidth = Reels[reelIndex]->Width;
    int reelHeight = Reels[reelIndex]->Height;

    int lampCount = SaveMAMELayoutGetVisibleSymbolCount(reelIndex);
    float lampWidth = (float)reelWidth; // TODO more work required for horizontal/band reels
    float lampHeight = (float)reelHeight / lampCount;
    float lampX = reelX; // TODO more work required for horizontal/band reels
    float lampY = reelY + (lampIndex * lampHeight); // TODO may end up with a missing pixel row at bottom

    static const int LAYER_COUNT = SAVE_MAME_LAYOUT_NO_GRAPHICS_REEL_LAMP_LAYER_COUNT;
    float lampDeltaX = lampWidth / 4 / LAYER_COUNT;
    float lampDeltaY = lampHeight / 4 / LAYER_COUNT;    

    String backdropName = "lamp" + IntToStr(lampNumber);
    String elementName;
    float lampLayerX;
    float lampLayerY;
    float lampLayerWidth;
    float lampLayerHeight;
    for(int layer = 0; layer < LAYER_COUNT; layer++)
    {
        elementName = "reel_lamp_layer_" + IntToStr(layer);
        lampLayerX = lampX + (lampDeltaX * layer);
        lampLayerY = lampY + (lampDeltaY * layer);
        lampLayerWidth = lampWidth - (lampDeltaX * layer * 2);
        lampLayerHeight = lampHeight - (lampDeltaY * layer * 2);

        SaveMAMELayoutXMLViewReelLampNoGraphicsLayer(xmlWriter, backdropName,
            elementName, lampLayerX, lampLayerY, lampLayerWidth, lampLayerHeight);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewReelLampNoGraphicsLayer(
    XMLWriter &xmlWriter, String backdropName, String elementName,
    float x, float y, float width, float height)
{
    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", elementName.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", FloatToStrF(height, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("width", FloatToStrF(width, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("y", FloatToStrF(y, ffFixed, 12, 4).c_str());
    xmlWriter.addAttribute("x", FloatToStrF(x, ffFixed, 12, 4).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDLamps(XMLWriter &xmlWriter)
{
    TControl *control;
    int lampIndexArray[SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT];
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if
        (
            !control->ClassNameIs("TSevenSegment")
            ||
            (
                control->ClassNameIs("TSevenSegment")
                &&
                !((TSevenSegment *)control)->Programmable
            )
        )
        {
            continue;
        }
        x = ((TSevenSegment *)control)->Left;
        y = ((TSevenSegment *)control)->Top;
        width = ((TSevenSegment *)control)->Width;
        height = ((TSevenSegment *)control)->Height;
        for(int i = 0; i < SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT; i++)
        {
            lampIndexArray[i] = ((TSevenSegment *)control)->GetMasks(i);
        }

        if(mSaveMAMELayoutNoGraphics)
        {
            SaveMAMELayoutXMLViewLEDLampNoGraphics(xmlWriter,
                lampIndexArray, x, y, width, height);
        }
        else
        {
            SaveMAMELayoutXMLViewLEDLamp(xmlWriter,
                lampIndexArray, x, y, width, height);
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDLamp(XMLWriter &xmlWriter,
        int *lampIndexArray, int x, int y, int width, int height)
{
    SaveMAMELayoutXMLViewLEDLampData(xmlWriter,
        "led_background", "led_background", x, y, width, height);
    String backdropName;
    String backdropElement;
    for(int segmentIndex = 0; segmentIndex < SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT; segmentIndex++)
    {
        backdropName = "lamp" + IntToStr(lampIndexArray[segmentIndex]);
        backdropElement = "led_" + IntToStr(segmentIndex);
        SaveMAMELayoutXMLViewLEDLampData(xmlWriter,
            backdropName, backdropElement, x, y, width, height);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDLampData(XMLWriter &xmlWriter,
    String backdropName, String backdropElement,
    int x, int y, int width, int height)
{
    xmlWriter.addAttribute("element", backdropElement.c_str());
    xmlWriter.addAttribute("name", backdropName.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x",IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}



void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDLampNoGraphics(XMLWriter &xmlWriter,
        int *lampIndexArray, int x, int y, int width, int height)
{
    static const float SEGMENT_WIDTH = 7;
    static const float SEGMENT_HEIGHT = 11;
    static const float SEGMENT_X_PIXELS[SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT] =
    {
        1, 5, 5, 1, 1, 1, 1, 6,
    };
    static const float SEGMENT_Y_PIXELS[SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT] =
    {
        1, 1, 5, 9, 5, 1, 5, 9,
    };
    static const float SEGMENT_WIDTH_PIXELS[SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT] =
    {
        5, 1, 1, 5, 1, 1, 5, 1,
    };
    static const float SEGMENT_HEIGHT_PIXELS[SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT] =
    {
        1, 5, 5, 1, 5, 5, 1, 1,
    };

    SaveMAMELayoutXMLViewLEDLampData(xmlWriter,
        "led_background", "led_background", x, y, width, height);
    String backdropName;
    String backdropElement;

    for(int segmentIndex = 0; segmentIndex < SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT; segmentIndex++)
    {
        backdropName = "led_off" + IntToStr(lampIndexArray[segmentIndex]);
        if(segmentIndex == SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT - 1)
        {
            backdropElement = "led_dot_off";
        }
        else
        {
            backdropElement = "led_off";
        }
        SaveMAMELayoutXMLViewLEDLampData(xmlWriter,
            backdropName, backdropElement,
            x + (((1.0f / SEGMENT_WIDTH) * SEGMENT_X_PIXELS[segmentIndex]) * width),
            y + (((1.0f / SEGMENT_HEIGHT) * SEGMENT_Y_PIXELS[segmentIndex]) * height),
            ((1.0f / SEGMENT_WIDTH) * SEGMENT_WIDTH_PIXELS[segmentIndex]) * width,
            ((1.0f / SEGMENT_HEIGHT) * SEGMENT_HEIGHT_PIXELS[segmentIndex]) * height);
    }

    for(int segmentIndex = 0; segmentIndex < SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT; segmentIndex++)
    {
        backdropName = "lamp" + IntToStr(lampIndexArray[segmentIndex]);
        if(segmentIndex == SAVE_MAME_LAYOUT_LED_SEGMENT_COUNT - 1)
        {
            backdropElement = "led_dot_on";
        }
        else
        {
            backdropElement = "led_on";
        }
        SaveMAMELayoutXMLViewLEDLampData(xmlWriter,
            backdropName, backdropElement,
            x + (((1.0f / SEGMENT_WIDTH) * SEGMENT_X_PIXELS[segmentIndex]) * width),
            y + (((1.0f / SEGMENT_HEIGHT) * SEGMENT_Y_PIXELS[segmentIndex]) * height),
            ((1.0f / SEGMENT_WIDTH) * SEGMENT_WIDTH_PIXELS[segmentIndex]) * width,
            ((1.0f / SEGMENT_HEIGHT) * SEGMENT_HEIGHT_PIXELS[segmentIndex]) * height);
    }
}



void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDDigits(XMLWriter &xmlWriter)
{
    TControl *control;
    int x;
    int y;
    int width;
    int height;
    int digitIndex;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if
        (
            !control->ClassNameIs("TSevenSegment")
            ||
            (
                control->ClassNameIs("TSevenSegment")
                &&
                ((TSevenSegment *)control)->Programmable
            )
        )
        {
            continue;
        }

        digitIndex = _SegmentMask(control->Tag);
        x = ((TSevenSegment *)control)->Left;
        y = ((TSevenSegment *)control)->Top;
        width = ((TSevenSegment *)control)->Width;
        height = ((TSevenSegment *)control)->Height;

        SaveMAMELayoutXMLViewLEDDigit(xmlWriter,
            digitIndex, x, y, width, height);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewLEDDigit(XMLWriter &xmlWriter,
        int digitIndex, int x, int y, int width, int height)
{
    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", "led_digit");

    xmlWriter.addAttribute("name", ("digit" + IntToStr(digitIndex)).c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(height).c_str());
    xmlWriter.addAttribute("width", IntToStr(width).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewAlphasBackground(XMLWriter &xmlWriter)
{
    TControl *control;
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(control->ClassNameIs("TAlpha") || control->ClassNameIs("TDotAlpha"))
        {
            xmlWriter.addAttribute("element", "vfd0_background"); // TODO support for multiple Alphas?
            xmlWriter.createTag("backdrop");

            x = control->Left;
            y = control->Top;
            width = control->Width;
            height = control->Height;

            xmlWriter.addAttribute("height", IntToStr(height).c_str());
            xmlWriter.addAttribute("width", IntToStr(width).c_str());
            xmlWriter.addAttribute("y", IntToStr(y).c_str());
            xmlWriter.addAttribute("x", IntToStr(x).c_str());
            xmlWriter.createTag("bounds");

            xmlWriter.closeLastTag();
            xmlWriter.closeLastTag();
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewAlphas(XMLWriter &xmlWriter)
{
    TControl *control;
    int alphaIndex = 0;
    int x;
    int y;
    float xSpacing;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(control->ClassNameIs("TAlpha") || control->ClassNameIs("TDotAlpha"))
        {
            x = ((TAlpha *)control)->Left;
            y = ((TAlpha *)control)->Top;
            xSpacing =
                (float)((TAlpha *)control)->Width / (float)SAVE_MAME_LAYOUT_ALPHA_CELL_COUNT;
            height = ((TAlpha *)control)->Height;
            SaveMAMELayoutXMLViewAlpha(xmlWriter, alphaIndex, x, y, xSpacing, height);
            alphaIndex++;
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewAlpha(XMLWriter &xmlWriter,
    int alphaIndex, int x, int y, float xSpacing, int height)
{
    int writeCell;
    int xSpacingAsInt = xSpacing + 0.5f;
    for(int cellIndex = 0; cellIndex < SAVE_MAME_LAYOUT_ALPHA_CELL_COUNT; cellIndex++)
    {
        xmlWriter.addAttribute("state", "0");
        xmlWriter.addAttribute("element", "vfd0"); // TODO support for multiple Alphas?

        if(SaveMAMELayoutIsVfdReversed())
        {
            writeCell = SAVE_MAME_LAYOUT_ALPHA_CELL_COUNT - cellIndex - 1;
        }
        else
        {
            writeCell = cellIndex;
        }
        xmlWriter.addAttribute("name", ("vfd" + IntToStr(writeCell)).c_str());
        xmlWriter.createTag("backdrop");

        xmlWriter.addAttribute("height", IntToStr(height).c_str());
        xmlWriter.addAttribute("width", IntToStr(xSpacingAsInt).c_str());
        xmlWriter.addAttribute("y", IntToStr(y).c_str());
        xmlWriter.addAttribute("x",
            IntToStr((int)(x + (xSpacingAsInt * cellIndex))).c_str());
        xmlWriter.createTag("bounds");

        xmlWriter.closeLastTag();
        xmlWriter.closeLastTag();
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewDMDsBackground(XMLWriter &xmlWriter)
{
    TControl *control;
    int x;
    int y;
    int width;
    int height;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(control->ClassNameIs("TDotmatrix"))
        {
            xmlWriter.addAttribute("element", "dmd_background");
            xmlWriter.createTag("backdrop");

            x = control->Left;
            y = control->Top;
            width = control->Width;
            height = control->Height;

            xmlWriter.addAttribute("height", IntToStr(height).c_str());
            xmlWriter.addAttribute("width", IntToStr(width).c_str());
            xmlWriter.addAttribute("y", IntToStr(y).c_str());
            xmlWriter.addAttribute("x", IntToStr(x).c_str());
            xmlWriter.createTag("bounds");

            xmlWriter.closeLastTag();
            xmlWriter.closeLastTag();
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewDMDs(XMLWriter &xmlWriter)
{
    int x;
    int y;
    int width;
    int height;
    int size;
    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(SaveMAMELayoutIsControlOutOfBounds(control)) { continue; }
        if(!control->ClassNameIs("TDotmatrix"))
        {
            continue;
        }
        
        x = ((TDotmatrix *)control)->Left;
        y = ((TDotmatrix *)control)->Top;
        width = ((TDotmatrix *)control)->Width;
        height = ((TDotmatrix *)control)->Height;
        size = ((TDotmatrix *)control)->Size;

        SaveMAMELayoutXMLViewDMD(xmlWriter, x, y, width, height, size);
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLViewDMD(XMLWriter &xmlWriter,
    int x, int y, int width, int height, int size)
{
     // Not sure if this is a MAME bug?  Would have expected 64x20.
    static const int DMD_PIXEL_WIDTH = 65;
    static const int DMD_PIXEL_HEIGHT = 21;
    int pixelOffset = 0;
    for(int pixelY = 0; pixelY < DMD_PIXEL_HEIGHT; pixelY++)
    {
        for(int pixelX = 0; pixelX < DMD_PIXEL_WIDTH; pixelX++)
        {
            SaveMAMELayoutXMLViewDMDDot(xmlWriter,
                pixelOffset, x + (pixelX * size), y + (pixelY * size), size);
            pixelOffset++;
        }
    }
}
 
void __fastcall TMainForm::SaveMAMELayoutXMLViewDMDDot(XMLWriter &xmlWriter,
    int pixelOffset, int x, int y, int size)
{
    xmlWriter.addAttribute("state", "0");
    xmlWriter.addAttribute("element", "dmd_dot");
    String name = "dotmatrix" + IntToStr(pixelOffset);
    xmlWriter.addAttribute("name", name.c_str());
    xmlWriter.createTag("backdrop");

    xmlWriter.addAttribute("height", IntToStr(size).c_str());
    xmlWriter.addAttribute("width", IntToStr(size).c_str());
    xmlWriter.addAttribute("y", IntToStr(y).c_str());
    xmlWriter.addAttribute("x", IntToStr(x).c_str());
    xmlWriter.createTag("bounds");

    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}





void __fastcall TMainForm::SaveMAMELayoutXMLConfig()
{
// TODO all with the updated paths for the overall layout pack
    string filename = ScanDir.c_str();
    filename.append(mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix.c_str());
    filename.append(mSaveMAMELayoutOutputFilepath.c_str());
    filename.append(".cfg");
    XMLWriter xmlWriter(filename);

    SaveMAMELayoutXMLConfigInitialise(xmlWriter);
    SaveMAMELayoutXMLConfigKeys(xmlWriter);
    SaveMAMELayoutXMLConfigDIPSwitches(xmlWriter);
    SaveMAMELayoutXMLConfigFinalise(xmlWriter);
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigInitialise(XMLWriter &xmlWriter)
{
    xmlWriter.addCarriageReturn();
    xmlWriter.addComment("  ****************************************************  ");
    xmlWriter.addComment("  * This MAME config file was generated by MFME2MAME *  ");
    xmlWriter.addComment("  * Please visit mfme2mame.org for more information. *  ");
    xmlWriter.addComment("  ****************************************************  ");
    xmlWriter.addCarriageReturn();
    xmlWriter.addAttribute("version", "10");
    xmlWriter.createTag("mameconfig");
    xmlWriter.addAttribute("name", mSaveMAMELayoutOutputFilepath.c_str());
    xmlWriter.createTag("system");
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigKeys(XMLWriter &xmlWriter)
{
    xmlWriter.createTag("input");

    TControl *control;    
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(!control->ClassNameIs("TLamp2"))
        {
            continue;
        }

        if(_ShortcutFromTag(control->Tag))
        {
            SaveMAMELayoutXMLConfigKey(xmlWriter, controlIndex);
        }
    }

    SaveMAMELayoutXMLConfigStandardSystemKeys(xmlWriter);

    SaveMAMELayoutXMLConfigUnmapRemainingButtons(xmlWriter);

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigStandardSystemKeys(XMLWriter &xmlWriter)
{
    switch(mSaveMAMELayoutSystemType)
    {
    case BARCREST_MPU4:
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":BLACK1", "SERVICE", "32", "KEYCODE_F2");
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":BLACK1", "SERVICE", "64", "KEYCODE_F1");
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":BLACK1", "INTERLOCK", "128", "KEYCODE_LSHIFT KEYCODE_F2");
        break;
    case UNKNOWN: // this is serving as Scorpion1 for now as that's how it works in MFME
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":STROBE0", "SERVICE", "32", "KEYCODE_F2");
        // TODOthe above is 'Red Test' in MAME, there is a separate 'Green Test'
        break;
    case BFM_SCORPION2:
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":STROBE3", "INTERLOCK", "1", "EYCODE_LSHIFT KEYCODE_F1");
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":STROBE3", "INTERLOCK", "2", "EYCODE_LSHIFT KEYCODE_F2");
        SaveMAMELayoutXMLConfigKey(xmlWriter,
            ":STROBE3", "OTHER", "4", "KEYCODE_F1");
        break;
    case BFM_SCORPION4:
        // TODO
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigUnmapRemainingButtons(XMLWriter &xmlWriter)
{
    bool *shouldUnmapButton;

    bool shouldUnmapButtonMPU4[64] =
    {
        1,  1,  1,  1,  1,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        1,  1,  1,  1,  1,  1,  1,  1,
        1,  1,  1,  1,  1,  1,  1,  1,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        1,  1,  1,  1,  1,  1,  1,  1,
        0,  0,  0,  0,  1,  1,  1,  1,
    };

    bool shouldUnmapButtonScorpion1[64] =
    {
        1,  1,  1,  1,  1,  1,  1,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        1,  1,  1,  1,  1,  1,  1,  1,
        1,  1,  1,  1,  1,  1,  1,  1,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
    };

    bool shouldUnmapButtonScorpion2[64] =
    {
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        1,  1,  1,  1,  1,  0,  0,  0,
        1,  0,  1,  0,  0,  0,  0,  0,
        1,  1,  1,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
        0,  0,  0,  0,  0,  0,  0,  0,
    };

    switch(mSaveMAMELayoutSystemType)
    {
    case BARCREST_MPU4:
        shouldUnmapButton = shouldUnmapButtonMPU4;
        break;
    case UNKNOWN: // this is serving as Scorpion1 for now as that's how it works in MFME
        shouldUnmapButton = shouldUnmapButtonScorpion1;
        break;
    case BFM_SCORPION2:
        shouldUnmapButton = shouldUnmapButtonScorpion2;
        break;
    case BFM_SCORPION4:
        shouldUnmapButton = shouldUnmapButtonMPU4;
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        break;
    }

    TControl *control;
    for(int controlIndex = 0; controlIndex < MainPanel->ControlCount; controlIndex++ )
    {
        control = MainPanel->Controls[controlIndex];
        if(!control->ClassNameIs("TLamp2"))
        {
            continue;
        }

        if
        (
            _ShortcutFromTag(control->Tag)
            &&
            _HasButton(control->Tag) // TODO Coins for Scorp 2 & 4
        )
        {
            shouldUnmapButton[mSaveMAMELayoutButtonNumbers[controlIndex]] = false;
        }
    }

    String inputMaskText;
    String inputTagText;
    String inputMAMETypeText;
    String inputMAMEKeycodeText;
    for(int buttonNumber = 0; buttonNumber < 64; buttonNumber++)
    {
        if(!shouldUnmapButton[buttonNumber])
        {
            continue;
        }

        SaveMAMELayoutGetButtonInputMaskText(buttonNumber, inputMaskText);
        SaveMAMELayoutGetButtonInputTagText(buttonNumber, inputTagText);
        inputTagText = ":" + inputTagText;
        SaveMAMELayoutGetButtonInputMAMETypeText(buttonNumber, inputMAMETypeText);
        inputMAMEKeycodeText = "NONE";

        SaveMAMELayoutXMLConfigKey(xmlWriter, inputTagText.c_str(),
            inputMAMETypeText.c_str(), inputMaskText.c_str(), inputMAMEKeycodeText.c_str());
    }
}




void __fastcall TMainForm::SaveMAMELayoutXMLConfigKey(XMLWriter &xmlWriter, int controlIndex)
{
    int buttonNumber = mSaveMAMELayoutButtonNumbers[controlIndex];
    TControl *control = MainPanel->Controls[controlIndex];
    int shortcutASCII = _ShortcutFromTag(control->Tag);

    bool inputButton = false;
    bool inputCoin = false;
    String inputMaskText;
    String inputTagText;
    String inputMAMETypeText;
    String inputMAMEKeycodeText;
    if(_HasButton(control->Tag))
    {
        inputButton = true;
        SaveMAMELayoutGetButtonInputMaskText(
            mSaveMAMELayoutButtonNumbers[controlIndex], inputMaskText);
        SaveMAMELayoutGetButtonInputTagText(
            mSaveMAMELayoutButtonNumbers[controlIndex], inputTagText);
        inputTagText = ":" + inputTagText;
        SaveMAMELayoutGetButtonInputMAMETypeText(
            mSaveMAMELayoutButtonNumbers[controlIndex], inputMAMETypeText);
        SaveMAMELayoutGetButtonInputMAMEKeycodeText(shortcutASCII, inputMAMEKeycodeText);
    }
    
    // TODO else COINS - Scorpion 2/4 etc

    SaveMAMELayoutXMLConfigKey(xmlWriter, inputTagText.c_str(),
        inputMAMETypeText.c_str(), inputMaskText.c_str(), inputMAMEKeycodeText.c_str());
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigKey(XMLWriter &xmlWriter,
    char *tag, char *type, char *mask, char *mameKeycode)
{
    xmlWriter.addAttribute("defvalue", "0");
    xmlWriter.addAttribute("mask", mask);
    xmlWriter.addAttribute("type", type);
    xmlWriter.addAttribute("tag", tag);
    xmlWriter.createTag("port");

    xmlWriter.addAttribute("type", "standard");
    xmlWriter.createTag("newseq");

    xmlWriter.addRawText(mameKeycode);

    xmlWriter.closeLastTag();

    xmlWriter.closeLastTag();
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigDIPSwitches(XMLWriter &xmlWriter)
{
//
}

void __fastcall TMainForm::SaveMAMELayoutXMLConfigFinalise(XMLWriter &xmlWriter)
{
    xmlWriter.closeLastTag();
    xmlWriter.closeLastTag();
}









bool __fastcall TMainForm::SaveMAMELayoutIsReel(int reelIndex)
{
    return
    (
        SaveMAMELayoutReelIsReel(reelIndex)
        ||
        SaveMAMELayoutReelIsFancyReel(reelIndex)
        ||
        SaveMAMELayoutReelIsDiscReel(reelIndex)
        ||
        SaveMAMELayoutReelIsBandReel(reelIndex)
    );
}

bool __fastcall TMainForm::SaveMAMELayoutReelIsReel(int reelIndex)
{
    return (Reels[reelIndex] && Reels[reelIndex]->ClassNameIs("TReel"));
}

bool __fastcall TMainForm::SaveMAMELayoutReelIsFancyReel(int reelIndex)
{
    return (Reels[reelIndex] && Reels[reelIndex]->ClassNameIs("TFancyReel"));
}

bool __fastcall TMainForm::SaveMAMELayoutReelIsDiscReel(int reelIndex)
{
    return (Reels[reelIndex] && Reels[reelIndex]->ClassNameIs("TDiscReel"));
}

bool __fastcall TMainForm::SaveMAMELayoutReelIsBandReel(int reelIndex)
{
    return (Reels[reelIndex] && Reels[reelIndex]->ClassNameIs("TBandReel"));
}


bool __fastcall TMainForm::SaveMAMELayoutReelHasOverlay(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return SaveMAMELayoutReelHasOverlayReel(reelIndex);
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->Overlay;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return ((TDiscReel *)Reels[reelIndex])->Overlay;
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return ((TBandReel *)Reels[reelIndex])->Overlay;
    }
    return false; // shouldn't get here
}

bool __fastcall TMainForm::SaveMAMELayoutReelHasOverlayReel(int reelIndex)
{
    // it's hard to determine this for TReel reels...
    if(!((TReel *)Reels[reelIndex])->Overlay)
    {
        return false;
    }

    int reelX = Reels[reelIndex]->Left;
    int reelY = Reels[reelIndex]->Top;
    int reelWidth = Reels[reelIndex]->Width;
    int reelHeight = Reels[reelIndex]->Height;

    int reelCentreX = reelX + (reelWidth / 2);
    int reelCentreY = reelY + (reelHeight / 2);
    int transparentColour = MainPanel->Background->Canvas->Pixels[reelCentreX][reelCentreY];
    int totalPixels = reelWidth * reelHeight;
    int pixelCount = 0;
    for(int y = 0; y < reelHeight; y++)
    {
        for(int x = 0; x < reelWidth; x++)
        {
            if(MainPanel->Background->Canvas->Pixels[reelX + x][reelY + y] == transparentColour)
            {
                pixelCount++;
            }
        }
    }

    static const float MINIMUM_TRANSPARENT_PIXEL_RATIO = 0.78f;
    bool isEnoughTransparentPixels
        = (pixelCount / (float)totalPixels) >= MINIMUM_TRANSPARENT_PIXEL_RATIO;
        
    return isEnoughTransparentPixels;
}

bool __fastcall TMainForm::SaveMAMELayoutReelHasLamps(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->FLamps;
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->FLamps;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return false; // TODO - but not seen one yet, need to find a layout with one
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return ((TBandReel *)Reels[reelIndex])->FLamps;
    }
    return false; // shouldn't get here
}

bool __fastcall TMainForm::SaveMAMELayoutReelHasCustomLamps(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->FCustomLamps;
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->FCustom;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return false; // TODO
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        // from Properties window, appears to always need lamp numbers, no Custom checkbox
        return true;
    }
    return false; // shouldn't get here
}

int __fastcall TMainForm::SaveMAMELayoutGetReelLampNumber(int reelIndex, int lampIndex)
{
// TODO will ultimately want to check if custom, otherwise lookup standard
// indexes - seems to be Scorpion1 and MPU4 that do this standard lamp number system

    if(SaveMAMELayoutGetVisibleSymbolCount(reelIndex) == 1) // number reel, sometimes only middle lamp number populated
    {
        lampIndex++;
    }

    switch(mSaveMAMELayoutSystemType)
    {
    case BARCREST_MPU4:
        return SaveMAMELayoutGetReelLampNumberMPU4(reelIndex, lampIndex);
    case UNKNOWN: // this is serving as Scorpion1 for now as that's how it works in MFME
        return SaveMAMELayoutGetReelLampNumberScorpion1(reelIndex, lampIndex);
    case BFM_SCORPION2:
    case BFM_SCORPION4:
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        return SaveMAMELayoutGetReelLampNumberFromMFMEValues(reelIndex, lampIndex);
    }
}

int __fastcall TMainForm::SaveMAMELayoutGetReelLampNumberFromMFMEValues
    (int reelIndex, int lampIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->GetLampNumber(lampIndex);
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->GetLampNumber(lampIndex + 1);
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return 0; // TODO
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return ((TBandReel *)Reels[reelIndex])->GetLampNumber(lampIndex);
    }
    return 0; // shouldn't get here
}

int __fastcall TMainForm::SaveMAMELayoutGetReelLampNumberScorpion1
    (int reelIndex, int lampIndex)
{
// TODO consts for the 5 and 3
// TODO safety check reel/lamp indices passed in are in range
    static const int LAMP_NUMBERS[5][3] =
    {
        {   34, 33, 32 },
        {   37, 36, 35 },
        {   50, 49, 48 },
        {   53, 52, 51 },
        {   -1, -1, -1 }, // TODO
    };
    return LAMP_NUMBERS[reelIndex][lampIndex];
}

int __fastcall TMainForm::SaveMAMELayoutGetReelLampNumberMPU4
    (int reelIndex, int lampIndex)
{
// TODO consts for the 5 and 3
// TODO safety check reel/lamp indices passed in are in range
    static const int LAMP_NUMBERS[5][3] =
    {
        {   0, 8, 16 },
        {   1, 9, 17 },
        {   2, 10, 18 },
        {   3, 11, 19 },
        {   -1, -1, -1 }, // TODO (? are there 4 reel + 1 number reel MPU4 machines?)
    };
    return LAMP_NUMBERS[reelIndex][lampIndex];
}
 
bool __fastcall TMainForm::SaveMAMELayoutReelIsHorizontal(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->Horizontal;
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->Horizontal; // not sure if this works?
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return false;
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return !((TBandReel *)Reels[reelIndex])->Vertical;
    }
    return false; // shouldn't get here

}

bool __fastcall TMainForm::SaveMAMELayoutReelIsReversed(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->Reversed;
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->Reversed;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return false; // DiscReel doesn't have reversed property
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return ((TBandReel *)Reels[reelIndex])->Reversed;
    }
    return false; // shouldn't get here
}

bool __fastcall TMainForm::SaveMAMELayoutReelIsReversedForMAME(int reelIndex)
{
    bool reversed = SaveMAMELayoutReelIsReversed(reelIndex);
    switch(mSaveMAMELayoutSystemType)
    {
    case BARCREST_MPU4:
        return !reversed;
    case UNKNOWN: // this is serving as Scorpion1 for now as that's how it works in MFME
    case BFM_SCORPION2:
    case BFM_SCORPION4:
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        return reversed;
    }
}

int __fastcall TMainForm::SaveMAMELayoutGetReelOffset(int reelIndex)
{
    if(SaveMAMELayoutReelIsReel(reelIndex))
    {
        return ((TReel *)Reels[reelIndex])->Offset;
    }
    else if(SaveMAMELayoutReelIsFancyReel(reelIndex))
    {
        return ((TFancyReel *)Reels[reelIndex])->Offset;
    }
    else if(SaveMAMELayoutReelIsDiscReel(reelIndex))
    {
        return ((TDiscReel *)Reels[reelIndex])->Offset;
    }
    else if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return ((TBandReel *)Reels[reelIndex])->Offset;
    }
    return 0; // shouldn't get here
}
int __fastcall TMainForm::SaveMAMELayoutGetReelRowCount(int reelIndex)
{
    int reelRow;
    Graphics::TBitmap *bitmap;
    for(reelRow = 0; reelRow < NBR_STOPS; reelRow++)
    {
        bitmap = ReelEditorForm->GetSymbol(reelRow, ReelEditorForm->Reels[reelIndex]);
        if(SaveMAMELayoutIsBitmapBlank(bitmap))
        {
            delete bitmap;
            break;
        }
        delete bitmap;
    }
    return reelRow;
}

bool __fastcall TMainForm::SaveMAMELayoutIsBitmapBlank(Graphics::TBitmap *bitmap)
{
    static const int BLANK_PIXEL = 16777215;
    int width = bitmap->Width;
    int height = bitmap->Height;
    int pixel;
    for(int x = 0; x < width; x++)
    {
        for(int y = 0; y < height; y++)
        {
            pixel = bitmap->Canvas->Pixels[x][y];
            if(pixel != BLANK_PIXEL)
            {
                return false;
            }
        }
    }
    return true;
}

int __fastcall TMainForm::SaveMAMELayoutGetVisibleSymbolCount(int reelIndex)
{
    const static float NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_12_STOPS = 1.30f; // usu. Number
    const static float NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_16_STOPS = 1.04f; // usu. Main
    const static float NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_24_STOPS = 1.12f; // Either

    bool isNumberReel;
    float height = ((TControl *)Reels[reelIndex])->Height;
    float width = ((TControl *)Reels[reelIndex])->Width;    
    float heightWidthRatio = 0.0f;
    if(width > 0)
    {
        heightWidthRatio = height / width;
    }
    switch(SaveMAMELayoutGetReelRowCount(reelIndex))
    {
    case 12:
        isNumberReel = heightWidthRatio < NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_12_STOPS;
        break;
    case 16:
        isNumberReel = heightWidthRatio < NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_16_STOPS;
        break;
    case 24:
        isNumberReel = heightWidthRatio < NUMBER_REEL_MAXIMUM_HEIGHT_WIDTH_RATIO_24_STOPS;
        break;
    default:
        isNumberReel = false; // not seen a 20 reel yet
        break;
    }

    // TODO this is another hack, until can do a proper model that exactly models
    // the number of symbols visible when tweaking values in MFME properties
    if(SaveMAMELayoutReelIsBandReel(reelIndex))
    {
        return 5;
    }
    else if(isNumberReel)
    {
        return 1;
    }
    else
    {
        return 3;
    }
}

int __fastcall TMainForm::SaveMAMELayoutGetStateOffset(int reelIndex)
{
    static const float MAME_REEL_SIZE = 65536;
    static const int REEL_STEP_COUNT = 96;
    static const float MAME_OFFSET_PER_STEP = MAME_REEL_SIZE / REEL_STEP_COUNT;
    static const float MAME_12_STOPS_BASE_OFFSET = -2 * MAME_OFFSET_PER_STEP;
    static const float MAME_16_STOPS_BASE_OFFSET = 4 * MAME_OFFSET_PER_STEP;
    static const float MAME_24_STOPS_BASE_OFFSET = 2 * MAME_OFFSET_PER_STEP;

    // the formulae for these numbers is in spreadsheet in dropbox 'MAME reel alignment'
    int reelRowCount = SaveMAMELayoutGetReelRowCount(reelIndex);
    float stateOffset;
    switch(mSaveMAMELayoutSystemType)
    {
    case UNKNOWN: // this is serving as Scorpion1 for now as that's how it works in MFME
        switch(reelRowCount)
        {
        case 12: stateOffset = -MAME_12_STOPS_BASE_OFFSET;     break;
        case 16: stateOffset = MAME_16_STOPS_BASE_OFFSET;      break;
        case 24: stateOffset = -MAME_24_STOPS_BASE_OFFSET;     break;
        default: stateOffset = 0;                              break;
        }
        break;
    case BFM_SCORPION4:
        // TODO this is all properly laid out with formulae in the
        // 'MAME reel alignmewnt' spreadsheet in Dropbox, implement
        // properly, I'm sure this will need more development
        switch(reelRowCount)
        {
        case 12: stateOffset = -15701;                         break;
        case 16: stateOffset = -6144;                          break;
        case 24: stateOffset = 0; /* not yet encountered */    break;
        default: stateOffset = 0;                              break;
        }
        break;
    case BFM_SCORPION2:
    case BARCREST_MPU4:
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        switch(reelRowCount)
        {
        case 12: stateOffset = MAME_12_STOPS_BASE_OFFSET;     break;
        case 16: stateOffset = MAME_16_STOPS_BASE_OFFSET;     break;
        case 24: stateOffset = MAME_24_STOPS_BASE_OFFSET;     break;
        default: stateOffset = 0;                             break;
        }
        break;
    }

    return stateOffset;
}
   
void __fastcall TMainForm::SaveMAMELayoutCreateMask(
    Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap)
{
    maskBitmap->Width = sourceBitmap->Width;
    maskBitmap->Height = sourceBitmap->Height;
    maskBitmap->Assign(sourceBitmap);
    maskBitmap->Mask(sourceBitmap->Canvas->Pixels[0][sourceBitmap->Height-1]);
    maskBitmap->PixelFormat = pf1bit;
    static const int BLANK_PIXEL = 16777215; // TODO make global to share with other function
    for(int y = 0; y < maskBitmap->Height; y++)
    {
        for(int x = 0; x < maskBitmap->Width; x++)
        {
            if(maskBitmap->Canvas->Pixels[x][y] == BLANK_PIXEL)
            {
                maskBitmap->Canvas->Pixels[x][y] = 0;
            }
            else
            {
                maskBitmap->Canvas->Pixels[x][y] = BLANK_PIXEL;
            }
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutCreateRotated(
    Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *rotatedBitmap)
{
    rotatedBitmap->Width = sourceBitmap->Height;
    rotatedBitmap->Height = sourceBitmap->Width;
    rotatedBitmap->PixelFormat = pf24bit;
    int writeX;
    int writeY;
    for(int readY = 0; readY < sourceBitmap->Height; readY++)
    {
        for(int readX = 0; readX < sourceBitmap->Width; readX++)
        {
            writeX = readY;
            writeY = sourceBitmap->Width - readX - 1;
            rotatedBitmap->Canvas->Pixels[writeX][writeY] =
                sourceBitmap->Canvas->Pixels[readX][readY];
        }
    }
}

void __fastcall TMainForm::SaveMAMELayoutFixTransparentPixels(
    Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *targetBitmap)
{
    static const int BLANK_PIXEL = 0;

    targetBitmap->Width = sourceBitmap->Width;
    targetBitmap->Height = sourceBitmap->Height;
    targetBitmap->Assign(sourceBitmap);
    targetBitmap->PixelFormat = pf24bit;

    Graphics::TBitmap *maskBitmap = new Graphics::TBitmap();
    SaveMAMELayoutCreateMask(sourceBitmap, maskBitmap);

	for(int readX = 0; readX < sourceBitmap->Width; readX++)
	{
		for(int readY = 0; readY < sourceBitmap->Height; readY++)
		{
			if(maskBitmap->Canvas->Pixels[readX][readY] != BLANK_PIXEL)
			{
				continue;
			}
			SaveMAMELayoutFixTransparentPixel(
                sourceBitmap, maskBitmap, targetBitmap, readX, readY);
		}	
	}

    delete maskBitmap;
}

void __fastcall TMainForm::SaveMAMELayoutFixTransparentPixel(
    Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap, Graphics::TBitmap *targetBitmap,
    const int &x, const int &y)
{
	// TOIMPROVE - include diagonals with lesser weighting rather than just N/S/E/W?
	int validPixelCount = 0;
	int validPixelRedTotal = 0;
	int validPixelGreenTotal = 0;
	int validPixelBlueTotal = 0;
	
	SaveMAMELayoutFixTransparentPixelTestValidPixel(
		sourceBitmap, maskBitmap, x, y - 1, validPixelCount,
        validPixelRedTotal, validPixelGreenTotal, validPixelBlueTotal);

	SaveMAMELayoutFixTransparentPixelTestValidPixel(
		sourceBitmap, maskBitmap, x, y + 1, validPixelCount,
        validPixelRedTotal, validPixelGreenTotal, validPixelBlueTotal);

	SaveMAMELayoutFixTransparentPixelTestValidPixel(
		sourceBitmap, maskBitmap, x - 1, y, validPixelCount,
        validPixelRedTotal, validPixelGreenTotal, validPixelBlueTotal);

	SaveMAMELayoutFixTransparentPixelTestValidPixel(
		sourceBitmap, maskBitmap, x + 1, y, validPixelCount,
        validPixelRedTotal, validPixelGreenTotal, validPixelBlueTotal);

	if(validPixelCount > 0)
	{
        int averageRed = validPixelRedTotal / validPixelCount;
        int averageGreen = validPixelGreenTotal / validPixelCount;
        int averageBlue = validPixelBlueTotal / validPixelCount;
        int averageColour =
            (averageRed << 16) | (averageGreen << 8) | (averageBlue << 0);

        targetBitmap->Canvas->Pixels[x][y] = averageColour;
	}
}

void __fastcall TMainForm::SaveMAMELayoutFixTransparentPixelTestValidPixel(
    Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap,
    const int &x, const int &y, int &validPixelCount,
    int &validPixelsRedTotal, int &validPixelsGreenTotal, int &validPixelsBlueTotal)
{
    static const int BLANK_PIXEL = 0;
	bool validPixel = true;
	if(x < 0 || y < 0 || x >= sourceBitmap->Width || y >= sourceBitmap->Height)
	{
		validPixel = false;
	}
	else if(maskBitmap->Canvas->Pixels[x][y] == BLANK_PIXEL)
	{
		validPixel = false;
	}
	
	if(validPixel)
	{
		validPixelCount++;
		SaveMAMELayoutFixTransparentPixelIncludeInAverage(sourceBitmap, x, y,
            validPixelsRedTotal, validPixelsGreenTotal, validPixelsBlueTotal); 
	}
}

void __fastcall TMainForm::SaveMAMELayoutFixTransparentPixelIncludeInAverage(
    Graphics::TBitmap *sourceBitmap, const int &x, const int &y,
	int &validPixelsRedTotal, int &validPixelsGreenTotal, int &validPixelsBlueTotal)
{
    int sourceColour = sourceBitmap->Canvas->Pixels[x][y];
	validPixelsRedTotal += ((sourceColour >> 0) & 255);
	validPixelsGreenTotal += ((sourceColour >> 8) & 255);
	validPixelsBlueTotal += ((sourceColour >> 16) & 255);
}
          
void __fastcall TMainForm::SaveMAMELayoutGetCoinInputMaskText(int coinNumber, String &textBuffer)
{
    String STRING_MASK[8] =
    {
        "0x01",
        "0x02",
        "0x04",
        "0x08",
        "0x10",
        "0x20",
        "0x40",
        "0x80"
    };
    switch(mSaveMAMELayoutSystemType)
    {
    case BFM_SCORPION2:
        coinNumber -= 15;
        if(coinNumber < 0 || coinNumber > 3)
        {
            coinNumber = 3;
        }
        break;
    case BFM_SCORPION4:
        coinNumber = 0; // TODO this is hardcoded £1
        break;
    case BARCREST_MPU4:
        coinNumber = 4; // TODO this is hardcoded £1
        break;
    case UNKNOWN:
        textBuffer = ""; // TODO
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        coinNumber = 0; // TODO
        break;
    }
    textBuffer = STRING_MASK[coinNumber];
}

void __fastcall TMainForm::SaveMAMELayoutGetCoinInputTagText(int coinNumber, String &textBuffer)
{
    switch(mSaveMAMELayoutSystemType)
    {
    // TODO - Find how "SCORPION1" is set into the .gam file, to better set up these Techs
    case BFM_SCORPION2:
        textBuffer = "COINS";
        break;
    case BFM_SCORPION4:
        textBuffer = "IN-COIN";
        break;
    case BARCREST_MPU4:
        textBuffer = "AUX2"; // TODO these are AUX2 standard switch channel
        break;
    case UNKNOWN:
        textBuffer = "";
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        textBuffer = "TODO";
        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutGetButtonInputMaskText(int buttonNumber, String &textBuffer)
{
    int inputMaskIndex = buttonNumber % 8;
    String STRING_MASK[8] =
    {
        "0x01",
        "0x02",
        "0x04",
        "0x08",
        "0x10",
        "0x20",
        "0x40",
        "0x80"
    };
    textBuffer = STRING_MASK[inputMaskIndex];
}

void __fastcall TMainForm::SaveMAMELayoutGetButtonInputTagText(int buttonNumber, String &textBuffer)
{
    int inputTagIndex = buttonNumber / 8;
    String STRING_TAG_BFM_SCORPION_1_2[8] =
    {
        "STROBE0",
        "STROBE1",
        "STROBE2",
        "STROBE3",
        "STROBE4",
        "STROBE5",
        "STROBE6",
        "STROBE7",
    };
    String STRING_TAG_BFM_SCORPION_4[32] =
    {
        "IN-0", "IN-1", "IN-2", "IN-3", "IN-4", "IN-5", "IN-6", "IN-7",
        "IN-8", "IN-9", "IN-10","IN-11","IN-12","IN-13","IN-14","IN-15",
        "IN-16","IN-17","IN-18","IN-19","IN-20","IN-21","IN-22","IN-23",
        "IN-24","IN-25","IN-26","IN-27","IN-28","IN-29","IN-30","IN-31",
    };

    String STRING_TAG_BARCREST_MPU4[8] =
    {
        "ORANGE1",
        "ORANGE2",
        "BLACK1",
        "BLACK2",
        "DIL1",
        "DIL2",
        "AUX1",
        "AUX2"
    };

    String STRING_TAG_MAYGAY_M1A[8] =
    {
        "STROBE1",
        "STROBE2",
        "STROBE3",
        "STROBE4",
        "STROBE5",
        "STROBE6",
        "STROBE7",
        "STROBE8",
    };

    switch(mSaveMAMELayoutSystemType)
    {
    // TODO - Find how "SCORPION1" is set into the .gam file, to better set up these Techs
    case UNKNOWN: // I tried a Scorpion 1 (Bar Trek and it came through as Unknown)
    case BFM_SCORPION2:
        textBuffer = STRING_TAG_BFM_SCORPION_1_2[inputTagIndex];
        break;
    case BFM_SCORPION4:
        textBuffer = STRING_TAG_BFM_SCORPION_4[inputTagIndex];
        break;
    case BARCREST_MPU4:
        textBuffer = STRING_TAG_BARCREST_MPU4[inputTagIndex];
        break;
    case MAYGAY_M1A:
        textBuffer = STRING_TAG_MAYGAY_M1A[inputTagIndex];
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        textBuffer = "TODO";
        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutGetButtonInputMAMETypeText(int buttonNumber, String &textBuffer)
{
    // TODO Scorpion 1, 2, 4... (maybe split out to one function per architecture?

    // These values from 'Button Input - lookup table approach.xlsx'
    String STRING_MAME_TYPE_BARCREST_MPU4[64] =
    {
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"P1_BUTTON1",
"P1_BUTTON2",
"OTHER",
"OTHER",
"OTHER",
"SERVICE",
"SERVICE",
"INTERLOCK",
"OTHER",
"OTHER",
"P1_BUTTON3",
"P1_BUTTON4",
"P1_BUTTON5",
"P1_BUTTON6",
"P1_BUTTON7",
"START1",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"--dip switch?--",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"OTHER",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"COIN1",
"COIN2",
"COIN3",
"COIN4",
    };

    String STRING_MAME_TYPE_SCORPION1[64] =
    {
"COIN1",
"COIN2",
"COIN3",
"COIN4",
"COIN5",
"SERVICE",
"SERVICE",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"START1",
"P1_BUTTON1",
"P1_BUTTON2",
"P1_BUTTON3",
"P1_BUTTON4",
"P1_BUTTON5",
"P1_BUTTON6",
"P1_BUTTON7",
"P1_BUTTON8",
"P1_BUTTON9",
"P1_BUTTON10",
"P1_BUTTON11",
"P1_BUTTON12",
"P1_BUTTON13",
"P1_BUTTON14",
"P1_BUTTON15",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
    };

    String STRING_MAME_TYPE_SCORPION2[64] =
    {
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"P1_BUTTON1",
"P1_BUTTON2",
"P1_BUTTON3",
"P1_BUTTON4",
"P1_BUTTON5",
"N/A?",
"N/A?",
"N/A?",
"P1_BUTTON6",
"N/A?",
"START1",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"INTERLOCK",
"INTERLOCK",
"OTHER",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
"N/A?",
    };

    switch(mSaveMAMELayoutSystemType)
    {
    // TODO - Find how "SCORPION1" is set into the .gam file, to better set up these Techs
    case UNKNOWN: // I tried a Scorpion 1 (Bar Trek and it came through as Unknown)
        textBuffer = STRING_MAME_TYPE_SCORPION1[buttonNumber];
        break;
    case BFM_SCORPION2:
        textBuffer = STRING_MAME_TYPE_SCORPION2[buttonNumber];
        break;
    case BFM_SCORPION4:
        textBuffer = "TODO";
        break;
    case BARCREST_MPU4:
        textBuffer = STRING_MAME_TYPE_BARCREST_MPU4[buttonNumber];
        break;
    case BARCREST_MPU3:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case MAYGAY_M1A:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        textBuffer = "TODO";
        break;
    }
}

void __fastcall TMainForm::SaveMAMELayoutGetButtonInputMAMEKeycodeText(int shortcutASCII,
    String &textBuffer)
{
    // These values from 'Button Input - lookup table approach.xlsx'
    String STRING_MAME_KEYCODE[256] =
    {
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_BACKSPACE",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_ENTER",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_SPACE",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_0",
"KEYCODE_1",
"KEYCODE_2",
"KEYCODE_3",
"KEYCODE_4",
"KEYCODE_5",
"KEYCODE_6",
"KEYCODE_7",
"KEYCODE_8",
"KEYCODE_9",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_A",
"KEYCODE_B",
"KEYCODE_C",
"KEYCODE_D",
"KEYCODE_E",
"KEYCODE_F",
"KEYCODE_G",
"KEYCODE_H",
"KEYCODE_I",
"KEYCODE_J",
"KEYCODE_K",
"KEYCODE_L",
"KEYCODE_M",
"KEYCODE_N",
"KEYCODE_O",
"KEYCODE_P",
"KEYCODE_Q",
"KEYCODE_R",
"KEYCODE_S",
"KEYCODE_T",
"KEYCODE_U",
"KEYCODE_V",
"KEYCODE_W",
"KEYCODE_X",
"KEYCODE_Y",
"KEYCODE_Z",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_A",
"KEYCODE_B",
"KEYCODE_C",
"KEYCODE_D",
"KEYCODE_E",
"KEYCODE_F",
"KEYCODE_G",
"KEYCODE_H",
"KEYCODE_I",
"KEYCODE_J",
"KEYCODE_K",
"KEYCODE_L",
"KEYCODE_M",
"KEYCODE_N",
"KEYCODE_O",
"KEYCODE_P",
"KEYCODE_Q",
"KEYCODE_R",
"KEYCODE_S",
"KEYCODE_T",
"KEYCODE_U",
"KEYCODE_V",
"KEYCODE_W",
"KEYCODE_X",
"KEYCODE_Y",
"KEYCODE_Z",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"KEYCODE_LCONTROL",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
"__TODO__",
    };

    textBuffer = STRING_MAME_KEYCODE[shortcutASCII];
}

void __fastcall TMainForm::SaveMAMELayoutCorrectMPU4ButtonNumber(int &buttonNumber)
{
    if(buttonNumber >= 44 && buttonNumber <= 47)
    {
        buttonNumber += 16;
    }
}

bool __fastcall TMainForm::SaveMAMELayoutIsVfdReversed()
{
    // This may not be true for all techs, more testing required
    return SaveMAMELayoutIsVfd16Segment();
}

// TODO may end up having this populate a String instead so can cover all vfd types
bool __fastcall TMainForm::SaveMAMELayoutIsVfd16Segment()
{
    switch(mSaveMAMELayoutSystemType)
    {
    case BARCREST_MPU4:
    case BARCREST_MPU3:
    case MAYGAY_M1A:
        return true;
    case UNKNOWN:
    case BARCREST_MPU5:
    case JPM_IMPACT:
    case BFM_SCORPION4:
    case JPM_MPS2:
    case ACE_SYSTEM1:
    case BFM_SCORPION2:
    case BFM_DOTMATRIX:
    case JPM_SYS80:
    case ACE_SPACE:
    case PROJECT_PROCONN:
    case ECOIN_SOUND:
    case ECOIN_BARX:
    default:
        return false;
    }
}

void __fastcall TMainForm::SaveMAMELayoutFillRect(Graphics::TBitmap *bitmap,
    const int &x, const int &y, const int &width, const int &height,
    const int &colour)
{
    for(int xWrite = x; xWrite < x + width; xWrite++)
    {
        for(int yWrite = y; yWrite < y + height; yWrite++)
        {
            bitmap->Canvas->Pixels[xWrite][yWrite] = colour;
        }
    }
}

bool __fastcall TMainForm::SaveMAMELayoutIsControlOutOfBounds(TControl *control)
{
    return
    (
        control->Left >= mSaveMAMELayoutWidth
        ||
        control->Top >= mSaveMAMELayoutHeight
        ||
        control->Left < 0
        ||
        control->Top < 0
    );
}











/*

bool __fastcall TMainForm::SaveMAMELayoutIsAnyReelAreaTransparent()
{
    // TOIMPROVE there may be layouts where only some reels are positioned
    // behind the background image, in which case I would lose those reels
    // if the background image isn't transparent on that reel window area
    Graphics::TBitmap *backgroundMask = new Graphics::TBitmap();
    SaveMAMELayoutCreateMask(MainPanel->Background, backgroundMask);
    bool anyReelAreaTransparent = false;
    for(int reelIndex = 0; reelIndex < NBR_REELS; reelIndex++)
    {
        if(SaveMAMELayoutIsReel(reelIndex))
        {
            if(SaveMAMELayoutIsAnyReelAreaTransparent(reelIndex, backgroundMask))
            {
                anyReelAreaTransparent = true;
                break;
            }
        }
    }
    
    return anyReelAreaTransparent;
}

bool __fastcall TMainForm::SaveMAMELayoutIsAnyReelAreaTransparent(
    int reelIndex, Graphics::TBitmap *backgroundMask)
{
    static const int TRANSPARENT_COLOUR = 16777215;
    int transparentPixelCount = 0;
    TReel *reel = (TReel *)Reels[reelIndex];
    Graphics::TBitmap *reelMask = new Graphics::TBitmap();
    for(int testX = 0; testX < reel->Width; testX++)
    {
        for(int testY = 0; testY < reel->Height; testY++)
        {
//            if(backgroundMask->Canvas->Pixels[testX][testY] == TRANSPARENT_COLOUR)
//if(reel->GetMask->Canvas->Pixels[testX][testY] == TRANSPARENT_COLOUR
            {
                transparentPixelCount++;
            }
        }
    }

    static const float MINIMUM_PERCENT_REQUIRED_TRANSPARENT = 0.20f;
    int totalPixels = reel->Width * reel->Height;
    float percentTransparent = transparentPixelCount / totalPixels;
    bool hasEnoughTransparency = percentTransparent >= MINIMUM_PERCENT_REQUIRED_TRANSPARENT;

    return hasEnoughTransparency;
}

 */












void __fastcall TMainForm::ExportLampsClick(TObject *Sender)
{
int count;
TControl *ptr;
String file;
int total = 0;
String Total;
String Filename;
int number;

  if ( NotLocked() && EditMode ) {
    if ( Application->MessageBox("Export Lamps, Are you sure ?",
                      "Confirm", MB_OKCANCEL | MB_ICONWARNING | MB_DEFBUTTON2) == IDOK ) {
      for ( count = 0; count < MainPanel->ControlCount; count++ ) {
        ptr = MainPanel->Controls[count];
        if ( ptr->ClassNameIs("TLamp2") ) {
          file = IntToStr(ptr->Left) + "_" + IntToStr(ptr->Top) + "_" +
                 IntToStr(_LampTag(ptr->Tag));
          number = 1;
          do {
            Filename = CurrGamePath + "\\" + file + "_" + IntToStr(number);
            number++;
          } while ( FileExists(Filename+".bmp") );
          ((TLamp2 *)ptr)->OnImage1->SaveToFile(Filename+".bmp");
          total++;
        }
      }
      if ( MainPanel->Background != NULL )
        MainPanel->Background->SaveToFile(CurrGamePath + "background.bmp");
      Total = IntToStr(total) + " lamp(s) exported to " + CurrGamePath;
      Application->MessageBox(Total.c_str(), "Information", MB_OK | MB_ICONINFORMATION);
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ImportLampsClick(TObject *Sender)
{
int count, nbr_images;
String bmp_file;
String name;
int x,y,nbr,inst;
TLamp2 *ptr;
Graphics::TBitmap *bgrnd_ptr;

  if ( NotLocked() && EditMode ) {
    OpenPictureDialog1->Filter = "Lamp Images (*.bmp)|*.bmp";
    OpenPictureDialog1->DefaultExt = AnsiString("bmp");
    OpenPictureDialog1->Options << ofFileMustExist;
    OpenPictureDialog1->FileName = "";
//  add = ((TControl *)Sender)->Tag;

    if ( OpenPictureDialog1->Execute() ) {
      LayoutChanged();
      nbr_images = OpenPictureDialog1->Files->Count;
      for ( count = 0; count < nbr_images; count++ ) {
        bmp_file = OpenPictureDialog1->Files->Strings[count];
        name = ExtractFileName(bmp_file);
        if ( name == "background.bmp" ) {
          bgrnd_ptr = new Graphics::TBitmap();
          bgrnd_ptr->LoadFromFile(bmp_file);
          MainPanel->Background = bgrnd_ptr;
          delete bgrnd_ptr;
        } else {
          sscanf(name.c_str(), "%d_%d_%d_%d.", &x, &y, &nbr, &inst);
          ClearLamp(nbr);
          ptr = CreateNewLamp(nbr,nbr,x,y);
          ptr->Tag |= _NoOutLineMask;
          ptr->SurfaceType = stBrushImage;
          ptr->Trans = true;
          ptr->OutlineStyle = psClear;
          ptr->OnImage1->LoadFromFile(bmp_file);
          ptr->SetBounds( x, y, ptr->OnImage1->Width, ptr->OnImage1->Height);
        }
//        ptr->Trans = trans == 0 ? false : true;
      }
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SpaceAlign(bool type, bool positive)
{
struct Points *pptr;
int left;
int top;
TRect R;
bool swapped = true;
struct Points tmp;
bool resize_tmp;
TControl *comp_ptr;
int spacing;

    if ( Spacing2->Checked )
      spacing = 2;
    else if ( Spacing3->Checked )
      spacing = 3;
    else
      spacing = 4;

    while ( swapped ) {
      swapped = false;
      for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
        if ( !pptr->next_ptr )
          break;
        if ( (pptr->comp->Left * pptr->comp->Top) >
             (pptr->next_ptr->comp->Left * pptr->next_ptr->comp->Top) ) {
          resize_tmp = pptr->Resizable;
          R = pptr->TheRect;
          comp_ptr = pptr->comp;
          pptr->Resizable = pptr->next_ptr->Resizable;
          pptr->comp = pptr->next_ptr->comp;
          pptr->TheRect = pptr->next_ptr->TheRect;
          pptr->next_ptr->Resizable = resize_tmp;
          pptr->next_ptr->comp = comp_ptr;
          pptr->next_ptr->TheRect = R;
          swapped = true;
        }
      }
    }
    if ( positive ) {
      left = group.ptr->comp->Left;
      top = group.ptr->comp->Top;
    } else {
      for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
        if ( !pptr->next_ptr ) {
          left = pptr->comp->Left;
          top = pptr->comp->Top;
        }
      }
    }
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr ) {
      pptr->comp->Left = left;
      pptr->comp->Top = top;
      R = pptr->comp->BoundsRect;
      pptr->TheRect = Rect( R.Left - 2, R.Top - 2, R.Right + 1, R.Bottom + 1);
      if ( type == 0 ) {
        if ( positive )
          left = left + pptr->comp->Width + spacing;
        else
          left = left - pptr->comp->Width - spacing;
      } else {
        if ( positive )
          top = top + pptr->comp->Height + spacing;
        else
          top = top - pptr->comp->Height - spacing;
      }
    }
    MainPanel->Repaint();
    for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr )
      DrawFrame(pptr->TheRect);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SpacingClick(TObject *Sender)
{
  ((TMenuItem *)Sender)->Checked = true;  
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BottomTopClick(TObject *Sender)
{
  SpaceAlign(1, false);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LeftRightClick(TObject *Sender)
{
  SpaceAlign(0, true);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TopBottomClick(TObject *Sender)
{
  SpaceAlign(1, true);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::RightLeftClick(TObject *Sender)
{
  SpaceAlign(0, false);
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::ClearLamp(int X)
{
struct lamp *ptr, *next_ptr;

    ptr = Lamps[X];
    while ( ptr ) {
      next_ptr = ptr->next;
      delete ptr->ptr;
      delete ptr;
      ptr = next_ptr;
    }
    Lamps[X] = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::CalculateGroupSize(void)
{
struct Points *pptr;

  group.top = group.left = 65535;
  group.right = group.bottom = 0;

  for ( pptr = group.ptr; pptr != NULL; pptr = pptr->next_ptr) {
    if ( pptr->TheRect.Top < group.top )
      group.top = pptr->TheRect.Top;
    if ( pptr->TheRect.Bottom > group.bottom )
      group.bottom = pptr->TheRect.Bottom;
    if ( pptr->TheRect.Left < group.left )
      group.left = pptr->TheRect.Left;
    if ( pptr->TheRect.Right > group.right )
      group.right = pptr->TheRect.Right;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LEDLampClick(TObject *Sender)
{
int count;

  for ( count = 0; count < NBR_LAMPS; count++ )
    if ( Lamps[count] == NULL ) {
      CreateLEDLamp(count, BiasX, BiasY);
      break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampLEDClick(TObject *Sender)
{
int left, top;
int Tag;

  Tag = ((TComponent *)menu_ptr)->Tag;
  top = menu_ptr->Top;
  left = menu_ptr->Left;
  if ( menu_ptr->ClassNameIs("TLamp2") ) {
    if ( _HasLamp(Tag) ) {
      RemoveLamp(_LampFromTag(Tag), menu_ptr);
    }
    if ( _HasLamp2(Tag) ) {
      RemoveLamp(_Lamp2FromTag(Tag), menu_ptr);
    }
    DeleteItem(menu_ptr);
    CreateLEDLamp(_LampFromTag(Tag),left,top);
  } else if ( menu_ptr->ClassNameIs("TzLED") && (menu_ptr->Tag & _LEDLampMask) ) {
    RemoveLamp(_LampFromTag(Tag), menu_ptr);
    DeleteItem(menu_ptr);
    CreateNewLamp(_LampFromTag(Tag),_LampFromTag(Tag),left,top,clYellow);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::CreateLEDLamp(int count, int left, int top)
{
TzLed *led_ptr;

  led_ptr = new TzLed(MainPanel);
  led_ptr->Parent = MainPanel;
  led_ptr->SetBounds( left, top, 17, 17);
  led_ptr->OnMouseDown = ShapeMouseDown;
  led_ptr->OnMouseMove = ShapeMouseMove;
  led_ptr->OnMouseUp   = ShapeMouseUp;
  led_ptr->LedStyle    = lstSimpleRound;
  led_ptr->Tag = _LEDLampMask + count;
  InsertLamp( count, led_ptr, clRed, 1);
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampHintToCaption(void)
{
int count;
TControl *ptr;
String tmp;
TLamp2 *lamp_ptr;

  for ( count = 0; count < MainPanel->ControlCount; count++ ) {
    ptr = MainPanel->Controls[count];
    if ( ptr->ClassNameIs("TLamp2") ) {
      lamp_ptr = (TLamp2 *)ptr;
      tmp = lamp_ptr->Caption;
      lamp_ptr->Caption = lamp_ptr->Hint;
      lamp_ptr->Hint = tmp;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::NewReelClick(TObject *Sender)
{
TReel *reel_ptr;
int count;

  for ( count = 0; count < NBR_REELS; count++ )
    if ( Reels[count] == NULL ) {
      reel_ptr = new TReel(MainPanel);
      reel_ptr->Parent = MainPanel;
      reel_ptr->SetBounds( BiasX, BiasY, 80, 140);
      reel_ptr->Tag = _ReelTag(count);
      reel_ptr->Stops = 16;
      reel_ptr->OnMouseDown = ShapeMouseDown;
      reel_ptr->OnMouseMove = ShapeMouseMove;
      reel_ptr->OnMouseUp   = ShapeMouseUp;
      reel_ptr->Number      = count;
      Reels[count] = reel_ptr;
      ReelType[count] = RT_REEL;
      break;
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::All1Click(TObject *Sender)
{
String type;

  CopyType = 31;
  source_ptr = menu_ptr;
  type = String(menu_ptr->ClassName());
  if ( type == "TReel" ||
       type == "TSevenSegment" ||
       type == "TzcShapeBitColBtn" ||
       type == "TCheckBox" ) {
    ;
  } else {
    CopyType = 0;
    source_ptr = NULL;
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FrameClick(TObject *Sender)
{
TFrame2 *new_ptr;

  LayoutChanged();
  new_ptr = new TFrame2(MainPanel);
  new_ptr->Top = BiasY;
  new_ptr->Left = BiasX;
  new_ptr->Width = 50;
  new_ptr->Height = 50;
  new_ptr->Shape = bsFrame;
  new_ptr->OnMouseDown = ShapeMouseDown;
  new_ptr->OnMouseMove = ShapeMouseMove;
  new_ptr->OnMouseUp = ShapeMouseUp;
  new_ptr->Parent = MainPanel;
  new_ptr->SendToBack();
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::CreateNewGraphic()
{
TLamp2 *ptr;
int count;
int Top, Left, Right, Bottom;

  Top = RBox.Top <= 0 ? 1 : RBox.Top;
  Left = RBox.Left <= 0 ? 1 : RBox.Left;
  Right = RBox.Right >= MainPanel->Width ? MainPanel->Width -1 : RBox.Right;
  Bottom = RBox.Bottom >= MainPanel->Height ? MainPanel->Height -1 : RBox.Bottom;

  for ( count = 0; count < NBR_LAMPS; count++ )
    if ( Lamps[count] == NULL ) {
      ptr = CreateNewLamp(count, count, Left, Top);
      ptr->Tag |= _NoOutLineMask;
      ptr->Width = Right - Left;
      ptr->Height = Bottom - Top;
      ptr->Trans = true;
//      ExtractBitmapClick(ptr);
      break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BitmapButtonClick(TObject *Sender)
{
int count;

  for ( count = 0; count < 48; count++ )
    if ( Buttons[count] == NULL ) {
      CreateBitmapButton(count, BiasX, BiasY, "");
      break;
    }
}
//---------------------------------------------------------------------------
TControl * __fastcall TMainForm::CreateBitmapButton(int nbr, int left, int top, String caption)
{
TzcShapeBitColBtn *new_ptr;

  if ( IsInside( Rect(left,top,left+73,top+25),
                 Rect(0,0,MainPanel->Width, MainPanel->Height)) ) {
    LayoutChanged();
    new_ptr = new TzcShapeBitColBtn(MainPanel);
    new_ptr->SetBounds( left, top, 73, 25);
    if ( caption == "" ) {
      if ( nbr > 31 )
        new_ptr->Caption = "AUX" + IntToStr((nbr-24)/8) + " , " + IntToStr(nbr % 8);
      else
        new_ptr->Caption = IntToStr(nbr);
    } else
      new_ptr->Caption = caption;
    new_ptr->ShowFocus = false;
    new_ptr->OnMouseDown = ShapeMouseDown;
    new_ptr->OnMouseMove = ShapeMouseMove;
    new_ptr->OnMouseUp = ShapeMouseUp;
    new_ptr->OnDragOver  = CheckLampToButton;
    new_ptr->OnDragDrop  = LampToButton;
    new_ptr->Parent = MainPanel;
    new_ptr->Tag = nbr << 8;
    new_ptr->Hint = new_ptr->Caption;
    if ( Buttons[nbr] != NULL ) {
      DeleteItem(Buttons[nbr]);
    }
    Buttons[nbr] = (TControl *)new_ptr;
  }
  return new_ptr;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::NewLamp21Click(TObject *Sender)
{
int count;

  for ( count = 0; count < NBR_LAMPS; count++ )
    if ( Lamps[count] == NULL ) {
      CreateNewLamp(count, count, BiasX, BiasY);
      break;
    }
}
//---------------------------------------------------------------------------

TLamp2 * __fastcall TMainForm::CreateNewLamp(int nbr, int hint, int left, int top, TColor Colour)
{
TLamp2 *new_ptr = NULL;

  if ( IsInside( Rect(left,top,left+17,top+17),
                 Rect(0,0,MainPanel->Width, MainPanel->Height)) ) {
    new_ptr = new TLamp2(MainPanel);
    new_ptr->SetBounds( left, top, 17, 17);
    new_ptr->Shape = gstRectangle;
    new_ptr->Visible = TRUE;
    new_ptr->Parent = MainPanel;
    new_ptr->OnMouseDown = ShapeMouseDown;
    new_ptr->OnMouseMove = ShapeMouseMove;
    new_ptr->OnMouseUp = ShapeMouseUp;
    new_ptr->OnDragOver = CheckLampToGraphic;
    new_ptr->OnDragDrop = GraphicDragDrop;
    new_ptr->OnEndDrag = LampEndDrag;
    new_ptr->Pattern = bsSolid;
    new_ptr->BackColor = clBtnFace;
    new_ptr->Colour1 = Colour;
    new_ptr->Colour2 = clWhite;
    new_ptr->RoundPerc = 10;
    new_ptr->SurfaceType = stBrushOpaque;
    new_ptr->InVectorPercent = 0;
    new_ptr->Vectors = 4;
    new_ptr->Trans = false;
    new_ptr->Tag = _LampTag(nbr);
    new_ptr->Hint = IntToStr(hint);
    InsertLamp(nbr, new_ptr, clYellow, 1);
    new_ptr->Tag |= _LampMask;
  }
  return new_ptr;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::EditCharacteriserClick(TObject *Sender)
{
  if ( NotLocked() )
    if ( ChrEditor == NULL )
      ChrEditor = new TChrEditor(this);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::NewBitmap(TObject *Sender)
{
TImage *bmp_ptr;

  bmp_ptr = new TImage(MainPanel);
  bmp_ptr->Parent = MainPanel;
  bmp_ptr->SetBounds( BiasX, BiasY, 25, 25);
  bmp_ptr->Tag = 0x10000;
  bmp_ptr->OnMouseDown = ShapeMouseDown;
  bmp_ptr->OnMouseMove = ShapeMouseMove;
  bmp_ptr->OnMouseUp   = ShapeMouseUp;
  bmp_ptr->Canvas->Brush->Color = clWhite;
  bmp_ptr->Canvas->FillRect(Rect(0,0,bmp_ptr->Width,bmp_ptr->Height));
  bmp_ptr->Stretch = true;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DoNewLayout(void)
{
int count, X, Y;
struct lamp *ptr, *next_ptr;

  loading = true;
  if ( !NoSound )
    Sound->ClearBuffer();
  EditMode = false;
  LampMode = false;
  DatFormat = true;
  EnableConfig(true);
  MeterPanel->Color = clBtnFace;
  layoutsn = sn;
  createdbysn = sn;
  if ( EditMenu )
    EditMenu->Checked = false;
  ShowHint = false;
  for ( X = 0; X < 3; X++ )
    display[X] = NULL;
  dotmatrix = NULL;
  dotalpha = NULL;
  bfmled = NULL;
  for ( X = 0; X < NBR_LAMPS; X++ ) {
    ptr = Lamps[X];
    while ( ptr ) {
      next_ptr = ptr->next;
      delete ptr;
      ptr = next_ptr;
    }
    Lamps[X] = NULL;
  }
  for ( X = 0; X < NBR_REELS; X++ ) {
    Reels[X] = NULL;
    ReelType[X] = RT_NONE;
  }
  for ( X = 0; X < 48; X++ )
    Buttons[X] = NULL;
  for ( X = 0; X < 40; X++ ) {
    led_display[X].digit = NULL;
    for ( Y = 0; Y < 8; Y++ )
      led_display[X].led[Y] = NULL;
  }
  for ( X = 0; X < 72; X++ )
    Character[X] = 0;
  MainPanel->Color = clBtnFace;
  MainPanel->Background = NULL;
  Speed = 5000;
  Speed2 = 5000;
  Config->ResetSettings();
  BackDoor->Checked = false;
  CashDoor->Checked = false;
  Refill->Checked = false;
  Volume_Type = 0;
  Reel_Type = 0;
  Sound_Type = 0;
  Extender_Type = 0;
  LED_Type = 0;
  Stake = 0;
  Jackpot = 0;
  Percent = 0;
  Hoppers = 0x50;
  MeterSense = -1;
  TriacSense = -1;
  MeterMask = 255;
  TriacMask = 255;
  TimesPlayed = 0;
  ReelLampX = 0;
  ReelLampY = 0;
  ReelLamp2 = 0;
  LVD_Type = 0;
  DIP1 = 0;
  DIP2 = 0;
  DIP3 = 0;
  PCkey = 0;
  STkey = 0;
  JPkey = 0;
  SampleFreq = 16000;
  DoorSwitch = 0;
  CashSwitch = 0;
  MPU3_AUX = 0;
  Stereo = 1;
  for ( count = 0; count < 512; count++ ) {
    sys80io[count].type = S80_LAMP;
    sys80io[count].value = 0;
  }
  for ( count = 0; count < MainPanel->ControlCount; count++ ) {
    DeleteItem(MainPanel->Controls[count]);
    count--;
  }

  for ( count = 0; count < 16; count++ )
    matrix[count] = 0;

  for ( count = 0; count < 31; count++ ) {
    SEC_Counters[count] = 0;
    SEC_Strings[count][0] = 0;
  }

  for ( count = 0; count < 255; count++ )
    shortcuts[count] = NULL;

  for ( count = 0; count < 10; count++ ) {
    TotalInMeterMult[count] = 0;
    TotalOutMeterMult[count] = 0;
    TotalInTriacMult[count] = 0;
    TotalOutTriacMult[count] = 0;
    TotalInSECMult[count] = 0;
    TotalOutSECMult[count] = 0;
  }
  TotalInMeterMult[0] = 1;
  TotalOutMeterMult[1] = 1;

  reelview = false;
  longterm = false;
  profitloss = false;
  STotalIn = 0;
  STotalOut = 0;
  TotalIn = 0;
  TotalOut = 0;
  UpdateMeters();

  ROMname = "";
  DOTROMname = "";
  RAMname = "";
  CharLoaded = false;
  ResName = "";
  Caption = "MFME";
  GameName[0] = 0;

  SoundList->Clear();

  ROMList->Clear();
  DOTROMList->Clear();
  Status->Brush->Color = clBtnFace;
  
  Layout_Changed = false;
  ManagerForm->Visible = false;
  loading = false;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DebugClick(TObject *Sender)
{
  MainDebug->Show();
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::MainPanelMouseDown(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
tagPOINT tp;

  if ( EditMode )
    if ( Button == mbLeft ) {
      if ( FMove == false ) {
        ReleaseGroup();
        RBox.Left = X;
        RBox.Top = Y;
        FFirstLine = true;
        FDrawing = true;
      }
    } else if ( Button == mbRight ) {
      tp = ((TControl *)Sender)->ClientOrigin;
      menu_ptr = (TControl *)Sender;
      BiasX = X;
      BiasY = Y;
      NewMenu->Popup(tp.x + X, tp.y + Y);
   }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::MainPanelMouseMove(TObject *Sender, TShiftState Shift,
      int X, int Y)
{
  if ( Shift.Contains(ssLeft) )
    if ( FDrawing == true ) {
      if ( FFirstLine == false )
        DrawFrame(RBox);
      RBox.Right = X;
      RBox.Bottom = Y;
      FFirstLine = false;
      DrawFrame(RBox);
    }
  Screen->Cursor = crDefault;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::MainPanelMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
TRect R;
int count;
int tmp;

    if ( FMove == false && FDrawing == true ) {
      RBox.Right = X;
      RBox.Bottom = Y;
      FDrawing = false;
      DrawFrame(RBox);
      if ( RBox.Right < RBox.Left ) {
        tmp = RBox.Right;
        RBox.Right = RBox.Left;
        RBox.Left = tmp;
      }
      if ( RBox.Bottom < RBox.Top ) {
        tmp = RBox.Bottom;
        RBox.Bottom = RBox.Top;
        RBox.Top = tmp;
      }
      if ( !LampMode ) {
        for ( count = 0; count < MainPanel->ControlCount; count++ ) {
          R = MainPanel->Controls[count]->BoundsRect;
          if ( IsInside( R, RBox ) )
            AddToGroup(MainPanel->Controls[count]);
        }
      } else if ( !FFirstLine )
        CreateNewGraphic();
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MatrixChange(TObject *Sender, bool state)
{
    bool coin = false;
    if ( ((TComponent *)Sender)->Tag & _CoinMask )
    {
        coin = true;
    }

    if(mSaveMAMELayoutStoreNumber)
    {
        // TODO this won't work for the non-tlamp gfx buttons
        int inputValue = ((TLamp2 *)Sender)->Button;
        if(coin)
        {
            mSaveMAMELayoutCoinNumbers[mSaveMAMELayoutStoreControlIndex] = inputValue;
        }
        else
        {
            if(mSaveMAMELayoutSystemType == BARCREST_MPU4)
            {
                SaveMAMELayoutCorrectMPU4ButtonNumber(inputValue);
            }
            mSaveMAMELayoutButtonNumbers[mSaveMAMELayoutStoreControlIndex] = inputValue;
        }
    }



  if ( Sender->ClassNameIs("TLAMP2") )
    MatrixChange2(((TLamp2 *)Sender)->Button, state, coin);
  else
    MatrixChange2(_ButtonFromTag(((TComponent *)Sender)->Tag), state, coin);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MatrixChange3(int Tag, bool state)
{
  MatrixChange2(_ButtonFromTag(Tag), state);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MatrixChange2(int button, bool state, bool coin)
{
int ButX, ButY, row;

  if ( coin ) {
    if ( Arch == BARCREST_MPU4 ) {
      row = 5;
      ButY = coinmasks[button];
    } else if ( Arch == JPM_IMPACT ) {
//      row = 9;
      ButY = coinmasks[button];
      if ( state ) {
        if ( !cointimer ) {
          matrix[9] |= ButY;
          cointimer = 80;
          coinTag = ButY;
        }
      }
      return;
    } else if ( Arch == BARCREST_MPU5 ) {
      row = 10;
      ButY = coinmasks[button];
      if ( state ) {
        if ( !cointimer ) {
          matrix[10] |= ButY;
          cointimer = 9;
          coinTag = ButY;
        }
      } else if ( !cointimer || Fruit == NULL ) {
        matrix[10] &= ~ButY;
        cointimer = 0;
      }
      return;
    } else if ( Arch == BFM_SCORPION2 && Fruit != NULL ) {
      if ( state )
        ((TSCORPION2 *)Fruit)->board.coin |= coinmasks[button];
      else
        ((TSCORPION2 *)Fruit)->board.coin &= ~coinmasks[button];
      return;
    } else if ( Arch == BFM_SCORPION4 && Fruit != NULL ) {
      ButY = coinmasks[button];
      if ( state ) {
        if ( !cointimer ) {
          ((TSCORPION4 *)Fruit)->board.coin |= ButY;
          cointimer = 40;
          coinTag = ButY;
        }
      }
      return;
    } else {
      return;
    }
    if ( state )
      matrix[row] |= ButY;
    else
      matrix[row] &= ~ButY;
  } else {
    ButX = (button & 0x78) >> 3;
    ButY = button & 0x7;
    if ( state == true ) {
      matrix[ButX] |= 1 << ButY;
      if ( ButX == 4 && MonitorActive && Arch == BARCREST_MPU4 )
        IOMonitor->UpdateAux1(matrix[4]);
      else if ( ButX == 5 && MonitorActive && Arch == BARCREST_MPU4 )
        IOMonitor->UpdateAux2(matrix[5]);
    } else {
      matrix[ButX] &= ~(1 << ButY);
      if ( ButX == 4 && MonitorActive && Arch == BARCREST_MPU4 )
        IOMonitor->UpdateAux1(matrix[4]);
      else if ( ButX == 5 && MonitorActive && Arch == BARCREST_MPU4 )
        IOMonitor->UpdateAux2(matrix[5]);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::HaltFruit(Byte state)
{

  State = state;
  if ( HasSampledSound ) {
    Sound->Stop();
    HasSampledSound = false;
  }
  if ( Display != NULL )
    Display->Terminate();
  if ( Fruit != NULL ) {
    SaveGameFile(CurrGamePath + Game);
    Fruit->Terminate();
  } else
    FruitTerminated(NULL);

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  State = 0;
  if ( Fruit != NULL ) {
    if ( ExitGameBox(false) == IDOK ) {
      SaveGameFile(CurrGamePath + Game);
      Fruit->Terminate();
      if ( Display )
        Display->Terminate();
    }
    Action = caNone;
  } else {
    FruitTerminated(NULL);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FruitTerminated(TObject *Sender)
{

  Fruit = NULL;
  CurrGamePath = ScanDir;

  switch ( State ) {
    case 0:
      Shutdown();
      break;
    case 2:
      DoNewLayout();
      break;
    case 3:
      DoNewLayout();
      LoadAGame();
      break;
    case 4:
      DoNewLayout();
      ManagerForm->Visible = false;
      Load(ListView1->Selected->SubItems->Strings[7]);
      break;
    case 5:
      DoNewLayout();
      Load(history[historynbr]);
      break;
  }

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DisplayTerminated(TObject *Sender)
{
  Display = NULL;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Exit1Click(TObject *Sender)
{
  if ( ExitGameBox(false) == IDOK )
    HaltFruit(0);
}

//---------------------------------------------------------------------------

bool __fastcall TMainForm::LoadResourceFile(String Filename)
{
int count, X, Y;
String type;
TControl *ptr;
int Tag;
TECLFileStream *res_ptr;
TMemoryStream *read_ptr;
int j;
String key;
char buffer[300];
int number, length;
String LoadedID, LoadedUser;
TImage *ReelSymbols[NBR_REELS][NBR_STOPS];
bool invalid = false;
bool first = true;
int stops[4] = { 12, 12, 16, 24 };

    memset( ReelSymbols, 0, sizeof(ReelSymbols));
    ResName = ExtractFileName(Filename);
    if ( !FileExists(Filename ) )
      return false;
    MainPanel->Visible = false;
    if ( ExtractFileExt(Filename).LowerCase() == ".dat" ) {
      DatFormat = true;
      res_ptr = new TECLFileStream(Filename, fmOpenRead, "", eclNone);
      read_ptr = new TMemoryStream();
      read_ptr->SetSize(res_ptr->Size);
      res_ptr->SaveToStream(read_ptr);
      delete res_ptr;
      do {
        read_ptr->Read(&number, 4);
        if ( first && number )
          invalid = true;
        else
          first = false;
        read_ptr->Read(&length, 4);
        switch ( number ) {
          case 0:
            read_ptr->Read(&authsn, 4);
            break;
          case 1:
            read_ptr->Read(&createdbysn, 4);
            break;
          case 2:
            read_ptr->Read(&layoutsn, 4);
            break;
          case 3:
            read_ptr->Read(buffer, length);
            buffer[length] = 0;
            LoadedID = AnsiString(buffer);
            break;
          case 4:
            read_ptr->Read(buffer, length);
            buffer[length] = 0;
            LoadedUser = AnsiString(buffer);
            break;
          case 5:
            read_ptr->Read(&Character,72);
            if ( Character[1] )
              CharLoaded = true;
            break;
          case 6:
            read_ptr->Read(&Reel_Type,4);
            Config->Reels->ItemIndex = Reel_Type;
            break;
          case 7:
            read_ptr->Read(&Hopper_Type,4);
            Config->Payout->ItemIndex = Hopper_Type;
            break;
          case 8:
            read_ptr->Read(&Program_Type,4);
            Config->ProgramType->ItemIndex = Program_Type;
            break;
          case 9:
            read_ptr->Read(&LED_Type,4);
//            if ( LED_Type > 0 )
//              MPU3_AUX = 1;
            if ( LED_Type > 2 )
              LED_Type -= 2;
            Config->SegmentDisplay->ItemIndex = LED_Type;
            break;
          case 10:
            read_ptr->Read(&Extender_Type,4);
            Config->Extender->ItemIndex = Extender_Type;
            break;
          case 11:
            for ( j = 0; j < 8; j++ ) {
              read_ptr->Read(&TotalInMeterMult[j], 4);
              read_ptr->Read(&TotalOutMeterMult[j], 4);
              read_ptr->Read(&TotalInTriacMult[j], 4);
              read_ptr->Read(&TotalOutTriacMult[j], 4);
            }
            Config->UpdateMeters();
            break;
          case 12:
            read_ptr->Read(GameName,101);
            Caption = AnsiString(GameName);
            Config->TGameName->Text = AnsiString(GameName);
            break;
          case 13:
            read_ptr->Read(GameVersion,8);
            Config->TGameVersion->Text = AnsiString(GameVersion);
            break;
          case 14:
            read_ptr->Read(&Sound_Type, 4);
            Config->Snd->ItemIndex = Sound_Type;
            break;
          case 15:
            read_ptr->Read(&Char_Type, 4);
            Config->CharType->ItemIndex = Char_Type;
            break;
          case 16:
            read_ptr->Read(&MeterSense, 4);
            if ( MeterSense != - 1 )
              Config->TMeterSense->Text = IntToStr(MeterSense >> 8);
            break;
          case 17:
            read_ptr->Read(&TriacSense, 4);
            if ( TriacSense != -1 )
              Config->TTriacSense->Text = IntToStr(TriacSense >> 8);
            break;
          case 18:
            read_ptr->Read(&CharAddr, 4);
            if ( CharAddr )
              Config->ChrAddress->Text = IntToHex(CharAddr,5);
            else
              Config->ChrAddress->Text = "";
            break;
          case 19:
            read_ptr->Read(&Volume_Type, 4);
            Config->Volume->ItemIndex = Volume_Type;
            break;
          case 20:
            read_ptr->Read(&ReelLampX, 4);
            Config->TReelLampX->Text = IntToStr(ReelLampX);
            read_ptr->Read(&ReelLampY, 4);
            Config->TReelLampY->Text = IntToStr(ReelLampY);
            break;
          case 21:
            read_ptr->Read(&MeterMask, 4);
            Config->TMeterMask->Text = IntToHex(MeterMask,2);
            read_ptr->Read(&TriacMask, 4);
            Config->TTriacMask->Text = IntToHex(TriacMask,2);
            break;
          case 22:
            read_ptr->Read(&LVD_Type, 4);
            Config->LVD->ItemIndex = LVD_Type;
            break;
          case 23:
            read_ptr->Read(&Auxinvert, 4);
            Config->Aux2inv->Checked = Auxinvert & 1 ? true : false;
            Config->Aux1inv->Checked = Auxinvert & 2 ? true : false;
            break;
          case 24:
            read_ptr->Read(&Hoppers, 4);
            Config->THopper1->Checked = Hoppers & 0x40 ? false : true;
            Config->THopper2->Checked = Hoppers & 0x10 ? false : true;
            break;
          case 25:
            read_ptr->Read(&MechType, 4);
            Config->CoinMech->ItemIndex = MechType;
            break;
          case 26:
            read_ptr->Read(&DoorInvert, 4);
            Config->TDoorInvert->Checked = DoorInvert ? true : false;
            break;
          case 27:
            read_ptr->Read(&ReelLamp2, 4);
            Config->TwoLines->Checked = ReelLamp2 == 0 ? false : true;
            break;
          case 28:
            read_ptr->Read(&HopperMPU5, 4);
            Config->THopperMPU5->ItemIndex = HopperMPU5;
            break;
          case 29:
            read_ptr->Read(&SampleFreq, 4);
            Config->SampleRate->Text = IntToStr(SampleFreq);
            break;
          case 30:
            read_ptr->Read(&SECFitted, 4);
            Config->TSECFitted->ItemIndex = SECFitted ? 1 : 0;
            break;
          case 31:
            read_ptr->Read(&DoorSwitch, 4);
            Config->Door->Text = IntToStr(DoorSwitch);
            break;
          case 32:
            read_ptr->Read(&CashSwitch, 4);
            Config->CashBox->Text = IntToStr(CashSwitch);
            break;
          case 33:
            read_ptr->Read(&MPU3_AUX, 4);
            Config->Aux->ItemIndex = MPU3_AUX;
            break;
          case 34:
            for ( j = 0; j < 10; j++ ) {
              read_ptr->Read(&TotalInMeterMult[j], 4);
              read_ptr->Read(&TotalOutMeterMult[j], 4);
              read_ptr->Read(&TotalInTriacMult[j], 4);
              read_ptr->Read(&TotalOutTriacMult[j], 4);
              read_ptr->Read(&TotalInSECMult[j], 4);
              read_ptr->Read(&TotalOutSECMult[j], 4);
            }
            Config->UpdateMeters();
            break;
          case 35:
            read_ptr->Read(&Stereo, 4);
            Config->Channels->ItemIndex = Stereo ? 0 : 1;
            break;
          case 36:
            read_ptr->Read(&RotaryMPS2, 4);
            Config->UpDown1->Position = RotaryMPS2;
            break;
          case 37:
            read_ptr->Read(&sys80io, sizeof(sys80io));
            Config->PortChange(NULL);
            break;
          case 0xffffffff:
            break;
          default:
            read_ptr->Position += length;
            break;
        }
      } while ( number != 0xffffffff && !invalid );
      try {
//        read_ptr->SaveToFile("fred.res");
        read_ptr->ReadComponentRes(MainPanel);
      }
      catch ( Exception &exception ) {
        delete read_ptr;
        MainPanel->Visible = true;
        Application->MessageBox("Invalid Layout", "Error", MB_OK | MB_ICONEXCLAMATION);
        return false;
      }
      delete read_ptr;
    } else {
      read_ptr = new TMemoryStream();
      read_ptr->LoadFromFile(Filename);
      read_ptr->ReadComponentRes(MainPanel);
      delete read_ptr;
    }
#ifndef UNLOCKED
    if ( layoutsn != sn && layoutsn != UNLOCKEDSN )
      EnableConfig(false);
#endif

    if(mSaveMAMELayoutFlagEnabled)
    {
        mSaveMAMELayoutWidth = MainPanel->Width;
        mSaveMAMELayoutHeight = MainPanel->Height;
    }

    MainPanel->Top = 33;
    MainPanel->BevelInner = bvNone;
    MainPanel->BevelOuter = bvRaised;
    ClientWidth = MainPanel->Width;
    ClientHeight = MainPanel->Height + MeterPanel->Height;
    MainPanel->Align = alClient;
    SetBounds( (Screen->Width/2) - (Width/2), (Screen->Height/2) - (Height/2), Width, Height);
    for ( count = 0; count < MainPanel->ControlCount; count++ ) {
      ptr = MainPanel->Controls[count];
      Tag = ptr->Tag;
      type = ptr->ClassName();
      if ( type == "TLamp" ) {
        TLamp *ptr2 = (TLamp *)ptr;
        TLamp2 *new_ptr = new TLamp2(MainPanel);
        new_ptr->BackColor = clBtnFace;
        new_ptr->Colour1 = ptr2->Colour1;
        new_ptr->Colour2 = ptr2->Colour2;
        new_ptr->Font = ptr2->Font;
        new_ptr->Caption = ptr2->Caption;
        new_ptr->Shape = TGPShapeType(ptr2->Shape);
        new_ptr->SurfaceType = stBrushOpaque;
        new_ptr->RoundPerc = 5;
        new_ptr->Trans = false;
        new_ptr->SetBounds(ptr2->Left,ptr2->Top,ptr2->Width,ptr2->Height);
        new_ptr->Parent = MainPanel;
        new_ptr->InVectorPercent = 0;
        new_ptr->Vectors = 4;
        new_ptr->Tag = Tag;
        new_ptr->Button = 0;
        new_ptr->Hint = IntToStr(_LampFromTag(Tag));
        delete ptr;
        count--;
      } else if ( type == "TLamp2" ) {
        TLamp2 *ptr2 = (TLamp2 *)ptr;
        ptr2->OnMouseDown = ShapeMouseDown;
        ptr2->OnMouseUp   = ShapeMouseUp;
        ptr2->OnMouseMove = ShapeMouseMove;
        ptr2->OnDragOver  = CheckLampToGraphic;
        ptr2->OnDragDrop  = GraphicDragDrop;
        ptr2->OnEndDrag   = LampEndDrag;
        ptr2->ForeColor   = clBtnFace;
        ptr2->State       = 0;
        if ( (Tag & _ButtonMask) && ptr2->Button == 0 )
          ptr2->Button = _ButtonFromTag(Tag);
        if ( Tag & _NoOutLineMask )
          ptr2->OutlineStyle = psClear;
        else
          ptr2->OutlineStyle = psSolid;
        ptr2->Hint = IntToStr(_LampFromTag(Tag));
        InsertLamp(_LampFromTag(Tag), ptr, ptr2->Colour1, 1);
        if ( _HasLamp2(Tag) ) {
          ptr2->Hint = IntToStr(_LampFromTag(Tag)) + "," +
                                 IntToStr(_Lamp2FromTag(Tag));
          InsertLamp(_Lamp2FromTag(Tag), ptr, ptr2->Colour2, 2);
        }
        if ( Tag & _ButtonMask )
          ptr2->Cursor = crHandPoint;
        if ( _ShortcutFromTag(Tag) ) {
          shortcuts[_ShortcutFromTag(Tag)] = ptr;
        }
      } else if ( type == "TCheckBox" ) {
        TCheckBox *ptr2 = (TCheckBox *)ptr;
        ptr2->OnMouseDown = ShapeMouseDown;
        ptr2->OnMouseUp   = ShapeMouseUp;
        ptr2->OnMouseMove = ShapeMouseMove;
        ptr2->OnClick = CheckBoxClick;
        ptr2->Visible = false;
        Buttons[_ButtonFromTag(Tag)] = ptr;
        CheckBoxClick((TObject *)ptr);
      } else if ( type == "TzNWColorBtn" ) {
        TzNWColorBtn *ptr2 = (TzNWColorBtn *)ptr;
        TzcShapeBitColBtn *new_ptr = new TzcShapeBitColBtn(MainPanel);
        new_ptr->OnColor = ptr2->Colour1;
        new_ptr->OffColor = ptr2->Colour2;
        new_ptr->Caption = ptr2->Caption;
        new_ptr->Font = ptr2->Font;
        new_ptr->MultipleLines = ptr2->MultipleLines;
        new_ptr->SetBounds(ptr2->Left,ptr2->Top,ptr2->Width,ptr2->Height);
        new_ptr->Parent = MainPanel;
        new_ptr->ShowFocus = false;
        new_ptr->Tag = ptr2->Tag;
        new_ptr->Cursor = crHandPoint;
        new_ptr->Hint = ptr->Hint;
        if ( ptr2->Colour2 != clBlack )
          new_ptr->OffColor = ptr2->Colour2;
        else {
          new_ptr->OffColor = clBtnFace;
        }
        delete ptr;
        count--;
      } else if ( type == "TImage" ) {
        if ( Tag == 0x10000 ) {
          ((TImage *)ptr)->OnMouseDown = ShapeMouseDown;
          ((TImage *)ptr)->OnMouseUp   = ShapeMouseUp;
          ((TImage *)ptr)->OnMouseMove = ShapeMouseMove;
        } else if ( (Tag & 0x1ffff) < 255 ) {
          TReel *new_ptr = new TReel(MainPanel);
          new_ptr->Parent = MainPanel;
          new_ptr->Tag = _ReelTag(Tag & 7);
          new_ptr->SetBounds(ptr->Left, ptr->Top, ptr->Width, ptr->Height);
          if ( Tag  & _ToggleMask )
            new_ptr->Toggle = true;
          new_ptr->View = _ReelWindow(Tag);
          new_ptr->Stops = stops[_ReelStops(Tag)];
          new_ptr->Offset = _RampMask(Tag);
          new_ptr->Flag = _FlagMask(Tag);
          if ( new_ptr->Stops == 12 )
            new_ptr->WinLine = false;
          new_ptr->OnMouseDown = ShapeMouseDown;
          new_ptr->OnMouseMove = ShapeMouseMove;
          new_ptr->OnMouseUp   = ShapeMouseUp;
          Reels[_ReelFromTag(Tag)] = new_ptr;
          ReelType[_ReelFromTag(Tag)] = RT_REEL;
          delete ptr;
          count--;
        } else {
          X = _ReelSym(Tag) / 24;
          Y = _ReelSym(Tag) % 24;
          ReelSymbols[X-1][Y] = (TImage *)ptr;
        }
      } else if ( type == "TReel" ) {
        TReel *reel_ptr = (TReel *)ptr;
        if ( Config->ConvertReel->Checked && reel_ptr->Horizontal == false ) {
          TFancyReel *new_ptr = new TFancyReel(MainPanel);
          new_ptr->Parent = MainPanel;
          new_ptr->SetBounds( reel_ptr->Left, reel_ptr->Top, reel_ptr->Width, reel_ptr->Height);
          new_ptr->Inverted    = reel_ptr->Inverted;
          new_ptr->Reversed    = reel_ptr->Reversed;
          new_ptr->Offset      = reel_ptr->Offset;
          new_ptr->Stops       = reel_ptr->Stops;
          new_ptr->TotalSteps  = reel_ptr->TotalSteps;
          new_ptr->Flag        = reel_ptr->Flag;
          new_ptr->OnMouseDown = ShapeMouseDown;
          new_ptr->OnMouseUp   = ShapeMouseUp;
          new_ptr->OnMouseMove = ShapeMouseMove;
          new_ptr->Number      = _ReelFromTag(Tag);
          new_ptr->Tag         = Tag;
          new_ptr->SetMask(reel_ptr->GetMask());
          new_ptr->Lamps       = reel_ptr->ReelLamps;
          new_ptr->CustomLamps = reel_ptr->CustomLamps;
          new_ptr->BorderWidth = reel_ptr->BorderWidth;
          new_ptr->BorderColour = reel_ptr->BorderColor;
          new_ptr->WinLines    = reel_ptr->WinLines;
          Reels[_ReelFromTag(Tag)] = (TFancyReel *)new_ptr;
          ReelType[_ReelFromTag(Tag)] = RT_FANCY;
          if ( reel_ptr->ReelLamps && reel_ptr->CustomLamps ) {
            for ( int i = 0; i < 3; i++ ) {
              if ( reel_ptr->GetLampNumber(i) >= 0 ) {
                new_ptr->SetLampNumber(i+1, reel_ptr->GetLampNumber(i));
                InsertLamp( reel_ptr->GetLampNumber(i), new_ptr, clYellow, i+1);
              }
            }
          }
          Graphics::TBitmap *symbols = new Graphics::TBitmap();
          symbols->Width = 80;
          symbols->Height = new_ptr->Stops * 50;
          for ( int i = 0; i < new_ptr->Stops; i++ ) {
            Graphics::TBitmap *ptr = reel_ptr->GetBitmap(i);
            TRect rect = Rect( 0, 50*i, 80, 50+50*i);
            symbols->Canvas->StretchDraw(rect, ptr);
          }
          new_ptr->SetBand(symbols);
          new_ptr->RHeight     = reel_ptr->RHeight;
          delete symbols;
          delete reel_ptr;
          count--;
        } else {
          reel_ptr->OnMouseDown = ShapeMouseDown;
          reel_ptr->OnMouseUp   = ShapeMouseUp;
          reel_ptr->OnMouseMove = ShapeMouseMove;
          reel_ptr->Number      = _ReelFromTag(Tag);
          Reels[_ReelFromTag(Tag)] = reel_ptr;
          ReelType[_ReelFromTag(Tag)] = RT_REEL;
          if ( reel_ptr->CustomLamps ) {
            for ( int i = 0; i < 3; i++ ) {
              if ( reel_ptr->GetLampNumber(i) >= 0 )
                InsertLamp(reel_ptr->GetLampNumber(i), ptr, clYellow, i);
            }
          }
        }
      } else if ( type == "TFancyReel" ) {
        ((TFancyReel *)ptr)->OnMouseDown = ShapeMouseDown;
        ((TFancyReel *)ptr)->OnMouseUp   = ShapeMouseUp;
        ((TFancyReel *)ptr)->OnMouseMove = ShapeMouseMove;
        ((TFancyReel *)ptr)->Number      = _ReelFromTag(Tag);
        Reels[_ReelFromTag(Tag)] = (TFancyReel *)ptr;
        ReelType[_ReelFromTag(Tag)] = RT_FANCY;
//        if ( ((TReel *)ptr)->CustomLamps ) {
          for ( int i = 0; i < 5; i++ ) {
            if ( ((TFancyReel *)ptr)->GetLampNumber(i) >= 0 )
              InsertLamp(((TFancyReel *)ptr)->GetLampNumber(i), ptr, clYellow, i);
          }
//        }
      } else if ( type == "TBandReel" ) {
        ((TBandReel *)ptr)->OnMouseDown = ShapeMouseDown;
        ((TBandReel *)ptr)->OnMouseUp   = ShapeMouseUp;
        ((TBandReel *)ptr)->OnMouseMove = ShapeMouseMove;
        ((TBandReel *)ptr)->Number      = _ReelFromTag(Tag);
        Reels[_ReelFromTag(Tag)] = (TBandReel *)ptr;
        ReelType[_ReelFromTag(Tag)] = RT_BAND;
        if ( ((TBandReel *)ptr)->Lamps ) {
          for ( int i = 0; i < 5; i++ ) {
            if ( ((TBandReel *)ptr)->GetLampNumber(i) >= 0 )
              InsertLamp(((TBandReel *)ptr)->GetLampNumber(i), ptr, clYellow, i);
          }
        }
      } else if ( type == "TLabel" ) {
        ((TLabel *)ptr)->OnMouseDown = ShapeMouseDown;
        ((TLabel *)ptr)->OnMouseUp   = ShapeMouseUp;
        ((TLabel *)ptr)->OnMouseMove = ShapeMouseMove;
        if ( _HasLamp(Tag) )
          InsertLamp(_LampFromTag(Tag), ptr, ((TLabel *)ptr)->Color, 1);
      } else if ( type == "TFrame2" ) {
        ((TFrame2 *)ptr)->OnMouseDown = ShapeMouseDown;
        ((TFrame2 *)ptr)->OnMouseUp   = ShapeMouseUp;
        ((TFrame2 *)ptr)->OnMouseMove = ShapeMouseMove;
        ((TFrame2 *)ptr)->SendToBack();
      } else if ( type == "TAlpha" ) {
        TAlpha *alpha = (TAlpha *)ptr;
        alpha->OnMouseDown = TImageMouseDown;
        alpha->OnMouseUp   = TImageMouseUp;
        alpha->OnMouseMove = TImageMouseMove;
        alpha->Display     = "                ";
        alpha->Intensity   = 0;
        display[alpha->Tag] = alpha;
      } else if ( type == "TDotAlpha" ) {
        TDotAlpha *alpha = (TDotAlpha *)ptr;
        alpha->OnMouseDown = TImageMouseDown;
        alpha->OnMouseUp   = TImageMouseUp;
        alpha->OnMouseMove = TImageMouseMove;
        dotalpha = alpha;
      } else if ( type == "TBFMLED" ) {
        TBFMLED *alpha = (TBFMLED *)ptr;
        alpha->OnMouseDown = TImageMouseDown;
        alpha->OnMouseUp   = TImageMouseUp;
        alpha->OnMouseMove = TImageMouseMove;
        bfmled = alpha;
      } else if ( type == "TSevenSegment" ) {
        TSevenSegment *led = (TSevenSegment *)ptr;
        led->OnMouseDown = ShapeMouseDown;
        led->OnMouseMove = ShapeMouseMove;
        led->OnMouseUp   = ShapeMouseUp;
        led->Value       = 0;
        if ( !led->Programmable )
          led_display[Tag % 40].digit = (TSevenSegment *)ptr;
        else {
          for ( int i = 0; i < 16; i++ )
            InsertLamp( led->GetMasks(i), led, clYellow, 0, 1<<i);
        }
      } else if ( type == "TzLed" ) {
        ((TzLed *)ptr)->OnMouseDown = ShapeMouseDown;
        ((TzLed *)ptr)->OnMouseMove = ShapeMouseMove;
        ((TzLed *)ptr)->OnMouseUp   = ShapeMouseUp;
        ((TzLed *)ptr)->Enabled = false;
        if ( Tag & _LEDLampMask ) {
          InsertLamp(_LampFromTag(Tag), ptr, clRed,1);
        } else {
          X = _DigitMask(Tag);
          Y = _SegmentMask(Tag);
          if ( X < 24 )
            led_display[X].led[Y] = (TzLed *)ptr;
        }
      } else if ( type == "TzcShapeBitColBtn" ) {
        TzcShapeBitColBtn *ptr2 = (TzcShapeBitColBtn *)ptr;
        ptr2->OnMouseDown = ShapeMouseDown;
        ptr2->OnMouseUp   = ShapeMouseUp;
        ptr2->OnMouseMove = ShapeMouseMove;
        ptr2->OnDragOver  = CheckLampToButton;
        ptr2->OnDragDrop  = LampToButton;
        ptr2->State  = false;
        ptr2->State2  = false;
        ptr2->Cursor = crHandPoint;
        if ( Tag & _OldCoinMask )
          ptr2->Tag |= _CoinMask;
        if ( (Tag & 0x8000 ) == 0 && (Tag & _CoinMask) == 0 )
          Buttons[_ButtonFromTag(Tag)] = ptr;
        if ( _HasLamp(Tag) ) {
          InsertLamp(_LampFromTag(Tag), ptr, ptr2->OnColor,1);
          ptr2->Tag |= _LampMask;
//          ptr2->Tag &= ~0x4000;
        }
        if ( ptr2->Lamp2 ) {
          InsertLamp(ptr2->Lamp2 - 1, ptr, ptr2->OnColor,2);
        }
        if ( _ShortcutFromTag(Tag) ) {
          shortcuts[_ShortcutFromTag(Tag)] = ptr;
        }
        if ( Tag & _LockMask )
          ptr2->Enabled = false;
        if ( Tag & 0x8000 ) {
          int coin = (Tag & 0xff00) >> 8;
          for ( j = 0; j < LENGTH(coinmasks); j++ )
            if ( coin == coinmasks[j] )
              break;
          if ( j < LENGTH(coinmasks) )
            ptr2->Tag = (Tag & 0xffff00ff) | _CoinMask | ((j + 1) << 8);
          else
            ptr2->Tag = Tag & 0xffff00ff;
        }
      } else if ( type == "TDiscReel" ) {
        TDiscReel *reel = (TDiscReel *)ptr;
        reel->OnMouseDown = TImageMouseDown;
        reel->OnMouseMove = TImageMouseMove;
        reel->OnMouseUp   = TImageMouseUp;
        reel->State       = 0;
        Reels[_ReelFromTag(Tag)] = ptr;
        ReelType[_ReelFromTag(Tag)] = RT_DISC;
        for ( int i = 0; i < 24; i++ )
          if ( reel->GetLamp(i) < NBR_LAMPS )
            InsertLamp( reel->GetLamp(i), reel, clYellow, 0, 1<<i);
      } else if ( type == "TDotmatrix" ) {
        TDotmatrix *display = (TDotmatrix *)ptr;
        display->OnMouseDown = TImageMouseDown;
        display->OnMouseUp   = TImageMouseUp;
        display->OnMouseMove = TImageMouseMove;
        dotmatrix = display;
      } else {
        delete ptr;
        count--;
      }
    }
    for ( X = 0; X < NBR_REELS; X++ ) {
      if ( Reels[X] )
        Reels[X]->SendToBack();
      for ( Y = 0; Y < NBR_STOPS; Y++ ) {
        if ( ReelSymbols[X][Y] ) {
          if ( Reels[X] ) {
            if ( Reels[X]->ClassNameIs("TReel") )
              ((TReel *)Reels[X])->SetBitmap(Y,ReelSymbols[X][Y]->Picture->Bitmap);
          }
          delete ReelSymbols[X][Y];
          ReelSymbols[X][Y] = NULL;
        }
      }
      if ( Reels[X] && Reels[X]->ClassNameIs("TReel") )
        ((TReel *)Reels[X])->DrawReels();
    }
    MainPanel->Visible = true;
    return true;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadGameClick(TObject *Sender)
{
  if ( Fruit != NULL ) {
    if ( ExitGameBox(true) == IDCANCEL )
      return;
  }
  HaltFruit(3);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadAGame(void)
{

  SetCurrentDirectory(ScanDir.c_str());
  OpenDialog1->Filter = "MFME Game (*.gam)|*.gam";
  OpenDialog1->DefaultExt = AnsiString("gam");
  OpenDialog1->Options << ofFileMustExist;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() )
    Load(OpenDialog1->FileName);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Load(String Name)
{
char classname[100];
char caption[150];
FILE *fp;
char *FileName;
String Bitmapname;
int Tag, i;
Byte ch;
Byte *cp;
bool validres = false;

    if ( !FileExists(Name) )
      return;

    for ( i = 0; i < 10; i++ )
      if ( history[i] == "" || history[i] == Name )
        break;
    if ( i == 10 ) {
      for ( i = 1; i < 10; i++ )
        history[i-1] = history[i];
      i = 9;
    }
    history[i] = Name;
    UpdateHistory(true);
    CurrGamePath = ExtractFilePath(Name);
    chdir(CurrGamePath.c_str());
    Game = ExtractFileName(Name);
    DoNewLayout();

    loading = true;
    FileName = Name.c_str();
    fp = fopen( FileName, "r");
    DatFormat = false;
    while ( !feof(fp) ) {
      fscanf( fp, "%s", classname);
      if ( feof(fp) )
        break;
      if ( !strcmp(classname,"System") ) {
        fscanf( fp, "%s\n", caption);
        Arch = SystemType(caption);
      } else if ( !strcmp(classname,"DOTROM" ) ) {
        fscanf( fp, "%s\n", caption);
        if ( FileExists(caption) ) {
          DOTROMList->Add(AnsiString(caption));
          DOTROMname = AnsiString(caption);
        } else
          Application->MessageBox("ROM file not found", "Error", MB_OK | MB_ICONWARNING);
      } else if ( !strcmp(classname,"ROM" ) ) {
        fscanf( fp, "%s\n", caption);
        if ( FileExists(caption) ) {
          ROMList->Add(AnsiString(caption));
          ROMname = AnsiString(caption);
        } else
          Application->MessageBox("ROM file not found", "Error", MB_OK | MB_ICONWARNING);
      } else if ( !strcmp(classname,"Layout") ) {
        fscanf( fp, "%s\n", caption);
        if ( FileExists(caption) )
          validres = LoadResourceFile(caption);
        else
          Application->MessageBox("Layout file not found", "Error", MB_OK | MB_ICONWARNING);
      } else if ( !strcmp(classname,"RAM") ) {
        fscanf( fp, "%s\n", caption);
        RAMname = AnsiString(caption);
      } else if ( !strcmp(classname,"DIP") ) {
        fscanf( fp, "%d %s\n", &Tag, caption);
        if ( Tag == 1 ) {
          DIP1 = StrToBin(caption);
          Config->SetDip1(DIP1);
        } else if ( Tag == 2 ) {
          DIP2 = StrToBin(caption);
          Config->SetDip2(DIP2);
        } else if ( Tag == 3 ) {
          DIP2 = StrToBin(caption);
          Config->SetDip3(DIP3);
        }
      } else if ( !strcmp(classname,"Character") && !DatFormat ) {
        fscanf( fp, "%s\n", caption);
        CharName = AnsiString(caption);
        FILE *fp2 = fopen( caption, "r");
        if ( fp2 != NULL ) {
          for ( int count = 0; count < 72; count++ ) {
            ch = fgetc(fp2);
            Character[count] = ch;
          }
          fclose(fp2);
        } else
          Application->MessageBox("Character file not found", "Error", MB_OK | MB_ICONWARNING);
      } else if ( !strcmp(classname,"Sound") ) {
        fscanf( fp, "%s\n", caption);
        if ( FileExists(caption) ) {
          SoundList->Add(AnsiString(caption));
        } else
          Application->MessageBox("Sound file not found", "Error", MB_OK | MB_ICONWARNING);
      } else if ( !strcmp(classname,"Game") ) {
        cp = caption;
        while ( ( ch = fgetc(fp)) == ' ' )
          ;
        while ( ch != '\n' && ch != 0xff ) {
          *cp++ = ch;
          ch = fgetc(fp);
        }
        *cp = '\0';
        strncpy( GameName, caption, 100);
        Config->TGameName->Text = AnsiString(GameName);
        Caption = AnsiString(GameName);
      } else if ( !strcmp(classname,"Stake") ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->StakeKey->Items->Count - 1 ) {
          Tag++;
          Config->StakeKey->ItemIndex = Tag;
          Config->StakeKeyChange(NULL);
        }
      } else if ( !strcmp(classname,"Jackpot") ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->JackpotKey->Items->Count - 1 ) {
          Tag++;
          Config->JackpotKey->ItemIndex = Tag;
          Config->JackpotKeyChange(NULL);
        }
      } else if ( !strcmp(classname,"Percentage") ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->PercentKey->Items->Count - 1 ) {
          Tag++;
          Config->PercentKey->ItemIndex = Tag;
          Config->PercentKeyChange(NULL);
        }
      } else if ( !strcmp(classname,"Hopper") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->Payout->Items->Count ) {
          Config->Payout->ItemIndex = Tag;
          Hopper_Type = Tag;
        }
      } else if ( !strcmp(classname,"Extender") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->Extender->Items->Count ) {
          Config->Extender->ItemIndex = Tag;
          Extender_Type = Tag;
        }
      } else if ( !strcmp(classname,"DMDelay") ) {
        fscanf( fp, "%d\n", &Speed2);
        Config->Delay2->Text = IntToStr(Speed2);
      } else if ( !strcmp(classname,"Delay") ) {
        fscanf( fp, "%d\n", &Speed);
        Config->TDelay->Text = IntToStr(Speed);
      } else if ( !strcmp(classname,"CharAddr") && !DatFormat ) {
        fscanf( fp, "%d\n", &CharAddr);
        Config->ChrAddress->Text = IntToHex(CharAddr,5);
      } else if ( !strcmp(classname,"MeterSense") && !DatFormat ) {
        fscanf( fp, "%d\n", &MeterSense);
        if ( (MeterSense >> 8) < 32 )
          Config->TMeterSense->Text = IntToStr(MeterSense>>8);
      } else if ( !strcmp(classname,"TriacSense") && !DatFormat ) {
        fscanf( fp, "%d\n", &TriacSense);
        if ( (TriacSense >> 8) < 32 )
          Config->TTriacSense->Text = IntToStr(TriacSense>>8);
      } else if ( !strcmp(classname,"DataType") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->ProgramType->Items->Count ) {
          Config->ProgramType->ItemIndex = Tag;
          Program_Type = Tag;
        }
      } else if ( !strcmp(classname,"Reel") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->Reels->Items->Count ) {
          Config->Reels->ItemIndex = Tag;
          Reel_Type = Tag;
        }
      } else if ( !strcmp(classname,"LED") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag > 2 )
          Tag -= 2;
        if ( Tag < Config->SegmentDisplay->Items->Count ) {
          Config->SegmentDisplay->ItemIndex = Tag;
          LED_Type = Tag;
        }
      } else if ( !strcmp(classname,"AudioType") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->Snd->Items->Count ) {
          Config->Snd->ItemIndex = Tag;
          Sound_Type = Tag;
        }
      } else if ( !strcmp(classname,"Volume") && !DatFormat ) {
        fscanf( fp, "%d\n", &Tag);
        if ( Tag < Config->Volume->Items->Count ) {
          Config->Volume->ItemIndex = Tag;
          Volume_Type = Tag;
        }
      } else if ( !strcmp(classname,"InMeter" ) && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalInMeterMult[0], &TotalInMeterMult[1],
                                                 &TotalInMeterMult[2], &TotalInMeterMult[3],
                                                 &TotalInMeterMult[4], &TotalInMeterMult[5],
                                                 &TotalInMeterMult[6], &TotalInMeterMult[7]);
      } else if ( !strcmp(classname,"OutMeter") && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalOutMeterMult[0], &TotalOutMeterMult[1],
                                                 &TotalOutMeterMult[2], &TotalOutMeterMult[3],
                                                 &TotalOutMeterMult[4], &TotalOutMeterMult[5],
                                                 &TotalOutMeterMult[6], &TotalOutMeterMult[7]);
      } else if ( !strcmp(classname,"InTriac") && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalInTriacMult[0], &TotalInTriacMult[1],
                                                 &TotalInTriacMult[2], &TotalInTriacMult[3],
                                                 &TotalInTriacMult[4], &TotalInTriacMult[5],
                                                 &TotalInTriacMult[6], &TotalInTriacMult[7]);
      } else if ( !strcmp(classname,"OutTriac") && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalOutTriacMult[0], &TotalOutTriacMult[1],
                                                 &TotalOutTriacMult[2], &TotalOutTriacMult[3],
                                                 &TotalOutTriacMult[4], &TotalOutTriacMult[5],
                                                 &TotalOutTriacMult[6], &TotalOutTriacMult[7]);
      } else if ( !strcmp(classname,"InSEC") && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalInSECMult[0], &TotalInSECMult[1],
                                                 &TotalInSECMult[2], &TotalInSECMult[3],
                                                 &TotalInSECMult[4], &TotalInSECMult[5],
                                                 &TotalInSECMult[6], &TotalInSECMult[7]);
      } else if ( !strcmp(classname,"OutSEC") && !DatFormat ) {
        fscanf( fp, "%d %d %d %d %d %d %d %d\n", &TotalOutSECMult[0], &TotalOutSECMult[1],
                                                 &TotalOutSECMult[2], &TotalOutSECMult[3],
                                                 &TotalOutSECMult[4], &TotalOutSECMult[5],
                                                 &TotalOutSECMult[6], &TotalOutSECMult[7]);
      } else if ( !strcmp(classname,"SetPercent") ) {
        fscanf( fp, "%d\n", &Percentage);
        Config->TPercentage->Text = StrToInt(Percentage);
      } else if ( !strcmp(classname,"TotalIn") ) {
        fscanf( fp, "%d\n", &TotalIn);
      } else if ( !strcmp(classname,"TotalOut") ) {
        fscanf( fp, "%d\n", &TotalOut);
      } else if ( !strncmp(classname,"SEC",3) ) {
        Tag = classname[3] - '1';
        if ( Tag < 31 ) {
          cp = caption;
          while ( ( ch = fgetc(fp)) != '\"' )
            ;
          ch = fgetc(fp);
          while ( ch != '\"' ) {
            *cp++ = ch;
            ch = fgetc(fp);
          }
          *cp = '\0';
          fscanf( fp, "%d\n", &SEC_Counters[Tag]);
          strcpy( SEC_Strings[Tag], caption);
          SECForm->SetText(Tag, AnsiString(SEC_Strings[Tag]));
          SECForm->SetValue(Tag, SEC_Counters[Tag]);
        }
      } else if ( !strcmp(classname,"Played") ) {
        fscanf( fp, "%d\n", &TimesPlayed);
      } else if ( !strcmp(classname,"Version") && !DatFormat ) {
        fscanf( fp, "%s\n", caption);
        strncpy( GameVersion, caption, 7);
        Config->TGameVersion->Text = AnsiString(GameVersion);
      } else
        fscanf( fp, "\n");
    }
    fclose(fp);

    BackDoorClick(BackDoor);
    CashDoorClick(CashDoor);
    ROMList->Sort();
    SoundList->Sort();
    
    if ( ROMList->Count && validres ) {
      switch ( Arch ) {
        case JPM_IMPACT:
          if ( !NoSound ) {
            Sound->SetSampleRate(8000);
            LoadJPMSound(8000);
          }
          Fruit = new TIMPACT(Game, CurrGamePath, ROMList);
          break;
        case BARCREST_MPU3:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
          }
          Fruit = new TMPU3(Game, CurrGamePath, ROMList);
          break;
        case BARCREST_MPU4:
          if ( !NoSound ) {
            Sound->SetSampleRate(16000);
            LoadSound();
          }
          Fruit = new TMPU4(Game, CurrGamePath, ROMList);
          break;
        case BARCREST_MPU5:
          if ( !NoSound ) {
            Sound->SetSampleRate(16000);
          }
          Fruit = new TMPU5(Game, CurrGamePath, ROMList);
          break;
        case BFM_SCORPION4:
          if ( !NoSound ) {
            Sound->SetSampleRate(16000);
            LoadScorp4Sound();
          }
          Fruit = new TSCORPION4(Game, CurrGamePath, ROMList);
          break;
        case MAYGAY_M1A:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
            LoadSound();
          }
          Fruit = new TM1A(Game, CurrGamePath, ROMList);
          break;
         case JPM_MPS2:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
          }
          Fruit = new TMPS2(Game, CurrGamePath, ROMList);
          break;
        case ACE_SYSTEM1:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
          }
          Fruit = new TACE1(Game, CurrGamePath, ROMList);
          break;
        case BFM_SCORPION2:
          if ( DOTROMList->Count )
            Display = new TDOTMATRIX(Game, CurrGamePath, DOTROMList);
          if ( !NoSound ) {
            Sound->SetSampleRate(40000);
            LoadJPMSound(0);
          }
          Fruit = new TSCORPION2(Game, CurrGamePath, ROMList);
          break;
         case JPM_SYS80:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
          }
          Fruit = new TSYS80(Game, CurrGamePath, ROMList);
          break;
        case PROJECT_PROCONN:
          if ( !NoSound ) {
            Sound->SetSampleRate(64000);
          }
          Fruit = new TProconn(Game, CurrGamePath, ROMList);
          break;
      }
      if ( Fruit )
        Fruit->OnTerminate = FruitTerminated;
      Config->UpdateMeters();
      UpdateMeters();
    }
    loading = false;
    TimesPlayed++;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::About1Click(TObject *Sender)
{
  Credit = new TCredit(this);
  Credit->ShowModal();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSound(void)
{
TMemoryStream *file_ptr;
int hdrcheck;
Byte filler;
int volume;


  if ( SoundList->Count ) {
    // Check for NEC sound
    file_ptr = new TMemoryStream();
    file_ptr->LoadFromFile(SoundList->Strings[0]);
    file_ptr->Position = 0;
    file_ptr->Read( &filler, 1);
    file_ptr->Read( &hdrcheck, 4);
    delete file_ptr;
    HasSampledSound = true;
    switch ( Volume_Type ) {
      case 0:
        volume = 15;
        break;
      case 1:
        volume = 8;
        break;
      case 2:
        volume = 0;
        break;
    }
    if ( hdrcheck != 0x5569A55A ) {
      Sound->LoadSound(SoundList, volume, SampleFreq);
      M1SampType = 0;
    } else {
      Sound->LoadJPMSound(SoundList, volume, 8000);
      M1SampType = 1;
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadJPMSound(int rate)
{
  if ( SoundList->Count ) {
    Sound->LoadJPMSound(SoundList, 8 * (2 - Volume_Type), rate);
    HasSampledSound = true;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadMPU5Sound(int length)
{
  Sound->LoadMPU5Sound(((TMPU5 *)Fruit)->board.rom, length);
  HasSampledSound = true;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::HopperType(TObject *Sender)
{
  if (((TMenuItem *)Sender)->Checked )
    ((TMenuItem *)Sender)->Checked = false;
  else {
    ((TMenuItem *)Sender)->Checked = true;
    Hopper_Type = ((TComponent *)Sender)->Tag;
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::ExtenderType(TObject *Sender)
{
  if (((TMenuItem *)Sender)->Checked )
    ((TMenuItem *)Sender)->Checked = false;
  else {
    ((TMenuItem *)Sender)->Checked = true;
    Extender_Type = ((TComponent *)Sender)->Tag;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::play(int nbr, int Channel)
{
  if ( Sound->Details(nbr) || nbr == 0 )
    Sound->PlaySample2(nbr, Channel);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::play2(int nbr, int Channel)
{
  if ( Sound->Details(nbr) || nbr == 0 )
    Sound->PlaySample(nbr, Channel);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PlayMPU5(int address, int channel)
{
    Sound->PlayMPU5sample(address, channel);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::StopMPU5(int channel)
{
    Sound->StopMPU5sample(channel);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::StopAllMPU5(void)
{
    Sound->StopAllMPU5sample();
}
//---------------------------------------------------------------------------
int __fastcall TMainForm::StatusMPU5(void)
{
    return Sound->StatusMPU5();
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBuffermpu4(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TMPU4 *)Fruit)->board.gi.Update, 0);
  Sound->UpdateSoundBuff2(((TMPU4 *)Fruit)->board.yamaha.Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBuffermpu3(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TMPU3 *)Fruit)->board.misc.SoundUpdate, cycles);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBufferm1a(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TM1A *)Fruit)->board.gi.Update, 0);
  Sound->UpdateSoundBuff2(((TM1A *)Fruit)->board.yamaha.Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBuffersys1(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TACE1 *)Fruit)->board.gi.Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBufferEcoin(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TECOINSND *)Display)->board.snd1.SN76496Update, 0);
  Sound->UpdateSoundBuff2(((TECOINSND *)Display)->board.snd2.SN76496Update, 0);
  Display->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBuffermps2(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TMPS2 *)Fruit)->board.sn.SN76496Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBufferscorp2(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TSCORPION2 *)Fruit)->board.yamaha.Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------
void __fastcall UpdateSoundBuffersys80(unsigned int cycles)
{
  Sound->UpdateSoundBuff(((TSYS80 *)Fruit)->board.gi.Update, 0);
  Fruit->sound_updates++;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::BinToStr(Byte value, Char *ptr)
{
Byte mask;
Byte count;

  mask = 1;

  for ( count = 0; count < 8; count++ ) {
    if ( value & mask )
      *ptr++ = '1';
    else
      *ptr++ = '0';
    mask <<= 1;
  }
  *ptr = '\0';
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TestMouseDown(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
  if ( Arch == BARCREST_MPU3 )
    MatrixChange3(5120, true);
  else if ( Arch == BARCREST_MPU4 )
    MatrixChange3(5376, true);
  else if ( Arch == JPM_IMPACT && Fruit != NULL )
    ((TIMPACT *)Fruit)->board.duart.ip &= ~0x20;
  else if ( Arch == BARCREST_MPU5 && Fruit != NULL )
    ((TMPU5 *)Fruit)->board.pic.key_map[0] |= 8;
  else if ( Arch == MAYGAY_M1A )
    MatrixChange3(2048, true);
  else if ( Arch == BFM_SCORPION2 )
    MatrixChange3(18432, true);
  else if ( Arch == BFM_SCORPION4 )
    ((TSCORPION4 *)Fruit)->board.TestSW |= 1;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TestMouseUp(TObject *Sender, TMouseButton Button,
      TShiftState Shift, int X, int Y)
{
  if ( Arch == BARCREST_MPU3 )
    MatrixChange3(5120, false);
  else if ( Arch == BARCREST_MPU4 )
    MatrixChange3(5376, false);
  else if ( Arch == JPM_IMPACT && Fruit != NULL )
    ((TIMPACT *)Fruit)->board.duart.ip |= 0x20;
  else if ( Arch == BARCREST_MPU5 && Fruit != NULL )
    ((TMPU5 *)Fruit)->board.pic.key_map[0] &= ~8;
  else if ( Arch == MAYGAY_M1A )
    MatrixChange3(2048, false);
  else if ( Arch == BFM_SCORPION2 )
    MatrixChange3(18432, false);
  else if ( Arch == BFM_SCORPION4 )
    ((TSCORPION4 *)Fruit)->board.TestSW &= ~1;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BackDoorClick(TObject *Sender)
{
  if ( ((TCheckBox *)Sender)->Checked ) {
    Config->StakeKey->Enabled = true;
    Config->JackpotKey->Enabled = true;
    Config->PercentKey->Enabled = true;
    Config->InMeter->Enabled = true;
    Config->OutMeter->Enabled = true;
    Config->TPercentage->Enabled = true;
    switch ( Arch ) {
      case BARCREST_MPU3:
        MatrixChange3( 2048, true);
        break;
      case BARCREST_MPU4:
        MatrixChange3( 5888, true);
        break;
      case BARCREST_MPU5:
        MatrixChange3( 512, true);
        break;
      case JPM_IMPACT:
        MatrixChange3( 8192, true);
        break;
      case MAYGAY_M1A:
        MatrixChange3( _ButtonTag(DoorSwitch), false);
        break;
      case JPM_MPS2:
        MatrixChange3( 0, true);
        break;
      case BFM_SCORPION4:
        if ( Fruit )
          ((TSCORPION4 *)Fruit)->board.TestSW |= DoorSwitch;
        break;
    }
  } else {
    Config->StakeKey->Enabled = false;
    Config->JackpotKey->Enabled = false;
    Config->PercentKey->Enabled = false;
    Config->InMeter->Enabled = false;
    Config->OutMeter->Enabled = false;
    Config->TPercentage->Enabled = false;
    switch ( Arch ) {
      case BARCREST_MPU3:
        MatrixChange3( 2048, false);
        break;
      case BARCREST_MPU4:
        MatrixChange3( 5888, false);
        break;
      case BARCREST_MPU5:
        MatrixChange3( 512, false);
        break;
      case JPM_IMPACT:
        MatrixChange3( 8192, false);
        break;
      case MAYGAY_M1A:
        MatrixChange3( _ButtonTag(DoorSwitch), true);
        break;
      case JPM_MPS2:
        MatrixChange3( 0, false);
        break;
      case BFM_SCORPION4:
        if ( Fruit )
          ((TSCORPION4 *)Fruit)->board.TestSW &= ~DoorSwitch;
        break;
    }
  }
  UpdateMeters();
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::UpdateMeters(void)
{
float percent;
float Drift;
float pl;
char buffer[20];
int Totin, Totout;

  if ( longterm || BackDoor->Checked ) {
    Totin = TotalIn;
    Totout = TotalOut;
  } else {
    Totin = STotalIn;
    Totout = STotalOut;
  }

  if ( Totin )
    percent = ( (float)Totout / (float)Totin ) * 100;
  else
    percent = 0;

  Drift = -( (((float)Totin/10)) * (((float)(100 - Percentage)) / 100)) + ((float)((Totin - Totout) / 10));
  pl = (float)(Totout-Totin)/10;

  sprintf( buffer, "%7d", Totin);
  TotalInMeter->Text = AnsiString(buffer);
  sprintf( buffer, "%7d", Totout);
  TotalOutMeter->Text = AnsiString(buffer);

  sprintf( buffer, "%7.2f", percent);
  PercentMeter->Text = AnsiString(buffer);
  if ( !profitloss ) {
    sprintf( buffer, "%8.2f", Drift);
    Meterlabel->Caption = "Drift";
  } else {
    sprintf( buffer, "%8.2f", pl);
    Meterlabel->Caption = "Profit/Loss";
  }
  DriftMeter->Text = AnsiString(buffer);
  sprintf( buffer, "%8d", VTP);
  VTPmeter->Text = AnsiString(buffer);
  if ( Config->Visible && !BackDoor->Checked ) {
    sprintf( buffer, "%d", TotalIn);
    Config->InMeter->Text = AnsiString(buffer);
    sprintf( buffer, "%d", TotalOut);
    Config->OutMeter->Text = AnsiString(buffer);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::UpdateLog(void)
{
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::ConfigurationClick(TObject *Sender)
{
  switch ( Arch ) {
    default:
    case BARCREST_MPU3:
      Config->Select->TabIndex = 0;
      break;
    case BARCREST_MPU4:
      Config->Select->TabIndex = 1;
      break;
    case BARCREST_MPU5:
      Config->Select->TabIndex = 2;
      break;
    case JPM_IMPACT:
      Config->Select->TabIndex = 3;
      break;
    case MAYGAY_M1A:
      Config->Select->TabIndex = 4;
      break;
    case JPM_MPS2:
      Config->Select->TabIndex = 5;
      break;
    case ACE_SYSTEM1:
      Config->Select->TabIndex = 6;
      break;
    case BFM_SCORPION2:
      Config->Select->TabIndex = 7;
      break;
    case BFM_SCORPION4:
      Config->Select->TabIndex = 8;
      break;
    case ACE_SPACE:
      Config->Select->TabIndex = 9;
      break;
    case PROJECT_PROCONN:
      Config->Select->TabIndex = 10;
      break;
    case JPM_SYS80:
      Config->Select->TabIndex = 11;
      break;
  }
  Config->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormKeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
int count;

  if ( Key == 38 ) {
    for ( int i = 0; i < NBR_REELS; i++ )
      if ( Reels[i] )
        ((TFancyReel *)Reels[i])->SetExpand(true);
  }

  if ( Key == 40 ) {
    for ( int i = 0; i < NBR_REELS; i++ )
      if ( Reels[i] )
        ((TFancyReel *)Reels[i])->SetExpand(false);
  }

  if ( Key == 69 && Shift.Contains(ssCtrl) ) {
    EditModeClick(NULL);
    Key = 0;
    return;
  }
  if ( Key == 83 && Shift.Contains(ssCtrl) ) {
    SaveDat(false);
    return;
  }
/*  if ( Key == 75 && Shift.Contains(ssCtrl) && !EditMode ) {
    if ( ShortCutMode ) {
      ShortCutMode = false;
      MeterPanel->Color = clBtnFace;
      ShortCutForm->Hide();
    } else {
      ShortCutMode = true;
      MeterPanel->Color = clGreen;
    }
    Key = 0;
    return;
  } */
  if ( Key == 187 && Shift.Contains(ssShift) && EditMode ) {
    SetScreenSize(true);
    Key = 0;
    return;
  }
  if ( Key == 189 && Shift.Contains(ssShift) && EditMode ) {
    SetScreenSize(false);
    Key = 0;
    return;
  }
  if ( Key == 84 && Shift.Contains(ssCtrl) && EditMode ) {
    LampHintToCaption();
    Key = 0;
    return;
  }
  if ( Key == 80 && Shift.Contains(ssCtrl) && Fruit != NULL ) {
    if ( !Fruit->state ) {
      Fruit->state = MS_EXECUTE_BP;
      SetEditMode(true);
    } else {
      Fruit->state = MS_RESUME;
      SetEditMode(false);
    }
    Key = 0;
    return;
  }
  if ( Key == 82 && Shift.Contains(ssCtrl) && Fruit != NULL ) {
    Fruit->state = MS_RESET;
    Key = 0;
    return;
  }
  if ( Key == 76 && Shift.Contains(ssCtrl) && EditMode ) {
    if ( LampMode ) {
      LampMode = false;
      MeterPanel->Color = clRed;
    } else {
      LampMode = true;
      MeterPanel->Color = clYellow;
    }
    Key = 0;
    return;
  }
  switch ( Key ) {
    case 46:  // Delete
      if ( EditMode )
        DeleteBlockClick(NULL);
      break;
    case VK_F12:
      if ( longterm )
        longterm = false;
      else
        longterm = true;
      UpdateMeters();
      break;
    case VK_F11:
      if ( profitloss )
        profitloss = false;
      else
        profitloss = true;
      UpdateMeters();
      break;
    case VK_F10:
      for ( count = 0; count < NBR_REELS; count++ ) {
        if ( Reels[count] && Reels[count]->ClassNameIs("TReel") ) {
          if ( ((TReel *)Reels[count])->Toggle ) {
            if ( ((TReel *)Reels[count])->RHeight == Reels[count]->Height )
              ((TReel *)Reels[count])->RHeight = ( ((TReel *)Reels[count])->RHeight * 186 ) / 140;
            else
              ((TReel *)Reels[count])->RHeight = Reels[count]->Height;
          }
        }
      }
      break;
/*
    case VK_F9:
      if ( MeterPanel->Visible )
        MeterPanel->Visible = false;
      else
        MeterPanel->Visible = true;
      break;
*/
    case VK_F9:
      DumpScreen();
      break;
    case VK_F7:
      if ( Fruit ) {
        if ( save_ptr )
          delete save_ptr;
        Byte *tmp = save_ptr = new Byte[50000];
        Fruit->state = MS_HALTED;
        while ( !Fruit->Stopped )
          Application->ProcessMessages();
        Fruit->SaveToStream(tmp);
//        save_ptr = tmp;
        Fruit->state = MS_RUNNING;
//        save_ptr->SaveToFile("fred.bin");
//        delete save_ptr;
      }
      break;
    case VK_F8:
      if ( Fruit ) {
        Byte *tmp = save_ptr;
//        if ( !save_ptr ) {
//          save_ptr = new TMemoryStream();
//          save_ptr->LoadFromFile("fred.bin");
//        }
        Fruit->state = MS_HALTED;
        while ( !Fruit->Stopped )
          Application->ProcessMessages();
//        save_ptr->Position = 0;
        Fruit->LoadFromStream(tmp);
        Fruit->state = MS_RUNNING;
      }
      break;
    default:
      if ( shortcuts[Key] != NULL && ((TControl *)shortcuts[Key])->Enabled && !EditMode )
        MatrixChange(shortcuts[Key], true);
      break;
  }
  Key = 0;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FormKeyUp(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
  if ( Sender == TotalInMeter || Sender == TotalOutMeter ) {
    Key = 0;
    return;
  }
  if ( shortcuts[Key] != NULL && !EditMode )
    MatrixChange(shortcuts[Key], false);
  Key = 0;
}
//---------------------------------------------------------------------------

String __fastcall TMainForm::IntToBin(unsigned char value)
{
int count;
char buff[9];

  buff[8] = '\0';

  for ( count = 0; count < 8; count++ ) {
    if ( value & 128 )
      buff[count] = '1';
    else
      buff[count] = '0';
    value = value << 1;
  }

  return AnsiString(buff);
}
//---------------------------------------------------------------------------
String __fastcall IntToBin(unsigned short value)
{
int count;
char buff[17];

  buff[16] = '\0';

  for ( count = 0; count < 16; count++ ) {
    if ( value & 0x8000 )
      buff[count] = '1';
    else
      buff[count] = '0';
    value = value << 1;
  }

  return AnsiString(buff);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::InsertLamp(int nbr, TObject *ptr, TColor Colour, int type, int mask)
{
struct lamp *last_ptr, *new_ptr;

//  int row = nbr / 16;
//  int hi = (nbr & 8) ^ 8;
//  int lo = (nbr & 7);
//  nbr = (row * 16) + hi + lo;
  if ( nbr >= 0 && nbr < NBR_LAMPS ) {
    new_ptr = new struct lamp;
    new_ptr->ptr = (TControl *)ptr;
    new_ptr->Colour = Colour;
    new_ptr->nbr = type;
    new_ptr->mask = mask;
    if ( ptr->ClassNameIs("TLamp2") )
      new_ptr->type = LT_LAMP;
    else if ( ptr->ClassNameIs("TzcShapeBitColBtn") )
      new_ptr->type = LT_BUTTON;
    else if ( ptr->ClassNameIs("TzLED") )
      new_ptr->type = LT_LED;
    else if ( ptr->ClassNameIs("TSevenSegment") )
      new_ptr->type = LT_SEVENSEG;
    else if ( ptr->ClassNameIs("TLabel") )
      new_ptr->type = LT_LABEL;
    else if ( ptr->ClassNameIs("TReel") )
      new_ptr->type = LT_REEL;
    else if ( ptr->ClassNameIs("TFancyReel") )
      new_ptr->type = LT_FANCYREEL;
    else if ( ptr->ClassNameIs("TDiscReel") )
      new_ptr->type = LT_DISCREEL;
    else if ( ptr->ClassNameIs("TBandReel") )
      new_ptr->type = LT_BANDREEL;
    else
      new_ptr->type = LT_NONE;
    last_ptr = Lamps[nbr];
    Lamps[nbr] = new_ptr;
    new_ptr->next = last_ptr;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RemoveLamp(int lamp, TObject *ptr)
{
struct lamp **last_ptr, *lamp_ptr;

  if ( lamp >= 0 && lamp < 320 ) {
    lamp_ptr = Lamps[lamp];
    last_ptr = &Lamps[lamp];

    if ( lamp_ptr ) {
      while ( lamp_ptr && lamp_ptr->ptr != ptr ) {
        last_ptr = &lamp_ptr->next;
        lamp_ptr = lamp_ptr->next;
      }
      if ( lamp_ptr ) {
        *last_ptr = lamp_ptr->next;
        delete lamp_ptr;
      }
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampColour(int lamp, TObject *ptr, TColor Colour)
{
struct lamp *lamp_ptr;

  lamp_ptr = Lamps[lamp];

  if ( lamp_ptr ) {
    while ( lamp_ptr && lamp_ptr->ptr != ptr ) {
      lamp_ptr = lamp_ptr->next;
    }
    lamp_ptr->Colour = Colour;
  }
}
//---------------------------------------------------------------------------
enum Arch_Types TMainForm::SystemType(char *name)
{
int i;

  for ( i = 1; i < LENGTH(arch_types); i++ ) {
    if ( !strcmp( name, arch_types[i]) )
      return (Arch_Types)i;
  }
  return UNKNOWN;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MonitorClick(TObject *Sender)
{
  switch ( Arch ) {
    default:
    case BARCREST_MPU3:
      IOMonitor->Select->TabIndex = 0;
      break;
    case BARCREST_MPU4:
      IOMonitor->Select->TabIndex = 1;
      break;
    case BARCREST_MPU5:
      IOMonitor->Select->TabIndex = 2;
      break;
    case JPM_IMPACT:
      IOMonitor->Select->TabIndex = 3;
      break;
    case MAYGAY_M1A:
      IOMonitor->Select->TabIndex = 2;
      break;
  }
  IOMonitor->Show();
  MonitorActive = true;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LayoutChanged(void)
{
  if ( !loading ) {
    if ( !Layout_Changed ) {
      Layout_Changed = true;
      Editing = " [edited]";
    }
    UpdateCaption();
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UpdateCaption(void)
{
  Caption = AnsiString(GameName) + Editing;
}
//---------------------------------------------------------------------------
int __fastcall TMainForm::ExitGameBox(bool Sure)
{
  if ( Layout_Changed && NotLocked() ) {
    if ( Application->MessageBox("Layout has changed, Save before exit ?", "Confirm", MB_YESNO | MB_ICONSTOP /*| MB_DEFBUTTON2*/) == IDYES )
      SaveDat(false);
    return IDOK;
  } else if ( Sure )
    return Application->MessageBox("Are you sure ?", "Confirm", MB_OKCANCEL | MB_ICONQUESTION);
  else
    return IDOK;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RefillClick(TObject *Sender)
{
  if ( ((TCheckBox *)Sender)->Checked ) {
    switch ( Arch ) {
      case BARCREST_MPU3:
        MatrixChange3( 2304, true);
        break;
      case BARCREST_MPU4:
        MatrixChange3( 5632, true);
        break;
      case BARCREST_MPU5:
        MatrixChange3( 256, true);
        break;
      case JPM_IMPACT:
        MatrixChange3( 15104, true);
        break;
     case MAYGAY_M1A:
        MatrixChange3( 6400, true);
        break;
     case BFM_SCORPION4:
        MatrixChange3( 4864, true);
        break;
    }
  } else {
    switch ( Arch ) {
      case BARCREST_MPU3:
        MatrixChange3( 2304, false);
        break;
      case BARCREST_MPU4:
        MatrixChange3( 5632, false);
        break;
      case BARCREST_MPU5:
        MatrixChange3( 256, false);
        break;
      case JPM_IMPACT:
        MatrixChange3( 15104, false);
        break;
      case MAYGAY_M1A:
        MatrixChange3( 6400, false);
        break;
     case BFM_SCORPION4:
        MatrixChange3( 4864, false);
        break;
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormResize(TObject *Sender)
{
    if ( Width < 740 && !resized ) {
      MeterPanel->Height += 28;
      resized = true;
      PercentMeter->Left -= 193;
      Label37->Left -= 193;
      DriftMeter->Left   -= 180;
      Meterlabel->Left   -= 180;
    } else if ( resized && Width >= 740 ) {
      resized = false;
      MeterPanel->Height -= 28;
      PercentMeter->Left += 193;
      Label37->Left      += 193;
      DriftMeter->Left   += 180;
      Meterlabel->Left   += 180;
    }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetScreenSize(bool dir)
{
int width, height;

  if ( dir ) {
    if ( Width < 1024 ) {
      width = 1024;
      height = 768;
    } else if ( Width < 1152 ) {
      width = 1152;
      height = 864;
    } else if ( Width < 1280 ) {
      width = 1280;
      height = 968;
    } else if ( Width < 1600 ) {
      width = 1600;
      height = 1200;
    } else {
      width = 1920;
      height = 1440;
    }
  } else {
    if ( Width > 1600 ) {
      width = 1600;
      height = 1200;
    } else if ( Width > 1280 ) {
      width = 1280;
      height = 968;
    } else if ( Width > 1152 ) {
      width = 1152;
      height = 864;
    } else if ( Width > 1024 ) {
      width = 1024;
      height = 768;
    } else {
      width = 800;
      height = 600;
    }
  }

  if ( width <= Screen->Width && height <= Screen->Height )
    SetBounds( (Screen->Width/2) - (width/2), (Screen->Height/2) - (height/2), width, height);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Timer1Timer(TObject *Sender)
{
  Timer1->Enabled = false;
  switch ( Timer1->Tag ) {
    case 0:
        if(!mSaveMAMELayoutFlagEnabled)
        {
            if(ParamCount())
            {
                Load(ParamStr(1));
            }
        }
      break;
    case 1:
      ScanClick(NULL);
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::GameManager1Click(TObject *Sender)
{
  ManagerForm->Visible = true;
  if ( !scanned ) {
    ScanClick(NULL);
//    Timer1->Tag = 1;
//    Timer1->Enabled = true;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetVTP(void)
{
  TRegIniFile *RegFile = new TRegIniFile("SOFTWARE\\CJW");
  RegFile->WriteInteger("MFME","VTP",VTP);
  RegFile->Free();
}
//---------------------------------------------------------------------------
bool __fastcall TMainForm::NotLocked(bool box)
{
#ifndef UNLOCKED
  if ( layoutsn != sn && layoutsn != UNLOCKEDSN ) {
//    if ( box )
//      Application->MessageBox("Layout is Locked", "Error", MB_OK|MB_ICONEXCLAMATION);
    return false;
  } else
#endif
    return true;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Search(String Path, int Attributes, int depth)
{
TSearchRec sr;

    done = FindFirst(Path + "\\*", Attributes, sr);
    while ( !done )
    {
      if ( sr.Attr & Attributes ) {
        if ( sr.Name.SubString(1, 1) != "." ) {
          Search( Path + "\\" + sr.Name, faDirectory, depth);
        }
      }
      if ( LowerCase(ExtractFileExt( sr.Name)) == ".gam" ) {
        CheckFile(Path + "\\" + sr.Name);
      }
      scanned++;
      Files->Caption = IntToStr(scanned) + " Files";
      Application->ProcessMessages();
      done = FindNext(sr);
    }
    FindClose(sr);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CheckFile(String Path)
{
FILE *fp;
char classname[50];
char caption[80];
int Tag;
bool found;
TListItem *ListItem;
String Name, System;
String Totali, Totalo;
String Version;
int TotI, TotO, Plays;
float Percentage;
String Status;
bool FoundROM;
bool FoundRES;
char NName[101], NVersion[8];
char buffer[50];
float perc;

  chdir(ExtractFilePath(Path).c_str());
  fp = fopen(Path.c_str(), "r");
  if ( fp ) {
    found = false;
    TotI = 0;
    TotO = 0;
    Plays = 0;
    Status = "OK";
    FoundROM = false;
    FoundRES = false;
    while ( !feof(fp) ) {
      fscanf( fp, "%s", classname);
      if ( feof(fp) )
        break;
      if ( !strcmp(classname,"System") ) {
        fscanf( fp, "%s\n", caption);
        found = true;
        System = AnsiString(caption);
      } else if ( found == false ) {
        break;
      } else if ( !strcmp(classname,"ROM" ) ) {
        fscanf( fp, "%s\n", caption);
        FoundROM = true;
        if ( !FileExists(caption) ) {
          Status = AnsiString(caption) + " missing";
          break;
        }
      } else if ( !strcmp(classname,"Layout") ) {
        fscanf( fp, "%s\n", caption);
        FoundRES = true;
        if ( !FileExists(caption) ) {
          Status = AnsiString(caption) + " missing";
          break;
        } else if ( ExtractFileExt( AnsiString(caption)) == ".dat" ) {
          NName[0] = 0;
          NVersion[0] = 0;
          ReadHeader(AnsiString(caption), NName, NVersion);
          Name = AnsiString(NName);
          Version = AnsiString(NVersion);
        }
      } else if ( !strcmp(classname,"Sound") ) {
        fscanf( fp, "%s\n", caption);
        if ( !FileExists(caption) ) {
          Status = AnsiString(caption) + " missing";
          break;
        }
      } else if ( !strcmp(classname,"SetPercent") ) {
        fscanf( fp, "%d\n", &Tag);
      } else if ( !strcmp(classname,"TotalIn") ) {
        fscanf( fp, "%d\n", &TotI);
        Totali = IntToStr(TotI);
      } else if ( !strcmp(classname,"TotalOut") ) {
        fscanf( fp, "%d\n", &TotO);
        Totalo = IntToStr(TotO);
      } else if ( !strcmp(classname,"Played") ) {
        fscanf( fp, "%d\n", &Plays);
      } else if ( !strcmp(classname,"Game") ) {
        char *cp = NName;
        char ch;
        while ( ( ch = fgetc(fp)) == ' ' )
          ;
        while ( ch != '\n' ) {
          *cp++ = ch;
          ch = fgetc(fp);
        }
        *cp = '\0';
        Name = AnsiString(NName);
      } else if ( !strcmp(classname,"Version") ) {
        fscanf( fp, "%s\n", NVersion);
      } else if ( !strcmp(classname,"Played") ) {
        fscanf( fp, "%d\n", &Plays);
      } else
        fscanf( fp, "\n");
    }
    fclose(fp);
    if ( found && Name != "" ) {
      Total_In += TotI;
      Total_Out += TotO;
      ListItem = ListView1->Items->Add();
      ListItem->Caption = Name;
      ListItem->SubItems->Add(Version);
      ListItem->SubItems->Add(System);
      ListItem->SubItems->Add(Plays);
      ListItem->SubItems->Add(Totali);
      ListItem->SubItems->Add(Totalo);
      if ( TotI )
        Percentage = ( (float)TotO / (float)TotI ) * 100;
      else
        Percentage = 0;
      sprintf( caption, "%.2f", Percentage);
      ListItem->SubItems->Add(AnsiString(caption));
      if ( FoundROM == false )
        Status = "ROM entry missing";
      else if ( FoundRES == false )
        Status = "RES entry missing";
      ListItem->SubItems->Add(Status);
      ListItem->SubItems->Add(Path);
      ListView1->Update();
      Total_Games++;
      NbrGames->Caption = IntToStr(Total_Games);
      MTotalIn->Caption = "£" + IntToStr(Total_In/10);
      MTotalOut->Caption = "£" + IntToStr(Total_Out/10);
      MPAndL->Caption = "£" + IntToStr((Total_Out-Total_In)/10);
      if ( Total_In > Total_Out )
        MPAndL->Font->Color = clRed;
      else
        MPAndL->Font->Color = clBlack;
      if ( Total_In )
        perc = ( (float)Total_Out / (float)Total_In ) * 100;
      else
        perc = 0;
      sprintf( buffer, "%.2f%%", perc);
      MTotPercentage->Caption = AnsiString(buffer);
    }
  }
}
//---------------------------------------------------------------------------

int __stdcall CustomSortProc(long Item1, long Item2, long ParamSort)
{
int ret;

  switch ( ParamSort ) {
    case 0:
      ret = lstrcmp(((TListItem *)Item1)->Caption.c_str(),
                     ((TListItem *)Item2)->Caption.c_str());
      break;
    case 1:
    case 2:
    case 7:
      ret = lstrcmp(((TListItem *)Item1)->SubItems->Strings[ParamSort-1].c_str(),
                     ((TListItem *)Item2)->SubItems->Strings[ParamSort-1].c_str());
      break;
    default:
      if ( atof(((TListItem *)Item1)->SubItems->Strings[ParamSort-1].c_str()) >=
           atof(((TListItem *)Item2)->SubItems->Strings[ParamSort-1].c_str()) )
        ret = -1;
      else
        ret = 1;
      break;
  }
  ret = ret * MainForm->sortstat[ParamSort];

  return ret;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ListView1DblClick(TObject *Sender)
{
  if ( done )
    RunGameClick(Sender);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ListView1ColumnClick(TObject *Sender,
      TListColumn *Column)
{
  ListView1->CustomSort(CustomSortProc, Column->Index);
  sortstat[Column->Index] *= -1;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ListView1Click(TObject *Sender)
{
String pic;

  if ( ListView1->Selected ) {
    GamePath->Caption = ListView1->Selected->SubItems->Strings[7];
    pic = GamePath->Caption.SubString(1,GamePath->Caption.Pos(".")) + "bmp";
    if ( FileExists(pic) )
      Thumbnail->Picture->Bitmap->LoadFromFile(pic);
    else
      Thumbnail->Picture = NULL;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::RunGameClick(TObject *Sender)
{
  if ( done ) {
    if ( ListView1->Selected && ListView1->Selected->SubItems->Strings[6] == "OK" ) {
      HaltFruit(4);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SetvtpClick(TObject *Sender)
{
  if ( done ) {
    VTP = Total_In;
    SetVTP();
    UpdateMeters();
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BackupRAMClick(TObject *Sender)
{
int count;
String src;
String dst;
TFileStream *srcp, *dstp;
int total = 0;
char message[50];

  if ( done ) {
    if ( !DirectoryExists( PathName + "\\RAMBackups" ) )
      CreateDir(PathName + "\\RAMBackups");
    for ( count = 0; count < ListView1->Items->Count; count++ ) {
      src = ListView1->Items->Item[count]->SubItems->Strings[7];
      src = src.SubString( 1, src.Length() - 3) + "ram";
      if ( FileExists(src) ) {
        dst = PathName + "RAMBackups\\" + ExtractFileName(src);
        srcp = new TFileStream( src, fmOpenRead);
        dstp = new TFileStream( dst, fmCreate);
        dstp->CopyFrom( srcp, 0);
        delete srcp;
        delete dstp;
        total++;
      }
    }
    sprintf( message, "%d RAM files written", total);
    Application->MessageBox(message, "Success", MB_OK | MB_ICONINFORMATION);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BrowseClick(TObject *Sender)
{
  if ( done ) {
    AnsiString Dir = RootDir->Text;
    if ( SelectDirectory( Dir, TSelectDirOpts(), 0) ) {
      RootDir->Text = Dir;
      TRegIniFile *RegFile = new TRegIniFile("SOFTWARE\\CJW");
      RegFile->WriteString("MFME","BrowseDir",RootDir->Text);
      RegFile->Free();
    }
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::ScanClick(TObject *Sender)
{
String dir;

  if ( done ) {
    ListView1->Items->Clear();
    Total_Games = 0;
    Total_In = 0;
    Total_Out = 0;
    dir = RootDir->Text;
    if ( dir.SubString( dir.Length(), 1) == "\\" )
      dir = dir.SubString( 1, dir.Length()-1);
    scanned = 0;
    Search( dir, faDirectory, 0);
    TRegIniFile *RegFile = new TRegIniFile("SOFTWARE\\CJW");
    RegFile->WriteString("MFME","BrowseDir",RootDir->Text);
    RegFile->Free();
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::HideClick(TObject *Sender)
{
  if ( done )
    ManagerForm->Visible = false;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EnableConfig(bool state)
{
int i;
TMenuItem *ptr;

  CompEnable(Config->Reels, state);
  CompEnable(Config->Payout, state);
  CompEnable(Config->ProgramType, state);
  CompEnable(Config->SegmentDisplay, state);
  CompEnable(Config->Extender, state);
  CompEnable(Config->CharType, state);
  CompEnable(Config->Meters, state);
  CompEnable(Config->Snd, state);
  CompEnable(Config->TGameName, state);
  CompEnable(Config->TGameVersion, state);
  CompEnable(Config->TMeterSense, state);
  CompEnable(Config->TTriacSense, state);
  CompEnable(Config->LVD, state);
  CompEnable(Config->ReelLamps, state);
  CompEnable(Config->CharacterAddr, state);
//  CompEnable(Config->StakeKey, state);
//  CompEnable(Config->JackpotKey, state);
  CompEnable(Config->PayoutSense, state);
  CompEnable(Config->Misc, state);
  CompEnable(Config->Freq, state);
  CompEnable(Config->Switches, state);
  CompEnable(Config->CoinMech, state);
  CompEnable(Config->Aux, state);
  ptr = MainMenu1->Items->Items[2];
  for ( i = 0; i < ptr->Count; i++ )
    ptr->Items[i]->Visible = state;

}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CompEnable(TWinControl *ptr, bool state)
{
int i;

  ptr->Enabled = state;
  for ( i = 0; i < ptr->ControlCount; i++ )
    ptr->Controls[i]->Enabled = state;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ReadHeader(String Filename, char *name, char *version)
{
unsigned int number, length;
TECLFileStream *read_ptr;
char buffer[1000];
char *ptr;

  read_ptr = new TECLFileStream(Filename, fmOpenRead, "", eclNone);
  if ( read_ptr != NULL ) {
  read_ptr->Read(&buffer, 1000);
  ptr = buffer;
  do {
    number = *(int *)ptr;
    ptr+=4;
    length = *(int *)ptr;
    ptr+=4;
    switch ( number ) {
      case 12:
        memcpy( name, ptr, length);
        ptr+=length;
        name[length] = 0;
        break;
      case 13:
        memcpy( version, ptr, length);
        ptr+=length;
        version[length] = 0;
        number = 22;
        break;
      case 0xffffffff:
        break;
      default:
        ptr += length;
        break;
    }
  } while ( number != 0xffffffff && number < 21 );
  delete read_ptr;
}
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DumpScreen(void)
{
Graphics::TBitmap *ptr = new Graphics::TBitmap();
TRect area = Rect(0, 0, MainPanel->Width, MainPanel->Height);
String Filename;
int version = 1;

  ptr->Width = MainPanel->Width;
  ptr->Height = MainPanel->Height;
  ptr->PixelFormat = pf24bit;

  ptr->Canvas->CopyRect(area, MainPanel->Canvas,area);
  if ( Game != "" )
    Filename = Game.SubString(1, Game.Pos(".")-1);
//    ptr->SaveToFile(Game.SubString(1, Game.Pos(".")) + "bmp");
  else
    Filename = "screenshot";
//    ptr->SaveToFile("screenshot.bmp");
  while ( FileExists(Filename+IntToStr(version)+".bmp") )
    version++;
  ptr->SaveToFile(Filename+IntToStr(version)+".bmp");
  delete ptr;
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Shutdown(void)
{
  if ( !NoSound )
    delete Sound;
  Application->Terminate();
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ExtractOffImagesClick(TObject *Sender)
{
int loop;
bool both = ((TComponent *)Sender)->Tag ? true : false;

  if ( NotLocked() && EditMode ) {
    for ( loop = 0; loop < MainPanel->ControlCount; loop++ ) {
      if ( MainPanel->Controls[loop]->ClassNameIs("TLamp2") ) {
        TLamp2 *ptr = (TLamp2 *)MainPanel->Controls[loop];
        ExtractBitmapClick(ptr, both);
      }
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MaskOffImagesClick(TObject *Sender)
{
int loop;
Graphics::TBitmap *mask = new Graphics::TBitmap();
Graphics::TBitmap *mask2 = new Graphics::TBitmap();

  if ( NotLocked() && EditMode ) {
    for ( loop = 0; loop < MainPanel->ControlCount; loop++ ) {
      if ( MainPanel->Controls[loop]->ClassNameIs("TLamp2") ) {
        TLamp2 *ptr = (TLamp2 *)MainPanel->Controls[loop];
        if ( ptr->Trans ) {
          mask->Width = ptr->OnImage1->Width;
          mask->Height = ptr->OnImage1->Height;
          mask2->Width = ptr->OnImage1->Width;
          mask2->Height = ptr->OnImage1->Height;
          TRect rect = Rect(0,0,ptr->Width,ptr->Height);
          mask->Assign(ptr->OnImage1);
          mask->Mask(ptr->OnImage1->Canvas->Pixels[0][ptr->OnImage1->Height-1]);
          mask->PixelFormat = pf24bit;
          mask2->Assign(mask);
          mask2->Canvas->CopyMode = cmSrcErase;
          mask2->Canvas->CopyRect(rect, ptr->OffImage->Canvas, rect);
          mask->Canvas->CopyMode = cmSrcAnd;
          mask->Canvas->CopyRect(rect, ptr->OnImage1->Canvas, rect);
          mask2->Canvas->CopyMode = cmSrcPaint;
          mask2->Canvas->CopyRect(rect, mask->Canvas, rect);
          ptr->OffImage->Assign(mask2);
        }
      }
    }
    delete mask;
    delete mask2;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ExtractOneClick(TObject *Sender)
{
  if ( menu_ptr->ClassNameIs("TLamp2") )
    ExtractBitmapClick((TLamp2 *)menu_ptr);
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ChangeVolume(void)
{
  if ( Sound ) {
    if ( SoundList->Count )
      Sound->LoadSound(SoundList, 8 * (2 - Volume_Type), SampleFreq);
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Samples1Click(TObject *Sender)
{
  if ( Sampler == NULL )
    Sampler = new TSampler(this);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::UpdateStatus(int state)
{
  if ( (state & 0x30) == 0 )
    Status->Brush->Color = clBtnFace;
  else if ( (state & 0x30) == 0x10 )
    Status->Brush->Color = clRed;
  else if ( (state & 0x30) == 0x20 )
    Status->Brush->Color = clLime;
  else
    Status->Brush->Color = clYellow;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadMPU5ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "MPU5 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( /*(OpenDialog1->Files->Count % 2) == 0 && */OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = BARCREST_MPU5;
      Sound->SetSampleRate(16000);
      Fruit = new TMPU5(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadIMPACTROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "IMPACT ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( (OpenDialog1->Files->Count % 2) == 0 && OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = JPM_IMPACT;
      Sound->SetSampleRate(8000);
      Fruit = new TIMPACT(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ButtonMatrixJPM1Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 10; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Buttons[Y+X*8] == NULL )
        CreateBitmapButton(Y+X*8, BiasX + Y * 80, BiasY + X * 30, IntToStr(Y+X*8));
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampMatrixJPM1Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 16; X++ ) {
    for ( Y = 0; Y < 16; Y++ ) {
//      if ( Lamps[Y + X * 16] == NULL )
        CreateNewLamp(Y + X * 16,Y + X * 16,BiasX + Y * 20,BiasY + X * 20);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SnapToGridClick(TObject *Sender)
{
  if ( EditMode ) {
    if ( SnapToGrid->Checked ) {
      XGrid = 0;
      YGrid = 0;
      SnapToGrid->Checked = false;
    } else {
      if ( SnapForm->ShowModal() == mrOk ) {
        XGrid = SnapForm->X->Text.ToIntDef(0);
        YGrid = SnapForm->Y->Text.ToIntDef(0);
        if ( XGrid | YGrid )
          SnapToGrid->Checked = true;
      }
    }
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::ChangetocheckboxClick(TObject *Sender)
{
  ButtonCheckBox(menu_ptr);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSCORPION4ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "SCORPION4 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( (OpenDialog1->Files->Count % 2) == 0 && OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = BFM_SCORPION4;
      Sound->SetSampleRate(16000);
      Fruit = new TSCORPION4(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::CashDoorClick(TObject *Sender)
{
  if ( ((TCheckBox *)Sender)->Checked ) {
    switch ( Arch ) {
      case JPM_IMPACT:
        MatrixChange3( 15616, true);
        break;
      case MAYGAY_M1A:
        MatrixChange3( _ButtonTag(CashSwitch), false);
        break;
      case BFM_SCORPION4:
        if ( Fruit )
          ((TSCORPION4 *)Fruit)->board.TestSW |= CashSwitch;
        break;
   }
  } else {
    switch ( Arch ) {
      case JPM_IMPACT:
        MatrixChange3( 15616, false);
        break;
      case MAYGAY_M1A:
        MatrixChange3( _ButtonTag(CashSwitch), true);
        break;
      case BFM_SCORPION4:
        if ( Fruit )
          ((TSCORPION4 *)Fruit)->board.TestSW &= ~CashSwitch;
        break;
    }
  }
  UpdateMeters();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DiagClick(TObject *Sender)
{
  DataWindow->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SendTobackClick(TObject *Sender)
{
  menu_ptr->SendToBack();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DeleteCharacterClick(TObject *Sender)
{
  CharLoaded = false;
  for ( int i = 0; i < 72; i++ )
    Character[i] = 0;
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::SetBackgroundClick(TObject *Sender)
{
TRect Area;
Graphics::TBitmap *ptr = new Graphics::TBitmap();

//  ptr->PixelFormat = pf24bit;
  ptr->Width = menu_ptr->Width;
  ptr->Height = menu_ptr->Height;
  ptr->PixelFormat = pf24bit;
  Area = menu_ptr->BoundsRect;
  ptr->Canvas->CopyRect(Rect(0,0,menu_ptr->Width, menu_ptr->Height), MainPanel->Background->Canvas, Area);
  if ( menu_ptr->ClassNameIs("TReel") )
  ((TReel *)menu_ptr)->SetBackground(ptr);
  else if ( menu_ptr->ClassNameIs("TFancyReel") )
    ((TFancyReel *)menu_ptr)->SetOverlay(ptr);
  else if ( menu_ptr->ClassNameIs("TBandReel") )
    ((TBandReel *)menu_ptr)->SetOverlay(ptr);
  delete ptr;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampMatrixMUX5Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 16; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[64 + Y + X * 8] == NULL )
        CreateNewLamp(64 + Y + X * 8, 64 + Y + X * 8,BiasX + X * 20,BiasY + Y * 20);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampMatrixMPU5Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 8; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[Y + X * 8] == NULL )
        CreateNewLamp(Y + X * 8, Y + X * 8,BiasX + X * 20,BiasY + Y * 20);
    }
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadHistory(TObject *Sender)
{
  historynbr = ((TMenuItem *)Sender)->Tag;
  if ( Fruit != NULL ) {
    if ( ExitGameBox(false) == IDCANCEL )
      return;
  }
  HaltFruit(5);
}

//---------------------------------------------------------------------------

void __fastcall TMainForm::UpdateHistory(bool updateregistry)
{
TMenuItem *ptr;
int loop, j;
String Name;
bool exists;

  TRegIniFile *RegFile = new TRegIniFile("SOFTWARE\\CJW");
  ptr = MainMenu1->Items->Items[0];
  for ( loop = 0; loop < 10; ) {
    if ( (history[loop] != "") && ( exists = FileExists(history[loop])) ) {
      Name = ExtractFileName(history[loop]);
      Name = Name.SubString( 1, Name.Length() - 4);
      ptr->Items[7+loop]->Caption = IntToStr(loop+1) + ".  " + Name;
      ptr->Items[7+loop]->Visible = true;
      ptr->Items[6]->Visible = true;
    } else {
      ptr->Items[7+loop]->Visible = false;
      if ( !exists && history[loop] != "" ) {
        updateregistry = true;
        for ( j = loop; j < 9; j++ )
          history[j] = history[j+1];
        history[j] = "";
        continue;
      }
    }
    loop++;
    }
    if ( updateregistry ) {
    for ( loop = 0; loop < 10; loop++ ) {
      char buffer[20];
      sprintf(buffer,"history%d", loop);
      RegFile->WriteString("MFME",buffer,history[loop]);
    }
  }
  RegFile->Free();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ResetHistoryClick(TObject *Sender)
{
int i;

  for ( i = 0; i < 10; i++ )
    history[i] = "";
  UpdateHistory(true);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DiscReelClick(TObject *Sender)
{
TDiscReel *reel_ptr;
int count;

  for ( count = 0; count < NBR_REELS; count++ )
    if ( Reels[count] == NULL ) {
      reel_ptr = new TDiscReel(MainPanel);
      reel_ptr->Parent = MainPanel;
      reel_ptr->SetBounds( BiasX, BiasY, 160, 160);
      reel_ptr->Tag = count;
//      reel_ptr->Stops = 16;
      reel_ptr->OnMouseDown = TImageMouseDown;
      reel_ptr->OnMouseMove = TImageMouseMove;
      reel_ptr->OnMouseUp   = TImageMouseUp;
//      reel_ptr->Number      = count;
      Reels[count] = reel_ptr;
      ReelType[count] = RT_DISC;
      break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TImageMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y,
      TCustomLayer *Layer)
{
  ShapeMouseDown( Sender, Button, Shift, X, Y);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TImageMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  ShapeMouseMove( Sender, Shift, X, Y);
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::TImageMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y,
      TCustomLayer *Layer)
{
  ShapeMouseUp( Sender, Button, Shift, X, Y);
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::LoadM1AROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "M1A ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
//    if ( (OpenDialog1->Files->Count % 2) == 0 && OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = MAYGAY_M1A;
      Sound->SetSampleRate(8000);
      Fruit = new TM1A(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
//    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampMatrixMUX51Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 16; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[192 + Y + X * 8] == NULL )
        CreateNewLamp(192 + Y + X * 8, 192 + Y + X * 8,BiasX + X * 20,BiasY + Y * 20);
    }
  }
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ChangeToGraphic1Click(TObject *Sender)
{
int count;
TControl *ptr;
String tmp;
TLamp2 *lamp_ptr;

  if ( NotLocked() && EditMode ) {
    if ( Application->MessageBox("Convert to graphics, Are you sure ?",
                      "Confirm", MB_OKCANCEL | MB_ICONWARNING | MB_DEFBUTTON2) == IDOK ) {
      for ( count = 0; count < MainPanel->ControlCount; count++ ) {
        ptr = MainPanel->Controls[count];
        if ( ptr->ClassNameIs("TLamp2") ) {
          lamp_ptr = (TLamp2 *)ptr;
          lamp_ptr->Caption = "";
          lamp_ptr->SurfaceType = stBrushImage;
          lamp_ptr->Trans = true;
          ptr->Tag |= _NoOutLineMask;
        }
      }
      LayoutChanged();
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadM1ASoundROM1Click(TObject *Sender)
{
int count;

  OpenDialog1->Filter = "M1A Sound (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( SoundList->Count ) {
      Sound->DeleteTunes();
      SoundList->Clear();
    }
    for ( count = 0; count < OpenDialog1->Files->Count; count++ )
      SoundList->Add(OpenDialog1->Files->Strings[count]);
    SoundList->Sort();
    if ( !NoSound ) {
      LoadSound();
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LampMatrixM1A1Click(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 16; X++ ) {
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[Y + X * 8] == NULL )
        CreateNewLamp(Y + X * 8,Y + X * 8,BiasX + X * 20,BiasY + Y * 20);
    }
    for ( Y = 0; Y < 8; Y++ ) {
      if ( Lamps[Y + 128 + X * 8] == NULL )
        CreateNewLamp(Y + 128 + X * 8,Y + 128 + X * 8,BiasX + X * 20,BiasY + (Y + 8) * 20);
    }
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::LoadMPS2ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "MPS2 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = JPM_MPS2;
      Sound->SetSampleRate(64000);
      Fruit = new TMPS2(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::Diag1Click(TObject *Sender)
{
  DataWindow->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::FancyReelClick(TObject *Sender)
{
TFancyReel *reel_ptr;
int count;

  for ( count = 0; count < NBR_REELS; count++ )
    if ( Reels[count] == NULL ) {
      reel_ptr = new TFancyReel(MainPanel);
      reel_ptr->Parent = MainPanel;
      reel_ptr->SetBounds( BiasX, BiasY, 80, 140);
      reel_ptr->Tag = _ReelTag(count);
      reel_ptr->Stops = 16;
      reel_ptr->OnMouseDown = ShapeMouseDown;
      reel_ptr->OnMouseMove = ShapeMouseMove;
      reel_ptr->OnMouseUp   = ShapeMouseUp;
      reel_ptr->Number      = count;
      Reels[count] = reel_ptr;
      ReelType[count] = RT_FANCY;
      break;
    }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSYS1ROM1Click(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "ACE System-One ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = ACE_SYSTEM1;
      Sound->SetSampleRate(64000);
      Fruit = new TACE1(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSCORPION2ROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "BFM Scorpion2 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = BFM_SCORPION2;
      Sound->SetSampleRate(64000);
      Fruit = new TSCORPION2(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSCORPION2SoundROMClick(TObject *Sender)
{
int count;

  OpenDialog1->Filter = "SCORPION2 Sound (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( SoundList->Count ) {
      Sound->DeleteTunes();
      SoundList->Clear();
    }
    for ( count = 0; count < OpenDialog1->Files->Count; count++ )
      SoundList->Add(OpenDialog1->Files->Strings[count]);
    SoundList->Sort();
    if ( !NoSound ) {
      LoadJPMSound(0);
    }
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadBFMDotmatrixROM1Click(TObject *Sender)
{
int count;

  if ( Display != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "BFM DotMatrix ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        DOTROMList->Add(OpenDialog1->Files->Strings[count]);
      DOTROMList->Sort();
      DOTROMname = ExtractFileName(OpenDialog1->FileName);
      Display = new TDOTMATRIX(Game, CurrGamePath, ROMList);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SendChar(Byte value)
{
  if ( Display ) {
    ((TDOTMATRIX *)Display)->QueueChar(value);
//    ((TDOTMATRIX *)Display)->board.chr = value;
//    ((TDOTMATRIX *)Display)->board.latch = 1;
//    ((TDOTMATRIX *)Display)->board.irq = true;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ResetMatrix(void)
{
  if ( Display ) {
    ((TDOTMATRIX *)Display)->state = MS_RESET;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DotMatrixDisplayClick(TObject *Sender)
{
TDotmatrix *new_ptr;

  if ( dotmatrix == NULL ) {
    new_ptr = new TDotmatrix(MainPanel);
    new_ptr->Tag = 0;
    new_ptr->Top = BiasY;
    new_ptr->Left = BiasX;
    new_ptr->OnMouseDown = TImageMouseDown;
    new_ptr->OnMouseMove = TImageMouseMove;
    new_ptr->OnMouseUp   = TImageMouseUp;
    new_ptr->Parent = MainPanel;
    LayoutChanged();
    dotmatrix = new_ptr;
  }
}
//---------------------------------------------------------------------------

int __fastcall TMainForm::LatchState(void)
{
  if ( Display ) {
    if ( /*(((TDOTMATRIX *)Display)->board.cc & 0x10 ) ||*/
         /*(((TDOTMATRIX *)Display)->board.latch == 1) ||*/
         ((((TDOTMATRIX *)Display)->board.status & 8 ) == 0) ) {
       if ( (((TDOTMATRIX *)Display)->board.status & 8 ) == 0 ) {
//         sprintf(buffer, "Waiting for end");
//         DataWindow->AddMessage((AnsiString)buffer, 0xb0);
       }
       if ( ((TDOTMATRIX *)Display)->board.latch == 1) {
//         sprintf(buffer, "Waiting for int");
//         DataWindow->AddMessage((AnsiString)buffer, 0xb0);
       }
       if ( ((TDOTMATRIX *)Display)->board.cc & 0x10 ) {
//         sprintf(buffer, "In int");
//         DataWindow->AddMessage((AnsiString)buffer, 0xb0);
       }
       return 0x40;
    }
  }
  return 0;
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadState1Click(TObject *Sender)
{
TMemoryStream *ptr;

  if ( Fruit ) {
    OpenDialog1->Filter = "Machine State File (*.ste)|*.ste";
    OpenDialog1->DefaultExt = AnsiString("ste");
    OpenDialog1->Options << ofFileMustExist;
    OpenDialog1->FileName = "";

    if ( OpenDialog1->Execute() ) {
      ptr = new TMemoryStream();
      ptr->LoadFromFile(OpenDialog1->FileName);
      Fruit->state = MS_HALTED;
      while ( !Fruit->Stopped )
        Application->ProcessMessages();
      ptr->Position = 0;
      Fruit->LoadFromStream((Byte *)ptr->Memory);
      Fruit->state = MS_RUNNING;
      delete ptr;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::SaveState1Click(TObject *Sender)
{
Byte *ptr;
FILE *fp;

  if ( Fruit ) {
    SaveDialog1->Filter = "Machine State File (*.ste)|*.ste";
    SaveDialog1->DefaultExt = String("ste");
    SaveDialog1->Options << ofOverwritePrompt;
    SaveDialog1->FileName = "";

    if ( SaveDialog1->Execute() ) {
      Byte *tmp = ptr = new Byte[50000];
      Fruit->state = MS_HALTED;
      while ( !Fruit->Stopped )
        Application->ProcessMessages();
      Fruit->SaveToStream(tmp);
      fp = fopen(SaveDialog1->FileName.c_str(),"wb");
      fwrite(ptr, tmp-ptr, 1, fp);
      fclose(fp);
      Fruit->state = MS_RUNNING;
      delete ptr;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DotMatrixBoard1Click(TObject *Sender)
{
  MatrixDebug->Show();    
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadScorp4Sound(void)
{
  if ( SoundList->Count ) {
    Sound->LoadScorp4Sound(SoundList, 8 * (2 - Volume_Type));
    Sound->SetStereo(Stereo);
    HasSampledSound = true;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSCORPION4SoundROMClick(TObject *Sender)
{
int count;

  OpenDialog1->Filter = "SCORPION4 Sound (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( SoundList->Count ) {
      Sound->DeleteTunes();
      SoundList->Clear();
    }
    for ( count = 0; count < OpenDialog1->Files->Count; count++ )
      SoundList->Add(OpenDialog1->Files->Strings[count]);
    SoundList->Sort();
    if ( !NoSound ) {
      LoadScorp4Sound();
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadSYSTEM80ROM1Click(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "SYS80 ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = JPM_SYS80;
      Sound->SetSampleRate(64000);
      Fruit = new TSYS80(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
  }
}
//---------------------------------------------------------------------------


void __fastcall TMainForm::SECClick(TObject *Sender)
{
  SECForm->Show();
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DotAlpha1Click(TObject *Sender)
{
TDotAlpha *new_ptr;

  if ( dotalpha == NULL ) {
    new_ptr = new TDotAlpha(MainPanel);
    new_ptr->Tag = 0;
    new_ptr->Top = BiasY;
    new_ptr->Left = BiasX;
    new_ptr->OnMouseDown = TImageMouseDown;
    new_ptr->OnMouseMove = TImageMouseMove;
    new_ptr->OnMouseUp   = TImageMouseUp;
    new_ptr->Parent = MainPanel;
    LayoutChanged();
    dotalpha = new_ptr;
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::BFMLEDDisplay1Click(TObject *Sender)
{
TBFMLED *new_ptr;

  if ( bfmled == NULL ) {
    new_ptr = new TBFMLED(MainPanel);
    new_ptr->Tag = 0;
    new_ptr->Top = BiasY;
    new_ptr->Left = BiasX;
    new_ptr->OnMouseDown = TImageMouseDown;
    new_ptr->OnMouseMove = TImageMouseMove;
    new_ptr->OnMouseUp   = TImageMouseUp;
    new_ptr->Parent = MainPanel;
    LayoutChanged();
    bfmled = new_ptr;
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadspACEROM1Click(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "spACE ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
    if ( OpenDialog1->Files->Count ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = ACE_SPACE;
      Sound->SetSampleRate(64000);
      Fruit = new TSPACE(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
    }
  }
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BandReel1Click(TObject *Sender)
{
TBandReel *reel_ptr;
int count;

  for ( count = 0; count < NBR_REELS; count++ )
    if ( Reels[count] == NULL ) {
      reel_ptr = new TBandReel(MainPanel);
      reel_ptr->Parent = MainPanel;
      reel_ptr->SetBounds( BiasX, BiasY, 200, 80);
      reel_ptr->Tag = _ReelTag(count);
      reel_ptr->Stops = 16;
      reel_ptr->OnMouseDown = ShapeMouseDown;
      reel_ptr->OnMouseMove = ShapeMouseMove;
      reel_ptr->OnMouseUp   = ShapeMouseUp;
      reel_ptr->Number      = count;
      Reels[count] = reel_ptr;
      ReelType[count] = RT_BAND;
      break;
    }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadProconnROMClick(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "Project Proconn ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Arch = PROJECT_PROCONN;
      Sound->SetSampleRate(64000);
      Fruit = new TProconn(Game, CurrGamePath, ROMList);
      Fruit->OnTerminate = FruitTerminated;
  }

}
//---------------------------------------------------------------------------

void __fastcall TMainForm::ButtonMatrixBFMClick(TObject *Sender)
{
int X, Y;

  for ( X = 0; X < 12; X++ ) {
    for ( Y = 0; Y < 6; Y++ ) {
      if ( Buttons[Y+X*8] == NULL )
        CreateBitmapButton(Y+X*8, BiasX + Y * 80, BiasY + X * 30, IntToStr(Y+X*6));
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::DesignLoadECoinSndClick(TObject *Sender)
{
int count;

  if ( Display != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "Electrocoin Sound ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        DOTROMList->Add(OpenDialog1->Files->Strings[count]);
      DOTROMList->Sort();
      DOTROMname = ExtractFileName(OpenDialog1->FileName);
      Display = new TECOINSND(Game, CurrGamePath, DOTROMList);
  }
}
//---------------------------------------------------------------------------

void __fastcall TMainForm::LoadElectrocoinBarXROM1Click(TObject *Sender)
{
int count;

  if ( Fruit != NULL ) {
    Application->MessageBox("Cannot load ROM while game is running", "Error", MB_OK | MB_ICONEXCLAMATION);
    return;
  }

  OpenDialog1->Filter = "Electrocoin ROM images (*.hex *.bin)|*.hex;*.bin| Any file (*.*) | *.*";
  OpenDialog1->DefaultExt = AnsiString("hex");
  OpenDialog1->Options << ofFileMustExist << ofAllowMultiSelect;
  OpenDialog1->FileName = "";

  if ( OpenDialog1->Execute() ) {
      for ( count = 0; count < OpenDialog1->Files->Count; count++ )
        ROMList->Add(OpenDialog1->Files->Strings[count]);
      ROMList->Sort();
      ROMname = ExtractFileName(OpenDialog1->FileName);
      Fruit = new TECOIN(Game, CurrGamePath, ROMList);
  }
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadGame1Click(TObject *Sender)
{
  // V20TODO 4e8bfc (495 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Notes1Click(TObject *Sender)
{
  // V20TODO 4f1b34 (96 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GeneralClick(TObject *Sender)
{
  // V20TODO 4f1c34 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SEC1Click(TObject *Sender)
{
  // V20TODO 4f1cf4 (127 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FullScreen1Click(TObject *Sender)
{
  // V20TODO 4f1d74 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Properties1Click(TObject *Sender)
{
  // V20TODO 4f755c (137 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SendToback1Click(TObject *Sender)
{
  // V20TODO 4f75e8 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BringToFront1Click(TObject *Sender)
{
  // V20TODO 4f7614 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ComponentList1Click(TObject *Sender)
{
  // V20TODO 4f7640 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BackgroundVisible1Click(TObject *Sender)
{
  // V20TODO 4f7658 (57 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLamp1Click(TObject *Sender)
{
  // V20TODO 4f7694 (76 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLampMatrixStd1Click(TObject *Sender)
{
  // V20TODO 4f77e8 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixMPU1Click(TObject *Sender)
{
  // V20TODO 4f7918 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixMUXClick(TObject *Sender)
{
  // V20TODO 4f7930 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteSelectionClick(TObject *Sender)
{
  // V20TODO 4f7a28 (42 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BitmapButton1Click(TObject *Sender)
{
  // V20TODO 4f7a54 (185 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMatrixBFM1Click(TObject *Sender)
{
  // V20TODO 4f7b48 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewCheckBox1Click(TObject *Sender)
{
  // V20TODO 4f7b64 (194 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewDisplay1Click(TObject *Sender)
{
  // V20TODO 4f8050 (308 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BFMAlphaDisplay1Click(TObject *Sender)
{
  // V20TODO 4f8184 (312 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DotMatrixDisplay1Click(TObject *Sender)
{
  // V20TODO 4f82bc (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ProconnAlpha1Click(TObject *Sender)
{
  // V20TODO 4f8408 (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FancyReel1Click(TObject *Sender)
{
  // V20TODO 4f84ac (229 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DiscReel1Click(TObject *Sender)
{
  // V20TODO 4f8594 (261 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLED1Click(TObject *Sender)
{
  // V20TODO 4f877c (263 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ACELEDDisplay1Click(TObject *Sender)
{
  // V20TODO 4f8928 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LED1Click(TObject *Sender)
{
  // V20TODO 4f89d0 (180 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LEDLamp1Click(TObject *Sender)
{
  // V20TODO 4f8a9c (71 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLabel1Click(TObject *Sender)
{
  // V20TODO 4f8c50 (217 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Bitmap1Click(TObject *Sender)
{
  // V20TODO 4f8d2c (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Frame1Click(TObject *Sender)
{
  // V20TODO 4f8dd0 (170 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::VideoScreen1Click(TObject *Sender)
{
  // V20TODO 4f8e7c (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveLayoutClick(TObject *Sender)
{
  // V20TODO 4f8f40 (231 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Visible1Click(TObject *Sender)
{
  // V20TODO 4fb480 (108 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GraphicEditorClick(TObject *Sender)
{
  // V20TODO 4fb4ec (62 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PlatformClick(TObject *Sender)
{
  // V20TODO 4fd110 (35 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RestorePositionClick(TObject *Sender)
{
  // V20TODO 4fd134 (11 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ReelEditor1Click(TObject *Sender)
{
  // V20TODO 4fd140 (88 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteItemClick(TObject *Sender)
{
  // V20TODO 4fd198 (115 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Swap1Click(TObject *Sender)
{
  // V20TODO 4fd248 (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MainBoard1Click(TObject *Sender)
{
  // V20TODO 4fd264 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AlignmentClick(TObject *Sender)
{
  // V20TODO 4fd408 (17 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SizeClick(TObject *Sender)
{
  // V20TODO 4fd518 (244 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GroupMenuPopup(TObject *Sender)
{
  // V20TODO 4fd60c (2167 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Changetocheckbox1Click(TObject *Sender)
{
  // V20TODO 4fe120 (585 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampLED1Click(TObject *Sender)
{
  // V20TODO 4fe36c (741 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Paste1Click(TObject *Sender)
{
  // V20TODO 4fe654 (239 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PropertiesMenuPopup(TObject *Sender)
{
  // V20TODO 4fe8e8 (2580 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewMenuPopup(TObject *Sender)
{
  // V20TODO 4ff634 (280 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CopyPropertiesClick(TObject *Sender)
{
  // V20TODO 4ff80c (10 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CopyComponentClick(TObject *Sender)
{
  // V20TODO 4ff818 (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SelectionApplyClick(TObject *Sender)
{
  // V20TODO 4ff890 (244 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixMUX5E11Click(TObject *Sender)
{
  // V20TODO 4ff984 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixEPOCH1Click(TObject *Sender)
{
  // V20TODO 4ff99c (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EpochAlphaDisplay1Click(TObject *Sender)
{
  // V20TODO 4ff9b4 (235 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SavePositionClick(TObject *Sender)
{
  // V20TODO 500ef4 (12 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetTransparentClick(TObject *Sender)
{
  // V20TODO 500f00 (178 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ChangetoGraphic2Click(TObject *Sender)
{
  // V20TODO 500fb4 (146 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetTransparent2Click(TObject *Sender)
{
  // V20TODO 501048 (85 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ImportOn2Bitmap3Click(TObject *Sender)
{
  // V20TODO 5010a0 (1 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ExtractOn2Bitmap3Click(TObject *Sender)
{
  // V20TODO 5010a4 (1 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CharacterEditor1Click(TObject *Sender)
{
  // V20TODO 5010a8 (13 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampImageEditor1Click(TObject *Sender)
{
  // V20TODO 5010b8 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetChecked1Click(TObject *Sender)
{
  // V20TODO 5010d0 (183 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ClearLayoutClick(TObject *Sender)
{
  // V20TODO 501188 (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ChangeToGraphicClick(TObject *Sender)
{
  // V20TODO 5011a4 (226 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetOverlap1Click(TObject *Sender)
{
  // V20TODO 501a30 (144 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampCreator1Click(TObject *Sender)
{
  // V20TODO 501b10 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SwapNumbers1Click(TObject *Sender)
{
  // V20TODO 501b60 (410 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RandomGameClick(TObject *Sender)
{
  // V20TODO 501d84 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AllVisibleClick(TObject *Sender)
{
  // V20TODO 501db0 (87 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Visible2Click(TObject *Sender)
{
  // V20TODO 501e08 (78 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewAlphaDisplay1Click(TObject *Sender)
{
  // V20TODO 5021c8 (204 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SwapButtonsClick(TObject *Sender)
{
  // V20TODO 501cfc (136 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FullScreenBorderlessClick(TObject *Sender)
{
  // V20TODO 502f88 (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FullScreenBorderlessMaxClick(TObject *Sender)
{
  // V20TODO 502f9c (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NormalBorderlessClick(TObject *Sender)
{
  // V20TODO 502f74 (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::QuickAlignClick(TObject *Sender)
{
  // V20TODO 502fb0 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadGroupClick(TObject *Sender)
{
  // V20TODO 50307c (653 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SaveToFile1Click(TObject *Sender)
{
  // V20TODO 5036e0 (722 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GroupBrowser1Click(TObject *Sender)
{
  // V20TODO 5039b4 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GroupAll1Click(TObject *Sender)
{
  // V20TODO 503d3c (12 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateOverlayClick(TObject *Sender)
{
  // V20TODO 503d48 (205 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteOverlayClick(TObject *Sender)
{
  // V20TODO 503e18 (69 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LockUnlockAllClick(TObject *Sender)
{
  // V20TODO 503e60 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LockUnlockClick(TObject *Sender)
{
  // V20TODO 503e78 (14 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LockUnlockGroupClick(TObject *Sender)
{
  // V20TODO 503e88 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BFMDotMatrixAlphaClick(TObject *Sender)
{
  // V20TODO 503ea0 (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetNoOutlineClick(TObject *Sender)
{
  // V20TODO 503f44 (169 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixUnused1Click(TObject *Sender)
{
  // V20TODO 503ff0 (124 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SevenSegBlock1Click(TObject *Sender)
{
  // V20TODO 5045c4 (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateBlockClick(TObject *Sender)
{
  // V20TODO 504668 (188 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UnBlockClick(TObject *Sender)
{
  // V20TODO 504724 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateBorder(TObject *Sender)
{
  // V20TODO 504750 (225 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LaunchModeClick(TObject *Sender)
{
  // V20TODO 504878 (27 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BFMVideoClick(TObject *Sender)
{
  // V20TODO 504894 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMatrixMPU5Mux1Click(TObject *Sender)
{
  // V20TODO 504b24 (71 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMatrixMPU5Click(TObject *Sender)
{
  // V20TODO 504b6c (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ReverseReelsMPU5Click(TObject *Sender)
{
  // V20TODO 504b88 (157 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CheckFonts1Click(TObject *Sender)
{
  // V20TODO 504c28 (68 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ConvertAlphaClick(TObject *Sender)
{
  // V20TODO 504dfc (794 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LED2Click(TObject *Sender)
{
  // V20TODO 505118 (71 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LEDMatrix1Click(TObject *Sender)
{
  // V20TODO 505160 (106 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RefillMouseActivate(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, int HitTest, TMouseActivate &MouseActivate)
{
  // V20TODO 5051cc (13 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ApplicationEvents1ModalBegin(TObject *Sender)
{
  // V20TODO 5051dc (95 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ApplicationEvents1ModalEnd(TObject *Sender)
{
  // V20TODO 50523c (13 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::IGTVFD1Click(TObject *Sender)
{
  // V20TODO 50524c (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BringToFront2Click(TObject *Sender)
{
  // V20TODO 5052f0 (93 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SendToBack2Click(TObject *Sender)
{
  // V20TODO 505350 (93 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ACEVideoClick(TObject *Sender)
{
  // V20TODO 5053b0 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SpriteViewer1Click(TObject *Sender)
{
  // V20TODO 505458 (13 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EpochLEDDisplayClick(TObject *Sender)
{
  // V20TODO 505468 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BarcrestPlasmaDisplay1Click(TObject *Sender)
{
  // V20TODO 505510 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BFMColourLedClick(TObject *Sender)
{
  // V20TODO 5055b8 (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PictureViewerClick(TObject *Sender)
{
  // V20TODO 50565c (144 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteAllBordersClick(TObject *Sender)
{
  // V20TODO 5056ec (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UndoClick(TObject *Sender)
{
  // V20TODO 505738 (235 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UndoAlignClick(TObject *Sender)
{
  // V20TODO 505d0c (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SwapTextClick(TObject *Sender)
{
  // V20TODO 505d28 (338 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NewLCDClickClick(TObject *Sender)
{
  // V20TODO 505e7c (169 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RGBLEDClick(TObject *Sender)
{
  // V20TODO 505f28 (45 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ClearAllLampNumbersClick(TObject *Sender)
{
  // V20TODO 505f58 (181 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMatrixMPU6LedUnit1Click(TObject *Sender)
{
  // V20TODO 506010 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixLedUnit1Click(TObject *Sender)
{
  // V20TODO 5067ac (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteAllOverlays1Click(TObject *Sender)
{
  // V20TODO 506a1c (94 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ReelLampsREEL5Click(TObject *Sender)
{
  // V20TODO 506a7c (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::JPMReelBonusReel1Click(TObject *Sender)
{
  // V20TODO 506a94 (218 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonLamp1Click(TObject *Sender)
{
  // V20TODO 506b70 (144 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ConvertButtonstoLamps1Click(TObject *Sender)
{
  // V20TODO 507134 (116 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EncodeMPU5SampleClick(TObject *Sender)
{
  // V20TODO 5071a8 (381 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EMEditor1Click(TObject *Sender)
{
  // V20TODO 507328 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Effects1Click(TObject *Sender)
{
  // V20TODO 507378 (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MAYGAYVideo1Click(TObject *Sender)
{
  // V20TODO 5073c4 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RotateClick(TObject *Sender)
{
  // V20TODO 50746c (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::WindowSizeClick(TObject *Sender)
{
  // V20TODO 507488 (203 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampMatrixAll1Click(TObject *Sender)
{
  // V20TODO 50772c (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MaygayM1FTU1Click(TObject *Sender)
{
  // V20TODO 507744 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteOffScreenCompsClick(TObject *Sender)
{
  // V20TODO 5077a8 (15 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::HideCursorTimeout(TObject *Sender)
{
  // V20TODO 5077b8 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AllButtons1Click(TObject *Sender)
{
  // V20TODO 5082ec (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Screen1Click(TObject *Sender)
{
  // V20TODO 508308 (155 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SplitROMClick(TObject *Sender)
{
  // V20TODO 5083a4 (2651 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::PrismLampClick(TObject *Sender)
{
  // V20TODO 508e14 (284 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::BitmapCopy(TObject *Sender)
{
  // V20TODO 508f30 (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FlipClick(TObject *Sender)
{
  // V20TODO 508f44 (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SpecialLampClick(TObject *Sender)
{
  // V20TODO 509c70 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::OKISoundROMeditor1Click(TObject *Sender)
{
  // V20TODO 509c88 (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormCloseQuery(TObject *Sender, bool &CanClose)
{
  // V20TODO 509cd4 (23 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ConsolidateLamps1Click(TObject *Sender)
{
  // V20TODO 50a268 (409 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Timer1Timeout(TObject *Sender)
{
  // V20TODO 50a404 (4854 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateBlendedLampClick(TObject *Sender)
{
  // V20TODO 50b71c (1190 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SendTriggerClick(TObject *Sender)
{
  // V20TODO 50bbc4 (18 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ExitWithoutSave1Click(TObject *Sender)
{
  // V20TODO 50bcb8 (41 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Timer2Timer(TObject *Sender)
{
  // V20TODO 50bce4 (80 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ReverseReelsMPS2Click(TObject *Sender)
{
  // V20TODO 50bd34 (99 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampPrismLampClick(TObject *Sender)
{
  // V20TODO 50bd98 (512 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LampLED3Click(TObject *Sender)
{
  // V20TODO 50bf98 (76 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::QuitGameClick(TObject *Sender)
{
  // V20TODO 50c52c (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LightSourceClick(TObject *Sender)
{
  // V20TODO 50c548 (163 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::HintTimerTimer(TObject *Sender)
{
  // V20TODO 50c664 (510 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LoadSoundROMs1Click(TObject *Sender)
{
  // V20TODO 50cc1c (939 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteAllShortcuts1Click(TObject *Sender)
{
  // V20TODO 50f434 (152 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FixOverlapClick(TObject *Sender)
{
  // V20TODO 50f71c (715 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize)
{
  // V20TODO 50f9e8 (146 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MoveMux2Lamps1Click(TObject *Sender)
{
  // V20TODO 50fa7c (225 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AutoPlay1Click(TObject *Sender)
{
  // V20TODO 50fb60 (13 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::HiddenFromManagerClick(TObject *Sender)
{
  // V20TODO 50fd04 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CcTalkInhibitsClick(TObject *Sender)
{
  // V20TODO 510930 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 510948 (38 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CopyImagestoBGClick(TObject *Sender)
{
  // V20TODO 510970 (367 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FullScreenStretch1Click(TObject *Sender)
{
  // V20TODO 510ae0 (20 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteUnusedBitmapsClick(TObject *Sender)
{
  // V20TODO 510af4 (562 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RebaseLampsClick(TObject *Sender)
{
  // V20TODO 511130 (171 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::AstraLEDDisplay1Click(TObject *Sender)
{
  // V20TODO 511da8 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RenumberClick(TObject *Sender)
{
  // V20TODO 511e50 (300 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UnpackBlendedLamp1Click(TObject *Sender)
{
  // V20TODO 511f7c (412 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UnpackBlendedLamps3Click(TObject *Sender)
{
  // V20TODO 512694 (402 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FlipReel1Click(TObject *Sender)
{
  // V20TODO 512878 (227 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ResizeLayouttoBackgroundImage1Click(TObject *Sender)
{
  // V20TODO 51295c (252 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::OptimiseLampsizesClick(TObject *Sender)
{
  // V20TODO 5130c8 (730 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetReelBounceClick(TObject *Sender)
{
  // V20TODO 5137ac (181 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::OriginalSizeClick(TObject *Sender)
{
  // V20TODO 513894 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::FormShow(TObject *Sender)
{
  // V20TODO 513d78 (8 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DeleteScreenClick(TObject *Sender)
{
  // V20TODO 513db4 (18 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::EditScreenTitleClick(TObject *Sender)
{
  // V20TODO 514910 (440 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::A5VideoViewer1Click(TObject *Sender)
{
  // V20TODO 514fb4 (66 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ApplicationEvents1Deactivate(TObject *Sender)
{
  // V20TODO 515548 (8 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::M1aLEDDisplay1Click(TObject *Sender)
{
  // V20TODO 515660 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetInvertedClick(TObject *Sender)
{
  // V20TODO 515708 (148 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Cropped1Click(TObject *Sender)
{
  // V20TODO 515f14 (40 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetCrop1Click(TObject *Sender)
{
  // V20TODO 515fdc (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ResetCrop1Click(TObject *Sender)
{
  // V20TODO 516040 (57 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SetNoOutline1Click(TObject *Sender)
{
  // V20TODO 516380 (155 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NoShadow1Click(TObject *Sender)
{
  // V20TODO 51641c (155 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPClient1AuthEvent(TObject * const Sender, TAuthTargetType AnAuthTarget, const UnicodeString ARealm, const UnicodeString AURL, UnicodeString &AUserName, UnicodeString &APassword, bool &AbortAuth, TAuthPersistenceType &Persistence)
{
  // V20TODO 516e18 (246 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPRequest2RequestCompleted(TObject * const Sender, IHTTPResponse * const AResponse)
{
  // V20TODO 51760c (159 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPRequest2RequestError(TObject * const Sender, const UnicodeString AError)
{
  // V20TODO 5176ac (82 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GetFile1Click(TObject *Sender)
{
  // V20TODO 517700 (196 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPRequest2ReceiveData(TObject * const Sender, __int64 AContentLength, __int64 AReadCount, bool &Abort)
{
  // V20TODO 5177c4 (7 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPRequest2NeedClientCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificateList *ACertificateList, int &AnIndex)
{
  // V20TODO 519710 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPClient1NeedClientCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificateList *ACertificateList, int &AnIndex)
{
  // V20TODO 519734 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPClient1ValidateServerCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificate &Certificate, bool &Accepted)
{
  // V20TODO 519758 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPClient1RequestCompleted(TObject * const Sender, IHTTPResponse * const AResponse)
{
  // V20TODO 51977c (460 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::NetHTTPClient1RequestError(TObject * const Sender, const UnicodeString AError)
{
  // V20TODO 519948 (139 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GetGame21Click(TObject *Sender)
{
  // V20TODO 5199d4 (196 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::GetGame31Click(TObject *Sender)
{
  // V20TODO 519a98 (196 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::UpdateCheckTimeout(TObject *Sender)
{
  // V20TODO 519b5c (308 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 519d10 (40 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 519d38 (40 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonLabelMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 519d60 (79 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonLabelMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 519db0 (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ButtonUpClick(TObject *Sender)
{
  // V20TODO 519dfc (51 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ToggleClick(TObject *Sender)
{
  // V20TODO 519e78 (88 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::Properties2Click(TObject *Sender)
{
  // V20TODO 519f18 (139 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CheckForUpdates1Click(TObject *Sender)
{
  // V20TODO 51a3e8 (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::DiscoButtonClick(TObject *Sender)
{
  // V20TODO 51bb00 (16 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateDiscoButton1Click(TObject *Sender)
{
  // V20TODO 51beb8 (16 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CoinmasterVideo1Click(TObject *Sender)
{
  // V20TODO 51c168 (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LEDRGBLED1Click(TObject *Sender)
{
  // V20TODO 51c210 (820 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::SnapShotTimerTimeout(TObject *Sender)
{
  // V20TODO 51c664 (25 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::RemoveAllMasks1Click(TObject *Sender)
{
  // V20TODO 51c990 (210 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::CreateDefaultMasks1Click(TObject *Sender)
{
  // V20TODO 51ca64 (600 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::MaskFromClick(TObject *Sender)
{
  // V20TODO 51ccbc (559 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::LEDMuxRGBLED1Click(TObject *Sender)
{
  // V20TODO 51ceec (737 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TMainForm::ClearPublished1Click(TObject *Sender)
{
  // V20TODO 51d1d0 (1 bytes)
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

void TMainForm::SetInput(int, bool, int, bool)
{
  // V20TODO
}
// 4e8330
//---------------------------------------------------------------------------

int TMainForm::ReadMouse(void)
{
  // V20TODO reads the movements from DirectInput into CursorX and CursorY
  return -1;
}
// 5bed2c
//---------------------------------------------------------------------------

int TMainForm::UpdateLayout(void)
{
  // V20TODO
  return 0;
}
// 5148e8
//---------------------------------------------------------------------------

void TMainForm::ROMError(void)
{
  // V20TODO
}
// 516918
//---------------------------------------------------------------------------

void TMainForm::Upload(AnsiString, TMemoryStream *)
{
  // V20TODO
}
// 51754c
//---------------------------------------------------------------------------
