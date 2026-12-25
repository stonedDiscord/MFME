//---------------------------------------------------------------------------
#ifndef ExportGameListH
#define ExportGameListH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TExportForm : public TForm
{
__published:	// IDE-managed Components
    TCheckBox *CustomNonRunners;
    TCheckBox *CustomWIPs;
    TSpeedButton *FilteredButton;
    TSpeedButton *FullButton;
    void __fastcall FilteredButtonClick(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3e0
private:	// User declarations
public:		// User declarations
    __fastcall TExportForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TExportForm *ExportForm;
//---------------------------------------------------------------------------
#endif
