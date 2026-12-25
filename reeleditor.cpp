//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdlib.h>
#include "reeleditor.h"
#include "interface.h"
#include "band.h"
#include "createband.h"

#define SHEIGHT 56
#define SWIDTH 80

//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TReelEditorForm *ReelEditorForm;

//---------------------------------------------------------------------------
__fastcall TReelEditorForm::TReelEditorForm(TComponent* Owner)
    : TForm(Owner)
{
int X, Y;
TRect rect;
int stops;

  BigReel->Canvas->Brush->Color = clWhite;
  Overlay->Canvas->Brush->Color = clWhite;
  Reels[0] = Reel1;
  Reels[1] = Reel2;
  Reels[2] = Reel3;
  Reels[3] = Reel4;
  Reels[4] = Reel5;
  Reels[5] = Reel6;
  Reels[6] = Reel7;
  Reels[7] = Reel8;
  Reels[8] = Reel9;
  Reels[9] = Reel10;

  for ( X = 0; X < NBR_REELS; X++ ) {
    Reels[X]->Picture->Bitmap->Width = SWIDTH;
    if ( MainForm->Reels[X] ) {
      switch ( MainForm->ReelType[X] ) {
        case RT_REEL:
          stops = ((TReel *)MainForm->Reels[X])->Stops;
          Reels[X]->Height = stops * 21;
          Reels[X]->Picture->Bitmap->Height = stops * SHEIGHT;
          for ( Y = 0; Y < NBR_STOPS; Y++ ) {
            if ( ((TReel *)MainForm->Reels[X])->GetBitmap(Y) != NULL ) {
              rect = Rect( 0, SHEIGHT * Y, SWIDTH, SHEIGHT + SHEIGHT * Y);
              Reels[X]->Picture->Bitmap->Canvas->StretchDraw(rect,((TReel *)MainForm->Reels[X])->GetBitmap(Y));
            }
          }
          break;
        case RT_FANCY:
          stops = ((TFancyReel *)MainForm->Reels[X])->Stops;
          Reels[X]->Height = stops * 21;
          Reels[X]->Picture->Bitmap->Assign(((TFancyReel *)MainForm->Reels[X])->GetBand());
          Reels[X]->Picture->Bitmap->Height = stops * SHEIGHT;
          break;
        case RT_BAND:
          stops = ((TBandReel *)MainForm->Reels[X])->Stops;
          Reels[X]->Height = stops * 21;
          Reels[X]->Picture->Bitmap->Assign(((TBandReel *)MainForm->Reels[X])->GetBand());
          Reels[X]->Picture->Bitmap->Height = stops * SHEIGHT;
          break;
      }
    } else {
      Reels[X]->Height = 25 * 21;
      Reels[X]->Picture->Bitmap->Height = 25 * SHEIGHT;
      Reels[X]->Picture->Bitmap->Canvas->Brush->Color = clWhite;
      Reels[X]->Picture->Bitmap->Canvas->FillRect(Rect(0,0,SWIDTH,25*SHEIGHT));
    }
  }
  CreateBandForm->BandHeight->Text = IntToStr(SHEIGHT);
  CreateBandForm->BandWidth->Text = IntToStr(SWIDTH);
  HasImage = false;
  Apply->Enabled = false;
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ApplyClick(TObject *Sender)
{
int X, Y;
Graphics::TBitmap *ptr;

  MainForm->LayoutChanged();
  for ( X = 0; X < NBR_REELS; X++ ) {
    if ( MainForm->Reels[X] ) {
      switch ( MainForm->ReelType[X] ) {
        case RT_REEL:
          for ( Y = 0; Y < NBR_STOPS; Y++ ) {
            ptr = GetSymbol( Y, Reels[X] );
            ((TReel *)MainForm->Reels[X])->SetBitmap( Y, ptr);
            delete ptr;
          }
          ((TReel *)MainForm->Reels[X])->DrawReels();
          ((TReel *)MainForm->Reels[X])->Draw();
          break;
        case RT_FANCY:
          ((TFancyReel *)MainForm->Reels[X])->SetBand(Reels[X]->Picture->Bitmap);
          break;
        case RT_BAND:
          ((TBandReel *)MainForm->Reels[X])->SetBand(Reels[X]->Picture->Bitmap);
          break;
      }
    }
  }
  Apply->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::ImageDrop(TObject *Sender, TObject *Source,
      int X, int Y)
{
Graphics::TBitmap *ptr;

  if ( Source != BigReel && Source != Overlay )
    ptr = GetSymbol(drag_symbol, (TImage *)Source);
  else
    ptr = ((TImage *)Source)->Picture->Bitmap;
  SetSymbol( Y / 21, (TImage *)Sender, ptr);
  if ( Source != BigReel && Source != Overlay )
    delete ptr;
    Apply->Enabled = true;
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::CopyToBigReel(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y)
{
    if ( Button == mbLeft ) {
      if ( 1 ) {
        Graphics::TBitmap *ptr = GetSymbol(Y/21,(TImage *)Sender);
        BigReel->Picture->Bitmap->Assign(ptr);
        delete ptr;
        HasImage = true;
      } else {
        BigReel->Canvas->Brush->Color = clWhite;
        BigReel->Canvas->FillRect(BigReel->Canvas->ClipRect);
        HasImage = false;
      }
      if ( !((TImage *)Sender)->Picture->Bitmap->Empty ) {
        ((TImage *)Sender)->BeginDrag(false,0);
        drag_symbol = Y / 21;
      }
    } else {
      int row = Y / 21;
      TRect rect = Rect(0, row * SWIDTH, SHEIGHT, SWIDTH + row * SWIDTH);
      ((TImage *)Sender)->Picture->Bitmap->Canvas->FillRect(rect);
      Apply->Enabled = true;
    }
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::ImageDragOver(TObject *Sender, TObject *Source,
      int X, int Y, TDragState State, bool &Accept)
{
  if ( drag_symbol == ( Y / 21 ) && Sender == Source )
    Accept = FALSE;
  else
    Accept = TRUE;
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SaveImagesClick(TObject *Sender)
{
int X, Y;
char FileName[8];
String Path;

  SaveDialog1->Filter = "BMP files (*.bmp)|*.bmp";
  SaveDialog1->DefaultExt = "bmp";
  if ( SaveDialog1->Execute() ) {
    Path = ExtractFilePath(SaveDialog1->FileName);
    Graphics::TBitmap *ptr;
    for ( X = 0; X < NBR_REELS; X++ ) {
      for ( Y = 0; Y < NBR_STOPS; Y++ ) {
        ptr = GetSymbol( Y, Reels[X] );
//        if ( !Images[X][Y]->Picture->Bitmap->Empty ) {
          sprintf( FileName, "%d%02d.bmp", X, Y + 1);
        ptr->SaveToFile(Path + AnsiString(FileName));
        delete ptr;
      }
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::LoadImagesClick(TObject *Sender)
{
int count;
String bmp_file;
int image_nbr;
int reel_nbr;
int nbr_images;
int id;
bool updated = false;
  OpenPictureDialog1->Filter = "Reel Images (*.bmp)|*.bmp";
  OpenPictureDialog1->DefaultExt = AnsiString("bmp");
  OpenPictureDialog1->Options << ofFileMustExist;

  if ( OpenPictureDialog1->Execute() ) {
    Graphics::TBitmap *ptr = new Graphics::TBitmap();
    nbr_images = OpenPictureDialog1->Files->Count;
    for ( count = 0; count < nbr_images; count++ ) {
      bmp_file = OpenPictureDialog1->Files->Strings[count];
      if ( bmp_file.Length() > 6 ) {
        id = StrToIntDef(bmp_file.SubString( bmp_file.Pos(".") - 3, 3), 65535);
        if ( id > 0 && id < 925 ) {
          reel_nbr = id/100;
          image_nbr = (id % 100)-1;
          ptr->LoadFromFile(bmp_file);
          SetSymbol( image_nbr, Reels[reel_nbr], ptr);
          updated = true;
        }
      }
    }
    delete ptr;
  }
  if ( updated )
    Apply->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::ClearClick(TObject *Sender)
{
int X;

  for ( X = 0; X < NBR_REELS; X++ )
    Reels[X]->Picture->Bitmap->Canvas->FillRect(Rect(0,0,Reels[X]->Picture->Bitmap->Width,Reels[X]->Picture->Bitmap->Height));
  Apply->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::DefaultClick(TObject *Sender)
{
int X, Y, width, height;
String Text;
TFont *font;
TColor Colors[5] = { clRed, clYellow, clGreen, clBlue, clTeal };
Graphics::TBitmap *ptr = new Graphics::TBitmap();

  ptr->Width = SWIDTH;
  ptr->Height = SHEIGHT;
  font = new TFont();
  font->Charset = 0;
  font->Height = 60;
  font->Name = "Challenge Extra Bold";
  ptr->Canvas->Font = font;
  ptr->Canvas->Brush->Color = clWhite;
  for ( X = 0; X < NBR_REELS; X++ ) {
    int stops = Reels[X]->Picture->Bitmap->Height / SHEIGHT;
    for ( Y = 0; Y < stops; Y++ ) {
      ptr->Canvas->FillRect(Rect(0,0,ptr->Width,ptr->Height));
//      ClearImage(Images[X][Y],clWhite);
//      Images[X][Y]->Picture->Bitmap->Width = 30;
//      Images[X][Y]->Picture->Bitmap->Height = 20;
      Text = IntToStr(Y + 1);
//      Images[X][Y]->Canvas->Font = font;
      ptr->Canvas->Font->Color = Colors[Y % 4];
      width = ptr->Canvas->TextWidth(Text);
      height = ptr->Canvas->TextHeight(Text);
      ptr->Canvas->TextOut((SWIDTH - width) / 2 ,( SHEIGHT - height) / 2, Text);
      Reels[X]->Picture->Bitmap->Canvas->Draw(0,SHEIGHT*Y,ptr);
    }
  }
  delete font;
  delete ptr;
  Apply->Enabled = true;
}
//---------------------------------------------------------------------------


void __fastcall TReelEditorForm::Font2Click(TObject *Sender)
{
  FontDialog2->Font = TextFont->Font;
  if ( FontDialog2->Execute() ) {
    TextFont->Font = FontDialog2->Font;
  }
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::AddNumberClick(TObject *Sender)
{
  int ogx, ogy;
  unsigned int Flags;
  TRect TxtRect;

  // Add Symbol
  // Panel: SymbFontPrev
  // Caption: EditSymbol
  BigReel->Picture->Bitmap->Canvas->Pen->Mode=pmCopy;
  BigReel->Picture->Bitmap->Canvas->Pen->Color=SymFont->Brush->Color;
  BigReel->Picture->Bitmap->Canvas->Brush->Color=SymFont->Brush->Color;
  BigReel->Picture->Bitmap->Canvas->Brush->Style = bsSolid;
  BigReel->Picture->Bitmap->Canvas->Font=SymFont->Font;
  ogy=BigReel->Picture->Bitmap->Canvas->TextHeight("W")+10;
  ogx=ogy;
  BigReel->Picture->Bitmap->Canvas->Ellipse(BigReel->Picture->Bitmap->Width-ogx-5,
  BigReel->Picture->Bitmap->Height-ogy-5,
  BigReel->Picture->Bitmap->Width-5,
  BigReel->Picture->Bitmap->Height-5);
  TxtRect.Top=BigReel->Picture->Bitmap->Height-ogy-1;
  TxtRect.Left=BigReel->Picture->Bitmap->Width-ogx-2;
  TxtRect.Bottom=TxtRect.Top+(ogy-5);
  TxtRect.Right=TxtRect.Left+(ogx-5);
  Flags=DT_EXPANDTABS | DT_VCENTER | DT_CENTER;
  Flags=DrawTextBiDiModeFlags(Flags);
  DrawText(BigReel->Picture->Bitmap->Canvas->Handle, Symbol->Text.c_str(), -1, &TxtRect, Flags);
}
//---------------------------------------------------------------------------


void __fastcall TReelEditorForm::BigReelMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y,
      TCustomLayer *Layer)
{
  if ( Button == mbLeft && !Shift.Contains(ssShift) && HasImage )
      BigReel->BeginDrag(false,0);
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::AddTextClick(TObject *Sender)
{
  int ogx, ogy;
  unsigned int Flags;
  TRect TxtRect;

  // Add Text
  // Panel: TextFontPrev
  // Caption: EditText
  BigReel->Picture->Bitmap->Canvas->Pen->Mode=pmCopy;
  BigReel->Picture->Bitmap->Canvas->Pen->Color=TextFont->Brush->Color;
  BigReel->Picture->Bitmap->Canvas->Brush->Color=TextFont->Brush->Color;
  BigReel->Picture->Bitmap->Canvas->Brush->Style = bsSolid;
  BigReel->Picture->Bitmap->Canvas->Font=TextFont->Font;
  ogy=BigReel->Picture->Bitmap->Canvas->TextHeight("W")+10;
  ogx=BigReel->Picture->Bitmap->Canvas->TextWidth(Word->Text)+10;
  BigReel->Picture->Bitmap->Canvas->RoundRect(((BigReel->Picture->Bitmap->Width / 2)-(ogx / 2)),
      BigReel->Picture->Bitmap->Height-ogy-5,
      ((BigReel->Picture->Bitmap->Width / 2)+(ogx / 2)),
      BigReel->Picture->Bitmap->Height-5, ogx / 2, ogy / 2);
  TxtRect.Top=BigReel->Picture->Bitmap->Height-ogy;
  TxtRect.Left=((BigReel->Picture->Bitmap->Width / 2)-(ogx / 2)+2);
  TxtRect.Bottom=TxtRect.Top+(ogy-5);
  TxtRect.Right=TxtRect.Left+(ogx-5);
  Flags=DT_EXPANDTABS | DT_VCENTER | DT_CENTER;
  Flags=DrawTextBiDiModeFlags(Flags);
  DrawText(BigReel->Picture->Bitmap->Canvas->Handle, Word->Text.c_str(), -1, &TxtRect, Flags);
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::Font1Click(TObject *Sender)
{
  FontDialog1->Font = SymFont->Font;
  if ( FontDialog1->Execute() ) {
    SymFont->Font = FontDialog1->Font;
  }
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ClearImage(TImage *Sender, TColor colour)
{
  Sender->Picture->Bitmap->Assign(NULL);
  Sender->Picture->Bitmap->Width = Sender->Width;
  Sender->Picture->Bitmap->Height = Sender->Height;
  Sender->Canvas->Brush->Color = colour;
  Sender->Canvas->FillRect(((TImage *)Sender)->Canvas->ClipRect);
  Sender->Repaint();
  Sender->Picture->Bitmap->Assign(NULL);
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::DeleteRow(TObject *Sender)
{
int i, row;
TRect rect;

  row = ((TControl *)Sender)->Tag;
  for ( i = 0; i < NBR_REELS; i++ ) {
    rect = Rect(0, row * 70, 90, 70 + row * 70);
    Reels[i]->Picture->Bitmap->Canvas->FillRect(rect);
  }
  Apply->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::DeleteColumn(TObject *Sender)
{
int row;

  row = ((TControl *)Sender)->Tag;
  Reels[row]->Picture->Bitmap->Canvas->FillRect(Rect(0,0,Reels[row]->Picture->Bitmap->Width,Reels[row]->Picture->Bitmap->Height));
  Apply->Enabled = true;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::DoneClick(TObject *Sender)
{
  Close();
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::FormCloseQuery(TObject *Sender, bool &CanClose)
{

  if ( Apply->Enabled )
    if ( Application->MessageBox("Symbols changed, Are you sure ?", "Confirm", MB_OKCANCEL | MB_ICONSTOP | MB_DEFBUTTON2) == ID_CANCEL )
      CanClose = false;
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::AddBoxClick(TObject *Sender)
{
int thickness, offset;

  thickness = Thickness->Text.ToIntDef(10);
  offset = Offset->Text.ToIntDef(6);
  BigReel->Picture->Bitmap->Canvas->Pen->Color = clBlack;
  BigReel->Picture->Bitmap->Canvas->Pen->Width = thickness;
  BigReel->Picture->Bitmap->Canvas->MoveTo( offset, offset);
  BigReel->Picture->Bitmap->Canvas->LineTo( BigReel->Picture->Bitmap->Width - offset, offset);
  BigReel->Picture->Bitmap->Canvas->LineTo( BigReel->Picture->Bitmap->Width - offset, BigReel->Picture->Bitmap->Height -offset );
  BigReel->Picture->Bitmap->Canvas->LineTo( offset, BigReel->Picture->Bitmap->Height - offset);
  BigReel->Picture->Bitmap->Canvas->LineTo( offset, offset);
  HasImage = true;

}
//---------------------------------------------------------------------------


void __fastcall TReelEditorForm::LoadOverlayClick(TObject *Sender)
{
  OpenPictureDialog1->FileName = "";
  if ( OpenPictureDialog1->Execute() ) {
    Overlay->Picture->Bitmap->LoadFromFile(OpenPictureDialog1->FileName);
    Overlay->Transparent = true;
  }
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::AddOverlayClick(TObject *Sender)
{
  BigReel->Picture->Bitmap->Canvas->Draw(0,0, Overlay->Picture->Bitmap);
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::LoadBand1Click(TObject *Sender)
{
int reel_nbr, stops, loop, width, height;
Graphics::TBitmap *ptr = new Graphics::TBitmap();
Graphics::TBitmap *sym = new Graphics::TBitmap();
TRect symrect;
static int Stops[] = { 8, 12, 16, 20, 24, 25 };

  OpenPictureDialog1->Filter = "Reel Band (*.bmp)|*.bmp";
  OpenPictureDialog1->DefaultExt = AnsiString("bmp");
  OpenPictureDialog1->Options << ofFileMustExist;

  OpenPictureDialog1->FileName = "";
  if ( OpenPictureDialog1->Execute() ) {
    if ( LoadBandForm->ShowModal() == mrOk ) {
      ptr->LoadFromFile(OpenPictureDialog1->FileName);
      reel_nbr = LoadBandForm->Reel->ItemIndex;
      stops = Stops[LoadBandForm->Stops->ItemIndex];
      height = ptr->Height / stops;
      width = ptr->Width;
      sym->Width = width;
      sym->Height = height;
      Reels[reel_nbr]->Height = stops * 21;
      Reels[reel_nbr]->Picture->Bitmap->Height = stops * SHEIGHT;
      Reels[reel_nbr]->Picture->Bitmap->Width = SWIDTH;
      symrect = Rect( 0, 0, width, height);
      for ( loop = 0; loop < stops; loop++ ) {
        sym->Canvas->CopyRect( symrect, ptr->Canvas,
                               Rect(0, height * loop, width, height + height *loop));
        SetSymbol(loop, Reels[reel_nbr], sym);
      }
      delete sym;
      delete ptr;
      Apply->Enabled = true;
    }
  }
}
//---------------------------------------------------------------------------


void __fastcall TReelEditorForm::SpeedButton1Click(TObject *Sender)
{
      OpenPictureDialog1->FileName = "";
      if ( OpenPictureDialog1->Execute() ) {
        BigReel->Picture->Bitmap->LoadFromFile(OpenPictureDialog1->FileName);
        HasImage = true;
      }
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::FormClose(TObject *Sender, TCloseAction &Action)
{
int X;

  for ( X = 0; X < NBR_REELS; X++ )
    delete Reels[X];
  Release();
  ReelEditorForm = NULL;
}
//---------------------------------------------------------------------------


void __fastcall TReelEditorForm::FontBGClick(TObject *Sender)
{
   // Select new Font BG Color
   // First pull the existing color
   ColorDialog1->Color=((TPanel *)(Sender))->Color;

   // And request another
   if (ColorDialog1->Execute())
      ((TPanel *)(Sender))->Color=ColorDialog1->Color; // And apply if OK
}
//---------------------------------------------------------------------------

void __fastcall TReelEditorForm::SaveBandsClick(TObject *Sender)
{
int X, stops, height, width, reel;
String Path;
Graphics::TBitmap *band = new Graphics::TBitmap();
Graphics::TBitmap *ptr;
static int Stops[] = { 8, 12, 16, 20, 24, 25 };
TRect rect;

  SaveDialog1->Filter = "BMP files (*.bmp)|*.bmp";
  SaveDialog1->DefaultExt = "bmp";
  if ( CreateBandForm->ShowModal() == mrOk ) {
    band->PixelFormat = pf24bit;
    reel = CreateBandForm->Reel->ItemIndex;
    stops = Stops[CreateBandForm->Stops->ItemIndex];
    height = CreateBandForm->BandHeight->Text.ToIntDef(0);
    width = CreateBandForm->BandWidth->Text.ToIntDef(0);
    band->Height = stops * height;
    band->Width = width;
    for ( X = 0; X < stops; X++ ) {
      rect = Rect(0, X*height, width, height+X*height);
      ptr = GetSymbol(X,Reels[reel]);
      band->Canvas->StretchDraw(rect,ptr);
      delete ptr;
    }
    if ( SaveDialog1->Execute() ) {
      Path = ExtractFilePath(SaveDialog1->FileName);
      band->SaveToFile(SaveDialog1->FileName);
      delete band;
    }
  }
}
//---------------------------------------------------------------------------

Graphics::TBitmap * __fastcall TReelEditorForm::GetSymbol(int symbol, TImage *source)
{
Graphics::TBitmap *ptr = new Graphics::TBitmap();
TRect rect;
int width, height;

  height = source->Picture->Bitmap->Height / ( source->Height/21);
  width  =  source->Picture->Bitmap->Width;
  ptr->Height = height;
  ptr->Width = width;
  rect = Rect(0, symbol * height, width, height + symbol * height);
  ptr->Canvas->CopyRect(Rect(0,0,width,height), source->Picture->Bitmap->Canvas, rect);

  return ptr;
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SetSymbol(int symbol, TImage *dest, Graphics::TBitmap *src)
{
TRect rect;

  rect = Rect( 0, SHEIGHT * symbol, SWIDTH, SHEIGHT + SHEIGHT * symbol);
  dest->Picture->Bitmap->Canvas->StretchDraw(rect,src);
}
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::TxtFontClick(TObject *Sender)
{
  // V20TODO 5ee46c (60 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SymbolFontClick(TObject *Sender)
{
  // V20TODO 5ee9cc (60 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ReelDragOver(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept)
{
  // V20TODO 5ef690 (53 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::FormShow(TObject *Sender)
{
  // V20TODO 5ef6c8 (8 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ColumnMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y)
{
  // V20TODO 5ef6d0 (66 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Clear1Click(TObject *Sender)
{
  // V20TODO 5ef75c (15 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::LoadBand2Click(TObject *Sender)
{
  // V20TODO 5ef76c (763 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SaveBand1Click(TObject *Sender)
{
  // V20TODO 5efa68 (807 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::MenuItem1Click(TObject *Sender)
{
  // V20TODO 5efd90 (459 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::AddOverlay1Click(TObject *Sender)
{
  // V20TODO 5eff5c (35 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::UndoClick(TObject *Sender)
{
  // V20TODO 5eff80 (86 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::GraphicEditor1Click(TObject *Sender)
{
  // V20TODO 5effd8 (205 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ImageMenuPopup(TObject *Sender)
{
  // V20TODO 5f00a8 (242 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::OverlayMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 5f019c (69 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ScrollClick(TObject *Sender)
{
  // V20TODO 5f0854 (381 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Undo1Click(TObject *Sender)
{
  // V20TODO 5f09d4 (81 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::PreviewClick(TObject *Sender)
{
  // V20TODO 5f0a48 (187 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ScratchDrag(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept)
{
  // V20TODO 5f0b04 (74 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ScratchDrop(TObject *Sender, TObject *Source, int X, int Y)
{
  // V20TODO 5f0b50 (877 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ScratchMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer)
{
  // V20TODO 5f0ecc (83 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::DefaultVertClick(TObject *Sender)
{
  // V20TODO 5f0f20 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Clear2Click(TObject *Sender)
{
  // V20TODO 5f1344 (18 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::LoadScratcthpad1Click(TObject *Sender)
{
  // V20TODO 5f1358 (402 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SaveScratchpad1Click(TObject *Sender)
{
  // V20TODO 5f166c (384 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Clear3Click(TObject *Sender)
{
  // V20TODO 5f17ec (131 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ReverseClick(TObject *Sender)
{
  // V20TODO 5f1870 (444 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::CopyToScratchClick(TObject *Sender)
{
  // V20TODO 5f1a2c (521 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::CopyClick(TObject *Sender)
{
  // V20TODO 5f1c44 (154 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::PasteClick(TObject *Sender)
{
  // V20TODO 5f1ce0 (78 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::RollClick(TObject *Sender)
{
  // V20TODO 5f1db0 (226 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::LoadBitmaps1Click(TObject *Sender)
{
  // V20TODO 5f2648 (466 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::RollUpClick(TObject *Sender)
{
  // V20TODO 5f2978 (617 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::BrowserClick(TObject *Sender)
{
  // V20TODO 5f2be4 (44 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::LoadScratchpad(TObject *Sender)
{
  // V20TODO 5f14ec (382 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SplitTwoClick(TObject *Sender)
{
  // V20TODO 5f2c10 (340 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Preview1Click(TObject *Sender)
{
  // V20TODO 5f2d64 (75 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ResizeBand1Click(TObject *Sender)
{
  // V20TODO 5f2db0 (131 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ResizeBand(TObject *Sender)
{
  // V20TODO 5f2e34 (309 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ReelUpdated(TObject *Sender)
{
  // V20TODO 5f2624 (34 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SaveBands1Click(TObject *Sender)
{
  // V20TODO 5f2f90 (877 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::DefaultBGColourClick(TObject *Sender)
{
  // V20TODO 5f35f4 (46 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SetColour1Click(TObject *Sender)
{
  // V20TODO 5f3624 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Copy1Click(TObject *Sender)
{
  // V20TODO 5f362c (34 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Paste1Click(TObject *Sender)
{
  // V20TODO 5f3650 (36 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::SplitThreeClick(TObject *Sender)
{
  // V20TODO 5f3674 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Copy2Click(TObject *Sender)
{
  // V20TODO 5f3830 (26 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Paste2Click(TObject *Sender)
{
  // V20TODO 5f384c (26 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::BorderXChange(TObject *Sender)
{
  // V20TODO 5f3a24 (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::BorderYChange(TObject *Sender)
{
  // V20TODO 5f3a8c (103 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::RollClickOverlay(TObject *Sender)
{
  // V20TODO 5f3af4 (671 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::LoadImages2Click(TObject *Sender)
{
  // V20TODO 5f3df0 (1135 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::DefaultHorzClick(TObject *Sender)
{
  // V20TODO 5f4260 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Rotate1801Click(TObject *Sender)
{
  // V20TODO 5f4684 (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::Flip1Click(TObject *Sender)
{
  // V20TODO 5f46a0 (28 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::ConvertToHorizontal1Click(TObject *Sender)
{
  // V20TODO 5f46bc (502 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::BigReelMenuPopup(TObject *Sender)
{
  // V20TODO 5f48dc (89 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::BigReelChange(TObject *Sender)
{
  // V20TODO 5f4938 (280 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::OverlayChange(TObject *Sender)
{
  // V20TODO 5f4a50 (280 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::GraphicEditor2Click(TObject *Sender)
{
  // V20TODO 5f4b68 (101 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TReelEditorForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 5f4be8 (934 bytes)
}
//---------------------------------------------------------------------------
