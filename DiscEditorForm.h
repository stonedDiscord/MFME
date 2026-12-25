//---------------------------------------------------------------------------
#ifndef DiscEditorFormH
#define DiscEditorFormH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TDiscReelEditorForm : public TForm
{
__published:	// IDE-managed Components
    TImage32 *Image;
    TSpeedButton *ApplyDisc;
    TLabeledEdit *Stops;
    TLabeledEdit *LampOffset;
    TLabeledEdit *LampNumber;
    TSpeedButton *SelectButton;
    TSpeedButton *RotateC;
    TSpeedButton *RotateCCW;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TImage32 *ReelBand;
    TSpeedButton *LoadReelBand;
    TSpeedButton *DrawBand;
    TLabeledEdit *DrawWidth;
    TLabeledEdit *DrawHeight;
    TLabeledEdit *DrawOffset;
    TLabeledEdit *Radius;
    TLabel *Label30;
    TPanel *OuterColour;
    TSpeedButton *DrawCircle;
    TPanel *InnerColour;
    TLabel *Label1;
    TUpDown *UpDown1;
    TUpDown *UpDown2;
    TUpDown *UpDown3;
    TLabeledEdit *BandStartPosition;
    TUpDown *UpDown4;
    TCheckBox *Direction;
    TCheckBox *FromTop;
    TImage32 *OverlayImage;
    TLabeledEdit *OverlayOuter;
    TLabeledEdit *OverlayInner;
    TUpDown *UpDown5;
    TUpDown *UpDown6;
    TSpeedButton *ApplyOverlay;
    TLabeledEdit *PieWidth;
    TUpDown *UpDown7;
    TCheckBox *Vertical;
    TLabeledEdit *Taper;
    TUpDown *UpDown8;
    TCheckBox *Pie;
    TCheckBox *IncludeInner;
    TLabel *Label2;
    TLabel *Label3;
    TPanel *OverlayColour;
    TLabel *Label4;
    TPopupMenu *ColourMenu;
    TMenuItem *Default;
    TMenuItem *Copy;
    TMenuItem *Paste;
    void __fastcall ApplyDiscClick(TObject *Sender);
    void __fastcall SelectButtonClick(TObject *Sender);
    void __fastcall RotateCClick(TObject *Sender);
    void __fastcall RotateCCWClick(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    void __fastcall LoadReelBandClick(TObject *Sender);
    void __fastcall DrawBandClick(TObject *Sender);
    void __fastcall DrawCircleClick(TObject *Sender);
    void __fastcall DrawChange(TObject *Sender);
    void __fastcall StopsChange(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall DirectionClick(TObject *Sender);
    void __fastcall RadiusClick(TObject *Sender);
    void __fastcall ApplyOverlayClick(TObject *Sender);
    void __fastcall ColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall HeightChange(TObject *Sender);
    void __fastcall DefaultClick(TObject *Sender);
    void __fastcall CopyClick(TObject *Sender);
    void __fastcall PasteClick(TObject *Sender);
    // V20TODO 112 bytes of private/public data at 0x498
private:	// User declarations
public:		// User declarations
    __fastcall TDiscReelEditorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TDiscReelEditorForm *DiscReelEditorForm;
//---------------------------------------------------------------------------
#endif
