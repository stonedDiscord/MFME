//---------------------------------------------------------------------------
#ifndef progressH
#define progressH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TProgressForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label1;
    TLabel *Label2;
    TImage32 *Bar1;
    TImage32 *Bar2;
    TLabel *Size;
    TLabel *CompSize;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 16 bytes of private/public data at 0x3e8
private:	// User declarations
public:		// User declarations
    __fastcall TProgressForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TProgressForm *ProgressForm;
//---------------------------------------------------------------------------
#endif
