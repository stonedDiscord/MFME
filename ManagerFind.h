//---------------------------------------------------------------------------
#ifndef ManagerFindH
#define ManagerFindH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TManagerFindForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TEdit *Name;
    TBitBtn *Find;
    void __fastcall FindClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall NameChange(TObject *Sender);
    void __fastcall FormKeyPress(TObject *Sender, System::WideChar &Key);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 8 bytes of private/public data at 0x3dc
private:	// User declarations
public:		// User declarations
    __fastcall TManagerFindForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TManagerFindForm *ManagerFindForm;
//---------------------------------------------------------------------------
#endif
