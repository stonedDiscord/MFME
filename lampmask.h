//---------------------------------------------------------------------------
#ifndef lampmaskH
#define lampmaskH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TLampMaskForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *ApplyButton;
    TEdit *Offsetx;
    TEdit *Offsety;
    TLabel *Label18;
    TLabel *Label15;
    TLabel *Label14;
    TEdit *Diameter;
    TLabel *Label16;
    TLabel *Label17;
    TEdit *DiameterFade;
    TImage32 *Preview;
    TUpDown *DiameterUpDown;
    TUpDown *FadeUpDown;
    TUpDown *OriginX;
    TUpDown *OriginY;
    TPanel *MaskColour;
    TPanel *BackgroundColour;
    TLabel *Label1;
    TColorDialog *ColorDialog;
    TEdit *BGLevel;
    TUpDown *UpDown1;
    TLabel *Label2;
    TEdit *DarkLevel;
    TLabel *Label3;
    TUpDown *UpDown2;
    TUpDown *UpDown3;
    TSpeedButton *ResetButton;
    TLabel *Label4;
    TCheckBox *LockX;
    TCheckBox *LockY;
    TSpeedButton *UndoButton;
    TPopupMenu *ColourMenu;
    TMenuItem *SetColour1;
    TMenuItem *Copy1;
    TMenuItem *Paste1;
    TMenuItem *ModifyColour1;
    void __fastcall ApplyButtonClick(TObject *Sender);
    void __fastcall DrawClick(TObject *Sender);
    void __fastcall MaskColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ResetButtonClick(TObject *Sender);
    void __fastcall PreviewMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall PreviewMouseMove(TObject *Sender, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall PreviewMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall UndoButtonClick(TObject *Sender);
    void __fastcall SetColour1Click(TObject *Sender);
    void __fastcall Copy1Click(TObject *Sender);
    void __fastcall Paste1Click(TObject *Sender);
    void __fastcall ModifyColour1Click(TObject *Sender);
    // V20TODO 80 bytes of private/public data at 0x460
private:	// User declarations
public:		// User declarations
    __fastcall TLampMaskForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLampMaskForm *LampMaskForm;
//---------------------------------------------------------------------------
#endif
