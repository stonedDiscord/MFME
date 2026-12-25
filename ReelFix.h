//---------------------------------------------------------------------------
#ifndef ReelFixH
#define ReelFixH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TReelFixForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *Clear;
    TSpeedButton *Set;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall UpDown1Click(TObject *Sender, TUDBtnType Button);
    void __fastcall ClearClick(TObject *Sender);
    void __fastcall SetClick(TObject *Sender);
    // V20TODO 40 bytes of private/public data at 0x3d8
private:	// User declarations
public:		// User declarations
    __fastcall TReelFixForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TReelFixForm *ReelFixForm;
//---------------------------------------------------------------------------
#endif
