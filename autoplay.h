//---------------------------------------------------------------------------
#ifndef autoplayH
#define autoplayH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TAutoPlayForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *AutoKey1;
    TLabel *Label1;
    TLabel *Label2;
    TEdit *AutoKey2;
    TEdit *AutoKey3;
    TEdit *AutoKey4;
    TEdit *AutoKey5;
    TEdit *AutoKey6;
    TEdit *AutoKey7;
    TEdit *AutoKey8;
    TEdit *AutoKey9;
    TEdit *AutoKey10;
    TEdit *AutoDelay;
    TLabel *Label3;
    TBitBtn *AutoStart;
    TBitBtn *AutoStop;
    TTimer *Timer1;
    TTimer *Timer2;
    TEdit *AutoKey11;
    TEdit *AutoKey12;
    TEdit *AutoKey13;
    TEdit *AutoKey14;
    TEdit *AutoKey15;
    TComboBox *AutoCount1;
    TComboBox *AutoCount2;
    TComboBox *AutoCount3;
    TComboBox *AutoCount4;
    TComboBox *AutoCount5;
    TComboBox *AutoCount6;
    TComboBox *AutoCount7;
    TComboBox *AutoCount8;
    TComboBox *AutoCount9;
    TComboBox *AutoCount10;
    TComboBox *AutoCount11;
    TComboBox *AutoCount12;
    TComboBox *AutoCount13;
    TComboBox *AutoCount14;
    TComboBox *AutoCount15;
    TEdit *AutoExecutes1;
    TEdit *AutoExecutes2;
    TEdit *AutoExecutes3;
    TEdit *AutoExecutes4;
    TEdit *AutoExecutes5;
    TEdit *AutoExecutes6;
    TEdit *AutoExecutes7;
    TEdit *AutoExecutes8;
    TEdit *AutoExecutes9;
    TEdit *AutoExecutes10;
    TEdit *AutoExecutes11;
    TEdit *AutoExecutes12;
    TEdit *AutoExecutes13;
    TEdit *AutoExecutes14;
    TEdit *AutoExecutes15;
    TLabel *Label4;
    TEdit *AutoLoops;
    TLabel *Label5;
    TBitBtn *ClearButton;
    TEdit *MaxIn;
    TEdit *MaxPercent;
    TLabel *Label6;
    TLabel *Label7;
    TEdit *Loops;
    TLabel *Label8;
    TLabel *Label9;
    TBitBtn *AutoLoad;
    TBitBtn *AutoSave;
    TCheckBox *NoEffects;
    void __fastcall AutoKey1KeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall AutoKey1KeyPress(TObject *Sender, System::WideChar &Key);
    void __fastcall AutoCountChange(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall AutoStartClick(TObject *Sender);
    void __fastcall AutoStopClick(TObject *Sender);
    void __fastcall AutoDelayChange(TObject *Sender);
    void __fastcall Timer2Timer(TObject *Sender);
    void __fastcall ClearButtonClick(TObject *Sender);
    void __fastcall AutoLoadClick(TObject *Sender);
    void __fastcall AutoSaveClick(TObject *Sender);
    void __fastcall AutoKey1Change(TObject *Sender);
    void __fastcall NoEffectsClick(TObject *Sender);
    // V20TODO 264 bytes of private/public data at 0x4dc
private:	// User declarations
public:		// User declarations
    __fastcall TAutoPlayForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TAutoPlayForm *AutoPlayForm;
//---------------------------------------------------------------------------
#endif
