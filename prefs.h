//---------------------------------------------------------------------------
#ifndef prefsH
#define prefsH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TGeneralConfig : public TForm
{
__published:	// IDE-managed Components
    TCheckBox *draggablereels;
    TCheckBox *startInGameManager;
    TCheckBox *meterPanelOff;
    TCheckBox *longTermMeters;
    TCheckBox *escQuitsProgram;
    TGroupBox *GroupBox1;
    TLabel *Label7;
    TCheckBox *MMX;
    TCheckBox *SSE;
    TCheckBox *SSE2;
    TCheckBox *dragmove;
    TComboBox *DefaultScreenMode;
    TLabel *Label8;
    TLabel *Label9;
    TEdit *TrackBallRes;
    TLabel *Label10;
    TLabel *Label11;
    TComboBox *NativeMonitor;
    TEdit *SlideShow;
    TLabel *Label12;
    TCheckBox *BMPJPGConvert;
    TCheckBox *EnableMagnifier;
    TLabel *Counter;
    TCheckBox *HideCursor;
    TCheckBox *Dragoffscreen;
    TLabel *Label1;
    TCheckBox *reelbounce;
    TCheckBox *SoundOff;
    TCheckBox *ClickPropertiesEdit;
    TSpeedButton *ClearHistory;
    TLabel *Label4;
    TTrackBar *EffectsSlider;
    TLabel *Label5;
    TLabel *EVolume;
    TCheckBox *ButtonEffects;
    TCheckBox *CoinNoteEffects;
    TCheckBox *MeterTriacEffects;
    TCheckBox *ReelEffects;
    TCheckBox *UseDesktop;
    TSpeedButton *ResetPositionInfo;
    TCheckBox *IgnorePosition;
    TCheckBox *RandomTiled;
    TCheckBox *RandomBackdrop;
    TCheckBox *IgnoreBackgrounds;
    TComboBox *NativeAudio;
    TLabel *Label3;
    TEdit *SampleRate;
    TSpeedButton *ResetManager;
    TLabel *Label6;
    TCheckBox *UnpackLamps;
    TCheckBox *CroppedLoad;
    TCheckBox *LocalEffects;
    TCheckBox *NoScreenSaver;
    TCheckBox *CheckForUpdates;
    TCheckBox *SnapshotReminder;
    TCheckBox *AddGame;
    TEdit *DragLimit;
    void __fastcall startInGameManagerClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall DefaultScreenModeChange(TObject *Sender);
    void __fastcall TrackBallResChange(TObject *Sender);
    void __fastcall NativeMonitorChange(TObject *Sender);
    void __fastcall SlideShowChange(TObject *Sender);
    void __fastcall CheckboxClick(TObject *Sender);
    void __fastcall ClearHistoryClick(TObject *Sender);
    void __fastcall EffectsSliderChange(TObject *Sender);
    void __fastcall ResetPositionInfoClick(TObject *Sender);
    void __fastcall NativeAudioChange(TObject *Sender);
    void __fastcall ResetManagerClick(TObject *Sender);
    void __fastcall DragLimitChange(TObject *Sender);
    // V20TODO 8 bytes of private/public data at 0x4b4
public:		// v10 members with no published v20.1 counterpart
    TCheckBox *Draggablereels;
    TCheckBox *ConvertReel;
    TCheckBox *MeterPanelResize;
    TCheckBox *NoAboutBox;
    TCheckBox *StartInGameManager;
    TCheckBox *MeterPanelOff;
    TCheckBox *LongTermMeters;
    TCheckBox *FileNames;
    TCheckBox *ActiveInEdit;
    TCheckBox *EscQuitsProgram;
    TCheckBox *HighPriority;
    void __fastcall DraggablereelsClick(TObject *Sender);
    void __fastcall ConvertReelClick(TObject *Sender);
    void __fastcall MeterPanelResizeClick(TObject *Sender);
    void __fastcall NoAboutBoxClick(TObject *Sender);
    void __fastcall StartInGameManagerClick(TObject *Sender);
    void __fastcall MeterPanelOffClick(TObject *Sender);
    void __fastcall LongTermMetersClick(TObject *Sender);
    void __fastcall FileNamesClick(TObject *Sender);
    void __fastcall ActiveInEditClick(TObject *Sender);
    void __fastcall EscQuitsProgramClick(TObject *Sender);
    void __fastcall HighPriorityClick(TObject *Sender);
private:	// User declarations
    void __fastcall SaveBool(String name, bool value);
    bool __fastcall ReadBool(String name);
    bool loaded;
    TRegIniFile *RegFile;
    public:		// User declarations
    __fastcall TGeneralConfig(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TGeneralConfig *GeneralConfig;
//---------------------------------------------------------------------------
#endif
