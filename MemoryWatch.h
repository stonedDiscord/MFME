//---------------------------------------------------------------------------
#ifndef MemoryWatchH
#define MemoryWatchH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TWatchForm : public TForm
{
__published:	// IDE-managed Components
    TPanel *Panel1;
    TLabel *Label17;
    TEdit *MemAddress;
    TLabel *Label1;
    TComboBox *Type;
    TScrollBar *Scroll;
    TSpeedButton *Reset;
    TComboBox *Columns;
    TLabel *Label2;
    TPaintBox32 *Data;
    TSpeedButton *Label;
    TLabel *Selection;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall TypeChange(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall ColumnsChange(TObject *Sender);
    void __fastcall DataMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall LabelClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 48 bytes of private/public data at 0x400
private:	// User declarations
public:		// User declarations
    __fastcall TWatchForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TWatchForm *WatchForm;
//---------------------------------------------------------------------------
#endif
