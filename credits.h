//---------------------------------------------------------------------------
#ifndef creditsH
#define creditsH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Buttons.hpp>
#include <ExtCtrls.hpp>
#include "zPanel2.hpp"
//---------------------------------------------------------------------------
class TCredit : public TForm
{
__published:	// IDE-managed Components
    TzcCreditScroll *scroll;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    
private:	// User declarations
public:		// User declarations
    __fastcall TCredit(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TCredit *Credit;
//---------------------------------------------------------------------------
#endif
