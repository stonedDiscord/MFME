//---------------------------------------------------------------------------
#ifndef RenumberH
#define RenumberH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TRenumberForm : public TForm
{
__published:	// IDE-managed Components
    TLabeledEdit *Offset;
    TSpeedButton *OKButton;
    TSpeedButton *CancelButton;
    void __fastcall OKButtonClick(TObject *Sender);
    void __fastcall CancelButtonClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 8 bytes of private/public data at 0x3dc
private:	// User declarations
public:		// User declarations
    __fastcall TRenumberForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TRenumberForm *RenumberForm;
//---------------------------------------------------------------------------
#endif
