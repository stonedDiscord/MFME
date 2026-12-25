//---------------------------------------------------------------------------
#ifndef reelgradientH
#define reelgradientH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TReelGradientForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Height;
    TUpDown *HeightUpDown;
    TLabel *Label16;
    TLabel *Label17;
    TUpDown *FadeUpDown;
    TEdit *HeightFade;
    TLabel *Label15;
    TUpDown *OriginUpDown;
    TEdit *Offsety;
    TPanel *MaskColour;
    TLabel *Label18;
    TSpeedButton *Apply;
    TImage32 *Preview;
    TSpeedButton *Mirror;
    TColorDialog *ColorDialog;
    TLabel *Label1;
    TUpDown *UpDown1;
    TEdit *LevelLo;
    TLabel *Label2;
    TUpDown *UpDown2;
    TEdit *LevelHi;
    TLabel *Label3;
    TUpDown *UpDown3;
    TEdit *Offsetx;
    TRadioButton *LeftToRight;
    TRadioButton *RightToLeft;
    TCheckBox *Vertical;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall DrawClick(TObject *Sender);
    void __fastcall MaskColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall MirrorClick(TObject *Sender);
    void __fastcall VerticalClick(TObject *Sender);
    // V20TODO 28 bytes of private/public data at 0x43c
private:	// User declarations
public:		// User declarations
    __fastcall TReelGradientForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TReelGradientForm *ReelGradientForm;
//---------------------------------------------------------------------------
#endif
