//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "properties.h"
#include "lamps.h"
//#include "systembase.h"
#include "interface.h"

//---------------------------------------------------------------------------
//#pragma package(smart_init)
//#pragma link "Gpshape"
//#pragma link "Lamp2"
//#pragma link "Seven"
//#pragma link "zLed"
//#pragma link "Std2"
#pragma resource "*.dfm"

TPropertiesForm *PropertiesForm;

int coinmasks[] = { 0x88, 0x9c, 0x8b, 0x8e, 0x8d, 0x9a, 0x9f, 0x9a, 0xf8, 0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80};

int DiscLamp[24];

//---------------------------------------------------------------------------
__fastcall TPropertiesForm::TPropertiesForm(TComponent* Owner)
    : TForm(Owner)
{
  for ( int i = 0; i < PageControl->PageCount; i++ )
    PageControl->Pages[i]->TabVisible = false;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::OKClick(TObject *Sender)
{
int X, Y;
String type;
int shortcut, old_shortcut;
TzLed *segs[8] = {
  PropertiesForm->SegA,
  PropertiesForm->SegB,
  PropertiesForm->SegC,
  PropertiesForm->SegD,
  PropertiesForm->SegE,
  PropertiesForm->SegF,
  PropertiesForm->SegG,
  PropertiesForm->SegH
};
TzLed *old_ptr;
int Lamp, old_lamp, Button, old_button, Coin;

  MainForm->LayoutChanged();
  type = String(sel_ptr->ClassName());
  if ( type == "TLamp2" ) {
    TLamp2 *ptr = (TLamp2 *)sel_ptr;
    old_shortcut = _ShortcutFromTag(ptr->Tag);
    Lamp = Glamp1->Text.ToIntDef(NBR_LAMPS);
    if ( Lamp < NBR_LAMPS ) {
      old_lamp = _LampFromTag(ptr->Tag);
      MainForm->RemoveLamp(old_lamp, ptr);
      ptr->Tag = _LampTag(Lamp) | _LampMask;
      MainForm->InsertLamp( Lamp, ptr, GColour1->Brush->Color, 1);
      ptr->Colour1 = GColour1->Brush->Color;
      sel_ptr->Hint = IntToStr(Lamp);
      ptr->Caption = Caption->Text;
      ptr->Font = Caption->Font;
    }
    if ( Glamp2->Text != "" ) {
      Lamp = Glamp2->Text.ToIntDef(NBR_LAMPS);
      if ( Lamp < NBR_LAMPS ) {
        ptr->Tag += _LampTag2(Lamp);
        ptr->Tag |= _LampMask2;
//        ptr->Tag &= ~_ButtonMask;
        MainForm->InsertLamp(Lamp, ptr, GColour2->Brush->Color, 2);
        ptr->Colour2 = GColour2->Brush->Color;
      }
    }
    Coin = ComboBox1->ItemIndex;
    if ( LButton->Text != "" ) {
      Button = LButton->Text.ToIntDef(NBR_BUTTONS);
      if ( Button < NBR_BUTTONS ) {
        ptr->Button = Button;
        ptr->Tag |= _ButtonMask;
        ptr->Tag &= ~_CoinMask;
        ptr->Cursor = crHandPoint;
//        ptr->Tag &= ~_LampMask2;
      }
    } else if ( Coin > 0 ) {
      ptr->Button = Coin - 1;
      ptr->Tag |= _CoinMask;
      ptr->Tag &= ~_ButtonMask;
      ptr->Hint = "Coin " + IntToStr(coinmasks[Coin-1]);
      ptr->Cursor = crHandPoint;
    } else {
      ptr->Tag &= ~(_CoinMask + _ButtonMask);
      ptr->Cursor = crDefault;
    }
    if ( NoOutLine->Checked )
      ptr->Tag |= _NoOutLineMask;
    else
      ptr->Tag &= ~_NoOutLineMask;
    ptr->Trans = Transparent->Checked;
    ptr->StartingAngle = Angle->Text.ToIntDef(90);
    ptr->BackColor = GColourOff->Brush->Color;
    ptr->Colour1 = GColour1->Brush->Color;
    ptr->Colour2 = GColour2->Brush->Color;
    MainForm->shortcuts[old_shortcut] = NULL;
    shortcut = StrToIntDef(Edit4->Text,0);
    if ( shortcut ) {
      MainForm->shortcuts[shortcut] = (TComponent *)ptr;
      ptr->Tag |= (shortcut << 20);
    }
  } else if ( type == "TLabel" ) {
    TLabel *ptr = (TLabel *)sel_ptr;
    ptr->Caption = Caption->Text;
    ptr->Font = Caption->Font;
    ptr->Transparent = TransLabel->Checked;
    ptr->Color = BackColour->Brush->Color;
    ptr->Font->Color = TextColour->Brush->Color;
    if ( _HasLamp(ptr->Tag) ) {
      Lamp = _LampFromTag(ptr->Tag);
      MainForm->RemoveLamp(Lamp, ptr);
      ptr->Tag = 0;
      ptr->Visible = true;
    }
    if ( LabelLamp->Text != "" ) {
      Lamp = LabelLamp->Text.ToIntDef(NBR_LAMPS);
      if ( Lamp < NBR_LAMPS ) {
        MainForm->InsertLamp(Lamp, ptr, ptr->Font->Color, 1);
        ptr->Tag = _LampMask + _LampTag(Lamp);
      }
    }
  } else if ( type == "TCheckBox" ) {
    TCheckBox *ptr = (TCheckBox *)sel_ptr;
    ptr->Caption = Caption->Text;
    ptr->Font = Caption->Font;
    Button = CheckBox->Text.ToIntDef(256);
    if ( Button < 48 ) {
      ptr->Caption = Caption->Text;
      ptr->Tag = Button << 8;
      ptr->Hint = IntToStr(Button);
    }
  } else if ( type == "TImage" ) {
    ((TImage *)sel_ptr)->Transparent = TransBitmap->Checked;
  } else if ( type == "TSevenSegment" ) {
    TSevenSegment *ptr = (TSevenSegment *)sel_ptr;
    TEdit *seg[16] = { Seg0, Seg1, Seg2, Seg3, Seg4, Seg5, Seg6, Seg7,
                       Seg8, Seg9, Seg10, Seg11, Seg12, Seg13, Seg14, Seg15 };
    int i, nbr;
    ptr->DPRight = !DPLeft->Checked;
    ptr->OnColor = SSColour->Brush->Color;
    ptr->Thickness = LEDThickness->Text.ToIntDef(5);
    ptr->HorzSpace = HSpacing->Text.ToIntDef(20);
    ptr->VertSpace = VSpacing->Text.ToIntDef(6);
    ptr->Space = Spacing->Text.ToIntDef(6);
    ptr->Seg14 = Seg16->Checked;
    ptr->DPOn = DPOn->Checked;
    ptr->Programmable = Programmable->Checked;
    if ( ptr->Programmable ) {
      for ( i = 0; i < 16; i++ ) {
        if ( ptr->GetMasks(i) < NBR_LAMPS )
          MainForm->RemoveLamp( ptr->GetMasks(i), ptr);
        if ( seg[i]->Text != "" ) {
          nbr = seg[i]->Text.ToIntDef(NBR_LAMPS);
          if ( nbr < NBR_LAMPS ) {
            MainForm->InsertLamp( nbr, ptr, clYellow, 0, seg[i]->Tag);
            ptr->SetMasks(i, nbr);
          }
        }
      }
    }
  } else if ( type == "TzLed" ) {
    TzLed *ptr = (TzLed *)sel_ptr;
    if ( ptr->Tag & _LEDLampMask ) {
      Lamp = LED1->Text.ToIntDef(NBR_LAMPS);
      ptr->Tag = _LEDLampMask + _LampTag(Lamp); //  *********
      ptr->LEDColor = LEDColour->LEDColor;
      if ( Lamp < NBR_LAMPS ) {
        old_lamp = _LampFromTag(ptr->Tag);
        MainForm->RemoveLamp(old_lamp, ptr);
        MainForm->InsertLamp(Lamp, ptr, clRed, 1);
      }
    } else {
      ptr->LEDColor = segs[LEDdigit->Tag]->LEDColor;
      X = _DigitMask(ptr->Tag);
      Y = _SegmentMask(ptr->Tag);
      if ( X < 16 && Y < 8 )
        MainForm->led_display[X].led[Y] = NULL; // Remove old
      X = LEDdigit->Text.ToIntDef(255);
      Y = LEDdigit->Tag;
      if ( X < 16 && Y < 8 ) {
        if ( MainForm->led_display[X].led[Y] != NULL ) {
          old_ptr = MainForm->led_display[X].led[Y];
          MainForm->led_display[X].led[Y] = NULL;
          delete old_ptr;
        }
        MainForm->led_display[X].led[Y] = ptr;
        ptr->Tag = (X << 4) + Y;
        ptr->Hint = IntToStr(X) + " , " + IntToStr(Y);
      }
    }
  } else if ( type == "TAlpha" ) {
    TAlpha *ptr = (TAlpha *)sel_ptr;
    ptr->Colour = AlphaColour->Brush->Color;
    ptr->Reversed = Reversed->Checked;
    ptr->DigitWidth = DigitWidth->Text.ToIntDef(17);
  } else if ( type == "TDotAlpha" ) {
    TDotAlpha *ptr = (TDotAlpha *)sel_ptr;
    ptr->Colour = DotColour->Brush->Color;
    ptr->SizeX = DotSizeX->Text.ToIntDef(2);
    ptr->SizeY = DotSizeY->Text.ToIntDef(2);
  } else if ( type == "TBFMLED" ) {
    TBFMLED *ptr = (TBFMLED *)sel_ptr;
    ptr->Colour = BFMledColour->Brush->Color;
    ptr->SizeX = BFMledX->Text.ToIntDef(4);
    ptr->SizeY = BFMledY->Text.ToIntDef(4);
    ptr->Spacing = BFMledSpacing->Text.ToIntDef(2);
  } else if ( type == "TReel" ) {
    TReel *ptr = (TReel *)sel_ptr;
    ptr->Tag = _ReelTag(Edit1->Text.ToIntDef(9));
    ptr->RHeight = Height->Text.ToIntDef(3);
    ptr->Offset = Edit3->Text.ToIntDef(0);
    ptr->Toggle = CheckBox1->Checked;
    ptr->WinLine = Edit7->Text.ToIntDef(0) > 0;
    ptr->WinLines = Edit7->Text.ToIntDef(0);
    ptr->WinLineWidth = Edit8->Text.ToIntDef(0);
    ptr->Coverage = Edit9->Text.ToIntDef(100);
    ptr->BorderWidth = BorderSize->Text.ToIntDef(1);
    ptr->BorderColor = ReelBorderColour->Brush->Color;
    ptr->Inverted = OptoInv->Checked;
    ptr->Stops = Edit5->Text.ToIntDef(16);
    ptr->Flag = Edit6->Text.ToIntDef(0);
    ptr->SetMask(LampMask->Picture->Bitmap);
    ptr->Hint = IntToStr(_ReelFromTag(ptr->Tag)) + " " + IntToStr(ptr->Stops);
    ptr->ReelLamps = ReelLamps->Checked;
    ptr->Horizontal = Horizontal->Checked;
    ptr->Smooth = Smooth->Checked;
    ptr->Reversed = Reverse->Checked;
    ptr->TotalSteps = Steps->Text.ToIntDef(96);
    ptr->CustomLamps = Custom->Checked;
    MainForm->RemoveLamp(ptr->Lamp1, ptr);
    MainForm->RemoveLamp(ptr->Lamp2, ptr);
    MainForm->RemoveLamp(ptr->Lamp3, ptr);
    if ( Custom->Checked ) {
      if ( Lamp1->Text != "" ) {
        ptr->Lamp1 = Lamp1->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp1, ptr, clYellow, 0);
      } else
        ptr->Lamp1 = -2;
      if ( Lamp2->Text != "" ) {
        ptr->Lamp2 = Lamp2->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp2, ptr, clYellow, 1);
      } else
        ptr->Lamp2 = -2;
      if ( Lamp3->Text != "" ) {
        ptr->Lamp3 = Lamp3->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp3, ptr, clYellow, 2);
      } else
        ptr->Lamp3 = -2;
    }
  } else if ( type == "TFancyReel" ) {
    TFancyReel *ptr = (TFancyReel *)sel_ptr;
    ptr->Stops = Edit5->Text.ToIntDef(16);
    ptr->Tag = _ReelTag(Edit1->Text.ToIntDef(9));
    ptr->RHeight = Height->Text.ToIntDef(3);
    ptr->Offset = Edit3->Text.ToIntDef(0);
    ptr->Toggle = CheckBox1->Checked;
//    ptr->WinLine = Edit7->Text.ToIntDef(0) > 0;
    ptr->WinLines = Edit7->Text.ToIntDef(0);
    ptr->WinLineWidth = Edit8->Text.ToIntDef(0);
//    ptr->Coverage = Edit9->Text.ToIntDef(100);
    ptr->BorderWidth = BorderSize->Text.ToIntDef(1);
    ptr->BorderColour = ReelBorderColour->Brush->Color;
    ptr->Inverted = OptoInv->Checked;
    ptr->Stops = Edit5->Text.ToIntDef(16);
    ptr->Flag = Edit6->Text.ToIntDef(0);
    ptr->SetMask(LampMask->Picture->Bitmap);
//    ptr->Hint = IntToStr(_ReelFromTag(ptr->Tag)) + " " + IntToStr(ptr->Stops);
    ptr->Lamps = ReelLamps->Checked;
//    ptr->Horizontal = Horizontal->Checked;
//    ptr->Smooth = Smooth->Checked;
    ptr->Reversed = Reverse->Checked;
    ptr->TotalSteps = Steps->Text.ToIntDef(96);
    ptr->CustomLamps = Custom->Checked;
    MainForm->RemoveLamp(ptr->Lamp2, ptr);
    MainForm->RemoveLamp(ptr->Lamp3, ptr);
    MainForm->RemoveLamp(ptr->Lamp4, ptr);
//    if ( Custom->Checked ) {
    if ( Lamp1->Text != "" ) {
      ptr->Lamp2 = Lamp1->Text.ToIntDef(0);
      MainForm->InsertLamp(ptr->Lamp2, ptr, clYellow, 1);
    } else
      ptr->Lamp2 = -2;
    if ( Lamp2->Text != "" ) {
      ptr->Lamp3 = Lamp2->Text.ToIntDef(0);
      MainForm->InsertLamp(ptr->Lamp3, ptr, clYellow, 2);
    } else
      ptr->Lamp3 = -2;
    if ( Lamp3->Text != "" ) {
      ptr->Lamp4 = Lamp3->Text.ToIntDef(0);
      MainForm->InsertLamp(ptr->Lamp4, ptr, clYellow, 3);
    } else
      ptr->Lamp4 = -2;
  } else if ( type == "TBandReel" ) {
    TBandReel *ptr = (TBandReel *)sel_ptr;
    ptr->Stops = BRstops->Text.ToIntDef(16);
    ptr->Tag = _ReelTag(BRnbr->Text.ToIntDef(9));
    ptr->Offset = BRoffset->Text.ToIntDef(0);
    ptr->BorderWidth = BRbordersize->Text.ToIntDef(1);
    ptr->BorderColour = BRbordercolour->Brush->Color;
    ptr->Reversed = BRoptoinvert->Checked;
    ptr->Vertical = Vertical->Checked;
    ptr->Stops = BRstops->Text.ToIntDef(16);
    ptr->SetMask(BRlampmask->Picture->Bitmap);
    ptr->Lamps = BRlamps->Checked;
    ptr->Reversed = BRreversespin->Checked;
    ptr->TotalSteps = BRmotorsteps->Text.ToIntDef(96);
    MainForm->RemoveLamp(ptr->Lamp1, ptr);
    MainForm->RemoveLamp(ptr->Lamp2, ptr);
    MainForm->RemoveLamp(ptr->Lamp3, ptr);
    MainForm->RemoveLamp(ptr->Lamp4, ptr);
    MainForm->RemoveLamp(ptr->Lamp5, ptr);
    if ( BRlamps->Checked ) {
      if ( BRlamp1->Text != "" ) {
        ptr->Lamp1 = BRlamp1->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp1, ptr, clYellow, 0);
      } else
        ptr->Lamp1 = -2;
      if ( BRlamp2->Text != "" ) {
        ptr->Lamp2 = BRlamp2->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp2, ptr, clYellow, 1);
      } else
        ptr->Lamp2 = -2;
      if ( BRlamp3->Text != "" ) {
        ptr->Lamp3 = BRlamp3->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp3, ptr, clYellow, 2);
      } else
        ptr->Lamp3 = -2;
      if ( BRlamp4->Text != "" ) {
        ptr->Lamp4 = BRlamp4->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp4, ptr, clYellow, 3);
      } else
        ptr->Lamp4 = -2;
      if ( BRlamp5->Text != "" ) {
        ptr->Lamp5 = BRlamp5->Text.ToIntDef(0);
        MainForm->InsertLamp(ptr->Lamp5, ptr, clYellow, 4);
      } else
        ptr->Lamp5 = -2;
    }
  } else if ( type == "TFrame2" ) {
    TFrame2 *ptr = (TFrame2 *)sel_ptr;
    ptr->Style = ( FrameRaised->Checked == true ? Extctrls::bsRaised : Extctrls::bsLowered);
    ptr->Shape = (TBevelShape)FrameShape->ItemIndex;
  } else if ( type == "TCanvasPanel" ) {
    MainForm->MainPanel->Background = BackgroundImage->OnImage1;
    MainForm->MainPanel->Color = BackgroundColour->Brush->Color;
    MainForm->Width = PWidth->Text.ToIntDef(800);
    MainForm->Height = PHeight->Text.ToIntDef(600);
  } else if ( type == "TzcShapeBitColBtn" ) {
    TzcShapeBitColBtn *ptr = (TzcShapeBitColBtn *)sel_ptr;
    old_shortcut = _ShortcutFromTag(ptr->Tag);
    if ( _HasLamp(ptr->Tag) ) {
      MainForm->RemoveLamp(_LampFromTag(ptr->Tag), ptr);
      ptr->Tag &= ~_LampMask;
    }
    if ( ptr->Lamp2 ) {
      MainForm->RemoveLamp(ptr->Lamp2-1, ptr);
      ptr->Lamp2 = 0;
    }
    if ( (ptr->Tag & _CoinMask) == 0 ) {
      old_button = _ButtonFromTag(ptr->Tag);
      MainForm->Buttons[old_button] = NULL;
    }
    ptr->Caption = Caption->Text;
    ptr->Font = Caption->Font;
//    ptr->Frame = ButFrame->Checked;
    ptr->Tag = 0;
    if ( Caption->Lines->Count > 1 )
      ptr->MultipleLines = true;
    else
      ptr->MultipleLines = false;
    Button = ButtonNumber->Text.ToIntDef(128);
    Coin = CoinNumber->ItemIndex;
    if ( Button < 128 ) {
      ptr->Tag = _ButtonTag(Button);
      MainForm->Buttons[Button] = ptr;
      ptr->Hint = IntToStr(Button);
    }
    if ( Coin > 0 ) {
      ptr->Tag = _ButtonTag(Coin-1) | _CoinMask;
      ptr->Hint = "Coin " + IntToStr(coinmasks[Coin-1]);
    }
    if ( ButtonLamp1->Text != "" ) {
      Lamp = ButtonLamp1->Text.ToIntDef(NBR_LAMPS);
      if ( Lamp < NBR_LAMPS ) {
        MainForm->InsertLamp(Lamp, ptr, ButtonOnColour->Brush->Color, 1);
        ptr->Tag |= _LampMask + _LampTag(Lamp);
        if ( CheckBox2->Checked )
          ptr->Tag |= _LockMask;
      }
    }
    if ( ButtonLamp2->Text != "" ) {
      Lamp = ButtonLamp2->Text.ToIntDef(NBR_LAMPS);
      if ( Lamp < NBR_LAMPS ) {
        MainForm->InsertLamp(Lamp, ptr, ButtonOnColour->Brush->Color, 2);
        ptr->Lamp2 = Lamp + 1;
      }
    }
    ptr->OnColor = ButtonOnColour->Brush->Color;
    ptr->OffColor = ButtonOffColour->Brush->Color;
    ptr->Tag &= ~0x0ff00000;
    MainForm->shortcuts[old_shortcut] = NULL;
    shortcut = StrToIntDef(Edit12->Text,0);
    if ( shortcut ) {
      MainForm->shortcuts[shortcut] = (TComponent *)ptr;
      ptr->Tag |= (shortcut << 20);
    }
  } else if ( type == "TDiscReel" ) {
    TDiscReel *ptr = (TDiscReel *)sel_ptr;
    int i, nbr;
    ptr->OuterH = OuterH->Text.ToIntDef(0);
    ptr->OuterL = OuterL->Text.ToIntDef(0);
    ptr->InnerH = InnerH->Text.ToIntDef(0);
    ptr->InnerL = InnerL->Text.ToIntDef(0);
    ptr->Lampsize = LampSize->Text.ToIntDef(0);
    ptr->Outline = Outline->Text.ToIntDef(0);
    ptr->SetSrc(Image->Picture->Bitmap);
    ptr->SetOverlay(Overlay->Picture->Bitmap);
    ptr->SetMask(Mask->Picture->Bitmap);
    ptr->Offset = Offset->Text.ToIntDef(0);
    ptr->LampOffset = LampOffset->Text.ToIntDef(0);
    ptr->Darkness = Darkness->Text.ToIntDef(0);
    ptr->Stops = DRStops->Text.ToIntDef(12);
    ptr->Steps = DRSteps->Text.ToIntDef(96);
    ptr->Inverted = DInvert->Checked;
    MainForm->Reels[ptr->Tag] = NULL;
    ptr->Tag = Nbr->Text.ToInt();
    MainForm->Reels[ptr->Tag] = ptr;
    for ( i = 0; i < 24; i++ ) {
      if ( ptr->GetLamp(i) < NBR_LAMPS )
        MainForm->RemoveLamp( ptr->GetLamp(i), ptr);
      nbr = DiscLamp[i];
      if ( nbr < NBR_LAMPS ) {
        MainForm->InsertLamp( nbr, ptr, clYellow, 0, 1 << i);
        ptr->SetLamp(i, nbr);
      }
    }
  } else if ( type == "TDotmatrix" ) {
    TDotmatrix *ptr = (TDotmatrix *)sel_ptr;
    ptr->Size = DotMatrixSize->Text.ToIntDef(7);
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::CancelClick(TObject *Sender)
{
  PropertiesForm->Visible = FALSE;
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampColourMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  if ( Button == mbLeft ) {
    if ( MainForm->ColorDialog1->Execute() )
     ((TShape *)Sender)->Brush->Color = MainForm->ColorDialog1->Color;
  } else if ( Button == mbRight && Sender == BackgroundColour )
     ((TShape *)Sender)->Brush->Color = clBtnFace;
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Updateposition(TRect pos)
{
  if ( sel_ptr != MainForm->MainPanel ) {
    Px->Text = IntToStr(pos.left);
    Py->Text = IntToStr(pos.top);
    PHeight->Text = IntToStr(pos.bottom-pos.top);
    PWidth->Text = IntToStr(pos.right-pos.left);
  } else {
    Px->Text = "";
    Py->Text = "";
    PHeight->Text = IntToStr(MainForm->Height);
    PWidth->Text = IntToStr(MainForm->Width);
  }
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Update(void)
{
String type;
int X;
char buffer[5];
int key, tag, Button;
TzLed *segs[8] = {
  PropertiesForm->SegA,
  PropertiesForm->SegB,
  PropertiesForm->SegC,
  PropertiesForm->SegD,
  PropertiesForm->SegE,
  PropertiesForm->SegF,
  PropertiesForm->SegG,
  PropertiesForm->SegH
};
TTabSheet *current_tab;

  sel_ptr = MainForm->menu_ptr;
  type = sel_ptr->ClassName();
  Caption->Text = "";
  Updateposition(sel_ptr->BoundsRect);

  if ( type == "TLamp2" ) {
    int Lamp;
    current_tab = GraphicLamps;
    TLamp2 *ptr = (TLamp2 *)sel_ptr;
    GShape->ItemIndex = (int)ptr->Shape;
    GColourOff->Brush->Color = ptr->BackColor;
    GColour1->Brush->Color = ptr->Colour1;
    GColour2->Brush->Color = ptr->Colour2;
    Graphic->Checked = ( ptr->SurfaceType == stBrushImage );
    OffLabel->Font->Color = clBlack;
    OnLabel1->Font->Color = clBlack;
    OnLabel2->Font->Color = clBlack;
    Points->Text = IntToStr(ptr->Vectors);
    Roundness->Text = IntToStr(ptr->RoundPerc);
    switch ( ptr->State ) {
      case 0:
        OffLabel->Font->Color = clRed;
        break;
      case 1:
        OnLabel1->Font->Color = clRed;
        break;
      case 2:
        OnLabel2->Font->Color = clRed;
        break;
    }
    if ( ptr->Tag & _NoOutLineMask )
      NoOutLine->Checked = true;
    else
      NoOutLine->Checked = false;
    Transparent->Checked = ptr->Trans;
    Angle->Text = IntToStr(ptr->StartingAngle);
    Lamp = _LampFromTag(ptr->Tag);
    Glamp1->Text = IntToStr(Lamp);
    GColour1->Brush->Color = ptr->Colour1;
    if ( _HasLamp2(ptr->Tag) ) {
      Lamp = _Lamp2FromTag(ptr->Tag);
      Glamp2->Text = IntToStr(Lamp);
      GColour2->Brush->Color = ptr->Colour2;
    } else {
      Glamp2->Text = "";
      GColour2->Brush->Color = clWhite;
    }
    if ( _HasButton(ptr->Tag) ) {
      if ( _HasCoin(ptr->Tag) ) {
        ComboBox1->ItemIndex = ptr->Button+1;
        LButton->Text = "";
        LButton->Enabled = false;
        ComboBox1->Enabled = true;
      } else {
        Button = ptr->Button;
        LButton->Text = IntToStr(Button);
        LButton->Enabled = true;
        ComboBox1->Enabled = false;
        ComboBox1->ItemIndex = 0;
      }
    } else {
      LButton->Text = "";
    }
    Caption->Text = ptr->Caption;
    Caption->Font = ptr->Font;
    FontDialog1->Font = Caption->Font;
    OnImage1->OffImage->Assign(ptr->OnImage1);
    OnImage2->OffImage->Assign(ptr->OnImage2);
    OffImage->OffImage->Assign(ptr->OffImage);
  } else if ( type == "TLabel" ) {
    TLabel *ptr = (TLabel *)sel_ptr;
    int Lamp;
    current_tab = Labels;
    Caption->Text = ptr->Caption;
    Caption->Font = ptr->Font;
    TransLabel->Checked = ptr->Transparent;
    BackColour->Brush->Color = ptr->Color;
    TextColour->Brush->Color = ptr->Font->Color;
    Caption->Enabled = true;
    if ( _HasLamp(ptr->Tag) ) {
      Lamp = _LampFromTag(ptr->Tag);
      LabelLamp->Text = IntToStr(Lamp);
    } else
      LabelLamp->Text = "";
  } else if ( type == "TCheckBox" ) {
    TCheckBox *ptr = (TCheckBox *)sel_ptr;
    current_tab = CheckBoxes;
    CheckBox->Text = IntToStr(_ButtonFromTag(ptr->Tag));
    Caption->Text = ptr->Caption;
    Caption->Font = ptr->Font;
  } else if ( type == "TImage" ) {
    TImage *ptr = (TImage *)sel_ptr;
      if ( ptr->Tag == 0x10000 ) {
        current_tab = Bitmap;
        BitmapImage->Picture->Bitmap->Assign(ptr->Picture->Bitmap);
        TransBitmap->Checked = ptr->Picture->Bitmap->Transparent;
      }
  } else if ( type == "TSevenSegment" ) {
    TSevenSegment *ptr = (TSevenSegment *)sel_ptr;
    TEdit *seg[16] = { Seg0, Seg1, Seg2, Seg3, Seg4, Seg5, Seg6, Seg7,
                       Seg8, Seg9, Seg10, Seg11, Seg12, Seg13, Seg14, Seg15 };
    int i;
    current_tab = LEDs;
    DPLeft->Checked = !ptr->DPRight;
    Seg16->Checked = ptr->Seg14;
    DPOn->Checked = ptr->DPOn;
    Programmable->Checked = ptr->Programmable;
    SSColour->Brush->Color = ptr->OnColor;
    if ( !Programmable->Checked )
      DigitNumber->Text = IntToStr(ptr->Tag);
    else
      DigitNumber->Text = "";
    LEDThickness->Text = IntToStr(ptr->Thickness);
    HSpacing->Text = IntToStr(ptr->HorzSpace);
    VSpacing->Text = IntToStr(ptr->VertSpace);
    Spacing->Text = IntToStr(ptr->Space);
    for ( i = 0; i < 16; i++ )
      if ( Programmable->Checked && ptr->GetMasks(i) < NBR_LAMPS )
        seg[i]->Text = IntToStr(ptr->GetMasks(i));
      else
        seg[i]->Text = "";
  } else if ( type == "TzLed" ) {
    TzLed *ptr = (TzLed *)sel_ptr;
    if ( ptr->Tag & _LEDLampMask ) {
      current_tab = LEDLamp;
      LED1->Text = IntToStr(_LampFromTag(ptr->Tag));
      LEDColour->LEDColor = ptr->LEDColor;
    } else {
      current_tab = LED;
      for ( X = 0; X < 8; X++ ) {
        segs[X]->Enabled = false;
        segs[X]->LEDColor = lctRed;
      }
      LEDdigit->Text = "";
      tag = _DigitMask(ptr->Tag);
      if ( tag < 16 ) {
        LEDdigit->Text = IntToStr(tag);
        tag = _SegmentMask(ptr->Tag);
        if ( tag < 8 ) {
          LEDdigit->Tag = tag;
          segs[tag]->Enabled = true;
          segs[tag]->LEDColor = ptr->LEDColor;
        }
      } else
        LEDdigit->Tag = 0xff;
    }
  } else if ( type == "TAlpha" ) {
    current_tab = Alpha;
    TAlpha *ptr = (TAlpha *)sel_ptr;
    DrawAlpha(ptr);
    AlphaNbr->Text = IntToStr(ptr->Tag);
    AlphaColour->Brush->Color = ptr->Colour;
//    AlphaImage->Height = ptr->Height;
//    AlphaImage->Width = ptr->Width/4;
    Reversed->Checked = ptr->Reversed;
    DigitWidth->Text = IntToStr(ptr->DigitWidth);
  } else if ( type == "TDotAlpha" ) {
    current_tab = DotAlpha;
    TDotAlpha *ptr = (TDotAlpha *)sel_ptr;
    DotNumber->Text = IntToStr(ptr->Tag);
    DotColour->Brush->Color = ptr->Colour;
    DotSizeX->Text = IntToStr(ptr->SizeX);
    DotSizeY->Text = IntToStr(ptr->SizeY);
  } else if ( type == "TBFMLED" ) {
    current_tab = BFMled;
    TBFMLED *ptr = (TBFMLED *)sel_ptr;
    BFMledColour->Brush->Color = ptr->Colour;
    BFMledX->Text = IntToStr(ptr->SizeX);
    BFMledY->Text = IntToStr(ptr->SizeY);
    BFMledSpacing->Text = IntToStr(ptr->Spacing);
  } else if ( type == "TReel" ) {
    TReel *ptr = (TReel *)sel_ptr;
    current_tab = Reel;
    CheckBox1->Checked = ptr->Toggle;
    OptoInv->Checked = ptr->Inverted;
    Edit7->Text = IntToStr(ptr->WinLines);
    Edit1->Text = IntToStr(_ReelFromTag(ptr->Tag));
    Height->Text = IntToStr(ptr->RHeight);
    Edit3->Text = IntToStr(ptr->Offset);
    BorderSize->Text = IntToStr(ptr->BorderWidth);
    Edit5->Text = IntToStr(ptr->Stops);
    Edit6->Text = IntToStr(ptr->Flag);
    Edit8->Text = IntToStr(ptr->WinLineWidth);
    Edit9->Text = IntToStr(ptr->Coverage);
    Steps->Text = IntToStr(ptr->TotalSteps);
    ReelBorderColour->Brush->Color = ptr->BorderColor;
    ReelLamps->Checked = ptr->ReelLamps;
    LampMask->Picture->Bitmap->Assign(ptr->GetMask());
    Horizontal->Checked = ptr->Horizontal;
    Smooth->Checked = ptr->Smooth;
    Reverse->Checked = ptr->Reversed;
    Custom->Checked = ptr->CustomLamps;
    if ( ptr->Lamp1 >= -1 )
      Lamp1->Text = IntToStr(ptr->Lamp1);
    else
      Lamp1->Text = "";
    if ( ptr->Lamp2 >= -1 )
      Lamp2->Text = IntToStr(ptr->Lamp2);
    else
      Lamp2->Text = "";
    if ( ptr->Lamp3 >= -1 )
      Lamp3->Text = IntToStr(ptr->Lamp3);
    else
      Lamp3->Text = "";
    if ( Custom->Checked ) {
      Lamp1->Enabled = true;
      Lamp2->Enabled = true;
      Lamp3->Enabled = true;
    } else {
      Lamp1->Enabled = false;
      Lamp2->Enabled = false;
      Lamp3->Enabled = false;
    }
  } else if ( type == "TFancyReel" ) {
    TFancyReel *ptr = (TFancyReel *)sel_ptr;
    current_tab = Reel;
    CheckBox1->Checked = ptr->Toggle;
    OptoInv->Checked = ptr->Inverted;
    Edit7->Text = IntToStr(ptr->WinLines);
    Edit1->Text = IntToStr(_ReelFromTag(ptr->Tag));
    Height->Text = IntToStr(ptr->RHeight);
    Edit3->Text = IntToStr(ptr->Offset);
    BorderSize->Text = IntToStr(ptr->BorderWidth);
    Edit5->Text = IntToStr(ptr->Stops);
    Edit6->Text = IntToStr(ptr->Flag);
    Edit8->Text = IntToStr(ptr->WinLineWidth);
//    Edit9->Text = IntToStr(ptr->Coverage);
    Steps->Text = IntToStr(ptr->TotalSteps);
    ReelBorderColour->Brush->Color = ptr->BorderColour;
    ReelLamps->Checked = ptr->Lamps;
    LampMask->Picture->Bitmap->Assign(ptr->GetMask());
//    Horizontal->Checked = ptr->Horizontal;
//    Smooth->Checked = ptr->Smooth;
    Reverse->Checked = ptr->Reversed;
    Custom->Checked = ptr->CustomLamps;
    if ( ptr->Lamp2 >= -1 )
      Lamp1->Text = IntToStr(ptr->Lamp2);
    else
      Lamp1->Text = "";
    if ( ptr->Lamp3 >= -1 )
      Lamp2->Text = IntToStr(ptr->Lamp3);
    else
      Lamp2->Text = "";
    if ( ptr->Lamp4 >= -1 )
      Lamp3->Text = IntToStr(ptr->Lamp4);
    else
      Lamp3->Text = "";
    if ( Custom->Checked ) {
      Lamp1->Enabled = true;
      Lamp2->Enabled = true;
      Lamp3->Enabled = true;
    } else {
      Lamp1->Enabled = false;
      Lamp2->Enabled = false;
      Lamp3->Enabled = false;
    }
  } else if ( type == "TBandReel" ) {
    TBandReel *ptr = (TBandReel *)sel_ptr;
    current_tab = BandReel;
    BRnbr->Text = IntToStr(_ReelFromTag(ptr->Tag));
    BRoffset->Text = IntToStr(ptr->Offset);
    BRbordersize->Text = IntToStr(ptr->BorderWidth);
    BRstops->Text = IntToStr(ptr->Stops);
    BRmotorsteps->Text = IntToStr(ptr->TotalSteps);
    BRbordercolour->Brush->Color = ptr->BorderColour;
    BRlamps->Checked = ptr->Lamps;
    Vertical->Checked = ptr->Vertical;
    BRlampmask->Picture->Bitmap->Assign(ptr->GetMask());
    BRreversespin->Checked = ptr->Reversed;
    BRlamps->Checked = ptr->Lamps;
    if ( ptr->Lamp1 >= -1 )
      BRlamp1->Text = IntToStr(ptr->Lamp1);
    else
      BRlamp1->Text = "";
    if ( ptr->Lamp2 >= -1 )
      BRlamp2->Text = IntToStr(ptr->Lamp2);
    else
      BRlamp2->Text = "";
    if ( ptr->Lamp3 >= -1 )
      BRlamp3->Text = IntToStr(ptr->Lamp3);
    else
      BRlamp3->Text = "";
    if ( ptr->Lamp4 >= -1 )
      BRlamp4->Text = IntToStr(ptr->Lamp4);
    else
      BRlamp4->Text = "";
    if ( ptr->Lamp5 >= -1 )
      BRlamp5->Text = IntToStr(ptr->Lamp5);
    else
      BRlamp5->Text = "";
    if ( BRlamps->Checked ) {
      BRlamp1->Enabled = true;
      BRlamp2->Enabled = true;
      BRlamp3->Enabled = true;
      BRlamp4->Enabled = true;
      BRlamp5->Enabled = true;
    } else {
      BRlamp1->Enabled = false;
      BRlamp2->Enabled = false;
      BRlamp3->Enabled = false;
      BRlamp4->Enabled = false;
      BRlamp5->Enabled = false;
    }
  } else if ( type == "TFrame2" ) {
    TFrame2 *ptr = (TFrame2 *)sel_ptr;
    current_tab = Frame;
    FrameRaised->Checked = ptr->Style == Extctrls::bsRaised;
    FrameShape->ItemIndex = (int)ptr->Shape;
  } else if ( type == "TCanvasPanel" ) {
    current_tab = Background;
    BackgroundImage->OnImage1->Assign(MainForm->MainPanel->Background);
    BackgroundColour->Brush->Color = MainForm->MainPanel->Color;
  } else if ( type == "TzcShapeBitColBtn" ) {
    TzcShapeBitColBtn *ptr = (TzcShapeBitColBtn *)sel_ptr;
    current_tab = BitmapButton;
    ButtonOnColour->Brush->Color = ptr->OnColor;
    if ( _HasLamp(ptr->Tag) ) {
      ButtonLamp1->Text = IntToStr(_LampFromTag(ptr->Tag));
    } else {
      ButtonLamp1->Text = "";
      ButtonOnColour->Brush->Color = clWhite;
    }
    if ( ptr->Lamp2 ) {
      ButtonLamp2->Text = IntToStr(ptr->Lamp2-1);
    } else {
      ButtonLamp2->Text = "";
    }
    TestButton->Shape = ptr->Shape;
    ButtonOffColour->Brush->Color = ptr->OffColor;
    if ( ptr->Tag & _CoinMask ) {
      CoinNumber->ItemIndex = _ButtonFromTag(ptr->Tag)+1;
      ButtonNumber->Text = "";
      ButtonNumber->Enabled = false;
      CoinNumber->Enabled = true;
    } else {
      ButtonNumber->Text = IntToStr(_ButtonFromTag(ptr->Tag));
      ButtonNumber->Enabled = true;
      CoinNumber->Enabled = false;
      CoinNumber->ItemIndex = 0;
    }
    Caption->Text = ptr->Caption;
    Caption->Font = ptr->Font;
//    ButFrame->Checked = ptr->Frame;
    FontDialog1->Font = Caption->Font;
    ButtonOffBMP->OffImage->Assign(ptr->OffBitmap);
    ButtonOn1BMP->OffImage->Assign(ptr->OnBitmap);
    ButtonOn2BMP->OffImage->Assign(ptr->OnBitmap2);
    key = _ShortcutFromTag(ptr->Tag);
    if ( key ) {
      sprintf(buffer,"0x%02x", key);
      Edit12->Text = AnsiString(buffer);
    } else
      Edit12->Text = "";
    if ( ptr->Tag & _LockMask )
      CheckBox2->Checked = true;
    else
      CheckBox2->Checked = false;
    CheckBox3->Checked = ptr->Graphic;
  } else if ( type == "TDiscReel" ) {
    current_tab = DiscReel;
    TDiscReel *ptr = (TDiscReel *)sel_ptr;
    OuterH->Text = IntToStr(ptr->OuterH);
    OuterL->Text = IntToStr(ptr->OuterL);
    InnerH->Text = IntToStr(ptr->InnerH);
    InnerL->Text = IntToStr(ptr->InnerL);
    LampSize->Text = IntToStr(ptr->Lampsize);
    Outline->Text = IntToStr(ptr->Outline);
    DRSteps->Text = IntToStr(ptr->Steps);
    DRStops->Text = IntToStr(ptr->Stops);
    DInvert->Checked = ptr->Inverted;
    Image->Picture->Bitmap->Assign(ptr->Source);
    Overlay->Picture->Bitmap->Assign(ptr->Overlay);
    Mask->Picture->Bitmap->Assign(ptr->LampMask);
    Nbr->Text = IntToStr(_ReelFromTag(ptr->Tag));
    Offset->Text = IntToStr(ptr->Offset);
    LampOffset->Text = IntToStr(ptr->LampOffset);
    Darkness->Text = IntToStr(ptr->Darkness);
    for ( int i = 0; i < 24; i++ )
      DiscLamp[i] = ptr->GetLamp(i);
    UpDown->Position = 1;
    if ( DiscLamp[0] < 256 )
      Lamp->Text = IntToStr(DiscLamp[0]);
    else
      Lamp->Text = "";
  } else if ( type == "TDotmatrix" ) {
    current_tab = DotMatrix;
    TDotmatrix *ptr = (TDotmatrix *)sel_ptr;
    DotMatrixSize->Text = IntToStr(ptr->Size);
  } else
    current_tab = None;

  if ( last_tab && last_tab != current_tab )
    last_tab->TabVisible = false;

  PageControl->ActivePage = current_tab;
  current_tab->TabVisible = true;
  last_tab = current_tab;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::PHeightChange(TObject *Sender)
{
  if ( PHeight->Text != "" && !MainForm->FResizing && !MainForm->FMove )
    if ( PHeight->Text.ToIntDef(0) > 5 )
      sel_ptr->Height = PHeight->Text.ToInt();
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::PWidthChange(TObject *Sender)
{
  if ( PWidth->Text != "" && !MainForm->FResizing && !MainForm->FMove )
    if ( PWidth->Text.ToIntDef(0) > 5 )
      sel_ptr->Width = PWidth->Text.ToInt();
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::PxChange(TObject *Sender)
{
  if ( Px->Text != "" && !MainForm->FResizing && !MainForm->FMove )
    sel_ptr->Left = Px->Text.ToIntDef(5);
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::PyChange(TObject *Sender)
{
  if ( Py->Text != "" && !MainForm->FResizing && !MainForm->FMove )
    sel_ptr->Top = Py->Text.ToIntDef(5);
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::FontClick(TObject *Sender)
{
  FontDialog1->Font = Caption->Font;
  if ( FontDialog1->Execute() ) {
    Caption->Font = FontDialog1->Font;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::ShapeChange(TObject *Sender)
{
  if ( sel_ptr->ClassNameIs("TLamp2") )
    ((TLamp2 *)sel_ptr)->Shape = (TGPShapeType)GShape->ItemIndex;
  else
    ((TFrame2 *)sel_ptr)->Shape = (TBevelShape)FrameShape->ItemIndex;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::OffImageClick(TObject *Sender)
{
Graphics::TBitmap *ptr;

  if ( sel_ptr->ClassNameIs("TLamp2") )
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      OffImage->OffImage->Assign(ptr);
      delete ptr;
      ((TLamp2 *)sel_ptr)->OffImage->Assign(OffImage->OffImage);
      ((TLamp2 *)sel_ptr)->SurfaceType = stBrushImage;
    }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::SegClick(TObject *Sender)
{
TzLed *segs[8] = {
  PropertiesForm->SegA,
  PropertiesForm->SegB,
  PropertiesForm->SegC,
  PropertiesForm->SegD,
  PropertiesForm->SegE,
  PropertiesForm->SegF,
  PropertiesForm->SegG,
  PropertiesForm->SegH
};
int loop;

  for ( loop = 0; loop < 8; loop++ ) {
    segs[loop]->Enabled = false;
    segs[loop]->LEDColor = lctRed;
  }
  ((TzLed *)Sender)->Enabled = true;
  LEDdigit->Tag = ((TzLed *)Sender)->Tag;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::SegDblClick(TObject *Sender)
{
  if ( ((TzLed *)Sender)->LEDColor == lctRed )
    ((TzLed *)Sender)->LEDColor = lctGreen;
  else
    ((TzLed *)Sender)->LEDColor = lctRed;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::OnImage1MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
Graphics::TBitmap *ptr;
Graphics::TBitmap *image_ptr;

  if ( Button == mbLeft )
    if ( !Shift.Contains(ssShift) ) {
      OpenPictureDialog1->FileName = "";
      if ( OpenPictureDialog1->Execute() ) {
        ptr = new Graphics::TBitmap();
        ptr->LoadFromFile(OpenPictureDialog1->FileName);
        ((TLamp2 *)Sender)->OffImage->Assign(ptr);
        switch ( ((TLamp2 *)Sender)->Tag ) {
          case 0:
            image_ptr = ((TLamp2 *)sel_ptr)->OffImage;
            break;
          case 1:
            image_ptr = ((TLamp2 *)sel_ptr)->OnImage1;
            break;
          case 2:
            image_ptr = ((TLamp2 *)sel_ptr)->OnImage2;
            break;
          case 3:
            image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OffBitmap;
            break;
          case 4:
            image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OnBitmap;
            break;
          case 5:
            image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OnBitmap2;
            break;
        }
        if ( ((TLamp2 *)Sender)->Tag < 3 ) {
          if ( GLAutoSize->Checked ) {
            ((TLamp2 *)sel_ptr)->Height = ptr->Height;
            ((TLamp2 *)sel_ptr)->Width = ptr->Width;
            PHeight->Text = IntToStr(ptr->Height);
            PWidth->Text = IntToStr(ptr->Width);
          }
          ((TLamp2 *)sel_ptr)->SurfaceType = stBrushImage;
        }
        image_ptr->Assign(ptr);
        delete ptr;
      }
    } else {
      SaveDialog1->DefaultExt = AnsiString("bmp");
      if ( SaveDialog1->Execute() ) {
//        SaveDialog1->InitialDir = ExtractFilePath(SaveDialog1->FileName);
        ((TLamp2 *)Sender)->OffImage->SaveToFile(SaveDialog1->FileName);
      }
    }
  else if ( Button == mbRight ) {
    ptr = new Graphics::TBitmap();
    ((TLamp2 *)Sender)->OffImage->Assign(ptr);
    switch ( ((TLamp2 *)Sender)->Tag ) {
      case 0:
        image_ptr = ((TLamp2 *)sel_ptr)->OffImage;
        break;
      case 1:
        image_ptr = ((TLamp2 *)sel_ptr)->OnImage1;
        break;
      case 2:
        image_ptr = ((TLamp2 *)sel_ptr)->OnImage2;
        break;
      case 3:
        image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OffBitmap;
        break;
      case 4:
        image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OnBitmap;
        break;
      case 5:
        image_ptr = ((TzcShapeBitColBtn *)sel_ptr)->OnBitmap2;
        break;
    }
    image_ptr->Assign(ptr);
    delete ptr;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::BitmapImageMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
Graphics::TBitmap *ptr;

  if ( Button == mbLeft ) {
    OpenPictureDialog1->FileName = "";
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      BitmapImage->Picture->Bitmap->Assign(ptr);
      if ( BitmapAutoSize->Checked ) {
        ((TImage *)sel_ptr)->Height = ptr->Height;
        ((TImage *)sel_ptr)->Width = ptr->Width;
        PHeight->Text = IntToStr(ptr->Height);
        PWidth->Text = IntToStr(ptr->Width);
      }
      ((TImage *)sel_ptr)->Picture->Bitmap->Assign(ptr);
      delete ptr;
    }
  } else {
    SaveDialog1->DefaultExt = AnsiString("bmp");
    if ( SaveDialog1->Execute() ) {
      ((TImage *)sel_ptr)->Picture->Bitmap->SaveToFile(SaveDialog1->FileName);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::OnLabel1MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
   if ( ((TLabel *)Sender)->Font->Color == clBlack ) {
     OnLabel1->Font->Color = clBlack;
     OnLabel2->Font->Color = clBlack;
     OffLabel->Font->Color = clBlack;
     ((TLabel *)Sender)->Font->Color = clRed;
     ((TLamp2 *)sel_ptr)->State = ((TLabel *)Sender)->Tag;
     if ( ((TLabel *)Sender)->Tag > 0 && NoOutLine->Checked )
       ((TLamp2 *)sel_ptr)->OutlineStyle = psClear;
     else
       ((TLamp2 *)sel_ptr)->OutlineStyle = psSolid;
   }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::ButColourMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  if ( MainForm->ColorDialog1->Execute() )
   ((TShape *)Sender)->Brush->Color = MainForm->ColorDialog1->Color;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::TransparentClick(TObject *Sender)
{
  if ( Transparent->Checked ) {
    ((TLamp2 *)sel_ptr)->Trans = true;
  } else
    ((TLamp2 *)sel_ptr)->Trans = false;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::FrameRaisedClick(TObject *Sender)
{
  ((TFrame2 *)sel_ptr)->Style = ( FrameRaised->Checked == true ? Extctrls::bsRaised : Extctrls::bsLowered);
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::PointsChange(TObject *Sender)
{
  ((TLamp2 *)sel_ptr)->Vectors = Points->Text.ToIntDef(3);
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::GraphicClick(TObject *Sender)
{
  if ( Graphic->Checked )
    ((TLamp2 *)sel_ptr)->SurfaceType = stBrushImage;
  else
    ((TLamp2 *)sel_ptr)->SurfaceType = stBrushOpaque;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::BackgroundImageMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
Graphics::TBitmap *ptr;

  if ( Button == mbLeft ) {
    if ( !Shift.Contains(ssShift) ) {
      OpenPictureDialog1->FileName = "";
      if ( OpenPictureDialog1->Execute() ) {
        ptr = new Graphics::TBitmap();
        ptr->LoadFromFile(OpenPictureDialog1->FileName);
        BackgroundImage->OnImage1->Assign(ptr);
        delete ptr;
      }
    } else {
      SaveDialog1->DefaultExt = AnsiString("bmp");
      if ( SaveDialog1->Execute() ) {
        BackgroundImage->OnImage1->SaveToFile(SaveDialog1->FileName);
      }
    }
  } else if ( Button == mbRight ) {
    ptr = new Graphics::TBitmap();
    BackgroundImage->OnImage1->Assign(ptr);
    delete ptr;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::CheckBox3Click(TObject *Sender)
{
  if ( CheckBox3->Checked )
    ((TzcShapeBitColBtn *)sel_ptr)->Graphic = true;
  else
    ((TzcShapeBitColBtn *)sel_ptr)->Graphic = false;
}
//---------------------------------------------------------------------------


void __fastcall TPropertiesForm::testbuttonClick(TObject *Sender)
{
  switch ( TestButton->Shape ) {
    case sbRectangle:
      TestButton->Shape = sbUpTriangle;
      break;
    case sbUpTriangle:
      TestButton->Shape = sbDnTriangle;
      break;
    case sbDnTriangle:
      TestButton->Shape = sbLTriangle;
      break;
    case sbLTriangle:
      TestButton->Shape = sbRTriangle;
      break;
    case sbRTriangle:
      TestButton->Shape = sbCircle;
      break;
    default:
      TestButton->Shape = sbRectangle;
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::TestButtonMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  switch ( TestButton->Shape ) {
    case sbRectangle:
      TestButton->Shape = sbUpTriangle;
      break;
    case sbUpTriangle:
      TestButton->Shape = sbDnTriangle;
      break;
    case sbDnTriangle:
      TestButton->Shape = sbLTriangle;
      break;
    case sbLTriangle:
      TestButton->Shape = sbRTriangle;
      break;
    case sbRTriangle:
      TestButton->Shape = sbCircle;
      break;
    default:
      TestButton->Shape = sbRectangle;
      break;
  }
  ((TzcShapeBitColBtn *)sel_ptr)->Shape = TestButton->Shape;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::LEDColourMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  switch ( ((TzLed *)Sender)->LEDColor ) {
    case lctRed:
      ((TzLed *)Sender)->LEDColor = lctGreen;
      break;
    case lctGreen:
      ((TzLed *)Sender)->LEDColor = lctyellow;
      break;
    case lctyellow:
      ((TzLed *)Sender)->LEDColor = lctBlue;
      break;
    default:
      ((TzLed *)Sender)->LEDColor = lctRed;
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::AlphaImageMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
Graphics::TBitmap *ptr;
int nbr;

  if ( Button == mbLeft ) {
    if ( !Shift.Contains(ssShift) ) {
      OpenPictureDialog1->FileName = "";
      if ( OpenPictureDialog1->Execute() ) {
        nbr = sel_ptr->Tag;
        ptr = new Graphics::TBitmap();
        ptr->LoadFromFile(OpenPictureDialog1->FileName);
//        if ( ((ptr->Width/64) * 64) == ptr->Width ) {
          if ( MainForm->display[nbr] ) {
            MainForm->display[nbr]->SetBitmap(ptr);
            DrawAlpha(MainForm->display[nbr]);
          }
//          AlphaImage->Picture->Bitmap->Assign(ptr);
//          AlphaImage->Height = ptr->Height;
//          AlphaImage->Width = (ptr->Width/64) * 4;
//        }
        delete ptr;
      }
    } else {
      if ( SaveDialog1->Execute() ) {
        nbr = ((TControl *)Sender)->Tag;
        ptr = new Graphics::TBitmap();
        ptr->Assign(MainForm->display[nbr]->GetBitmap());
        ptr->SaveToFile(SaveDialog1->FileName);
        delete ptr;
      }
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::LampMaskClick(TObject *Sender)
{
Graphics::TBitmap *ptr;

//    OpenPictureDialog1->FileName = "";
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      ((TImage *)Sender)->Picture->Bitmap->Assign(ptr);
      delete ptr;
    }
}
//---------------------------------------------------------------------------



void __fastcall TPropertiesForm::BitmapButtonMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
   if ( ((TLabel *)Sender)->Font->Color == clBlack ) {
     Label40->Font->Color = clBlack;
     Label37->Font->Color = clBlack;
     Label41->Font->Color = clBlack;
     ((TLabel *)Sender)->Font->Color = clRed;
     switch ( ((TLabel *)Sender)->Tag ) {
       case 0:
         ((TzcShapeBitColBtn *)sel_ptr)->State = false;
         ((TzcShapeBitColBtn *)sel_ptr)->State2 = false;
         break;
       case 1:
         ((TzcShapeBitColBtn *)sel_ptr)->State = true;
         ((TzcShapeBitColBtn *)sel_ptr)->State2 = false;
         break;
       case 2:
         ((TzcShapeBitColBtn *)sel_ptr)->State = false;
         ((TzcShapeBitColBtn *)sel_ptr)->State2 = true;
         break;
     }
   }

}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::RoundnessChange(TObject *Sender)
{
  ((TLamp2 *)sel_ptr)->RoundPerc = Roundness->Text.ToIntDef(5);
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::Edit12KeyDown(TObject *Sender, WORD &Key,
      TShiftState Shift)
{
char buffer[6];

  if ( Key < VK_F7 || Key > VK_F12 ) {
    sprintf(buffer,"0x%02x",Key);
    ((TEdit *)Sender)->Text = AnsiString(buffer);
  }
  Key = 0;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::Edit12KeyPress(TObject *Sender, char &Key)
{
  Key = 0;    
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::ClearClick(TObject *Sender)
{
  Edit12->Text = "";
}
//---------------------------------------------------------------------------


void __fastcall TPropertiesForm::Seg16Click(TObject *Sender)
{
TEdit *seg[16] = { Seg0, Seg1, Seg2, Seg3, Seg4, Seg5, Seg6, Seg7,
                   Seg8, Seg9, Seg10, Seg11, Seg12, Seg13, Seg14, Seg15 };

  for ( int i = 0; i < 16; i++ ) {
    if ( Programmable->Checked ) {
      if ( (Seg16->Checked && i > 7) || i < 8 )
        seg[i]->Enabled = true;
      else
        seg[i]->Enabled = false;
    } else
      seg[i]->Enabled = false;
  }
  if ( !Programmable->Checked )
    DigitNumber->Text = IntToStr(sel_ptr->Tag);
  else
    DigitNumber->Text = "";
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::NumberChange(TObject *Sender)
{
  if ( CoinNumber->ItemIndex <= 0 )
    ButtonNumber->Enabled = true;
  else
    ButtonNumber->Enabled = false;
  if ( ButtonNumber->Text == "" )
    CoinNumber->Enabled = true;
  else
    CoinNumber->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::CustomClick(TObject *Sender)
{
  if ( Custom->Checked ) {
    Lamp1->Enabled = true;
    Lamp2->Enabled = true;
    Lamp3->Enabled = true;
  } else {
    Lamp1->Enabled = false;
    Lamp2->Enabled = false;
    Lamp3->Enabled = false;
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::ImageClick(TObject *Sender)
{
Graphics::TBitmap *ptr;

    OpenPictureDialog1->FileName = "";
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      Image->Picture->Bitmap->Assign(ptr);
      delete ptr;
    }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::OverlayClick(TObject *Sender)
{
Graphics::TBitmap *ptr;

    OpenPictureDialog1->FileName = "";
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      Overlay->Picture->Bitmap->Assign(ptr);
      delete ptr;
    }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::MaskClick(TObject *Sender)
{
Graphics::TBitmap *ptr;

    OpenPictureDialog1->FileName = "";
    if ( OpenPictureDialog1->Execute() ) {
      ptr = new Graphics::TBitmap();
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      Mask->Picture->Bitmap->Assign(ptr);
      delete ptr;
    }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::UpDownClick(TObject *Sender,
      TUDBtnType Button)
{
   int value = DiscLamp[UpDown->Position-1];
   if ( value < 256 )
     Lamp->Text = IntToStr(value);
   else
     Lamp->Text = "";
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::LampChange(TObject *Sender)
{
   DiscLamp[UpDown->Position-1] = Lamp->Text.ToIntDef(256);
}
//---------------------------------------------------------------------------


void __fastcall TPropertiesForm::SpeedButton1MouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  int mask = 1 << (UpDown->Position - 1);
  ((TDiscReel *)sel_ptr)->State |= mask;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::SpeedButton1MouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
  int mask = 1 << (UpDown->Position - 1);
  ((TDiscReel *)sel_ptr)->State &= ~mask;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::DrawAlpha(TAlpha *ptr)
{
  Graphics::TBitmap *bmp = new Graphics::TBitmap();
  bmp->Assign(ptr->GetBitmap());
//  AlphaImage->Width = ((bmp->Width / ptr->DigitWidth) / 8) * ptr->DigitWidth;
//  AlphaImage->Height = bmp->Height * 8;
  AlphaImage->Width = (bmp->Width / 64) * 8;
  AlphaImage->Height = bmp->Height * ((bmp->Width / ptr->DigitWidth) / 8);
  AlphaImage->Picture->Bitmap->Width = AlphaImage->Width;
  AlphaImage->Picture->Bitmap->Height = AlphaImage->Height;
  for ( int i = 0; i < bmp->Width / ptr->DigitWidth; i++ ) {
    TRect src = Rect( ptr->DigitWidth * i, 0, ptr->DigitWidth + ptr->DigitWidth * i, bmp->Height);
    int X = i % 8;
    int Y = i / 8;
    TRect dst = Rect( ptr->DigitWidth * X,
                      bmp->Height * Y,
                      ptr->DigitWidth + ptr->DigitWidth * X,
                      bmp->Height + bmp->Height * Y);
    AlphaImage->Picture->Bitmap->Canvas->CopyRect( dst, bmp->Canvas, src);
  }
  delete bmp;
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BRlampsClick(TObject *Sender)
{
  if ( BRlamps->Checked ) {
    BRlamp1->Enabled = true;
    BRlamp2->Enabled = true;
    BRlamp3->Enabled = true;
    BRlamp4->Enabled = true;
    BRlamp5->Enabled = true;
  } else {
    BRlamp1->Enabled = false;
    BRlamp2->Enabled = false;
    BRlamp3->Enabled = false;
    BRlamp4->Enabled = false;
    BRlamp5->Enabled = false;
  }

}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::LampMaskMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
Graphics::TBitmap *ptr;

  if ( Button == mbLeft ) {
    if ( Shift.Contains(ssShift) ) {
      if ( SaveDialog1->Execute() )
        ((TImage *)Sender)->Picture->Bitmap->SaveToFile(SaveDialog1->FileName);
    } else {
      if ( OpenPictureDialog1->Execute() ) {
        ptr = new Graphics::TBitmap();
        ptr->LoadFromFile(OpenPictureDialog1->FileName);
        ((TImage *)Sender)->Picture->Bitmap->Assign(ptr);
        delete ptr;
      }
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::HeightAdjustClick(TObject *Sender,
      TUDBtnType Button)
{
  if ( sel_ptr->ClassNameIs("TFancyReel") )
    ((TFancyReel *)sel_ptr)->RHeight = HeightAdjust->Position;
}
//---------------------------------------------------------------------------

void __fastcall TPropertiesForm::LButtonChange(TObject *Sender)
{
  if ( ComboBox1->ItemIndex <= 0 )
    LButton->Enabled = true;
  else
    LButton->Enabled = false;
  if ( LButton->Text == "" )
    ComboBox1->Enabled = true;
  else
    ComboBox1->Enabled = false;
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BoundsChange1(TObject *Sender)
{
  // V20TODO 5dce5c (433 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::GraphicEditor1Click(TObject *Sender)
{
  // V20TODO 5dfb1c (110 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LoadBitmap1Click(TObject *Sender)
{
  // V20TODO 5dfb8c (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SaveBitmap1Click(TObject *Sender)
{
  // V20TODO 5dfce4 (127 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ExtractBackgroundClick(TObject *Sender)
{
  // V20TODO 5dfd64 (64 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Preview1Click(TObject *Sender)
{
  // V20TODO 5dfda4 (83 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Clear1Click(TObject *Sender)
{
  // V20TODO 5dfdf8 (121 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampShapeChange(TObject *Sender)
{
  // V20TODO 5e0348 (106 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampCheckBoxClick(TObject *Sender)
{
  // V20TODO 5e03b4 (85 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ApplyClick(TObject *Sender)
{
  // V20TODO 5e055c (381 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ButtonShapeChange(TObject *Sender)
{
  // V20TODO 5e06dc (41 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ButtonCheckboxClick(TObject *Sender)
{
  // V20TODO 5e0708 (81 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::UndoClick(TObject *Sender)
{
  // V20TODO 5e07bc (133 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ComponentTextChange(TObject *Sender)
{
  // V20TODO 5e0844 (158 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Copy1Click(TObject *Sender)
{
  // V20TODO 5e08e4 (17 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Paste1Click(TObject *Sender)
{
  // V20TODO 5e08f8 (59 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SetColourClick(TObject *Sender)
{
  // V20TODO 5e0a1c (240 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DefaultClick(TObject *Sender)
{
  // V20TODO 5e0b0c (126 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CopyClick(TObject *Sender)
{
  // V20TODO 5e0b8c (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PasteClick(TObject *Sender)
{
  // V20TODO 5e0bac (142 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampNumberChange(TObject *Sender)
{
  // V20TODO 5e0c3c (361 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ResizeComponentClick(TObject *Sender)
{
  // V20TODO 5e0da8 (224 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e0e88 (66 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e0ecc (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ButtonSplitClick(TObject *Sender)
{
  // V20TODO 5e0f00 (41 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DiscEditChange(TObject *Sender)
{
  // V20TODO 5e13e4 (215 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DiscReelCheckBoxClick(TObject *Sender)
{
  // V20TODO 5e15cc (124 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampNumChange(TObject *Sender)
{
  // V20TODO 5e1698 (159 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampValueChanged(TObject *Sender)
{
  // V20TODO 5e1738 (200 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ReelEditChange(TObject *Sender)
{
  // V20TODO 5e1800 (199 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ReelCheckBoxClick(TObject *Sender)
{
  // V20TODO 5e1c48 (154 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::AlphaEditChange(TObject *Sender)
{
  // V20TODO 5e1f68 (253 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BitmapCheckBoxClick(TObject *Sender)
{
  // V20TODO 5e2068 (96 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LabelTransparentClick(TObject *Sender)
{
  // V20TODO 5e2258 (53 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SegmentClick(TObject *Sender)
{
  // V20TODO 5e2290 (70 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SegmentEditChange(TObject *Sender)
{
  // V20TODO 5e2738 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ButtonEditChange(TObject *Sender)
{
  // V20TODO 5e29d4 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ImageMenuPopup(TObject *Sender)
{
  // V20TODO 5e2bc4 (2573 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ColourMenuPopup(TObject *Sender)
{
  // V20TODO 5e35d4 (213 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampEditChange(TObject *Sender)
{
  // V20TODO 5e36ac (704 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ShortcutKeyDown(TObject *Sender, WORD &Key, TShiftState Shift)
{
  // V20TODO 5e3970 (271 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ShortcutKeyPress(TObject *Sender, System::WideChar &Key)
{
  // V20TODO 5e3a80 (4 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CoinChange(TObject *Sender)
{
  // V20TODO 5e3a84 (560 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelEditChange(TObject *Sender)
{
  // V20TODO 5e3d78 (165 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelCheckBoxClick(TObject *Sender)
{
  // V20TODO 5e3edc (72 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FrameChange(TObject *Sender)
{
  // V20TODO 5e4444 (77 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::AlphaReversedClick(TObject *Sender)
{
  // V20TODO 5e45c0 (54 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LEDEditChange(TObject *Sender)
{
  // V20TODO 5e45f8 (359 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LEDComboChange(TObject *Sender)
{
  // V20TODO 5e4760 (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DiscReelTestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e4950 (109 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DiscReelTestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e49c0 (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FormCloseQuery(TObject *Sender, bool &CanClose)
{
  // V20TODO 5e4a28 (201 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DotMatrixSizeChange(TObject *Sender)
{
  // V20TODO 5e4b9c (225 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CheckboxEditChange(TObject *Sender)
{
  // V20TODO 5e4c80 (187 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 5e4e54 (118 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMReversedClick(TObject *Sender)
{
  // V20TODO 5e4fbc (54 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMDigitEditChange(TObject *Sender)
{
  // V20TODO 5e4ff4 (219 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ProconnSizeChange(TObject *Sender)
{
  // V20TODO 5e518c (166 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::EpochAlphaSizeChange(TObject *Sender)
{
  // V20TODO 5e578c (213 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DotAlphaSizeChange(TObject *Sender)
{
  // V20TODO 5e5864 (164 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ACEEditChange(TObject *Sender)
{
  // V20TODO 5e5c58 (199 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::AceFlipClick(TObject *Sender)
{
  // V20TODO 5e5d20 (77 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMEditChange(TObject *Sender)
{
  // V20TODO 5e5d70 (237 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FormDestroy(TObject *Sender)
{
  // V20TODO 5e5e60 (304 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SpeedButton8MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e5fe0 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SpeedButton8MouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e6010 (40 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::StretchFilterClick(TObject *Sender)
{
  // V20TODO 5e6038 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TestTimerTimer(TObject *Sender)
{
  // V20TODO 5e6068 (276 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ModifyColourClick(TObject *Sender)
{
  // V20TODO 5e617c (68 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SevenSegmentTestClick(TObject *Sender)
{
  // V20TODO 5e61c0 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::AlphaNewChange(TObject *Sender)
{
  // V20TODO 5e62c8 (219 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::AlphaNewCheckboxClick(TObject *Sender)
{
  // V20TODO 5e64f8 (121 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::MaskImage(TObject *Sender)
{
  // V20TODO 5e6574 (405 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ShortcutChange(TObject *Sender)
{
  // V20TODO 5e670c (261 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CharsetClick(TObject *Sender)
{
  // V20TODO 5e6814 (78 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::MatrixAlphaSizeChange(TObject *Sender)
{
  // V20TODO 5e5958 (212 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5e6864 (200 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BorderBorderEditChange(TObject *Sender)
{
  // V20TODO 5e692c (180 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BlockEditChange(TObject *Sender)
{
  // V20TODO 5e6d00 (188 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DigitsChange(TObject *Sender)
{
  // V20TODO 5e7108 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SSCheckboxClick(TObject *Sender)
{
  // V20TODO 5e7384 (88 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BorderClick(TObject *Sender)
{
  // V20TODO 5e749c (75 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BGTransparentClick(TObject *Sender)
{
  // V20TODO 5e74e8 (88 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMVideoSizeClick(TObject *Sender)
{
  // V20TODO 5e7684 (43 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMVideoEditChange(TObject *Sender)
{
  // V20TODO 5e76b0 (190 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SegmentStyleChange(TObject *Sender)
{
  // V20TODO 5e7770 (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SegmentBlockStyleChange(TObject *Sender)
{
  // V20TODO 5e77a4 (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TextTabChange(TObject *Sender, int NewTab, bool &AllowChange)
{
  // V20TODO 5e77d8 (433 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::VideoEditChange(TObject *Sender)
{
  // V20TODO 5e798c (219 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LEDLedClick(TObject *Sender)
{
  // V20TODO 5e7a68 (133 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::IGTVFDChange(TObject *Sender)
{
  // V20TODO 5e7c54 (229 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::EpochMatrixSizeChange(TObject *Sender)
{
  // V20TODO 5e7e34 (168 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PlasmaSizeChange(TObject *Sender)
{
  // V20TODO 5e7edc (168 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BFMColourLedSizeChange(TObject *Sender)
{
  // V20TODO 5e8118 (187 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ResizeBitmapClick(TObject *Sender)
{
  // V20TODO 5e81d4 (270 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DefaultBitmapClick(TObject *Sender)
{
  // V20TODO 5e82e4 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ImageDragDrop(TObject *Sender, TObject *Source, int X, int Y)
{
  // V20TODO 5e8748 (221 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ImageDragOver(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept)
{
  // V20TODO 5e8828 (143 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PasteColourClick(TObject *Sender)
{
  // V20TODO 5e88bc (105 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FillClick(TObject *Sender)
{
  // V20TODO 5e8928 (466 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 5e8be4 (155 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SetTransClick(TObject *Sender)
{
  // V20TODO 5e8c84 (322 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RBChange(TObject *Sender)
{
  // V20TODO 5e9000 (210 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::UpdateMinMax(TObject *Sender)
{
  // V20TODO 5dcb98 (83 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::OffChange(TObject *Sender)
{
  // V20TODO 5e90d4 (77 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ClearAllButtonClick(TObject *Sender)
{
  // V20TODO 5e9124 (80 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PrismStyleClick(TObject *Sender)
{
  // V20TODO 5e9174 (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PrismSpacingChange(TObject *Sender)
{
  // V20TODO 5e91dc (195 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CreateLampMask1Click(TObject *Sender)
{
  // V20TODO 5e92a0 (256 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::DiscReelEditorClick(TObject *Sender)
{
  // V20TODO 5e93a0 (162 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CreateGradientMask1Click(TObject *Sender)
{
  // V20TODO 5e9444 (201 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CreateOverlayClick(TObject *Sender)
{
  // V20TODO 5e95d8 (192 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BackgroundEditChange(TObject *Sender)
{
  // V20TODO 5e9698 (246 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RGBLedNbrChange(TObject *Sender)
{
  // V20TODO 5e9c30 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SSBFillClick(TObject *Sender)
{
  // V20TODO 5e9dc8 (397 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PreviousNextClick(TObject *Sender)
{
  // V20TODO 5e9bd0 (93 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SSBClearClick(TObject *Sender)
{
  // V20TODO 5e9f58 (149 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::MaygayVideoQualityChange(TObject *Sender)
{
  // V20TODO 5ea078 (54 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ButtonOffChange(TObject *Sender)
{
  // V20TODO 5ea0b0 (77 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RGBComboBoxChange(TObject *Sender)
{
  // V20TODO 5ea100 (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RGBMuxLedClick(TObject *Sender)
{
  // V20TODO 5ea14c (324 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::MaygayVideoVerticalClick(TObject *Sender)
{
  // V20TODO 5ea290 (50 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CaptureAllClick(TObject *Sender)
{
  // V20TODO 5ea2c4 (64 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BrightnessChange(TObject *Sender)
{
  // V20TODO 5ea304 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::PageClick(TObject *Sender)
{
  // V20TODO 5ea390 (1848 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelTestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5eab70 (228 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelTestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5eac54 (187 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FlipReelEditChange(TObject *Sender)
{
  // V20TODO 5eaf88 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FlipReelCheckboxClick(TObject *Sender)
{
  // V20TODO 5eb158 (96 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::UpDownAngleClick(TObject *Sender, TUDBtnType Button)
{
  // V20TODO 5eb1b8 (157 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TestReelLamp1Click(TObject *Sender)
{
  // V20TODO 5eb25c (95 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FlipReelTestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5eb2bc (37 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FlipReelTestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5eb2e4 (31 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::CombinedMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 5eb304 (149 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::TransparencyTypeChange(TObject *Sender)
{
  // V20TODO 5eb3a0 (115 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ShowAlphaClick(TObject *Sender)
{
  // V20TODO 5eb414 (63 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::FillWithColourClick(TObject *Sender)
{
  // V20TODO 5eb494 (124 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LightSourceIntensityChange(TObject *Sender)
{
  // V20TODO 5e9b30 (160 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LampReverseClick(TObject *Sender)
{
  // V20TODO 5eb510 (208 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::EffectChange(TObject *Sender)
{
  // V20TODO 5e3cb4 (194 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LoadOverlay1Click(TObject *Sender)
{
  // V20TODO 5eb9d8 (231 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LabelTestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5ebac0 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::LabelTestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5ebae4 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ImageChange(TObject *Sender)
{
  // V20TODO 5ebb08 (116 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Split1Click(TObject *Sender)
{
  // V20TODO 5ebb7c (362 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::Clear2Click(TObject *Sender)
{
  // V20TODO 5ebce8 (18 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RemoveTransparencyClick(TObject *Sender)
{
  // V20TODO 5ebcfc (426 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::RotateClick(TObject *Sender)
{
  // V20TODO 5ebea8 (367 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ExtractFromLampCreator1Click(TObject *Sender)
{
  // V20TODO 5ec018 (450 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::ReelOffColour2Change(TObject *Sender)
{
  // V20TODO 5ec1dc (125 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::SetFontName(TObject *Sender)
{
  // V20TODO 5ec25c (275 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelMaskTypeChange(TObject *Sender)
{
  // V20TODO 5ec370 (125 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelLampMaskChange(TObject *Sender)
{
  // V20TODO 5ec3f0 (47 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TPropertiesForm::BandReelLamp1Change(TObject *Sender)
{
  // V20TODO 5ec420 (344 bytes)
}
//---------------------------------------------------------------------------
