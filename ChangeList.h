//---------------------------------------------------------------------------
#ifndef ChangeListH
#define ChangeListH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TChangeListForm : public TForm
{
__published:	// IDE-managed Components
    TRichEdit *RichEdit1;
    TTimer *Timer1;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3d8
private:	// User declarations
public:		// User declarations
    __fastcall TChangeListForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TChangeListForm *ChangeListForm;
//---------------------------------------------------------------------------
#endif
