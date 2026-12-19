//---------------------------------------------------------------------------

#ifndef DiagH
#define DiagH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
#include <Buttons.hpp>
#include <ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TDataWindow : public TForm
{
__published:	// IDE-managed Components
    TMemo *Data;
    TPanel *Panel1;
    TSpeedButton *SpeedButton1;
    TCheckBox *Mux5;
    TCheckBox *Reel5;
    TCheckBox *Pic;
    TCheckBox *Misc;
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
