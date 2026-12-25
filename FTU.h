//---------------------------------------------------------------------------
#ifndef FTUH
#define FTUH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TFTUForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *SpeedButton1;
    TShape *Result;
    TShape *Port1_1;
    TShape *Port1_2;
    TShape *Port1_3;
    TShape *Port1_4;
    TShape *Port1_5;
    TShape *Port1_6;
    TShape *Port1_7;
    TShape *Port1_8;
    TShape *Port2_1;
    TShape *Port2_2;
    TShape *Port2_3;
    TShape *Port2_4;
    TShape *Port2_5;
    TShape *Port2_6;
    TShape *Port2_7;
    TShape *Port2_8;
    TShape *Port3_1;
    TShape *Port3_2;
    TShape *Port3_3;
    TShape *Port3_4;
    TShape *Port3_5;
    TShape *Port3_6;
    TShape *Port3_7;
    TShape *Port3_8;
    TTimer *Timer1;
    TSpeedButton *SpeedButton2;
    TSpeedButton *SpeedButton3;
    TSpeedButton *SpeedButton4;
    TSpeedButton *SpeedButton5;
    TSpeedButton *SpeedButton6;
    TSpeedButton *SpeedButton7;
    TSpeedButton *SpeedButton8;
    TSpeedButton *SpeedButton9;
    TSpeedButton *SpeedButton10;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    void __fastcall SpeedButton3Click(TObject *Sender);
    void __fastcall SpeedButton4Click(TObject *Sender);
    void __fastcall SpeedButton5Click(TObject *Sender);
    void __fastcall SpeedButton6Click(TObject *Sender);
    void __fastcall SpeedButton7Click(TObject *Sender);
    void __fastcall SpeedButton8Click(TObject *Sender);
    void __fastcall SpeedButton9Click(TObject *Sender);
    void __fastcall SpeedButton10Click(TObject *Sender);
    // V20TODO 40 bytes of private/public data at 0x460
private:	// User declarations
public:		// User declarations
    __fastcall TFTUForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFTUForm *FTUForm;
//---------------------------------------------------------------------------
#endif
