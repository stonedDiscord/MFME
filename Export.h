//---------------------------------------------------------------------------
#ifndef ExportH
#define ExportH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ExtDlgs.hpp>
//---------------------------------------------------------------------------
class TLampExportForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *ExportPath;
    TSpeedButton *Browse;
    TRadioGroup *ExportType;
    TRadioGroup *ImportType;
    TCheckBox *OverWrite;
    TSpeedButton *ExportImage1;
    TGroupBox *GraphicOptions;
    TSpeedButton *ImportImage1;
    TSpeedButton *SetGraphicApply;
    TCheckBox *Transparent;
    TCheckBox *ClearText;
    TCheckBox *NoOutLine;
    TCheckBox *Rectangle;
    TRadioGroup *ExtractType;
    TSpeedButton *ExtractApply;
    TRadioGroup *MaskType;
    TSpeedButton *MaskApply;
    TLabel *Label1;
    TOpenPictureDialog *OpenPictureDialog1;
    TSpeedButton *ExportSheet1;
    TSpeedButton *ImportSheet1;
    TCheckBox *ImportAll;
    TRadioGroup *CopyType;
    TSpeedButton *CopyApply;
    TCheckBox *CreateMissing;
    TCheckBox *ClearUnused;
    TSpeedButton *GameDir;
    void __fastcall ExportTypeClick(TObject *Sender);
    void __fastcall ImportTypeClick(TObject *Sender);
    void __fastcall ExtractTypeClick(TObject *Sender);
    void __fastcall MaskTypeClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall BrowseClick(TObject *Sender);
    void __fastcall ExportImage1Click(TObject *Sender);
    void __fastcall ImportImage1Click(TObject *Sender);
    void __fastcall ExtractApplyClick(TObject *Sender);
    void __fastcall MaskApplyClick(TObject *Sender);
    void __fastcall SetGraphicApplyClick(TObject *Sender);
    void __fastcall ExportSheet1Click(TObject *Sender);
    void __fastcall ImportSheet1Click(TObject *Sender);
    void __fastcall CopyTypeClick(TObject *Sender);
    void __fastcall CopyApplyClick(TObject *Sender);
    void __fastcall CurrentClick(TObject *Sender);
    void __fastcall GameDirClick(TObject *Sender);
    // V20TODO 16 bytes of private/public data at 0x43c
private:	// User declarations
public:		// User declarations
    __fastcall TLampExportForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLampExportForm *LampExportForm;
//---------------------------------------------------------------------------
#endif
