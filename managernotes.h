//---------------------------------------------------------------------------
#ifndef managernotesH
#define managernotesH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TGameNotes : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TLabel *Label6;
    TLabel *Label7;
    TLabel *Label8;
    TEdit *Manufacturer;
    TEdit *ReleaseDate;
    TEdit *MachineType;
    TEdit *Technology;
    TEdit *Stakes;
    TEdit *Prizes;
    TMemo *Notes;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TLabel *Label1;
    TLabel *Label2;
    TEdit *Name;
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall SpeedButton2Click(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 4 bytes of private/public data at 0x418
private:	// User declarations
public:		// User declarations
    __fastcall TGameNotes(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TGameNotes *GameNotes;
//---------------------------------------------------------------------------
#endif
