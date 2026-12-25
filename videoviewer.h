//---------------------------------------------------------------------------
#ifndef videoviewerH
#define videoviewerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TVideoViewerForm : public TForm
{
__published:	// IDE-managed Components
    TImage32 *Image321;
    TEdit *Edit1;
    TEdit *Edit2;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TImage32 *Image322;
    TSpeedButton *SpeedButton3;
    TEdit *Edit3;
    TEdit *Edit4;
    TSpeedButton *SpeedButton4;
    TScrollBar *ScrollBar1;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    void __fastcall SpeedButton3Click(TObject *Sender);
    void __fastcall SpeedButton4Click(TObject *Sender);
    void __fastcall ScrollBar1Change(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3fc
private:	// User declarations
public:		// User declarations
    __fastcall TVideoViewerForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TVideoViewerForm *VideoViewerForm;
//---------------------------------------------------------------------------
#endif
