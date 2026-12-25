//---------------------------------------------------------------------------
#ifndef SnapshotH
#define SnapshotH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TSnapshotForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *Yes;
    TSpeedButton *No;
    TLabel *Label1;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall NoClick(TObject *Sender);
    void __fastcall YesClick(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    // V20TODO 4 bytes of private/public data at 0x3dc
private:	// User declarations
public:		// User declarations
    __fastcall TSnapshotForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSnapshotForm *SnapshotForm;
//---------------------------------------------------------------------------
#endif
