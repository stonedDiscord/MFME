//---------------------------------------------------------------------------
#ifndef SizeH
#define SizeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TSizeForm : public TForm
{
__published:	// IDE-managed Components
    TRadioGroup *Width;
    TRadioGroup *Height;
    TSpeedButton *Apply;
    TSpeedButton *Cancel;
    TEdit *SetWidth;
    TEdit *SetHeight;
    TCheckBox *ResetOnClose;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall CheckApply(TObject *Sender);
    void __fastcall CancelClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TSizeForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSizeForm *SizeForm;
//---------------------------------------------------------------------------
#endif
