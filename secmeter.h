//---------------------------------------------------------------------------
#ifndef secmeterH
#define secmeterH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TSECForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 148 bytes of private/public data at 0x3e0
public:		// v10 members with no published v20.1 counterpart
    TEdit *Value1;
    TEdit *Value2;
    TEdit *Value3;
    TEdit *Value4;
    TEdit *Value5;
    TEdit *Value6;
    TEdit *Text1;
    TEdit *Text2;
    TEdit *Text3;
    TEdit *Text4;
    TEdit *Text5;
    TEdit *Text6;
    TEdit *Text7;
    TEdit *Value7;
    TEdit *Text8;
    TEdit *Value8;
private:	// User declarations
public:		// User declarations
    void __fastcall SetText(int nbr, String text);
    void __fastcall SetValue(int nbr, int value);
    __fastcall TSECForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSECForm *SECForm;
//---------------------------------------------------------------------------
#endif
