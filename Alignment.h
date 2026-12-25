//---------------------------------------------------------------------------
#ifndef AlignmentH
#define AlignmentH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TAlignmentForm : public TForm
{
__published:	// IDE-managed Components
    TRadioGroup *Horizontal;
    TRadioGroup *Vertical;
    TSpeedButton *Apply;
    TSpeedButton *Cancel;
    TEdit *SpaceX;
    TEdit *SpaceY;
    TCheckBox *ResetOnClose;
    TSpeedButton *Undo;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall CheckApply(TObject *Sender);
    void __fastcall CancelClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall UndoClick(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3f0
private:	// User declarations
public:		// User declarations
    __fastcall TAlignmentForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TAlignmentForm *AlignmentForm;
//---------------------------------------------------------------------------
#endif
