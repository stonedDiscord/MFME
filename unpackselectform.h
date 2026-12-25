//---------------------------------------------------------------------------
#ifndef unpackselectformH
#define unpackselectformH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TUnpackNameForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *OrigName;
    TLabel *Label1;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TCheckBox *DataPak;
    TRadioGroup *ROMTypes;
    TLabel *Label2;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    // V20TODO 12 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TUnpackNameForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TUnpackNameForm *UnpackNameForm;
//---------------------------------------------------------------------------
#endif
