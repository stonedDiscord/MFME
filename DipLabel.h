//---------------------------------------------------------------------------
#ifndef DipLabelH
#define DipLabelH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TDIPLabelForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Label;
    TLabel *DIPNumber;
    TSpeedButton *Apply;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 8 bytes of private/public data at 0x3dc
private:	// User declarations
public:		// User declarations
    __fastcall TDIPLabelForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TDIPLabelForm *DIPLabelForm;
//---------------------------------------------------------------------------
#endif
