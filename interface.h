//---------------------------------------------------------------------------
#ifndef interfaceH
#define interfaceH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.AppEvnts.hpp>
#include <Vcl.ExtDlgs.hpp>
#include <Vcl.Buttons.hpp>
#include <System.Net.HttpClientComponent.hpp>

#include "Seven.hpp"
#include "zLed.hpp"
#include "Lamps.h"
#include "Lamp2.h"
#include "CanvasPanel.h"
#include "Reelunit.h"
#include "DiscReel.h"
#include "BandReel.h"
#include "Reelunit.h"
#include "FancyReel.h"
#include "Frame2.h"
#include "sample.h"
#include "matrixdisplay.h"
#include "matrixalpha.h"
#include "alphadisplay.h"
#include "bfmleddisplay.h"
//#include "Ledgadgt.hpp"
#include "xmlwriter.h"

#define NBR_REELS 10
#define NBR_STOPS 25
#define NBR_LAMPS 320
#define NBR_BUTTONS 128
#define BUFFLEN 6000
#define SAMPLERATE 44100
#define UNLOCKEDSN 0x12345678

#define LENGTH(x) ( sizeof(x) / sizeof(x[0]) )

#undef int8
#undef int16
#undef int32
#undef uint
#undef uint8
#undef uint16
#undef uint

#define int8   signed char			/* ASG: changed from char to signed char */
#define uint8  unsigned char
#define int16  short
#define uint16 unsigned short
#define int32  long
#define uint   unsigned int

#include "systembase.h"

    enum Lamp_Types {
      LT_NONE,
      LT_LAMP,
      LT_BUTTON,
      LT_LED,
      LT_SEVENSEG,
      LT_LABEL,
      LT_REEL,
      LT_FANCYREEL,
      LT_DISCREEL,
      LT_BANDREEL
    };

    enum Reel_Types {
      RT_NONE,
      RT_REEL,
      RT_FANCY,
      RT_BAND,
      RT_DISC
    };

    struct lamp {
      TControl *ptr;
      TColor   Colour;
      int nbr;
      int mask;
      Lamp_Types type;
      struct lamp *next;
    };

    struct led_type {
      TSevenSegment *digit;
      TzLed *led[8];
    };
