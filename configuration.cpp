//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "configuration.h"
#include "shared.h"
#include "sample.h"
#include "systembase.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "zonzoff"
#pragma link "zPanel"
#pragma resource "*.dfm"

TConfig *Config;
extern TSystem *Fruit;

//---------------------------------------------------------------------------
__fastcall TConfig::TConfig(TComponent* Owner)
    : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ReelsClick(TObject *Sender)
{
  Reel_Type = Reels->ItemIndex;
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ProgramTypeClick(TObject *Sender)
{
  Program_Type = ProgramType->ItemIndex;
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PayoutClick(TObject *Sender)
{
  Hopper_Type = Payout->ItemIndex;    
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ExtenderClick(TObject *Sender)
{
  Extender_Type = Extender->ItemIndex;    
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SegmentDisplayClick(TObject *Sender)
{
  LED_Type = SegmentDisplay->ItemIndex;
  if ( LED_Type > 1 && !loading )
    LED_Type += 2;
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Dip1Click(TObject *Sender)
{
  if ( ((TzcLightOnOff *)Sender)->SwitchOn )
    DIP1 |= ((TzcLightOnOff *)Sender)->Tag;
  else
    DIP1 &= ~((TzcLightOnOff *)Sender)->Tag;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Dip2Click(TObject *Sender)
{
  if ( ((TzcLightOnOff *)Sender)->SwitchOn )
    DIP2 |= ((TzcLightOnOff *)Sender)->Tag;
  else
    DIP2 &= ~((TzcLightOnOff *)Sender)->Tag;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SetDip1(Byte value)
{
  if ( value & 128 )
    Dip10->SwitchOn = true;
  else
    Dip10->SwitchOn = false;

  if ( value & 64 )
    Dip11->SwitchOn = true;
  else
    Dip11->SwitchOn = false;

  if ( value & 32 )
    Dip12->SwitchOn = true;
  else
    Dip12->SwitchOn = false;

  if ( value & 16 )
    Dip13->SwitchOn = true;
  else
    Dip13->SwitchOn = false;

  if ( value & 8 )
    Dip14->SwitchOn = true;
  else
    Dip14->SwitchOn = false;

  if ( value & 4 )
    Dip15->SwitchOn = true;
  else
    Dip15->SwitchOn = false;

  if ( value & 2 )
    Dip16->SwitchOn = true;
  else
    Dip16->SwitchOn = false;

  if ( value & 1 )
    Dip17->SwitchOn = true;
  else
    Dip17->SwitchOn = false;

}
//---------------------------------------------------------------------------

void __fastcall TConfig::SetDip2(Byte value)
{
  if ( value & 128 )
    Dip20->SwitchOn = true;
  else
    Dip20->SwitchOn = false;

  if ( value & 64 )
    Dip21->SwitchOn = true;
  else
    Dip21->SwitchOn = false;

  if ( value & 32 )
    Dip22->SwitchOn = true;
  else
    Dip22->SwitchOn = false;

  if ( value & 16 )
    Dip23->SwitchOn = true;
  else
    Dip23->SwitchOn = false;

  if ( value & 8 )
    Dip24->SwitchOn = true;
  else
    Dip24->SwitchOn = false;

  if ( value & 4 )
    Dip25->SwitchOn = true;
  else
    Dip25->SwitchOn = false;

  if ( value & 2 )
    Dip26->SwitchOn = true;
  else
    Dip26->SwitchOn = false;

  if ( value & 1 )
    Dip27->SwitchOn = true;
  else
    Dip27->SwitchOn = false;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SetDip3(Byte value)
{
  if ( value & 8 )
    Dip33->SwitchOn = true;
  else
    Dip33->SwitchOn = false;

  if ( value & 4 )
    Dip32->SwitchOn = true;
  else
    Dip32->SwitchOn = false;

  if ( value & 2 )
    Dip31->SwitchOn = true;
  else
    Dip31->SwitchOn = false;

  if ( value & 1 )
    Dip30->SwitchOn = true;
  else
    Dip30->SwitchOn = false;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::StakeKeyChange(TObject *Sender)
{
Byte Value;

  switch ( Stake = StakeKey->ItemIndex ) {
    case 0:
    case 1:
      Value = 0;
      break;
    case 2:
      Value = 1;
      break;
    case 3:
      Value = 2;
      break;
    case 4:
      Value = 3;
      break;
    case 5:
      Value = 4;
      break;
  }
  STkey = Value;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::JackpotKeyChange(TObject *Sender)
{
Byte Value;

  switch ( Jackpot = JackpotKey->ItemIndex ) {
    case 0:
      Value = 0;
      break;
    case 1:
      Value = 8;
      break;
    case 2:
      Value = 6;
      break;
    case 3:
      Value = 5;
      break;
    case 4:
      Value = 7;
      break;
    case 5:
      Value = 9;
      break;
    case 6:
      Value = 10;
      break;
  }
  JPkey = Value;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PercentKeyChange(TObject *Sender)
{
  Percent = PercentKey->ItemIndex;
  PCkey = PercentKey->ItemIndex;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TDelayChange(TObject *Sender)
{
  Speed = StrToIntDef(TDelay->Text,0);
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TotalInChange(TObject *Sender)
{
Byte item;
Byte type;
Byte mult;
Byte multiplier[5] = { 1, 2, 4, 5, 10};

  for ( item = 0; item < 10; item++ ) {
    TotalInMeterMult[item] = 0;
    TotalInTriacMult[item] = 0;
    TotalInSECMult[item] = 0;
  }

  if ( CashInSource->ItemIndex != -1 &&
       CashInMult->ItemIndex != -1 ) {
    item = CashInSource->ItemIndex % 10;
    type = CashInSource->ItemIndex / 10;
    mult = multiplier[CashInMult->ItemIndex];

    switch ( type ) {
      case 0:
        TotalInMeterMult[item] = mult;
        break;
      case 1:
        TotalInTriacMult[item] = mult;
        break;
      case 2:
        TotalInSECMult[item] = mult;
        break;
    }
  }

  if ( TokenInSource->ItemIndex != -1 &&
       TokenInMult->ItemIndex != -1 ) {

    item = TokenInSource->ItemIndex % 10;
    type = TokenInSource->ItemIndex / 10;
    mult = multiplier[TokenInMult->ItemIndex];

    switch ( type ) {
      case 0:
        TotalInMeterMult[item] = mult;
        break;
      case 1:
        TotalInTriacMult[item] = mult;
        break;
      case 2:
        TotalInSECMult[item] = mult;
        break;
    }
  }
  if ( CashInSource2->ItemIndex != -1 &&
       CashInMult2->ItemIndex != -1 ) {

    item = CashInSource2->ItemIndex % 10;
    type = CashInSource2->ItemIndex / 10;
    mult = multiplier[CashInMult2->ItemIndex];

    switch ( type ) {
      case 0:
        TotalInMeterMult[item] = mult;
        break;
      case 1:
        TotalInTriacMult[item] = mult;
        break;
      case 2:
        TotalInSECMult[item] = mult;
        break;
    }
  }
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TotalOutChange(TObject *Sender)
{
Byte item;
Byte type;
Byte mult;
Byte multiplier[5] = { 1, 2, 4, 5, 10 };

  for ( item = 0; item < 10; item++ ) {
    TotalOutMeterMult[item] = 0;
    TotalOutTriacMult[item] = 0;
    TotalOutSECMult[item] = 0;
  }

  if ( CashOutSource->ItemIndex != -1 &&
       CashOutMult->ItemIndex != -1 ) {
    item = CashOutSource->ItemIndex % 10;
    type = CashOutSource->ItemIndex / 10;
    mult = multiplier[CashOutMult->ItemIndex];

    switch ( type ) {
      case 0:
        TotalOutMeterMult[item] = mult;
        break;
      case 1:
        TotalOutTriacMult[item] = mult;
        break;
      case 2:
        TotalOutSECMult[item] = mult;
        break;
    }
  }
  if ( TokenOutSource->ItemIndex != -1 &&
       TokenOutMult->ItemIndex != -1 ) {
    item = TokenOutSource->ItemIndex % 10;
    type = TokenOutSource->ItemIndex / 10;
    mult = multiplier[TokenOutMult->ItemIndex];

    switch ( type ) {
      case 0:
        TotalOutMeterMult[item] = mult;
        break;
      case 1:
        TotalOutTriacMult[item] = mult;
        break;
      case 2:
        TotalOutSECMult[item] = mult;
        break;
    }
  }
  if ( CashOutSource2->ItemIndex != -1 &&
       CashOutMult2->ItemIndex != -1 ) {
    item = CashOutSource2->ItemIndex % 10;
    type = CashOutSource2->ItemIndex / 10;
    mult = multiplier[CashOutMult2->ItemIndex];

    switch ( type ) {
      case 0:
        TotalOutMeterMult[item] = mult;
        break;
      case 1:
        TotalOutTriacMult[item] = mult;
        break;
      case 2:
        TotalOutSECMult[item] = mult;
        break;
    }
  }
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PercentageChange(TObject *Sender)
{
  Percentage = StrToIntDef(TPercentage->Text,0);
  UpdateMeters();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::UpdateMeters(void)
{
int count;
int itemIn, itemOut;
int offset;
int mult;

  for ( count = 0, itemIn = 0, itemOut = 0; count < 10; count++ ) {
    mult = -1;
    if ( TotalInMeterMult[count] > 0 ) {
      offset = 0;
      mult = GetMultiplier( TotalInMeterMult[count]);
    } else if ( TotalInTriacMult[count] > 0 ) {
      offset = 10;
      mult = GetMultiplier( TotalInTriacMult[count]);
    } else if ( TotalInSECMult[count] > 0 ) {
      offset = 20;
      mult = GetMultiplier( TotalInSECMult[count]);
    }
    if ( mult >= 0 ) {
      switch ( itemIn) {
        case 0:
          CashInSource->ItemIndex = offset + count;
          CashInMult->ItemIndex = mult;
          itemIn++;
          break;
        case 1:
          TokenInSource->ItemIndex = offset + count;
          TokenInMult->ItemIndex = mult;
          itemIn++;
          break;
        case 2:
          CashInSource2->ItemIndex = offset + count;
          CashInMult2->ItemIndex = mult;
          itemIn++;
          break;
      }
    }
    mult = -1;
    if ( TotalOutMeterMult[count] > 0 ) {
      offset = 0;
      mult = GetMultiplier( TotalOutMeterMult[count]);
    } else if ( TotalOutTriacMult[count] > 0 ) {
      offset = 10;
      mult = GetMultiplier( TotalOutTriacMult[count]);
    } else if ( TotalOutSECMult[count] > 0 ) {
      offset = 20;
      mult = GetMultiplier( TotalOutSECMult[count]);
    }
    if ( mult >= 0 ) {
      switch ( itemOut ) {
        case 0:
          CashOutSource->ItemIndex = offset + count;
          CashOutMult->ItemIndex = mult;
          itemOut++;
          break;
        case 1:
          TokenOutSource->ItemIndex = offset + count;
          TokenOutMult->ItemIndex = mult;
          itemOut++;
          break;
        case 2:
          CashOutSource2->ItemIndex = offset + count;
          CashOutMult2->ItemIndex = mult;
          itemOut++;
          break;
      }
    }
  }
}
//---------------------------------------------------------------------------

int __fastcall TConfig::GetMultiplier(int mult)
{
int value;

  switch ( mult ) {
    case 1:
      value = 0;
      break;
    case 2:
      value = 1;
      break;
    case 4:
      value = 2;
      break;
    case 5:
      value = 3;
      break;
    case 10:
      value = 4;
      break;
    default:
      value = -1;
  }
  return value;
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TGameNameChange(TObject *Sender)
{
  strcpy(GameName,TGameName->Text.c_str());
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::MeterDisplayClick(TObject *Sender)
{
  UpdateMeters();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::SndClick(TObject *Sender)
{
  LayoutChanged();
  Sound_Type = Snd->ItemIndex;
//  ChangeVolume();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::VolumeClick(TObject *Sender)
{
  Volume_Type = Volume->ItemIndex;
//  ChangeVolume();
}
//---------------------------------------------------------------------------


void __fastcall TConfig::TGameVersionKeyPress(TObject *Sender,
      System::WideChar &Key)
{
  if ( Key == ' ' )
    Key = 0;
}
//---------------------------------------------------------------------------


void __fastcall TConfig::MeterChange(TObject *Sender)
{
int value;

    value = ((TEdit *)Sender)->Text.ToIntDef(0);
    if ( Sender == InMeter )
      TotalIn = value;
    else if ( Sender == OutMeter )
      TotalOut = value;
    else
      Percentage = value;

    UpdateMeters();

}
//---------------------------------------------------------------------------

void __fastcall TConfig::FormShow(TObject *Sender)
{
  SelectChange(NULL);
  InMeter->Text = IntToStr(TotalIn);
  OutMeter->Text = IntToStr(TotalOut);
}
//---------------------------------------------------------------------------


void __fastcall TConfig::TGameVersionChange(TObject *Sender)
{
  strcpy(GameVersion, TGameVersion->Text.c_str());
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::SenseChange(TObject *Sender)
{
int value;

  value = ((TEdit *)Sender)->Text.ToIntDef(-1);
  if ( value > 31 )
    value = -1;
  if ( value != -1 )
    value = value << 8;
  if ( Sender == TMeterSense )
    MeterSense = value;
  else
    TriacSense = value;

}
//---------------------------------------------------------------------------

void __fastcall TConfig::ChrAddressChange(TObject *Sender)
{
  CharAddr = StrToHex(ChrAddress->Text.c_str());
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::CharTypeClick(TObject *Sender)
{
  Char_Type = CharType->ItemIndex;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::ResetClick(TObject *Sender)
{
  if ( Fruit != NULL )
    Fruit->state = 5;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::RamclearClick(TObject *Sender)
{
  if ( Fruit ) {
    if ( Application->MessageBox("Are you sure ?",
                                 "Confirm Clear Ram",
                                 MB_OKCANCEL | MB_ICONQUESTION) == ID_OK ) {
      STotalIn = 0;
      STotalOut = 0;
      TotalIn = 0;
      TotalOut = 0;
      UpdateMeters();
      InMeter->Text = "0";
      OutMeter->Text = "0";
      if ( Fruit != NULL ) {
        Fruit->state = 4;
        Fruit->ClearRAM();
        Fruit->state = 5;
      }
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TReelLampXChange(TObject *Sender)
{
  ReelLampX = TReelLampX->Text.ToIntDef(0);
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TReelLampYChange(TObject *Sender)
{
  ReelLampY = TReelLampY->Text.ToIntDef(0);
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::MaskChange(TObject *Sender)
{
int value;

  value = StrToHex(((TEdit *)Sender)->Text.c_str());
  if ( Sender == TMeterMask )
    MeterMask = value;
  else
    TriacMask = value;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::LVDClick(TObject *Sender)
{
  LVD_Type = LVD->ItemIndex;
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ResetSettings(void)
{
  TDelay->Text = "0";
  StakeKey->ItemIndex = 0;
  JackpotKey->ItemIndex = 0;
  PercentKey->ItemIndex = 0;
  Volume->ItemIndex = 0;
  LVD->ItemIndex = 0;
  StakeKey->Enabled = false;
  JackpotKey->Enabled = false;
  PercentKey->Enabled = false;
  TGameName->Text = "";
  TGameVersion->Text = "";
  TPercentage->Text = "";
  CashInSource->ItemIndex = -1;
  CashInMult->ItemIndex = -1;
  TokenInSource->ItemIndex = -1;
  TokenInMult->ItemIndex = -1;
  CashOutSource->ItemIndex = -1;
  CashOutMult->ItemIndex = -1;
  TokenOutSource->ItemIndex = -1;
  TokenOutMult->ItemIndex = -1;
  Extender->ItemIndex = 0;
  Reels->ItemIndex = 0;
  SegmentDisplay->ItemIndex = 0;
  Payout->ItemIndex = 0;
  Volume->ItemIndex = 0;
  CharType->ItemIndex = 0;
  ProgramType->ItemIndex = 0;
  Snd->ItemIndex = 0;
  TotalInChange(NULL);
  TotalOutChange(NULL);
  ChrAddress->Text = "";
  TMeterSense->Text = "";
  TTriacSense->Text = "";
  TMeterMask->Text = "FF";
  TTriacMask->Text = "FF";
  TReelLampX->Text = "0";
  TReelLampY->Text = "0";
  SetDip1(0);
  SetDip2(0);
  TwoLines->Checked = false;
  Aux2inv->Checked = false;
  TDoorInvert->Checked = false;
  THopper1->Checked = false;
  THopper2->Checked = false;
  SampleRate->Text = "16000";
  J2->ItemIndex = 0;
  Aux->ItemIndex = 0;
  Channels->ItemIndex = 0;
}
//---------------------------------------------------------------------------


void __fastcall TConfig::SelectChange(TObject *Sender)
{
int i;

  for ( i = 0; i < Select->ControlCount; i++ )
    Select->Controls[i]->Visible = false;

  switch ( Select->TabIndex ) {
    case 0: // MPU3
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      CharacterAddr->Left = 16;
      CharacterAddr->Top = 344;
      CharacterAddr->Visible = true;
      Meters->Left = 16;
      Meters->Top = 224;
      Meters->Visible = true;
      PayoutSense->Left = 320;
      PayoutSense->Top = 32;
      PayoutSense->Visible = true;
      Aux->Visible = true;
      break;
    case 1: // MPU4
      Reels->Visible = true;
      Snd->Visible = true;
      ProgramType->Visible = true;
      DIPSwitch1->Left = 264;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 264;
      DIPSwitch2->Visible = true;
      Volume->Visible = true;
      Payout->Visible = true;
      Extender->Visible = true;
      LVD->Visible = true;
      CharType->Visible = true;
      ReelLamps->Visible = true;
      StakePrize->Left = 264;
      StakePrize->Top = 224;
      StakePrize->Visible = true;
      Misc->Visible = true;
      SegmentDisplay->Visible = true;
      Freq->Visible = true;
      Meters->Left = 136;
      Meters->Top = 304;
      Meters->Visible = true;
      break;
    case 2: // MPU5
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      StakePrize->Left = 16;
      StakePrize->Top = 224;
      StakePrize->Visible = true;
      J2->Visible = true;
      THopperMPU5->Visible = true;
      Meters->Left = 16;
      Meters->Top = 304;
      Meters->Visible = true;
      CoinMech->Left = 200;
      CoinMech->Top = 224;
      CoinMech->Visible = true;
      TSECFitted->Left = 320;
      TSECFitted->Top = 110;
      TSECFitted->Visible = true;
      CharacterAddr->Left = 320;
      CharacterAddr->Top = 170;
      CharacterAddr->Visible = true;
      break;
    case 3: // IMPACT
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      StakePrize->Left = 16;
      StakePrize->Top = 128;
      StakePrize->Visible = true;
      Meters->Left = 16;
      Meters->Top = 290;
      Meters->Visible = true;
      THoppers->Left = 16;
      THoppers->Top = 208;
      THoppers->Visible = true;
      CoinMech->Left = 112;
      CoinMech->Top = 208;
      CoinMech->Visible = true;
      break;
    case 4: // M1A/B
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      StakePrize->Left = 16;
      StakePrize->Top = 224;
      StakePrize->Visible = true;
      Meters->Left = 16;
      Meters->Top = 304;
      Meters->Visible = true;
      CoinMech->Left = 200;
      CoinMech->Top = 224;
      CoinMech->Visible = true;
      Switches->Top = 32;
      Switches->Left = 320;
      Switches->Visible = true;
      break;
    case 5: // MPS2
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      THoppers->Left = 16;
      THoppers->Top = 128;
      THoppers->Visible = true;
      RotarySwitch->Left = 16;
      RotarySwitch->Top = 208;
      RotarySwitch->Visible = true;
      break;
    case 6: // SYS1
      break;
    case 7: // SCORPION II
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      CharacterAddr->Left = 16;
      CharacterAddr->Top = 344;
      Meters->Left = 16;
      Meters->Top = 224;
      Meters->Visible = true;
      break;
    case 8: // SCORPION IV
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      CharacterAddr->Left = 16;
      CharacterAddr->Top = 344;
      StakePrize->Left = 320;
      StakePrize->Top = 32;
      StakePrize->Visible = true;
      Meters->Left = 16;
      Meters->Top = 224;
      Meters->Visible = true;
      TSECFitted->Left = 16;
      TSECFitted->Top = 344;
      TSECFitted->Visible = true;
      Switches->Top = 344;
      Switches->Left = 112;
      Switches->Visible = true;
      THoppers->Left = 216;
      THoppers->Top = 344;
      THoppers->Visible = true;
      Channels->Top = 344;
      Channels->Left = 312;
      Channels->Visible = true;
      break;
    case JPM_SYS80:
      DIPSwitch1->Left = 16;
      DIPSwitch1->Visible = true;
      DIPSwitch2->Left = 16;
      DIPSwitch2->Visible = true;
      DIPSwitch3->Left = 16;
      DIPSwitch3->Visible = true;
      Meters->Left = 16;
      Meters->Top = 320;
      Meters->Visible = true;
      RotarySwitch->Left = 204;
      RotarySwitch->Top = 224;
      RotarySwitch->Visible = true;
      IOMapping->Visible = True;
      IOMapping->Top = 32;
      IOMapping->Left = 326;
  }
}
//---------------------------------------------------------------------------

void __fastcall TConfig::HopperClick(TObject *Sender)
{
Byte mask;

   LayoutChanged();
   if ( Sender == THopper1 )
     mask = 0x40;
   else
     mask = 0x10;
   if ( ((TCheckBox *)Sender)->Checked )
     Hoppers &= ~mask;
   else
     Hoppers |= mask;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::CoinMechClick(TObject *Sender)
{
   LayoutChanged();
   MechType = CoinMech->ItemIndex;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TDoorInvertClick(TObject *Sender)
{
  DoorInvert = TDoorInvert->Checked ? 128 : 0;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TwoLinesClick(TObject *Sender)
{
  ReelLamp2 = TwoLines->Checked ? 1 : 0;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::SampleRateChange(TObject *Sender)
{
   LayoutChanged();
   SampleFreq = SampleRate->Text.ToIntDef(16000);
}
//---------------------------------------------------------------------------

void __fastcall TConfig::SwitchChange(TObject *Sender)
{
int value = ((TEdit *)Sender)->Text.ToIntDef(255);

  if ( Sender == Door )
    DoorSwitch = value;
  else
    CashSwitch = value;
  LayoutChanged();
}
//---------------------------------------------------------------------------
void __fastcall TConfig::J2Click(TObject *Sender)
{
   LayoutChanged();
   IRQType = J2->ItemIndex;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::THopperMPU5Click(TObject *Sender)
{
   LayoutChanged();
   HopperMPU5 = THopperMPU5->ItemIndex;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TSECFittedClick(TObject *Sender)
{
  SECFitted = TSECFitted->ItemIndex ? true : false;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::AuxClick(TObject *Sender)
{
  MPU3_AUX = Aux->ItemIndex;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::Delay2Change(TObject *Sender)
{
  Speed2 = StrToIntDef(Delay2->Text,0);
}
//---------------------------------------------------------------------------

void __fastcall TConfig::ChannelsClick(TObject *Sender)
{
  Stereo = Channels->ItemIndex ? 0 : 1;
  Sound->SetStereo(Stereo);
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::UpDown1Click(TObject *Sender, TUDBtnType Button)
{
  RotaryMPS2 = UpDown1->Position;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::AuxinvClick(TObject *Sender)
{
  if ( Aux1inv->Checked )
    Auxinvert |= 2;
  else
    Auxinvert &= ~2;
  if ( Aux2inv->Checked )
    Auxinvert |= 1;
  else
    Auxinvert &= ~1;
  LayoutChanged();
}
//---------------------------------------------------------------------------

void __fastcall TConfig::Dip3Click(TObject *Sender)
{
  if ( ((TzcLightOnOff *)Sender)->SwitchOn )
    DIP3 |= ((TzcLightOnOff *)Sender)->Tag;
  else
    DIP3 &= ~((TzcLightOnOff *)Sender)->Tag;
}
//---------------------------------------------------------------------------

void __fastcall TConfig::PortChange(TObject *Sender)
{
  int port = Port->Text.ToIntDef(0);
  if ( port && port < 512) {
    Value->Text = IntToStr(sys80io[port].value);
    switch ( sys80io[port].type ) {
      case S80_UNUSED:
        unused->Checked = true;
        Value->Enabled = false;
        break;
      case S80_LAMP:
        lamp->Checked = true;
        Value->Enabled = false;
        break;
      case S80_METER:
        meter->Checked = true;
        Value->Enabled = true;
        break;
      case S80_TRIAC:
        triac->Checked = true;
        Value->Enabled = true;
        break;
      case S80_SEG:
        ledseg->Checked = true;
        Value->Enabled = true;
        break;
      case S80_BCD:
        ledbcd->Checked = true;
        Value->Enabled = true;
        break;
      case S80_SEG_DIGIT:
        ledsegdigit->Checked = true;
        Value->Enabled = true;
        break;
      case S80_BCD_DIGIT:
        ledbcddigit->Checked = true;
        Value->Enabled = true;
        break;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TConfig::TypeClick(TObject *Sender)
{
  int port = Port->Text.ToIntDef(0);
  if ( port && port < 512 ) {
    int value = Value->Text.ToIntDef(0);
    switch ( ((TRadioButton *)Sender)->Tag ) {
      case S80_UNUSED:
        sys80io[port].type = S80_UNUSED;
        Value->Enabled = false;
        break;
      case S80_LAMP:
        sys80io[port].type = S80_LAMP;
        Value->Enabled = false;
        break;
      case S80_METER:
        sys80io[port].type = S80_METER;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
      case S80_TRIAC:
        sys80io[port].type = S80_TRIAC;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
      case S80_SEG:
        sys80io[port].type = S80_SEG;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
      case S80_BCD:
        sys80io[port].type = S80_BCD;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
      case S80_SEG_DIGIT:
        sys80io[port].type = S80_SEG_DIGIT;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
      case S80_BCD_DIGIT:
        sys80io[port].type = S80_BCD_DIGIT;
        sys80io[port].value = value;
        Value->Enabled = true;
        break;
    }
    LayoutChanged();
  }
}
//---------------------------------------------------------------------------

void __fastcall TConfig::ValueChange(TObject *Sender)
{
  int port = Port->Text.ToIntDef(0);
  if ( port && port < 512) {
    sys80io[port].value = Value->Text.ToIntDef(0);
    LayoutChanged();
  }
}
//---------------------------------------------------------------------------


void __fastcall TConfig::ResetAllClick(TObject *Sender)
{
int count;

  for ( count = 0; count < 512; count++ ) {
    sys80io[count].type = S80_LAMP;
    sys80io[count].value = 0;
  }
  PortChange(NULL);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TConfig::DataPakClick(TObject *Sender)
{
  // V20TODO 422d1c (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SegmentDisplayTypeClick(TObject *Sender)
{
  // V20TODO 422d7c (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::sys5soundClick(TObject *Sender)
{
  // V20TODO 426610 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MPU4TypeClick(TObject *Sender)
{
  // V20TODO 426b9c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ShortNameChange(TObject *Sender)
{
  // V20TODO 427a18 (170 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ReelBoardClick(TObject *Sender)
{
  // V20TODO 427ac4 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::NoteAccClick(TObject *Sender)
{
  // V20TODO 427af4 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::EpochHopClick(TObject *Sender)
{
  // V20TODO 427b14 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MUX5EClick(TObject *Sender)
{
  // V20TODO 427b34 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Sys1ReelTypeClick(TObject *Sender)
{
  // V20TODO 427b54 (82 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::S4LEDSClick(TObject *Sender)
{
  // V20TODO 427ba8 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PagingClick(TObject *Sender)
{
  // V20TODO 427bc8 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::RotaryCtlClick(TObject *Sender)
{
  // V20TODO 427bec (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AceExtenderClick(TObject *Sender)
{
  // V20TODO 427c64 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::DIPLabelClick(TObject *Sender)
{
  // V20TODO 427c84 (825 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::DIPClearAllClick(TObject *Sender)
{
  // V20TODO 428150 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SetAllDips(TObject *Sender)
{
  // V20TODO 428158 (22 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PICTypeClick(TObject *Sender)
{
  // V20TODO 42858c (69 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PICChange(TObject *Sender)
{
  // V20TODO 4285d4 (181 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AutoLampTestClick(TObject *Sender)
{
  // V20TODO 42868c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::WIPBoxClick(TObject *Sender)
{
  // V20TODO 4286ac (347 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::RNGClick(TObject *Sender)
{
  // V20TODO 42892c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ProconnTypeClick(TObject *Sender)
{
  // V20TODO 42894c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Palette_TypeClick(TObject *Sender)
{
  // V20TODO 42896c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::xramClick(TObject *Sender)
{
  // V20TODO 42898c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::CopyAll1Click(TObject *Sender)
{
  // V20TODO 4289ac (137 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PasteAll1Click(TObject *Sender)
{
  // V20TODO 428a38 (131 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ReelClick(TObject *Sender)
{
  // V20TODO 428abc (195 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Old1Click(TObject *Sender)
{
  // V20TODO 428b80 (452 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Reel2Click(TObject *Sender)
{
  // V20TODO 428f4c (195 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Old2Click(TObject *Sender)
{
  // V20TODO 429010 (440 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PCKeyLocClick(TObject *Sender)
{
  // V20TODO 4291c8 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::EncryptionClick(TObject *Sender)
{
  // V20TODO 4291e8 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SampledSoundClick(TObject *Sender)
{
  // V20TODO 42920c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BFMPicTypeChange(TObject *Sender)
{
  // V20TODO 42922c (59 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MPU2TriacChange(TObject *Sender)
{
  // V20TODO 429268 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SetReelsClick(TObject *Sender)
{
  // V20TODO 42b6ac (143 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MPS2SpecificClick(TObject *Sender)
{
  // V20TODO 42928c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TrustedClick(TObject *Sender)
{
  // V20TODO 4292ac (55 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::DESClick(TObject *Sender)
{
  // V20TODO 429360 (66 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBNVRamClick(TObject *Sender)
{
  // V20TODO 429500 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBReelTypeClick(TObject *Sender)
{
  // V20TODO 429520 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ECoinLEDClick(TObject *Sender)
{
  // V20TODO 429540 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::PitchSliderChange(TObject *Sender)
{
  // V20TODO 429560 (48 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBSoundTypeClick(TObject *Sender)
{
  // V20TODO 429590 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TriacEffectChange(TObject *Sender)
{
  // V20TODO 4295b0 (96 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TriacEffectClearClick(TObject *Sender)
{
  // V20TODO 4297b0 (72 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::IOTypeChange(TObject *Sender)
{
  // V20TODO 4297f8 (1284 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 42a20c (134 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 42a294 (57 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MeterEffectChange(TObject *Sender)
{
  // V20TODO 42a470 (106 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MeterEffectClearClick(TObject *Sender)
{
  // V20TODO 42a4dc (72 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ccTalkEnClick(TObject *Sender)
{
  // V20TODO 42a524 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MachineIDClick(TObject *Sender)
{
  // V20TODO 42a544 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MPU4AlphaClick(TObject *Sender)
{
  // V20TODO 42a564 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SoundsClick(TObject *Sender)
{
  // V20TODO 42b688 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ProconnDisplayClick(TObject *Sender)
{
  // V20TODO 42b73c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MouseButtonChange(TObject *Sender)
{
  // V20TODO 42b75c (152 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::NoCursorClick(TObject *Sender)
{
  // V20TODO 42b7f4 (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBMotorTypeClick(TObject *Sender)
{
  // V20TODO 42b828 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBRelayTypeClick(TObject *Sender)
{
  // V20TODO 42b848 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BBTestRunTypeClick(TObject *Sender)
{
  // V20TODO 42b868 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::FPGATypeClick(TObject *Sender)
{
  // V20TODO 42b888 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::IOTypeClick(TObject *Sender)
{
  // V20TODO 42b8a8 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::A1HopperTypeClick(TObject *Sender)
{
  // V20TODO 42b8c8 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ID_DetectClick(TObject *Sender)
{
  // V20TODO 42b8e8 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MODTypeClick(TObject *Sender)
{
  // V20TODO 42b908 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::EditKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
  // V20TODO 42b928 (174 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ShortcutKeyPress(TObject *Sender, System::WideChar &Key)
{
  // V20TODO 42b9d8 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MAXI_ReelTypeClick(TObject *Sender)
{
  // V20TODO 42b9e0 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::NetIdChange(TObject *Sender)
{
  // V20TODO 42ba00 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SYS1StepperClick(TObject *Sender)
{
  // V20TODO 42ba24 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ECoinMotorChange(TObject *Sender)
{
  // V20TODO 42ba44 (138 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ECoinOptoChange(TObject *Sender)
{
  // V20TODO 42bad0 (138 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SpaceDongleTypeClick(TObject *Sender)
{
  // V20TODO 42bb5c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Reel1JClick(TObject *Sender)
{
  // V20TODO 42bb7c (310 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Reel2JClick(TObject *Sender)
{
  // V20TODO 42bcb4 (310 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AddEffectsClick(TObject *Sender)
{
  // V20TODO 42bdec (223 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AstraDMClick(TObject *Sender)
{
  // V20TODO 42becc (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::VolumeControlClick(TObject *Sender)
{
  // V20TODO 42beec (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::CabinetTypeClick(TObject *Sender)
{
  // V20TODO 42bf0c (65 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Hop1TypeChange(TObject *Sender)
{
  // V20TODO 42bf50 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Hop2TypeChange(TObject *Sender)
{
  // V20TODO 42bf74 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::CoinSetTypeChange(TObject *Sender)
{
  // V20TODO 42bf98 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::NoteSetTypeChange(TObject *Sender)
{
  // V20TODO 42bfbc (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SerialMechTypeChange(TObject *Sender)
{
  // V20TODO 42bfe0 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::BillMechTypeChange(TObject *Sender)
{
  // V20TODO 42c004 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ConfigButtonClick(TObject *Sender)
{
  // V20TODO 42c028 (267 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ResetKeysClick(TObject *Sender)
{
  // V20TODO 42c134 (28 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ShowTimeClick(TObject *Sender)
{
  // V20TODO 42c150 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ClockClick(TObject *Sender)
{
  // V20TODO 42c170 (24 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::DisplayIntensityChange(TObject *Sender)
{
  // V20TODO 42c188 (19 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestDisplaysClick(TObject *Sender)
{
  // V20TODO 42c19c (34 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestInputsClick(TObject *Sender)
{
  // V20TODO 42c1c0 (34 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AddEntryClick(TObject *Sender)
{
  // V20TODO 42c1e4 (443 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::DeleteEntryClick(TObject *Sender)
{
  // V20TODO 42c3a0 (361 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::OutputChange(TObject *Sender)
{
  // V20TODO 42c50c (523 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AssignmentsSelectItem(TObject *Sender, TListItem *Item, bool Selected)
{
  // V20TODO 42c73c (654 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ReplaceEntryClick(TObject *Sender)
{
  // V20TODO 42c9cc (207 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ShortcutChange(TObject *Sender)
{
  // V20TODO 42ca9c (117 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ShortcutClearClick(TObject *Sender)
{
  // V20TODO 42cb14 (68 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::NumberChange(TObject *Sender)
{
  // V20TODO 42cea4 (151 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestHopperClick(TObject *Sender)
{
  // V20TODO 42d048 (90 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::TestSelectedMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 42d0a4 (109 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::LabelChange(TObject *Sender)
{
  // V20TODO 42d114 (144 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SaveTemplateClick(TObject *Sender)
{
  // V20TODO 42d3d4 (343 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::LoadTemplateClick(TObject *Sender)
{
  // V20TODO 42d52c (161 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
  // V20TODO 42d5d0 (54 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::AstraR5OptosClick(TObject *Sender)
{
  // V20TODO 42d608 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::S4SerialPortClick(TObject *Sender)
{
  // V20TODO 42d628 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Adder5ScreenClick(TObject *Sender)
{
  // V20TODO 42d648 (324 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::VideoLevelChange(TObject *Sender)
{
  // V20TODO 42d78c (149 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::SYS85IrqClick(TObject *Sender)
{
  // V20TODO 42d824 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::Sys5CoinIfClick(TObject *Sender)
{
  // V20TODO 42d844 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::oki_rateChange(TObject *Sender)
{
  // V20TODO 42d864 (162 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::OKIClockResetClick(TObject *Sender)
{
  // V20TODO 42d908 (111 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::S5AlphaClick(TObject *Sender)
{
  // V20TODO 42d978 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::ReelsmoothingClick(TObject *Sender)
{
  // V20TODO 42d9dc (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::FormDestroy(TObject *Sender)
{
  // V20TODO 42d9fc (57 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::MPU5RamsizeClick(TObject *Sender)
{
  // V20TODO 42da38 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::GameTagsChange(TObject *Sender)
{
  // V20TODO 42da58 (183 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TConfig::M1ADongleClick(TObject *Sender)
{
  // V20TODO 42db10 (31 bytes)
}
//---------------------------------------------------------------------------
