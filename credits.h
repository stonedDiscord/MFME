//---------------------------------------------------------------------------
#ifndef creditsH
#define creditsH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "Mystd.hpp"
#include <Vcl.ExtCtrls.hpp>
#include "zPanel2.hpp"
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TCredit : public TForm
{
__published:	// IDE-managed Components
    TzcURLLabel *zcURLLabel1;
    Tz3DLabel *z3DLabel1;
    TzcURLLabel *zcURLLabel2;
    TImage *Logo;
    TzcCreditScroll *scroll;
    TSpeedButton *CloseButton;
    TLabel *Label1;
    Tz3DLabel *z3DLabel3;
    TzcURLLabel *zcURLLabel3;
    TzcURLLabel *zcURLLabel4;
    TzcURLLabel *zcURLLabel5;
    TLabel *Build;
    TLabel *Label2;
    TLabel *Updates;
    TzcURLLabel *zcURLLabel6;
    TLabel *Label3;
    void __fastcall scrollMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall scrollMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall scrollCompleted(TObject *Sender);
    void __fastcall CloseButtonClick(TObject *Sender);
    void __fastcall LogoClick(TObject *Sender);
    // V20TODO 16 bytes of private/public data at 0x410
private:	// User declarations
public:		// User declarations
    __fastcall TCredit(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TCredit *Credit;
//---------------------------------------------------------------------------
#endif