//---------------------------------------------------------------------------
class TDebugForm;
namespace Gr32 { class DELPHICLASS TBitmap32; }
// Common base of the layout components. Virtual functions are listed with their
// offset in the v20.1 vtable; the components still have to be translated.
struct reel_t;
struct alpha_text;
struct dot_text;
struct TLayoutItem : public TGraphicControl
{
    Byte Type;								// 98
    int  Tag2;								// c8
    __fastcall TLayoutItem(TComponent *Owner) : TGraphicControl(Owner) {}
    virtual void SetPosition(int pos) {}							// 3c	reels
    virtual void SetBounce(float amount) {}							// 40
    virtual void SetSegments(int index, Word segments, const Byte *levels, int unused) {}	// 50
    virtual void SetState(int index, int on, int brightness) {}		// 58	lamps and leds
    virtual void SetText(const alpha_text *text) {}					// 68	displays
    virtual void SetIntensity(int level) {}							// 6c
    virtual void SetDots(const dot_text *text, int first, int last) {}	// 74	displays with dots
    virtual void SetFrame(const Byte *data, int size) {}			// 84	dot matrix displays
    virtual void SetLevels(const Byte *data, const Byte *brightness) {}	// 88	LED matrix displays
    // Not virtual in v20.1. V20TODO the component that uses vsdd_display
    virtual void SetVideo(const Word *reg, Word *ram, bool blink) {}	// 4b041c	Maygay M1 video
    virtual void SetScreen(Gr32::TBitmap32 *screen) {}				// 47e23c	Ace video
    // Part of TSystem::SetReels in v20.1: copies steps, stops, opto type, ...
    virtual void GetReel(reel_t *ptr, int offset) {}
};
// List of the components that show a lamp, led, ...
struct LampLink {
    TLayoutItem *lamp;
    int          index;		// lamp of the component, or number of the display
    LampLink    *next;
};
//---------------------------------------------------------------------------
// Base of every window that shows layout components (1368 bytes in v20.1)
class GRForm : public TForm
{
public:
    // V20TODO 388 bytes of data at 0x3d4
    __fastcall GRForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
class TMainForm : public GRForm
{
__published:	// IDE-managed Components
    TMainMenu *MainMenu;
    TOpenDialog *OpenDialog;
    TPanel *MeterPanel;
    TEdit *TotalInMeter;
    TEdit *TotalOutMeter;
    TEdit *DriftMeter;
    TEdit *PercentMeter;
    TLabel *InLabel;
    TLabel *OutLabel;
    TLabel *PercLabel;
    TLabel *Meterlabel;
    TMenuItem *File;
    TMenuItem *LoadGame1;
    TMenuItem *Exit;
    TMenuItem *About1;
    TCheckBox *BackDoor;
    TCheckBox *Refill;
    TMenuItem *GameManager1;
    TMenuItem *Samples1;
    TLabel *VTPLabel;
    TEdit *VTPmeter;
    TShape *Status;
    TCheckBox *CashDoor;
    TMenuItem *N8;
    TMenuItem *H2;
    TMenuItem *H1;
    TMenuItem *H3;
    TMenuItem *H4;
    TMenuItem *H5;
    TMenuItem *H6;
    TMenuItem *H7;
    TMenuItem *H8;
    TMenuItem *H9;
    TMenuItem *H10;
    TMenuItem *N12;
    TMenuItem *Notes1;
    TMenuItem *N10;
    TMenuItem *Preferences1;
    TMenuItem *SEC1;
    TMenuItem *Window1;
    TMenuItem *FullScreen1;
    TMenuItem *OriginalSize;
    TMenuItem *Design1;
    TMenuItem *EditMenu;
    TPopupMenu *PropertiesMenu;
    TMenuItem *Properties1;
    TMenuItem *N1;
    TMenuItem *Copy1;
    TMenuItem *CopyAllProperties;
    TMenuItem *Text1;
    TMenuItem *Font1;
    TMenuItem *Size1;
    TMenuItem *Shape1;
    TMenuItem *Colour1;
    TMenuItem *N2;
    TMenuItem *SelectionApply;
    TMenuItem *N3;
    TMenuItem *SendToback1;
    TMenuItem *LampLED1;
    TMenuItem *Delete1;
    TPopupMenu *NewMenu;
    TMenuItem *Properties;
    TMenuItem *N5;
    TMenuItem *Lamps1;
    TMenuItem *NewLamp1;
    TMenuItem *NewLampMatrixStd1;
    TMenuItem *NewLampMatrixExt1;
    TMenuItem *NewLampMatrixExt2;
    TMenuItem *LampMatrixJPM1;
    TMenuItem *LampMatrixM1A1;
    TMenuItem *LampMatrixMPU1;
    TMenuItem *LampMatrixMUX;
    TMenuItem *LampMatrixMUX2;
    TMenuItem *Buttons1;
    TMenuItem *BitmapButton1;
    TMenuItem *NewButtonMatrix1;
    TMenuItem *ButtonMatrixJPM1;
    TMenuItem *ButtonMatrixBFM1;
    TMenuItem *NewCheckBox1;
    TMenuItem *AlphaDisplays1;
    TMenuItem *NewDisplay1;
    TMenuItem *BFMAlphaDisplay1;
    TMenuItem *DotAlpha1;
    TMenuItem *ProconnAlpha1;
    TMenuItem *Reels1;
    TMenuItem *FancyReel1;
    TMenuItem *DiscReel1;
    TMenuItem *BandReel1;
    TMenuItem *N7SegDisplays1;
    TMenuItem *NewLED1;
    TMenuItem *BFMLEDDisplay1;
    TMenuItem *ACELEDDisplay1;
    TMenuItem *LED1;
    TMenuItem *LEDLamp1;
    TMenuItem *Misc1;
    TMenuItem *NewLabel1;
    TMenuItem *Bitmap1;
    TMenuItem *Frame1;
    TMenuItem *VideoScreen1;
    TPopupMenu *GroupMenu;
    TMenuItem *Alignment;
    TMenuItem *N6;
    TMenuItem *ChangeToGraphic;
    TMenuItem *N9;
    TMenuItem *GroupApply;
    TMenuItem *Swap1;
    TMenuItem *N11;
    TMenuItem *DeleteBlock1;
    TMenuItem *BringToFront1;
    TMenuItem *ComponentList1;
    TMenuItem *N14;
    TMenuItem *BackgroundVisible1;
    TMenuItem *SnapToGrid;
    TSaveDialog *SaveDialog;
    TMenuItem *LayoutGame1;
    TMenuItem *SaveGame1;
    TMenuItem *LoadLayout2;
    TMenuItem *SaveLayout1;
    TMenuItem *PublishLayout;
    TMenuItem *Visible1;
    TMenuItem *SetInvisible1;
    TMenuItem *GraphicEditor;
    TMenuItem *Platform;
    TMenuItem *RestorePosition;
    TMenuItem *DotMatrixDisplay1;
    TMenuItem *ReelEditor1;
    TMenuItem *Debug1;
    TMenuItem *MainBoard1;
    TMenuItem *DotMatrixBoard1;
    TMenuItem *Configuration;
    TMenuItem *Size;
    TMenuItem *RestoreGroupPosition;
    TMenuItem *Paste1;
    TMenuItem *N7;
    TMenuItem *CopyComponent;
    TMenuItem *N19;
    TMenuItem *Diag1;
    TMenuItem *LampMatrixMUX5E11;
    TMenuItem *LampMatrixEPOCH1;
    TMenuItem *EpochAlphaDisplay1;
    TMenuItem *ButtonCheckBox1;
    TMenuItem *SavePosition;
    TMenuItem *SetTransparent;
    TMenuItem *SaveGroupPosition;
    TMenuItem *CharacterEditor1;
    TMenuItem *LampImageEditor1;
    TMenuItem *ClearTransparent1;
    TMenuItem *SetChecked1;
    TMenuItem *ClearChecked1;
    TMenuItem *LampOptions1;
    TMenuItem *ButtonOptions1;
    TMenuItem *Position1;
    TMenuItem *Visibility1;
    TMenuItem *ClearLayout;
    TMenuItem *ChangeToNormal1;
    TMenuItem *SetOverlap1;
    TMenuItem *ClearOverlap1;
    TMenuItem *LampCreator1;
    TMenuItem *TextFont1;
    TMenuItem *Swap2;
    TMenuItem *SwapNumbers1;
    TMenuItem *Position2;
    TMenuItem *RandomGame;
    TMenuItem *N16;
    TMenuItem *GroupCopy;
    TMenuItem *AllVisible;
    TMenuItem *Visible2;
    TMenuItem *LampLED2;
    TMenuItem *Convert1;
    TMenuItem *Convert2;
    TMenuItem *ButtonCheckbox2;
    TMenuItem *N17;
    TMenuItem *NewAlphaDisplay1;
    TMenuItem *Borderless1;
    TMenuItem *SwapButtons;
    TMenuItem *FullScreen2;
    TMenuItem *Normal;
    TMenuItem *FullScreenMax;
    TMenuItem *AlignTops;
    TMenuItem *AlignLeft1;
    TMenuItem *LoadFromFile1;
    TMenuItem *SaveToFile1;
    TMenuItem *SaveToFile2;
    TMenuItem *GroupBrowser1;
    TMenuItem *OffColour1;
    TMenuItem *OnColour1;
    TMenuItem *BackgroundColour1;
    TMenuItem *GroupAll1;
    TMenuItem *GroupAll2;
    TMenuItem *N15;
    TMenuItem *Position3;
    TMenuItem *SizeandPosition1;
    TMenuItem *N18;
    TMenuItem *CreateOverlay;
    TMenuItem *DeleteOverlay;
    TMenuItem *LockUnlock;
    TMenuItem *LockGroup;
    TMenuItem *N20;
    TMenuItem *Position4;
    TMenuItem *LockAll;
    TMenuItem *UnlockAll;
    TMenuItem *UnlockGroup;
    TMenuItem *BFMDotMatrixAlpha;
    TMenuItem *Set1;
    TMenuItem *SetNoOutline;
    TMenuItem *Clear1;
    TMenuItem *ClearNoOutline;
    TMenuItem *LampMatrixUnused1;
    TMenuItem *SevenSegBlock1;
    TMenuItem *CreateBlock;
    TMenuItem *UnBlock;
    TMenuItem *OuterBorder;
    TMenuItem *InnerBorder;
    TMenuItem *CreateBorder1;
    TMenuItem *Both1;
    TMenuItem *CheckFonts1;
    TMenuItem *BFMVideo;
    TMenuItem *ButtonMatrixMPU5Mux1;
    TMenuItem *ButtonMatrixMPU5;
    TMenuItem *ButtonMatrixMUX52;
    TMenuItem *Tools;
    TMenuItem *ReverseReelsMPU5;
    TMenuItem *ConvertAlpha;
    TMenuItem *LED2;
    TMenuItem *LEDMatrix1;
    TApplicationEvents *ApplicationEvents1;
    TMenuItem *IGTVFD1;
    TMenuItem *BringToFront2;
    TMenuItem *SendToBack2;
    TMenuItem *N4;
    TMenuItem *N23;
    TMenuItem *ACEVideo;
    TMenuItem *SpriteViewer1;
    TMenuItem *EpochLEDDisplay;
    TMenuItem *BarcrestPlasmaDisplay1;
    TMenuItem *BFMColourLed;
    TMenuItem *LampMatrixMUX531;
    TMenuItem *PictureViewer;
    TMenuItem *DeleteAllBorders;
    TMenuItem *Undo1;
    TMenuItem *N24;
    TMenuItem *Undo2;
    TMenuItem *UndoAlign;
    TMenuItem *SwapText;
    TMenuItem *NewLCDClick;
    TMenuItem *RGBLED;
    TMenuItem *ClearAllLampNumbers;
    TMenuItem *ButtonMatrixMPU6LedUnit1;
    TMenuItem *LampMatrixLedUnit1;
    TMenuItem *DeleteAllOverlays1;
    TMenuItem *ReelLampsREEL511;
    TMenuItem *ReelLampsREEL52;
    TMenuItem *Effects1;
    TMenuItem *JPMReelBonusReel1;
    TMenuItem *ButtonLamp1;
    TMenuItem *ButtonLamp2;
    TMenuItem *ConvertButtonstoLamps1;
    TMenuItem *EncodeMPU5Sample;
    TMenuItem *EMEditor1;
    TMenuItem *MAYGAYVideo1;
    TMenuItem *Rotate;
    TMenuItem *RotateCCW;
    TMenuItem *RotateCW;
    TMenuItem *WindowSize1;
    TMenuItem *N800x600;
    TMenuItem *N1280x800;
    TMenuItem *N1440x900;
    TMenuItem *N1680x1050;
    TMenuItem *N1920x1200;
    TMenuItem *N2560x1600;
    TMenuItem *LampMatrixAll1;
    TMenuItem *MaygayM1FTU1;
    TMenuItem *DeleteOffScreenComps1;
    TTimer *HideCursorTimer;
    TMenuItem *N1280x10241;
    TMenuItem *SpaceEqually1;
    TMenuItem *AllButtons1;
    TMenuItem *Screen1;
    TMenuItem *SplitROM;
    TMenuItem *PrismLamp;
    TMenuItem *Bitmap2;
    TMenuItem *OffImage1;
    TMenuItem *OnImage11;
    TMenuItem *OnImage21;
    TMenuItem *OnImage41;
    TMenuItem *Mask1;
    TMenuItem *Mask2;
    TMenuItem *OnImage22;
    TMenuItem *AlignBottoms;
    TMenuItem *Flip1;
    TMenuItem *Horizontal1;
    TMenuItem *Vertical1;
    TMenuItem *InhibitLampsMPU51;
    TMenuItem *MPU51;
    TMenuItem *MPU41;
    TMenuItem *MPU52;
    TMenuItem *EPOCH1;
    TMenuItem *InhibitLamps1;
    TMenuItem *riacLamps1;
    TMenuItem *FrontDoorBoard1;
    TMenuItem *OKISoundROMeditor1;
    TMenuItem *N3840x21601;
    TMenuItem *N5120x28801;
    TMenuItem *ConsolidateLamps1;
    TMenuItem *N2560x14401;
    TMenuItem *N1920x10801;
    TTimer *Timer1;
    TMenuItem *SendTrigger;
    TMenuItem *SendTrigger2;
    TMenuItem *ExitWithoutSave1;
    TTimer *Timer2;
    TMenuItem *CreateLamp1;
    TMenuItem *QuickAlign1;
    TMenuItem *ButtonMatrixMUX531;
    TMenuItem *ReverseReelsMPS2;
    TMenuItem *ReverseReels1;
    TMenuItem *Aux2Lamps1;
    TMenuItem *LampPrismLamp;
    TMenuItem *LampPrismLamp1;
    TMenuItem *LampLED3;
    TOpenPictureDialog *OpenPictureDialog1;
    TSavePictureDialog *SavePictureDialog1;
    TSpeedButton *TopUp;
    TLabel *TopUpLabel;
    TLabel *TestLabel;
    TSpeedButton *JPReset;
    TSpeedButton *Test;
    TLabel *JPResetLabel;
    TMenuItem *QuitGame;
    TMenuItem *LightSource;
    TTimer *HintTimer;
    TMenuItem *Videos1;
    TMenuItem *MaxSize1;
    TMenuItem *LoadSoundROMs1;
    TMenuItem *OKI1;
    TMenuItem *NEC1;
    TMenuItem *YMZ1;
    TMenuItem *DSPMPU51;
    TMenuItem *Custom1;
    TMenuItem *DeleteAllShortcuts1;
    TMenuItem *Mask3;
    TMenuItem *Mask4;
    TMenuItem *AllMasks;
    TMenuItem *FixOverlap;
    TImageList *ImageList1;
    TMenuItem *MoveMux2Lamps1;
    TMenuItem *AutoPlay1;
    TMenuItem *Background1;
    TMenuItem *HiddenFromManager;
    TMenuItem *N21;
    TMenuItem *ccTalkInhibits;
    TMenuItem *NoteAcceptorInhibits;
    TMenuItem *CoinMechInhibits;
    TMenuItem *CopyOffImagestoBG1;
    TMenuItem *CopyOnImagestoBG1;
    TMenuItem *FullScreenStretch1;
    TMenuItem *DeleteUnusedBitmaps1;
    TMenuItem *RebaseLamps;
    TMenuItem *AstraLEDDisplay1;
    TMenuItem *Renumber1;
    TMenuItem *Lamp11;
    TMenuItem *Lamp21;
    TMenuItem *UnpackBlendedLamps1;
    TMenuItem *UnpackBlendedLamp1;
    TMenuItem *UnpackBlendedLamps3;
    TMenuItem *FlipReel1;
    TMenuItem *ResizeLayouttoBackgroundImage1;
    TMenuItem *DeleteUnusedBitmaps2;
    TMenuItem *DeleteOffScreenComponents1;
    TMenuItem *Tidy;
    TMenuItem *OptimiseLampsizes;
    TMenuItem *SetReelBounce;
    TMenuItem *DefaultUnusedFonts;
    TMenuItem *SpaceEquallyV1;
    TMenuItem *Right1;
    TMenuItem *DeleteScreen;
    TMenuItem *EditScreenTitle;
    TMenuItem *A5VideoViewer1;
    TSpeedButton *Demo;
    TLabel *DemoLabel;
    TMenuItem *M1aLEDDisplay1;
    TMenuItem *ButtonOptions;
    TMenuItem *SetInverted1;
    TMenuItem *ClearInverted1;
    TMenuItem *UnpackBlendedLamp2;
    TMenuItem *Cropped1;
    TMenuItem *SetCrop1;
    TMenuItem *ResetCrop1;
    TMenuItem *SCORPION451;
    TMenuItem *CCTalkInhibits1;
    TMenuItem *CoinMech1;
    TMenuItem *NoteAcceptor1;
    TMenuItem *LEDs1;
    TMenuItem *SetNoOutline1;
    TMenuItem *ClearNoOutline1;
    TMenuItem *Set2;
    TMenuItem *Clear2;
    TMenuItem *NoShadow1;
    TMenuItem *NoShadow2;
    TNetHTTPClient *NetHTTPClient1;
    TNetHTTPRequest *NetHTTPRequest2;
    TMenuItem *GetFile1;
    TMenuItem *GetGame21;
    TMenuItem *GetGame31;
    TTimer *UpdateCheckTimer;
    TSpeedButton *Test2;
    TLabel *Test2Label;
    TMenuItem *Properties2;
    TMenuItem *N22;
    TMenuItem *CheckForUpdates1;
    TMenuItem *CreateDiscoButton1;
    TMenuItem *CoinmasterVideo1;
    TMenuItem *Angle1;
    TMenuItem *LEDRGBLED1;
    TTimer *SnapShotTimer;
    TMenuItem *RemoveAllMasks1;
    TMenuItem *CreateDefaultMasks1;
    TMenuItem *AddDefaultMask21;
    TMenuItem *Mask5;
    TMenuItem *MaskOn1ImagewithOffImage1;
    TMenuItem *MaskOn2ImagefromOffImage1;
    TMenuItem *OffImagefromOn1Image1;
    TMenuItem *OffImagefromOn2Image1;
    TMenuItem *LEDMuxRGBLED1;
    TMenuItem *LEDRGBLED2;
    TMenuItem *LEDMuxRGBLED2;
    TMenuItem *ClearPublished1;
    TNetHTTPRequest *NetHTTPRequest1;
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall LoadGame1Click(TObject *Sender);
    void __fastcall About1Click(TObject *Sender);
    void __fastcall BackDoorClick(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall RefillClick(TObject *Sender);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall Samples1Click(TObject *Sender);
    void __fastcall CashDoorClick(TObject *Sender);
    void __fastcall LoadHistory(TObject *Sender);
    void __fastcall Notes1Click(TObject *Sender);
    void __fastcall GeneralClick(TObject *Sender);
    void __fastcall SEC1Click(TObject *Sender);
    void __fastcall FullScreen1Click(TObject *Sender);
    void __fastcall EditModeClick(TObject *Sender);
    void __fastcall Properties1Click(TObject *Sender);
    void __fastcall SendToback1Click(TObject *Sender);
    void __fastcall BringToFront1Click(TObject *Sender);
    void __fastcall ComponentList1Click(TObject *Sender);
    void __fastcall BackgroundVisible1Click(TObject *Sender);
    void __fastcall NewLamp1Click(TObject *Sender);
    void __fastcall NewLampMatrixStd1Click(TObject *Sender);
    void __fastcall NewLampMatrixExt1Click(TObject *Sender);
    void __fastcall NewLampMatrixExt2Click(TObject *Sender);
    void __fastcall LampMatrixJPM1Click(TObject *Sender);
    void __fastcall LampMatrixM1A1Click(TObject *Sender);
    void __fastcall LampMatrixMPU1Click(TObject *Sender);
    void __fastcall LampMatrixMUXClick(TObject *Sender);
    void __fastcall DeleteSelectionClick(TObject *Sender);
    void __fastcall BitmapButton1Click(TObject *Sender);
    void __fastcall NewButtonMatrix1Click(TObject *Sender);
    void __fastcall ButtonMatrixJPM1Click(TObject *Sender);
    void __fastcall ButtonMatrixBFM1Click(TObject *Sender);
    void __fastcall NewCheckBox1Click(TObject *Sender);
    void __fastcall NewDisplay1Click(TObject *Sender);
    void __fastcall BFMAlphaDisplay1Click(TObject *Sender);
    void __fastcall DotMatrixDisplay1Click(TObject *Sender);
    void __fastcall DotAlpha1Click(TObject *Sender);
    void __fastcall ProconnAlpha1Click(TObject *Sender);
    void __fastcall FancyReel1Click(TObject *Sender);
    void __fastcall DiscReel1Click(TObject *Sender);
    void __fastcall BandReel1Click(TObject *Sender);
    void __fastcall NewLED1Click(TObject *Sender);
    void __fastcall BFMLEDDisplay1Click(TObject *Sender);
    void __fastcall ACELEDDisplay1Click(TObject *Sender);
    void __fastcall LED1Click(TObject *Sender);
    void __fastcall LEDLamp1Click(TObject *Sender);
    void __fastcall NewLabel1Click(TObject *Sender);
    void __fastcall Bitmap1Click(TObject *Sender);
    void __fastcall Frame1Click(TObject *Sender);
    void __fastcall VideoScreen1Click(TObject *Sender);
    void __fastcall SnapToGridClick(TObject *Sender);
    void __fastcall SaveLayoutClick(TObject *Sender);
    void __fastcall SaveGameClick(TObject *Sender);
    void __fastcall LoadLayoutClick(TObject *Sender);
    void __fastcall Visible1Click(TObject *Sender);
    void __fastcall GraphicEditorClick(TObject *Sender);
    void __fastcall PlatformClick(TObject *Sender);
    void __fastcall RestorePositionClick(TObject *Sender);
    void __fastcall ReelEditor1Click(TObject *Sender);
    void __fastcall DeleteItemClick(TObject *Sender);
    void __fastcall Swap1Click(TObject *Sender);
    void __fastcall MainBoard1Click(TObject *Sender);
    void __fastcall DotMatrixBoard1Click(TObject *Sender);
    void __fastcall ConfigurationClick(TObject *Sender);
    void __fastcall AlignmentClick(TObject *Sender);
    void __fastcall SizeClick(TObject *Sender);
    void __fastcall GroupMenuPopup(TObject *Sender);
    void __fastcall Changetocheckbox1Click(TObject *Sender);
    void __fastcall LampLED1Click(TObject *Sender);
    void __fastcall Paste1Click(TObject *Sender);
    void __fastcall PropertiesMenuPopup(TObject *Sender);
    void __fastcall NewMenuPopup(TObject *Sender);
    void __fastcall CopyPropertiesClick(TObject *Sender);
    void __fastcall CopyComponentClick(TObject *Sender);
    void __fastcall SelectionApplyClick(TObject *Sender);
    void __fastcall LampMatrixMUX5E11Click(TObject *Sender);
    void __fastcall LampMatrixEPOCH1Click(TObject *Sender);
    void __fastcall EpochAlphaDisplay1Click(TObject *Sender);
    void __fastcall SavePositionClick(TObject *Sender);
    void __fastcall SetTransparentClick(TObject *Sender);
    void __fastcall ChangetoGraphic2Click(TObject *Sender);
    void __fastcall SetTransparent2Click(TObject *Sender);
    void __fastcall ImportOn2Bitmap3Click(TObject *Sender);
    void __fastcall ExtractOn2Bitmap3Click(TObject *Sender);
    void __fastcall CharacterEditor1Click(TObject *Sender);
    void __fastcall LampImageEditor1Click(TObject *Sender);
    void __fastcall SetChecked1Click(TObject *Sender);
    void __fastcall ClearLayoutClick(TObject *Sender);
    void __fastcall ChangeToGraphicClick(TObject *Sender);
    void __fastcall SetOverlap1Click(TObject *Sender);
    void __fastcall LampCreator1Click(TObject *Sender);
    void __fastcall SwapNumbers1Click(TObject *Sender);
    void __fastcall RandomGameClick(TObject *Sender);
    void __fastcall AllVisibleClick(TObject *Sender);
    void __fastcall Visible2Click(TObject *Sender);
    void __fastcall NewAlphaDisplay1Click(TObject *Sender);
    void __fastcall SwapButtonsClick(TObject *Sender);
    void __fastcall FullScreenBorderlessClick(TObject *Sender);
    void __fastcall FullScreenBorderlessMaxClick(TObject *Sender);
    void __fastcall NormalBorderlessClick(TObject *Sender);
    void __fastcall QuickAlignClick(TObject *Sender);
    void __fastcall LoadGroupClick(TObject *Sender);
    void __fastcall SaveToFile1Click(TObject *Sender);
    void __fastcall GroupBrowser1Click(TObject *Sender);
    void __fastcall GroupAll1Click(TObject *Sender);
    void __fastcall CreateOverlayClick(TObject *Sender);
    void __fastcall DeleteOverlayClick(TObject *Sender);
    void __fastcall LockUnlockAllClick(TObject *Sender);
    void __fastcall LockUnlockClick(TObject *Sender);
    void __fastcall LockUnlockGroupClick(TObject *Sender);
    void __fastcall BFMDotMatrixAlphaClick(TObject *Sender);
    void __fastcall SetNoOutlineClick(TObject *Sender);
    void __fastcall LampMatrixUnused1Click(TObject *Sender);
    void __fastcall SevenSegBlock1Click(TObject *Sender);
    void __fastcall CreateBlockClick(TObject *Sender);
    void __fastcall UnBlockClick(TObject *Sender);
    void __fastcall CreateBorder(TObject *Sender);
    void __fastcall LaunchModeClick(TObject *Sender);
    void __fastcall BFMVideoClick(TObject *Sender);
    void __fastcall ButtonMatrixMPU5Mux1Click(TObject *Sender);
    void __fastcall ButtonMatrixMPU5Click(TObject *Sender);
    void __fastcall ReverseReelsMPU5Click(TObject *Sender);
    void __fastcall CheckFonts1Click(TObject *Sender);
    void __fastcall Diag1Click(TObject *Sender);
    void __fastcall ConvertAlphaClick(TObject *Sender);
    void __fastcall LED2Click(TObject *Sender);
    void __fastcall LEDMatrix1Click(TObject *Sender);
    void __fastcall RefillMouseActivate(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, int HitTest, TMouseActivate &MouseActivate);
    void __fastcall ApplicationEvents1ModalBegin(TObject *Sender);
    void __fastcall ApplicationEvents1ModalEnd(TObject *Sender);
    void __fastcall IGTVFD1Click(TObject *Sender);
    void __fastcall BringToFront2Click(TObject *Sender);
    void __fastcall SendToBack2Click(TObject *Sender);
    void __fastcall ACEVideoClick(TObject *Sender);
    void __fastcall SpriteViewer1Click(TObject *Sender);
    void __fastcall EpochLEDDisplayClick(TObject *Sender);
    void __fastcall BarcrestPlasmaDisplay1Click(TObject *Sender);
    void __fastcall BFMColourLedClick(TObject *Sender);
    void __fastcall PictureViewerClick(TObject *Sender);
    void __fastcall DeleteAllBordersClick(TObject *Sender);
    void __fastcall UndoClick(TObject *Sender);
    void __fastcall GameManager1Click(TObject *Sender);
    void __fastcall UndoAlignClick(TObject *Sender);
    void __fastcall SwapTextClick(TObject *Sender);
    void __fastcall NewLCDClickClick(TObject *Sender);
    void __fastcall RGBLEDClick(TObject *Sender);
    void __fastcall ClearAllLampNumbersClick(TObject *Sender);
    void __fastcall ButtonMatrixMPU6LedUnit1Click(TObject *Sender);
    void __fastcall LampMatrixLedUnit1Click(TObject *Sender);
    void __fastcall DeleteAllOverlays1Click(TObject *Sender);
    void __fastcall ReelLampsREEL5Click(TObject *Sender);
    void __fastcall JPMReelBonusReel1Click(TObject *Sender);
    void __fastcall ButtonLamp1Click(TObject *Sender);
    void __fastcall ConvertButtonstoLamps1Click(TObject *Sender);
    void __fastcall EncodeMPU5SampleClick(TObject *Sender);
    void __fastcall EMEditor1Click(TObject *Sender);
    void __fastcall Effects1Click(TObject *Sender);
    void __fastcall MAYGAYVideo1Click(TObject *Sender);
    void __fastcall RotateClick(TObject *Sender);
    void __fastcall WindowSizeClick(TObject *Sender);
    void __fastcall LampMatrixAll1Click(TObject *Sender);
    void __fastcall MaygayM1FTU1Click(TObject *Sender);
    void __fastcall DeleteOffScreenCompsClick(TObject *Sender);
    void __fastcall HideCursorTimeout(TObject *Sender);
    void __fastcall AllButtons1Click(TObject *Sender);
    void __fastcall Screen1Click(TObject *Sender);
    void __fastcall SplitROMClick(TObject *Sender);
    void __fastcall PrismLampClick(TObject *Sender);
    void __fastcall BitmapCopy(TObject *Sender);
    void __fastcall FlipClick(TObject *Sender);
    void __fastcall SpecialLampClick(TObject *Sender);
    void __fastcall OKISoundROMeditor1Click(TObject *Sender);
    void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
    void __fastcall ConsolidateLamps1Click(TObject *Sender);
    void __fastcall Timer1Timeout(TObject *Sender);
    void __fastcall CreateBlendedLampClick(TObject *Sender);
    void __fastcall SendTriggerClick(TObject *Sender);
    void __fastcall ExitWithoutSave1Click(TObject *Sender);
    void __fastcall Timer2Timer(TObject *Sender);
    void __fastcall ReverseReelsMPS2Click(TObject *Sender);
    void __fastcall LampPrismLampClick(TObject *Sender);
    void __fastcall LampLED3Click(TObject *Sender);
    void __fastcall QuitGameClick(TObject *Sender);
    void __fastcall LightSourceClick(TObject *Sender);
    void __fastcall HintTimerTimer(TObject *Sender);
    void __fastcall LoadSoundROMs1Click(TObject *Sender);
    void __fastcall DeleteAllShortcuts1Click(TObject *Sender);
    void __fastcall FixOverlapClick(TObject *Sender);
    void __fastcall FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize);
    void __fastcall MoveMux2Lamps1Click(TObject *Sender);
    void __fastcall AutoPlay1Click(TObject *Sender);
    void __fastcall HiddenFromManagerClick(TObject *Sender);
    void __fastcall CcTalkInhibitsClick(TObject *Sender);
    void __fastcall FormMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall CopyImagestoBGClick(TObject *Sender);
    void __fastcall FullScreenStretch1Click(TObject *Sender);
    void __fastcall DeleteUnusedBitmapsClick(TObject *Sender);
    void __fastcall RebaseLampsClick(TObject *Sender);
    void __fastcall AstraLEDDisplay1Click(TObject *Sender);
    void __fastcall RenumberClick(TObject *Sender);
    void __fastcall UnpackBlendedLamp1Click(TObject *Sender);
    void __fastcall UnpackBlendedLamps3Click(TObject *Sender);
    void __fastcall FlipReel1Click(TObject *Sender);
    void __fastcall ResizeLayouttoBackgroundImage1Click(TObject *Sender);
    void __fastcall OptimiseLampsizesClick(TObject *Sender);
    void __fastcall SetReelBounceClick(TObject *Sender);
    void __fastcall OriginalSizeClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall DeleteScreenClick(TObject *Sender);
    void __fastcall EditScreenTitleClick(TObject *Sender);
    void __fastcall A5VideoViewer1Click(TObject *Sender);
    void __fastcall ApplicationEvents1Deactivate(TObject *Sender);
    void __fastcall M1aLEDDisplay1Click(TObject *Sender);
    void __fastcall SetInvertedClick(TObject *Sender);
    void __fastcall Cropped1Click(TObject *Sender);
    void __fastcall SetCrop1Click(TObject *Sender);
    void __fastcall ResetCrop1Click(TObject *Sender);
    void __fastcall SetNoOutline1Click(TObject *Sender);
    void __fastcall NoShadow1Click(TObject *Sender);
    void __fastcall NetHTTPClient1AuthEvent(TObject * const Sender, TAuthTargetType AnAuthTarget, const UnicodeString ARealm, const UnicodeString AURL, UnicodeString &AUserName, UnicodeString &APassword, bool &AbortAuth, TAuthPersistenceType &Persistence);
    void __fastcall NetHTTPRequest2RequestCompleted(TObject * const Sender, IHTTPResponse * const AResponse);
    void __fastcall NetHTTPRequest2RequestError(TObject * const Sender, const UnicodeString AError);
    void __fastcall GetFile1Click(TObject *Sender);
    void __fastcall NetHTTPRequest2ReceiveData(TObject * const Sender, __int64 AContentLength, __int64 AReadCount, bool &Abort);
    void __fastcall NetHTTPRequest2NeedClientCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificateList *ACertificateList, int &AnIndex);
    void __fastcall NetHTTPClient1NeedClientCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificateList *ACertificateList, int &AnIndex);
    void __fastcall NetHTTPClient1ValidateServerCertificate(TObject * const Sender, const TURLRequest *ARequest, const TCertificate &Certificate, bool &Accepted);
    void __fastcall NetHTTPClient1RequestCompleted(TObject * const Sender, IHTTPResponse * const AResponse);
    void __fastcall NetHTTPClient1RequestError(TObject * const Sender, const UnicodeString AError);
    void __fastcall GetGame21Click(TObject *Sender);
    void __fastcall GetGame31Click(TObject *Sender);
    void __fastcall UpdateCheckTimeout(TObject *Sender);
    void __fastcall ButtonMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ButtonMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ButtonLabelMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ButtonLabelMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ButtonUpClick(TObject *Sender);
    void __fastcall ToggleClick(TObject *Sender);
    void __fastcall Properties2Click(TObject *Sender);
    void __fastcall CheckForUpdates1Click(TObject *Sender);
    void __fastcall DiscoButtonClick(TObject *Sender);
    void __fastcall CreateDiscoButton1Click(TObject *Sender);
    void __fastcall CoinmasterVideo1Click(TObject *Sender);
    void __fastcall LEDRGBLED1Click(TObject *Sender);
    void __fastcall SnapShotTimerTimeout(TObject *Sender);
    void __fastcall RemoveAllMasks1Click(TObject *Sender);
    void __fastcall CreateDefaultMasks1Click(TObject *Sender);
    void __fastcall MaskFromClick(TObject *Sender);
    void __fastcall LEDMuxRGBLED1Click(TObject *Sender);
    void __fastcall ClearPublished1Click(TObject *Sender);
    // V20TODO the rest of 31076 bytes of private/public data at 0xc04
