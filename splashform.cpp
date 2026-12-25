//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "splashform.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "CustomPanel"
#pragma link "GR32_Image"
#pragma resource "*.dfm"
TSplashScreen *SplashScreen;
//---------------------------------------------------------------------------
__fastcall TSplashScreen::TSplashScreen(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TSplashScreen::FormDestroy(TObject *Sender)
{
  // V20TODO 6190f4 (19 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TSplashScreen::Step(int nbr)
{
  Position += nbr;
  if ( Position > Max )
    Position = Max;
  Bar1->Bitmap->FillRect(0, 0, Bar1->Bitmap->Width * Position / Max, Bar1->Bitmap->Height, 0xff00ff00);
  Update();
}
// 61904c
//---------------------------------------------------------------------------
void __fastcall TSplashScreen::SetPercent(int percent)
{
  Bar1->Bitmap->FillRect(0, 0, Bar1->Bitmap->Width * percent / 100, Bar1->Bitmap->Height, 0xff00ff00);
  Update();
}
// 6190a8
//---------------------------------------------------------------------------
void __fastcall TSplashScreen::StartManager(void)
{
  // V20TODO 539e84(ManagerForm)
}
// 619108
//---------------------------------------------------------------------------
