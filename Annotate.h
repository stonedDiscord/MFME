//---------------------------------------------------------------------------
#ifndef AnnotateH
#define AnnotateH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TAnnotateForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Comment;
    TLabel *Label1;
    TLabel *Label2;
    TEdit *Address;
    TSpeedButton *SpeedButton1;
    TLabel *Label3;
    TEdit *Label;
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall FormKeyPress(TObject *Sender, System::WideChar &Key);
    void __fastcall AddressChange(TObject *Sender);
    // V20TODO 8 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TAnnotateForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TAnnotateForm *AnnotateForm;
//---------------------------------------------------------------------------
#endif
