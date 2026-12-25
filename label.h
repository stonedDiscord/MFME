//---------------------------------------------------------------------------
#ifndef LabelH
#define LabelH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TLabelForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Label;
    TButton *Apply;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall FormKeyPress(TObject *Sender, System::WideChar &Key);
    // V20TODO 4 bytes of private/public data at 0x3d8
private:	// User declarations
public:		// User declarations
    __fastcall TLabelForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLabelForm *LabelForm;
//---------------------------------------------------------------------------
#endif
