//---------------------------------------------------------------------------
#ifndef LampCreatorH
#define LampCreatorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
#include <Vcl.ExtDlgs.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TLampCreatorForm : public TForm
{
__published:	// IDE-managed Components
    TImage32 *OnImage;
    TOpenPictureDialog *OpenPictureDialog1;
    TSpeedButton *CreateLit;
    TImage32 *Background;
    TImage32 *Result;
    TEdit *Diff;
    TEdit *Filter;
    TSpeedButton *CreateMaskBlack;
    TSpeedButton *CreateMaskWhite;
    TLabel *Label1;
    TLabel *Label2;
    TSavePictureDialog *SavePictureDialog1;
    TSpeedButton *DiffsBlue;
    TSpeedButton *DiffsGreen;
    TSpeedButton *DiffsRed;
    TPopupMenu *PopupMenu1;
    TMenuItem *LoadImage1;
    TMenuItem *UpdateBackground;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TMenuItem *GetBackground;
    TMenuItem *CopyOtherImage1;
    TMenuItem *Preview1;
    TScrollBar *OnBrightness;
    TLabel *Label6;
    TScrollBar *OffBrightness;
    TLabel *Label7;
    TLabel *OnPercent;
    TLabel *OffPercent;
    TSpeedButton *LampWizard;
    TSpeedButton *MaskImages1;
    TSpeedButton *UpdateOns;
    TSpeedButton *UpdateOffs;
    TPanel *TransparentColour;
    TLabel *Label8;
    TColorDialog *ColorDialog1;
    TMenuItem *SetasBackground;
    TMenuItem *SaveImage;
    TScrollBar *OnContrast;
    TLabel *Label9;
    TScrollBar *OffContrast;
    TLabel *Label10;
    TMenuItem *ResetImage;
    TMenuItem *GraphicEditor;
    TSpeedButton *UpdateOns2;
    TLabel *Label11;
    TImage32 *On2Image;
    TScrollBar *On2Brightness;
    TLabel *Label12;
    TLabel *On2Percent;
    TScrollBar *On2Contrast;
    TLabel *Label14;
    TLabel *On2ContrastPercent;
    TLabel *OnContrastPercent;
    TLabel *OffContrastPercent;
    void __fastcall LoadImage1Click(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall CreateLitClick(TObject *Sender);
    void __fastcall UpdateBackgroundClick(TObject *Sender);
    void __fastcall GetBackgroundClick(TObject *Sender);
    void __fastcall PopupMenu1Popup(TObject *Sender);
    void __fastcall CopyOtherImageClick(TObject *Sender);
    void __fastcall Preview1Click(TObject *Sender);
    void __fastcall OnBrightnessChange(TObject *Sender);
    void __fastcall OffBrightnessChange(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall WizardClick(TObject *Sender);
    void __fastcall MaskImages1Click(TObject *Sender);
    void __fastcall TransparentColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall UpdateClick(TObject *Sender);
    void __fastcall SetasBackgroundClick(TObject *Sender);
    void __fastcall SaveImageClick(TObject *Sender);
    void __fastcall OnContrastChange(TObject *Sender);
    void __fastcall OffContrastChange(TObject *Sender);
    void __fastcall ResetImageClick(TObject *Sender);
    void __fastcall GraphicEditorClick(TObject *Sender);
    void __fastcall On2ContrastChange(TObject *Sender);
    void __fastcall On2BrightnessChange(TObject *Sender);
    void __fastcall DiffChange(TObject *Sender);
    void __fastcall FilterChange(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 36 bytes of private/public data at 0x4b0
private:	// User declarations
public:		// User declarations
    __fastcall TLampCreatorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLampCreatorForm *LampCreatorForm;
//---------------------------------------------------------------------------
#endif
