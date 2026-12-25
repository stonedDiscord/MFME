//---------------------------------------------------------------------------
#ifndef extraH
#define extraH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "interface.h"
//---------------------------------------------------------------------------
class TExtraForm : public GRForm
{
__published:	// IDE-managed Components
    void __fastcall FormResize(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
    void __fastcall FormDestroy(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TExtraForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TExtraForm *ExtraForm;
//---------------------------------------------------------------------------
#endif
