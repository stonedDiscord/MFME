//---------------------------------------------------------------------------
#ifndef hexviewH
#define hexviewH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class THexViewerForm : public TForm
{
__published:	// IDE-managed Components
    TScrollBar *ScrollBar;
    TPanel *Panel1;
    TEdit *SearchText;
    TSpeedButton *Search;
    TLabel *Type;
    TCheckBox *IgnoreCase;
    TLabel *Label2;
    TRadioButton *TextSearch;
    TRadioButton *HexSearch;
    TEdit *Address;
    TPaintBox32 *Data;
    TSpeedButton *Reset;
    TPopupMenu *PopupMenu1;
    TMenuItem *DisplayCode1;
    TMenuItem *DisplayMemory1;
    TMenuItem *AddReadBP1;
    TMenuItem *AddWriteBP1;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall SearchClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall SearchTypeClick(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall DisplayCode1Click(TObject *Sender);
    void __fastcall DisplayMemory1Click(TObject *Sender);
    void __fastcall AddReadBP1Click(TObject *Sender);
    void __fastcall AddWriteBP1Click(TObject *Sender);
    // V20TODO 76 bytes of private/public data at 0x414
private:	// User declarations
public:		// User declarations
    __fastcall THexViewerForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE THexViewerForm *HexViewerForm;
//---------------------------------------------------------------------------
#endif
