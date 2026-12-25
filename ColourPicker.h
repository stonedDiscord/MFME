//---------------------------------------------------------------------------
#ifndef ColourPickerH
#define ColourPickerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TColourForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *Red;
    TPanel *ColourPanel;
    TSpeedButton *Apply;
    TTrackBar *Adjust;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TSpeedButton *Undo;
    TEdit *IntensityValue;
    TLabel *Label6;
    TEdit *Green;
    TEdit *Blue;
    TUpDown *RedValue;
    TUpDown *GreenValue;
    TUpDown *BlueValue;
    TColorDialog *ColorDialog1;
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall AdjustChange(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall UndoClick(TObject *Sender);
    void __fastcall ValueClick(TObject *Sender, TUDBtnType Button);
    void __fastcall EditChange(TObject *Sender);
    void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
    // V20TODO 32 bytes of private/public data at 0x418
private:	// User declarations
public:		// User declarations
    __fastcall TColourForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TColourForm *ColourForm;
//---------------------------------------------------------------------------
#endif
