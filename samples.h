//---------------------------------------------------------------------------
#ifndef samplesH
#define samplesH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------
class TSampler : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *Save;
    TEdit *Rate;
    TLabel *Label3;
    TSaveDialog *SaveDialog1;
    TSpeedButton *SaveAll;
    TSpeedButton *Stop;
    TListView *SampleList;
    TTrackBar *Volume;
    TLabel *Vol;
    TTimer *Timer1;
    TSpeedButton *All;
    TSpeedButton *Refresh;
    TSpeedButton *Loop;
    TCheckBox *Override;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SaveClick(TObject *Sender);
    void __fastcall SaveClickAllClick(TObject *Sender);
    void __fastcall StopClick(TObject *Sender);
    void __fastcall SampleListSelectItem(TObject *Sender, TListItem *Item, bool Selected);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall VolumeChange(TObject *Sender);
    void __fastcall SampleListClick(TObject *Sender);
    void __fastcall AllClick(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall SampleListColumnClick(TObject *Sender, TListColumn *Column);
    void __fastcall SampleListKeyUp(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall RefreshClick(TObject *Sender);
    void __fastcall LoopClick(TObject *Sender);
    void __fastcall GetTune(TObject *Sender);
    // V20TODO 24 bytes of private/public data at 0x408
public:		// v10 members with no published v20.1 counterpart
    TSpeedButton *SpeedButton1;
    TListBox *ListBox1;
    TLabel *Label1;
    TLabel *Label2;
    TSpeedButton *Apply;
    void __fastcall SpeedButton1Click(TObject *Sender);
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall RateChange(TObject *Sender);
private:	// User declarations
public:		// User declarations
    __fastcall TSampler(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSampler *Sampler;
extern TSampler *SampleWindow;		// b73020	samples of the game
extern TSampler *EffectWindow;		// b73024	sound effects
//---------------------------------------------------------------------------
#endif
