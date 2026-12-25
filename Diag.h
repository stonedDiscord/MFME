//---------------------------------------------------------------------------
#ifndef DiagH
#define DiagH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TDataWindow : public TForm
{
__published:	// IDE-managed Components
    TMemo *Data;
    TPanel *Panel1;
    TSpeedButton *ClearButton;
    TCheckBox *Mux5;
    TCheckBox *Reel5;
    TCheckBox *Pic;
    TCheckBox *Misc;
    TCheckBox *DataPak;
    TCheckBox *Eye;
    TCheckBox *Led;
    TCheckBox *RGB;
    TCheckBox *Barbus;
    TCheckBox *Mux6;
    TCheckBox *Reel6;
    TCheckBox *ccTalk;
    void __fastcall ClearButtonClick(TObject *Sender);
    void __fastcall BoxClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    // V20TODO 12 bytes of private/public data at 0x40c
public:		// v10 members with no published v20.1 counterpart
    TSpeedButton *SpeedButton1;
    void __fastcall SpeedButton1Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
    void __fastcall AddMessage(String Message,int unit);
    __fastcall TDataWindow(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TDataWindow *DataWindow;
//---------------------------------------------------------------------------
#endif
