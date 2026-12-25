//---------------------------------------------------------------------------
#ifndef DiscoH
#define DiscoH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TDiscoForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Base;
    TComboBox *Type;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TEdit *Spacing;
    TLabel *Label4;
    TEdit *LEDSize;
    TLabel *Label5;
    TEdit *RowSize;
    TPanel *OffColour;
    TLabel *Label6;
    TPopupMenu *ColourMenu;
    TMenuItem *SetColour;
    TMenuItem *DefaultColour;
    TMenuItem *CopyColour;
    TMenuItem *PasteColour;
    TMenuItem *ModifyColour;
    TSpeedButton *CreateButton;
    TSpeedButton *DeleteButton;
    TLabel *Label7;
    TEdit *DiffX;
    TUpDown *UpDown1;
    TUpDown *UpDown2;
    TLabel *Label8;
    TEdit *StartPos;
    TUpDown *UpDown5;
    TLabel *Label9;
    TEdit *CentreX;
    TUpDown *UpDown3;
    TLabel *Label10;
    TEdit *CentreY;
    TUpDown *UpDown4;
    TSpeedButton *DefaultButton;
    TLabel *Label11;
    TEdit *DiffY;
    TUpDown *UpDown6;
    TCheckBox *Circular;
    void __fastcall EditChange(TObject *Sender);
    void __fastcall TypeChange(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SetColourClick(TObject *Sender);
    void __fastcall DefaultColourClick(TObject *Sender);
    void __fastcall CopyColourClick(TObject *Sender);
    void __fastcall PasteColourClick(TObject *Sender);
    void __fastcall ModifyColourClick(TObject *Sender);
    void __fastcall OffColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall CreateButtonClick(TObject *Sender);
    void __fastcall DeleteButtonClick(TObject *Sender);
    void __fastcall ColourMenuPopup(TObject *Sender);
    void __fastcall DefaultButtonClick(TObject *Sender);
    // V20TODO 96 bytes of private/public data at 0x468
private:	// User declarations
public:		// User declarations
    __fastcall TDiscoForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TDiscoForm *DiscoForm;
//---------------------------------------------------------------------------
#endif
