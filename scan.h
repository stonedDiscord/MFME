//---------------------------------------------------------------------------
#ifndef scanH
#define scanH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TScanWindow : public TForm
{
__published:	// IDE-managed Components
    TButton *Cancel;
    TLabel *Label9;
    TLabel *Files;
    TLabel *Label1;
    TLabel *Found;
    TLabel *Label2;
    TLabel *FolderName;
    TLabel *Label3;
    TLabel *Added;
    TTimer *Timer1;
    void __fastcall CancelClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    // V20TODO 16 bytes of private/public data at 0x3f8
private:	// User declarations
public:		// User declarations
    bool cancel;
    __fastcall TScanWindow(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TScanWindow *ScanWindow;
//---------------------------------------------------------------------------
#endif
