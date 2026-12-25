//---------------------------------------------------------------------------
#ifndef CamFormH
#define CamFormH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TDisplayCamsForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Position;
    TPanel *bevel;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall PositionMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall PositionMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall PositionMouseMove(TObject *Sender, TShiftState Shift, int X, int Y);
    // V20TODO 84 bytes of private/public data at 0x3d8
private:	// User declarations
public:		// User declarations
    __fastcall TDisplayCamsForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TDisplayCamsForm *DisplayCamsForm;
//---------------------------------------------------------------------------
#endif
