//---------------------------------------------------------------------------
#ifndef SimulatorH
#define SimulatorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TSimulatorForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *Start;
    TSpeedButton *Stop;
    TSpeedButton *Step;
    TCheckBox *Sounds;
    TSpeedButton *Reset;
    TTrackBar *SpeedBar;
    TLabel *Label1;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall StartClick(TObject *Sender);
    void __fastcall StopClick(TObject *Sender);
    void __fastcall StepClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SoundsClick(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall SpeedBarChange(TObject *Sender);
    // V20TODO 88 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TSimulatorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSimulatorForm *SimulatorForm;
//---------------------------------------------------------------------------
#endif
