//---------------------------------------------------------------------------
#ifndef SNAPH
#define SNAPH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TSnapForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *X;
    TEdit *Y;
    TLabel *Label1;
    TLabel *Label2;
    TCheckBox *ShowGrid1;
    TCheckBox *SnapToGrid1;
    void __fastcall Change(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 16 bytes of private/public data at 0x3e8
public:		// v10 members with no published v20.1 counterpart
    TSpeedButton *SpeedButton1;
    void __fastcall SpeedButton1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TSnapForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSnapForm *SnapForm;
//---------------------------------------------------------------------------
#endif
