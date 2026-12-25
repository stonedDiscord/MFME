//---------------------------------------------------------------------------
#ifndef maskH
#define maskH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TMaskForm : public TForm
{
__published:	// IDE-managed Components
    TTimer *Timer1;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall FormHide(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3d4
private:	// User declarations
public:		// User declarations
    __fastcall TMaskForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TMaskForm *MaskForm;
//---------------------------------------------------------------------------
#endif