public:
    LampLink *ReelLinks[10];			// c70
    LampLink *LampLinks[0x270];			// c98
    LampLink *LedLinks[0x200];			// 1658
    LampLink *DigitLinks[0x40];			// 1e58
    LampLink *AlphaLinks;				// 1f58
    LampLink *LedDisplay;				// 1f5c
    LampLink *ScreenLinks;				// 1f68	Ace video
    LampLink *VideoLinks;				// 1f6c	Maygay M1 video
    TDebugForm *DebugForm1;				// 2604
    TDebugForm *DebugForm2;				// 2608
    void SetInput(int nbr, bool on, int unused, bool insert);	// 4e8330
    int  UpdateLayout(void);			// 5148e8
    int  ReadMouse(void);			// 5bed2c
    bool log_trackball;				// 254d
    void ROMError(void);				// 516918
    void Upload(AnsiString url, TMemoryStream *stream);		// 51754c
public:		// v10 members with no published v20.1 counterpart
    TMainMenu *MainMenu1;
    TBevel *Bevel2;
    TOpenDialog *OpenDialog1;
    TLabel *Label35;
    TLabel *Label36;
    TLabel *Label37;
    TSaveDialog *SaveDialog1;
    TMenuItem *NewLabel;
    TMenuItem *NewCheckBox;
    TMenuItem *NewDisplay;
    TMenuItem *NewLED;
    TMenuItem *NewLampMatrixStd;
    TMenuItem *Changetocheckbox;
    TPopupMenu *AlignmentMenu;
    TMenuItem *DeleteBlock;
    TColorDialog *ColorDialog1;
    TMenuItem *LoadGame;
    TMenuItem *Align1;
    TMenuItem *AlignRight1;
    TMenuItem *AlignTop1;
    TMenuItem *AlignBottom1;
    TMenuItem *Copy2;
    TMenuItem *Apply1;
    TMenuItem *Colour2;
    TMenuItem *Apply2;
    TMenuItem *NewLamp21;
    TMenuItem *Bitmap;
    TMenuItem *Monitor;
    TMenuItem *LED;
    TMenuItem *ExtractBitmap;
    TMenuItem *Swap;
    TMenuItem *Spacing1;
    TMenuItem *TopBottom;
    TMenuItem *RightLeft;
    TMenuItem *BottomTop;
    TMenuItem *LeftRight;
    TMenuItem *Spacing4;
    TMenuItem *Spacing3;
    TMenuItem *Spacing2;
    TMenuItem *LEDLamp;
    TMenuItem *LampLED;
    TMenuItem *NewReel;
    TPanel *ManagerForm;
    TListView *ListView1;
    TPanel *Panel2;
    TButton *Scan;
    TButton *RunGame;
    TLabel *Label8;
    TEdit *RootDir;
    TButton *Browse;
    TButton *Hide;
    TPanel *Panel3;
    TLabel *Label6;
    TLabel *GamePath;
    TMenuItem *All1;
    TMenuItem *Frame;
    TMenuItem *BitmapButton;
    TMenuItem *NewLayout1;
    TLabel *Label9;
    TLabel *Files;
    TButton *Setvtp;
    TButton *BackupRAM;
    TLabel *Label3;
    TLabel *NbrGames;
    TLabel *Label2;
    TLabel *MTotalIn;
    TLabel *Label4;
    TLabel *MTotalOut;
    TLabel *Label5;
    TLabel *MPAndL;
    TLabel *Label7;
    TLabel *MTotPercentage;
    TImage *Thumbnail;
    TLabel *Label1;
    TMenuItem *Design;
    TMenuItem *LampImages1;
    TMenuItem *ExportOnLampImages1;
    TMenuItem *ImportOnLampImages1;
    TMenuItem *ExtractOnLampImages1;
    TMenuItem *ExtractOffLampImages1;
    TMenuItem *MaskOffImages1;
    TMenuItem *LoadLayout;
    TMenuItem *SaveLayout;
    TMenuItem *SaveLockedLayout;
    TMenuItem *LoadMPU3ROM;
    TMenuItem *LoadMPU4ROM;
    TMenuItem *LoadMPU5ROM;
    TMenuItem *LoadIMPACTROM;
    TMenuItem *LoadCharacter;
    TMenuItem *EditCharacter;
    TMenuItem *SaveCharacter;
    TMenuItem *LoadMPU4SoundROM;
    TMenuItem *Character1;
    TMenuItem *Sound1;
    TMenuItem *ReelEditor;
    TMenuItem *ROM1;
    TMenuItem *LoadIMPACTSoundROM;
    TMenuItem *SaveGame;
    TMenuItem *LoadSCORPION4ROM;
    TMenuItem *SendToback;
    TMenuItem *DeleteCharacter;
    TMenuItem *SetBackground;
    TMenuItem *LampMatrixMUX5;
    TMenuItem *LampMatrixMPU5;
    TButton *ResetHistory;
    TMenuItem *LoadM1AROM;
    TMenuItem *LampMatrixMUX51;
    TMenuItem *ChangeToGraphic1;
    TMenuItem *LoadM1ASoundROM1;
    TMenuItem *LoadMPS2ROM;
    TMenuItem *FancyReel;
    TMenuItem *LoadSYS1ROM1;
    TMenuItem *DiscReel;
    TMenuItem *LoadSCORPION2ROM;
    TMenuItem *LoadSCORPION2SoundROM;
    TMenuItem *LoadBFMDotmatrixROM1;
    TMenuItem *DotMatrixDisplay;
    TMenuItem *LoadState1;
    TMenuItem *SaveState1;
    TMenuItem *LoadSCORPION4SoundROM;
    TMenuItem *LoadSYSTEM80ROM1;
    TMenuItem *SEC;
    TMenuItem *LoadspACEROM1;
    TMenuItem *LoadProconnROM1;
    TMenuItem *ButtonMatrixBFM;
    TMenuItem *DesignLoadECoinSnd;
    TMenuItem *LoadElectrocoinBarXROM1;
    void __fastcall CheckBoxClick(TObject *Sender);
    void __fastcall ShapeMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ShapeMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall ShapeMouseMove(TObject *Sender, TShiftState Shift, int X, int Y);
    void __fastcall Delete1Click(TObject *Sender);
    void __fastcall NewLabelClick(TObject *Sender);
    void __fastcall NewCheckBoxClick(TObject *Sender);
    void __fastcall NewDisplayClick(TObject *Sender);
    void __fastcall MainPanelMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall MainPanelMouseMove(TObject *Sender, TShiftState Shift, int X, int Y);
    void __fastcall PropertiesClick(TObject *Sender);
    void __fastcall NewLEDClick(TObject *Sender);
    void __fastcall NewLampMatrixStdClick(TObject *Sender);
    void __fastcall DebugClick(TObject *Sender);
    void __fastcall ReelEditorClick(TObject *Sender);
    void __fastcall LampToButton(TObject *Sender, TObject *Source, int X, int Y);
    void __fastcall CheckLampToButton(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept);
    void __fastcall LampEndDrag(TObject *Sender, TObject *Target, int X, int Y);
    void __fastcall MainPanelDragDrop(TObject *Sender, TObject *Source, int X, int Y);
    void __fastcall AlignLClick(TObject *Sender);
    void __fastcall AlignRClick(TObject *Sender);
    void __fastcall AlignTClick(TObject *Sender);
    void __fastcall AlignBClick(TObject *Sender);
    void __fastcall DeleteBlockClick(TObject *Sender);
    void __fastcall MainPanelMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall AlColorClick(TObject *Sender);
    void __fastcall ResizeLeftClick(TObject *Sender);
    void __fastcall ResizeRightClick(TObject *Sender);
    void __fastcall LoadCharacteriserClick(TObject *Sender);
    void __fastcall UnusedLampsClick(TObject *Sender);
    void __fastcall NewLayoutClick(TObject *Sender);
    void __fastcall LoadMPU4ROMClick(TObject *Sender);
    void __fastcall MainPanelDragOver(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept);
    void __fastcall LoadGameClick(TObject *Sender);
    void __fastcall Text1Click(TObject *Sender);
    void __fastcall Apply1Click(TObject *Sender);
    void __fastcall Size1Click(TObject *Sender);
    void __fastcall Shape1Click(TObject *Sender);
    void __fastcall Font1Click(TObject *Sender);
    void __fastcall Colour1Click(TObject *Sender);
    void __fastcall Apply2Click(TObject *Sender);
    void __fastcall HopperType(TObject *Sender);
    void __fastcall ExtenderType(TObject *Sender);
    void __fastcall LoadSoundClick(TObject *Sender);
    void __fastcall NewLamp21Click(TObject *Sender);
    void __fastcall NewBitmap(TObject *Sender);
    void __fastcall TestMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall TestMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall LoadMPU3ROMClick(TObject *Sender);
    void __fastcall MonitorClick(TObject *Sender);
    void __fastcall LEDClick(TObject *Sender);
    void __fastcall SwapClick(TObject *Sender);
    void __fastcall TopBottomClick(TObject *Sender);
    void __fastcall RightLeftClick(TObject *Sender);
    void __fastcall SpacingClick(TObject *Sender);
    void __fastcall BottomTopClick(TObject *Sender);
    void __fastcall LeftRightClick(TObject *Sender);
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall LEDLampClick(TObject *Sender);
    void __fastcall LampLEDClick(TObject *Sender);
    void __fastcall NewReelClick(TObject *Sender);
    void __fastcall ListView1DblClick(TObject *Sender);
    void __fastcall ListView1ColumnClick(TObject *Sender, TListColumn *Column);
    void __fastcall ListView1Click(TObject *Sender);
    void __fastcall RunGameClick(TObject *Sender);
    void __fastcall SetvtpClick(TObject *Sender);
    void __fastcall BackupRAMClick(TObject *Sender);
    void __fastcall BrowseClick(TObject *Sender);
    void __fastcall ScanClick(TObject *Sender);
    void __fastcall HideClick(TObject *Sender);
    void __fastcall All1Click(TObject *Sender);
    void __fastcall FrameClick(TObject *Sender);
    void __fastcall BitmapButtonClick(TObject *Sender);
    void __fastcall SaveDatLayout(TObject *Sender);
    void __fastcall EditCharacteriserClick(TObject *Sender);
    void __fastcall SaveCharacteriserClick(TObject *Sender);
    void __fastcall SaveMAMELayout();
    void __fastcall SaveMAMELayoutReadCommandLineParameters();
    void __fastcall SaveMAMELayoutShowGamFileDialog();
    void __fastcall SaveMAMELayoutReadGamFileData();
    void __fastcall SaveMAMELayoutReadDatFile();
    void __fastcall SaveMAMELayoutStoreButtonNumbers();
    void __fastcall SaveMAMELayoutStoreButtonNumber(TControl *control, int controlIndex);
    void __fastcall SaveMAMELayoutCreateDirectory();
    void __fastcall SaveMAMELayoutImages();
    void __fastcall SaveMAMELayoutImagesBackground();
    void __fastcall SaveMAMELayoutImagesBackgroundResized();
    void __fastcall SaveMAMELayoutImagesBackgroundFillInPanels();
    void __fastcall SaveMAMELayoutImagesBackgroundFillInPanelsReels();
    void __fastcall SaveMAMELayoutImagesBackgroundFillInPanelsReel(int reelIndex);
    void __fastcall SaveMAMELayoutImagesLamps();
    void __fastcall SaveMAMELayoutImagesLamp(TControl *control, int controlIndex);
    void __fastcall SaveMAMELayoutImagesLampMask(Graphics::TBitmap *bitmap, String fullFilename);
    void __fastcall SaveMAMELayoutImagesReels();
    void __fastcall SaveMAMELayoutImagesReel(int reelIndex);
    void __fastcall SaveMAMELayoutXML();
    void __fastcall SaveMAMELayoutXMLInitialise(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElements(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementBackdrop(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLamps(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLamp(XMLWriter &xmlWriter, String elementName, String filenameOn, String filenameOnMask, String filenameOff, String filenameOffMask);
    void __fastcall SaveMAMELayoutXMLElementLampsNoGraphics(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLampNoGraphics(XMLWriter &xmlWriter, int controlIndex, bool border);
    void __fastcall SaveMAMELayoutXMLElementLampNoGraphicsShape(XMLWriter &xmlWriter, int state, int colour, bool rectangle);
    void __fastcall SaveMAMELayoutXMLElementLampNoGraphicsStrings(XMLWriter &xmlWriter, int controlIndex);
    void __fastcall SaveMAMELayoutXMLElementString(XMLWriter &xmlWriter, String text, bool rect, bool forceWhite);
    void __fastcall SaveMAMELayoutXMLElementStringRow(XMLWriter &xmlWriter, String text, int row, int rowCount, bool rect, bool forceWhite);
    int __fastcall SaveMAMELayoutGetRowCount(const String &string);
    String __fastcall SaveMAMELayoutGetRowString(const String &string, const int row);
    void __fastcall SaveMAMELayoutReplaceCharacter( String &string, const String findCharacter, const String replaceCharacter);
    void __fastcall SaveMAMELayoutXMLElementColourButtons(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementColourButton(XMLWriter &xmlWriter, int controlIndex, bool border);
    void __fastcall SaveMAMELayoutXMLElementColourButtonRect(XMLWriter &xmlWriter, int state, int colour);
    void __fastcall SaveMAMELayoutXMLElementColourButtonStrings(XMLWriter &xmlWriter, int controlIndex);
    void __fastcall SaveMAMELayoutXMLElementLabels(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLabel(XMLWriter &xmlWriter, int controlIndex);
    void __fastcall SaveMAMELayoutXMLElementLabelRect(XMLWriter &xmlWriter, int colour);
    void __fastcall SaveMAMELayoutXMLElementLabelStrings(XMLWriter &xmlWriter, int controlIndex);
    int __fastcall SaveMAMELayoutGetDarkerColour(int brightColour, bool border);
    void __fastcall SaveMAMELayoutXMLElementReelsNoGraphicsBackground(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookup();
    void __fastcall SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReadFiles();
    void __fastcall SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupReplaceChars();
    void __fastcall SaveMAMELayoutXMLElementReelsNoGraphicsBuildLookupStripUnderscores();
    void __fastcall SaveMAMELayoutXMLElementReels(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementReel(XMLWriter &xmlWriter, int reelIndex);
    void __fastcall SaveMAMELayoutXMLElementReelGetSymbolListEntry( int reelIndex, int reelRow, char *symbolEntry);
    void __fastcall SaveMAMELayoutXMLElementReelGetSymbolListEntryGraphics( int reelIndex, int reelRow, char *symbolEntry);
    void __fastcall SaveMAMELayoutXMLElementReelGetSymbolListEntryNoGraphics( int reelIndex, int reelRow, char *symbolEntry);
    int __fastcall SaveMAMELayoutXMLElementReelGetSymbolListIndex( int reelIndex, int reelRow);
    bool __fastcall SaveMAMELayoutIsBitmapMatching( Graphics::TBitmap *bitmap1, Graphics::TBitmap *bitmap2);
    void __fastcall SaveMAMELayoutXMLElementLEDLamps(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLEDLamp(XMLWriter &xmlWriter, String elementName, int imageState, String imageFile);
    void __fastcall SaveMAMELayoutXMLElementLEDLampsNoGraphics(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementLEDDigit(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementAlphas(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementDMD(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementAlphasBackground(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementDMDBackground(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementReelLamp(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementReelLampNoGraphicsLayers(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLElementReelLampNoGraphicsLayer( XMLWriter &xmlWriter, int layer);
    void __fastcall SaveMAMELayoutXMLView(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewBackdrop(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewLamps(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewLamp(XMLWriter &xmlWriter, String backdropName, String backdropElementName, bool inputCoin, String &inputCoinMaskText, String &inputCoinTagText, bool inputButton, String &inputButtonMaskText, String &inputButtonTagText, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewColourButtons(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewColourButton(XMLWriter &xmlWriter, String backdropName, String backdropElementName, String &inputButtonMaskText, String &inputButtonTagText, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewLabels(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewLabel(XMLWriter &xmlWriter, String backdropName, String backdropElementName, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewReelNoGraphicsBackground(XMLWriter &xmlWriter, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewReels( XMLWriter &xmlWriter, bool behindBackdrop);
    void __fastcall SaveMAMELayoutXMLViewReel(XMLWriter &xmlWriter, int reelIndex);
    void __fastcall SaveMAMELayoutXMLViewReelLamps( XMLWriter &xmlWriter, int reelIndex);
    void __fastcall SaveMAMELayoutXMLViewReelLamp( XMLWriter &xmlWriter, int reelIndex, int lampIndex, int lampNumber);
    void __fastcall SaveMAMELayoutXMLViewReelLampNoGraphics( XMLWriter &xmlWriter, int reelIndex, int lampIndex, int lampNumber);
    void __fastcall SaveMAMELayoutXMLViewReelLampNoGraphicsLayer( XMLWriter &xmlWriter, String backdropName, String elementName, float x, float y, float width, float height);
    void __fastcall SaveMAMELayoutXMLViewLEDLamps(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewLEDLamp(XMLWriter &xmlWriter, int *lampIndexArray, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewLEDLampData(XMLWriter &xmlWriter, String backdropName, String backdropElement, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewLEDLampNoGraphics(XMLWriter &xmlWriter, int *lampIndexArray, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewLEDDigits(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewLEDDigit(XMLWriter &xmlWriter, int digitIndex, int x, int y, int width, int height);
    void __fastcall SaveMAMELayoutXMLViewAlphas(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewAlpha(XMLWriter &xmlWriter, int alphaIndex, int x, int y, float xSpacing, int height);
    void __fastcall SaveMAMELayoutXMLViewDMDs(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewDMD(XMLWriter &xmlWriter, int x, int y, int width, int height, int size);
    void __fastcall SaveMAMELayoutXMLViewDMDDot(XMLWriter &xmlWriter, int pixelOffset, int x, int y, int size);
    void __fastcall SaveMAMELayoutXMLViewAlphasBackground(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLViewDMDsBackground(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfig();
    void __fastcall SaveMAMELayoutXMLConfigInitialise(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfigKeys(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfigStandardSystemKeys(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfigUnmapRemainingButtons(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfigKey(XMLWriter &xmlWriter, int controlIndex);
    void __fastcall SaveMAMELayoutXMLConfigKey(XMLWriter &xmlWriter, char *tag, char *type, char *mask, char *mameKeycode);
    void __fastcall SaveMAMELayoutXMLConfigDIPSwitches(XMLWriter &xmlWriter);
    void __fastcall SaveMAMELayoutXMLConfigFinalise(XMLWriter &xmlWriter);
    bool __fastcall SaveMAMELayoutIsReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsFancyReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsDiscReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsBandReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelHasOverlay(int reelIndex);
    bool __fastcall SaveMAMELayoutReelHasOverlayReel(int reelIndex);
    bool __fastcall SaveMAMELayoutReelHasLamps(int reelIndex);
    bool __fastcall SaveMAMELayoutReelHasCustomLamps(int reelIndex);
    int __fastcall SaveMAMELayoutGetReelLampNumber(int reelIndex, int lampIndex);
    int __fastcall SaveMAMELayoutGetReelLampNumberFromMFMEValues(int reelIndex, int lampIndex);
    int __fastcall SaveMAMELayoutGetReelLampNumberScorpion1(int reelIndex, int lampIndex);
    int __fastcall SaveMAMELayoutGetReelLampNumberMPU4(int reelIndex, int lampIndex);
    bool __fastcall SaveMAMELayoutReelIsHorizontal(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsReversed(int reelIndex);
    bool __fastcall SaveMAMELayoutReelIsReversedForMAME(int reelIndex);
    int __fastcall SaveMAMELayoutGetReelOffset(int reelIndex);
    int __fastcall SaveMAMELayoutGetReelRowCount(int reelIndex);
    bool __fastcall SaveMAMELayoutIsBitmapBlank(Graphics::TBitmap *bitmap);
    int __fastcall SaveMAMELayoutGetVisibleSymbolCount(int reelIndex);
    int __fastcall SaveMAMELayoutGetStateOffset(int reelIndex);
    void __fastcall SaveMAMELayoutCreateMask( Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap);
    void __fastcall SaveMAMELayoutCreateRotated( Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *rotatedBitmap);
    void __fastcall SaveMAMELayoutFixTransparentPixels( Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *targetBitmap);
    void __fastcall SaveMAMELayoutFixTransparentPixel( Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap, Graphics::TBitmap *targetBitmap, const int &x, const int &y);
    void __fastcall SaveMAMELayoutFixTransparentPixelTestValidPixel( Graphics::TBitmap *sourceBitmap, Graphics::TBitmap *maskBitmap, const int &x, const int &y, int &validPixelCount, int &validPixelsRedTotal, int &validPixelsGreenTotal, int &validPixelsBlueTotal);
    void __fastcall SaveMAMELayoutFixTransparentPixelIncludeInAverage( Graphics::TBitmap *sourceBitmap, const int &x, const int &y, int &validPixelsRedTotal, int &validPixelsGreenTotal, int &validPixelsBlueTotal);
    void __fastcall SaveMAMELayoutGetCoinInputMaskText(int coinNumber, String &textBuffer);
    void __fastcall SaveMAMELayoutGetCoinInputTagText(int coinNumber, String &textBuffer);
    void __fastcall SaveMAMELayoutGetButtonInputMaskText(int buttonNumber, String &textBuffer);
    void __fastcall SaveMAMELayoutGetButtonInputTagText(int buttonNumber, String &textBuffer);
    void __fastcall SaveMAMELayoutGetButtonInputMAMETypeText(int buttonNumber, String &textBuffer);
    void __fastcall SaveMAMELayoutGetButtonInputMAMEKeycodeText(int shortcutASCII, String &textBuffer);
    void __fastcall SaveMAMELayoutCorrectMPU4ButtonNumber(int &buttonNumber);
    bool __fastcall SaveMAMELayoutIsVfdReversed();
    bool __fastcall SaveMAMELayoutIsVfd16Segment();
    void __fastcall SaveMAMELayoutFillRect(Graphics::TBitmap *bitmap, const int &x, const int &y, const int &width, const int &height, const int &colour);
    bool __fastcall SaveMAMELayoutIsControlOutOfBounds(TControl *control);
    void __fastcall ExportLampsClick(TObject *Sender);
    void __fastcall ImportLampsClick(TObject *Sender);
    void __fastcall ExtractOneClick(TObject *Sender);
    void __fastcall LoadMPU5ROMClick(TObject *Sender);
    void __fastcall LoadIMPACTROMClick(TObject *Sender);
    void __fastcall MaskOffImagesClick(TObject *Sender);
    void __fastcall ExtractOffImagesClick(TObject *Sender);
    void __fastcall LoadJPMSoundClick(TObject *Sender);
    void __fastcall ChangetocheckboxClick(TObject *Sender);
    void __fastcall LoadSCORPION4ROMClick(TObject *Sender);
    void __fastcall DiagClick(TObject *Sender);
    void __fastcall SendTobackClick(TObject *Sender);
    void __fastcall DeleteCharacterClick(TObject *Sender);
    void __fastcall SetBackgroundClick(TObject *Sender);
    void __fastcall LampMatrixMUX5Click(TObject *Sender);
    void __fastcall LampMatrixMPU5Click(TObject *Sender);
    void __fastcall ResetHistoryClick(TObject *Sender);
    void __fastcall DiscReelClick(TObject *Sender);
    void __fastcall LoadM1AROMClick(TObject *Sender);
    void __fastcall LampMatrixMUX51Click(TObject *Sender);
    void __fastcall ChangeToGraphic1Click(TObject *Sender);
    void __fastcall LoadM1ASoundROM1Click(TObject *Sender);
    void __fastcall LoadMPS2ROMClick(TObject *Sender);
    void __fastcall FancyReelClick(TObject *Sender);
    void __fastcall LoadSYS1ROM1Click(TObject *Sender);
    void __fastcall LoadSCORPION2ROMClick(TObject *Sender);
    void __fastcall LoadSCORPION2SoundROMClick(TObject *Sender);
    void __fastcall LoadBFMDotmatrixROM1Click(TObject *Sender);
    void __fastcall DotMatrixDisplayClick(TObject *Sender);
    void __fastcall LoadState1Click(TObject *Sender);
    void __fastcall SaveState1Click(TObject *Sender);
    void __fastcall LoadSCORPION4SoundROMClick(TObject *Sender);
    void __fastcall LoadSYSTEM80ROM1Click(TObject *Sender);
    void __fastcall SECClick(TObject *Sender);
    void __fastcall LoadspACEROM1Click(TObject *Sender);
    void __fastcall LoadProconnROMClick(TObject *Sender);
    void __fastcall ButtonMatrixBFMClick(TObject *Sender);
    void __fastcall DesignLoadECoinSndClick(TObject *Sender);
    void __fastcall LoadElectrocoinBarXROM1Click(TObject *Sender);
private:	// User declarations
    void __fastcall DoNewLayout(void);
    bool __fastcall LoadResourceFile(String Filename);
    void __fastcall LoadAGame(void);
    void __fastcall DrawFrame(TRect TheRect);
    bool __fastcall IsInside(TRect A, TRect B);
    TLamp2 * __fastcall CreateNewLamp(int nbr, int hint, int left, int top, TColor Colour=clYellow);
    TControl * __fastcall CreateCheckBox(int nbr, int left, int top, String caption);
    void __fastcall AddToGroup(TObject *Sender);
    void __fastcall ReleaseGroup();
    bool __fastcall IsInGroup(TObject *Sender);
    void __fastcall RemoveFromGroup(TObject *Sender);
    void __fastcall CreateNewGraphic(void);
    void __fastcall CheckLampToGraphic(TObject *Sender, TObject *Source,
      int X, int Y, TDragState State, bool &Accept);
    void __fastcall GraphicDragDrop(TObject *Sender, TObject *Source,
      int X, int Y);
    TControl * __fastcall CreateBitmapButton(int nbr, int left, int top, String caption);
    TMenuItem * __fastcall AddItem(TMenuItem *ptr, String caption, TNotifyEvent handler, int tag=0);
    void __fastcall CreateLEDLamp(int count, int left, int top);
    void __fastcall LampHintToCaption(void);
    void __fastcall SetEditMode(bool state);
    void __fastcall LoadSound(void);
    void __fastcall DoApply(TControl *ptr, bool group);
    void __fastcall BinToStr(Byte value, Char *ptr);
    void __fastcall MatrixChange(TObject *Sender, bool state);
    void __fastcall LampColour(int lamp, TObject *ptr, TColor Colour);
    void __fastcall reset(Byte Channel);
    void __fastcall SaveGameFile(String name);
    void __fastcall ExtractBitmapClick(TLamp2 *ptr, bool both=true);
    TControl * __fastcall TMainForm::ButtonCheckBox(TControl *ptr);
    enum Arch_Types SystemType(char *name);
    void __fastcall LoadJPMSound(int rate);
    struct Points {
      TRect TheRect;
      TControl *comp;
      bool Resizable;
      struct Points *next_ptr;
    };
    struct Group {
      int left;
      int right;
      int top;
      int bottom;
      int items;
      struct Points *ptr;
    };
public:		// User declarations
    String mSaveMAMELayoutLampLocalFilename[1024];
    enum Arch_Types mSaveMAMELayoutSystemType;
    int mSaveMAMELayoutButtonNumbers[256];
    int mSaveMAMELayoutCoinNumbers[256];
    bool mSaveMAMELayoutStoreNumber;
    int mSaveMAMELayoutStoreControlIndex;
    bool mSaveMAMELayoutFlagEnabled;
    int mSaveMAMELayoutWidth;
    int mSaveMAMELayoutHeight;
    AnsiString mSaveMAMELayoutGamFilename;
    AnsiString mSaveMAMELayoutDatFilename;

    AnsiString mSaveMAMELayoutOutputFilepath;
    AnsiString mSaveMAMELayoutOutputFilepathSlashesPrefix;
    AnsiString mSaveMAMELayoutOutputFilepathSlashesPrefixAndSuffix;

    bool mSaveMAMELayoutClassicOriginalColours;
    bool mSaveMAMELayoutNoGraphics;

    int     mSaveMAMELayoutReelLookupFileCount;
    String  mSaveMAMELayoutReelLookupName[256];
    Graphics::TBitmap *mSaveMAMELayoutReelLookupBitmap[256];









    TCanvasPanel *MainPanel;
    String PathName;
    String CurrGamePath;
    String ROMname;
    String DOTROMname;
    String RAMname;
    String ScanDir;
    String CharName;
    String Editing;
//    String Saving;
//    bool CharLoaded;
    String ResName;
//    char GameName[101];
//    char GameVersion[8];
    String Game;
    bool Layout_Changed;
    bool Terminated;
    bool EditMode;
    bool LampMode;
    bool DatFormat;
    int BiasX;
    int BiasY;
    Boolean Move;
    Boolean left, right, top, bottom;
    TControl *menu_ptr, *source_ptr;
    TAlpha *display[3];
    TDotAlpha *dotalpha;
    TDotmatrix *dotmatrix;
    TBFMLED *bfmled;
    struct led_type led_display[40];
    TControl *Reels[NBR_REELS];
    enum Reel_Types ReelType[NBR_REELS];
    struct lamp *Lamps[NBR_LAMPS];
    TControl *Buttons[128];
    Byte ReelStops;
//    Byte matrix[16];
//    Byte Stake;
//    Byte Jackpot;
//    Byte Percent;
//    Byte Character[72];
    bool FDrawing, FMove, FFirstLine, FResizing;
    Byte FResize;
    TRect RBox;
    struct Group group;
    Byte State;
    TStringList *SoundList;
    TStringList *ROMList;
    TStringList *DOTROMList;
    int CopyType;
    int XGrid;
    int YGrid;
    unsigned long sn;
    int playing[2];
    bool longterm;
    bool profitloss;
    bool reelview;
    unsigned long authsn;
    int TimesPlayed;
    TComponent *shortcuts[256];
    Arch_Types Arch;
    unsigned long createdbysn;
    int Total_In;
    int Total_Out;
    int Total_Games;
    bool Scanned;
    int sortstat[8];
    unsigned long layoutsn;
    String ID;
    String User;
    int scanned;
    int done;
    Byte *save_ptr;
    TSearchRec sr;
    String history[10];
    int historynbr;
    TCanvas *MainCanvas;
    bool resized;
    __fastcall TMainForm(TComponent* Owner);
    String __fastcall IntToBin(unsigned char value);
    String __fastcall IntToBin(unsigned short value);
    void __fastcall play(int nbr, int Channel);
    void __fastcall play2(int nbr, int Channel);
    void __fastcall PlayMPU5(int address, int channel);
    void __fastcall StopMPU5(int channel);
    void __fastcall StopAllMPU5(void);
     int __fastcall StatusMPU5(void);
    void __fastcall UpdateMeters(void);
    void __fastcall FruitTerminated(TObject *Sender);
    void __fastcall DisplayTerminated(TObject *Sender);
    void __fastcall InsertLamp(int nbr, TObject *ptr, TColor Colour, int type, int mask = 0);
    void __fastcall RemoveLamp(int lamp, TObject *ptr);
    void __fastcall LayoutChanged(void);
     int __fastcall ExitGameBox(bool Sure);
    void __fastcall UpdateSample(void);
    void __fastcall SetOutlines(bool value);
    void __fastcall DeleteItem(TObject *Item);
    void __fastcall SpaceAlign(bool type, bool positive);
    void __fastcall ClearLamp(int X);
    void __fastcall CalculateGroupSize(void);
    void __fastcall SetScreenSize(bool dir);
    void __fastcall Load(String FileName);
    void __fastcall HaltFruit(Byte state);
    void __fastcall SetVTP(void);
    void __fastcall MatrixChange2(int pos, bool state, bool coin = false);
    void __fastcall MatrixChange3(int pos, bool state);
    void __fastcall SaveLockedClick(TObject *Sender);
    bool __fastcall NotLocked(bool box = false);
    void __fastcall Search(String Path, int Attributes, int depth);
    void __fastcall CheckFile(String Path);
    void __fastcall EnableConfig(bool state);
    void __fastcall CompEnable(TWinControl *ptr, bool state);
    void __fastcall ReadHeader(String Filename, char *name, char *version);
    void __fastcall DumpScreen(void);
    void __fastcall Shutdown(void);
    void __fastcall ChangeVolume(void);
    void __fastcall UpdateCaption(void);
    void __fastcall UpdateStatus(int state);
    void __fastcall UpdateLog(void);
    void __fastcall DefaultShortcuts(void);
    void __fastcall LoadMPU5Sound(int length);
    void __fastcall UpdateHistory(bool updateregistry = false);
    void __fastcall SaveDat(bool prompt);
    void __fastcall TImageMouseDown(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y,
      TCustomLayer *Layer);
    void __fastcall TImageMouseMove(TObject *Sender,
      TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall TImageMouseUp(TObject *Sender,
      TMouseButton Button, TShiftState Shift, int X, int Y,
      TCustomLayer *Layer);
    void __fastcall SendChar(Byte value);
    int __fastcall LatchState(void);
    void __fastcall ResetMatrix(void);
    void __fastcall LoadScorp4Sound(void);
};
//---------------------------------------------------------------------------
#define _LampMask       0x20000
#define _LampMask2      0x10000
#define _ButtonMask     0x40000000
#define _CoinMask       0x80000000
#define _LEDLampMask    0x1000
#define _NoOutLineMask  0x40000
#define _OldCoinMask    0x40000
#define _LockMask       0x80000
#define _ToggleMask     0x20000
#define _HasLamp(x) ( (x) & _LampMask )
#define _HasLamp2(x) ( (x) & _LampMask2 )
#define _HasButton(x) ( (x) & _ButtonMask )
#define _HasCoin(x) ( (x) & _CoinMask )
#define _ReelWindow(x) (((x) & 0x38) >> 3)
#define _ReelStops(x) (((x) & 0xc0) >> 6)
#define _ReelFromTag(x)   (((x) & 7) | (((x) & 0x10000000) >> 25))
#define _ReelTag(x)   (((x) & 7) | (((x) & 0x8) << 25))
#define _ReelSym(x) (((x) & 0xff00) >> 8)
#define _LampTag(x)  (((x) & 0xff) | (((x) & 0x100) << 20))
#define _LampTag2(x)  ((((x) & 0xff) << 8) | (((x) & 0x100) << 21))
#define _LampFromTag(x) (((x) & 0xff) | (((x) & 0x10000000) >> 20))
#define _Lamp2FromTag(x) ((((x) & 0xff00) >> 8) | (((x) & 0x20000000) >> 21) )
#define _ButtonTag(x) ((x) << 8)
#define _ButtonFromTag(x) ((((x) & 0xff00) >> 8 ) & 0x7f )
#define _ShortcutFromTag(x) ( ((x) & 0x0ff00000) >> 20 )
#define _DigitMask(x) ( ((x) & 0xff0) >> 4 )
#define _SegmentMask(x) ( (x) & 0x0f)
#define _RampMask(x) ( ((x) & 0x1c0000) >> 18)
#define _FlagMask(x) ( ((x) & 0x200000) >> 21)

/*
     87654321876543218765432187654321
  Lamp Format:

                   2   2   1   1
     cBxx........lo21xxxxxyyyxxxxxyyy

  Button Format:

                     B     1   1
     c.xxbbbbbbbblc2.xxxxxyyyxxxxxyyy

  Reel Format:

     ...n......frrrTBssssssssSSwwwnnn

*/
extern TMainForm *MainForm;
//---------------------------------------------------------------------------
#endif
