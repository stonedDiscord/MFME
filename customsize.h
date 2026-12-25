//---------------------------------------------------------------------------
#ifndef customsizeH
#define customsizeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TCustomSizeForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *ResWidth;
    TEdit *ResHeight;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TUpDown *UpDown1;
    TUpDown *UpDown2;
    TSpeedButton *Undo;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TSpeedButton *SpeedButton3;
    TSpeedButton *SpeedButton4;
    void __fastcall ResWidthChange(TObject *Sender);
    void __fastcall UndoClick(TObject *Sender);
    void __fastcall SpeedButtonClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 16 bytes of private/public data at 0x400
private:	// User declarations
public:		// User declarations
    __fastcall TCustomSizeForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TCustomSizeForm *CustomSizeForm;
//---------------------------------------------------------------------------
#endif
