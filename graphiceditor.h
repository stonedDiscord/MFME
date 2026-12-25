//---------------------------------------------------------------------------
#ifndef graphiceditorH
#define graphiceditorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include "GR32_Image.hpp"
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TGraphicEditorForm : public TForm
{
__published:	// IDE-managed Components
    TPanel *Panel1;
    TImgView32 *LargeView;
    TStatusBar *StatusBar1;
    TPanel *Panel2;
    TBevel *Bevel1;
    TBevel *Bevel2;
    TSpeedButton *LoadBitmapA;
    TLabel *Label1;
    TLabel *ScaleValue;
    TLabel *Label4;
    TLabel *BrightnessValue;
    TLabel *Label10;
    TLabel *Label11;
    TLabel *Label12;
    TLabel *Label13;
    TSpeedButton *SaveBitmap;
    TSpeedButton *Apply;
    TSpeedButton *Undo;
    TLabel *RedValue;
    TLabel *GreenValue;
    TLabel *BlueValue;
    TLabel *ContrastValue;
    TLabel *Label27;
    TSpeedButton *ScrollUp;
    TSpeedButton *ScrollDown;
    TSpeedButton *ScrollRight;
    TSpeedButton *ScrollLeft;
    TScrollBar *Scale;
    TScrollBar *Brightness;
    TScrollBar *Red;
    TScrollBar *Green;
    TScrollBar *Blue;
    TScrollBar *Contrast;
    TColorDialog *ColorDialog;
    TSpeedButton *Draw;
    TSpeedButton *Dropper;
    TSpeedButton *BlockFill;
    TLabel *Label30;
    TSpeedButton *FloodFill;
    TLabel *Label21;
    TSpeedButton *Line;
    TTabControl *LayerTab;
    TSpeedButton *Lasso;
    TSpeedButton *Circle;
    TSpeedButton *Ellipse;
    TSpeedButton *Box;
    TLabel *Label33;
    TEdit *Thickness;
    TSpeedButton *Redo;
    TPanel *DrawColour;
    TPopupMenu *ColourMenu;
    TMenuItem *SetColour1;
    TMenuItem *ModifyColour1;
    TMenuItem *UniqueColour1;
    TMenuItem *Copy1;
    TMenuItem *Paste1;
    TSpeedButton *Select;
    TSpeedButton *GrayScale;
    TScrollBar *Transparency;
    TLabel *AllTransparencyValue;
    TLabel *Label16;
    TCheckBox *ShowCheckerBoard;
    TBevel *Bevel3;
    TSpeedButton *SpeedButton1;
    TSpeedButton *SpeedButton2;
    TSpeedButton *SpeedButton3;
    TSpeedButton *SpeedButton5;
    TLabel *Label18;
    TSpeedButton *StretchOutH;
    TSpeedButton *StretchOutV;
    TSpeedButton *StretchInH;
    TSpeedButton *StretchInV;
    TLabel *Label19;
    TSpeedButton *SetTransparency;
    TSpeedButton *ClearTransparency;
    TSpeedButton *ClearTransparent;
    TSpeedButton *FloodFillOutline;
    TMainMenu *MainMenu1;
    TMenuItem *File1;
    TMenuItem *Layer1;
    TMenuItem *ools1;
    TMenuItem *LoadBitmap3;
    TMenuItem *SaveBitmap1;
    TMenuItem *N4;
    TMenuItem *Exit1;
    TMenuItem *ResizeBitmap1;
    TMenuItem *LampMask1;
    TMenuItem *GradientMask1;
    TMenuItem *DiscReelEditor;
    TMenuItem *LayerVisible1;
    TMenuItem *LayerDrawMode1;
    TMenuItem *Opaque1;
    TMenuItem *Additive1;
    TMenuItem *Blend1;
    TMenuItem *N1;
    TMenuItem *LoadBitmap1;
    TMenuItem *LoadNewLayer1;
    TMenuItem *CollapseLayers1;
    TMenuItem *N2;
    TMenuItem *NewLayer1;
    TMenuItem *DeleteLayer1;
    TMenuItem *ClearLayer1;
    TMenuItem *MaskColour;
    TEdit *FloodFillDiff;
    TLabel *Label17;
    TScrollBar *PerColourTransparency;
    TLabel *ColourTransparencyValue;
    TLabel *Label29;
    TSpeedButton *SetBrightness;
    TSpeedButton *SetContrast;
    TSpeedButton *SaveSelection;
    TPopupMenu *ShapeMenu;
    TMenuItem *Copy2;
    TMenuItem *Delete1;
    TMenuItem *Cut1;
    TMenuItem *Fill1;
    TMenuItem *UndoMove1;
    TMenuItem *UndoStretchScroll1;
    TSpeedButton *Erase;
    TMenuItem *MaskBackground1;
    void __fastcall ScaleChange(TObject *Sender);
    void __fastcall LargeViewMouseLeave(TObject *Sender);
    void __fastcall BrightnessChange(TObject *Sender);
    void __fastcall LoadBitmapClick(TObject *Sender);
    void __fastcall SaturationChange(TObject *Sender);
    void __fastcall SaveBitmapClick(TObject *Sender);
    void __fastcall ApplyClick(TObject *Sender);
    void __fastcall ContrastChange(TObject *Sender);
    void __fastcall ScrollClick(TObject *Sender);
    void __fastcall ScrollSelection(TObject *Sender);
    void __fastcall NewLayer1Click(TObject *Sender);
    void __fastcall DeleteLayer1Click(TObject *Sender);
    void __fastcall LayerTabChange(TObject *Sender);
    void __fastcall LoadBitmap1Click(TObject *Sender);
    void __fastcall LayerMenuPopup(TObject *Sender);
    void __fastcall LayerVisibleClick(TObject *Sender);
    void __fastcall CollapseLayers1Click(TObject *Sender);
    void __fastcall LayerClear1Click(TObject *Sender);
    void __fastcall UndoClick(TObject *Sender);
    void __fastcall RedoClick(TObject *Sender);
    void __fastcall SetColour1Click(TObject *Sender);
    void __fastcall ModifyColour1Click(TObject *Sender);
    void __fastcall UniqueColour1Click(TObject *Sender);
    void __fastcall Copy1Click(TObject *Sender);
    void __fastcall Paste1Click(TObject *Sender);
    void __fastcall GrayScaleClick(TObject *Sender);
    void __fastcall DrawColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall ResizeBitmap1Click(TObject *Sender);
    void __fastcall LampMask1Click(TObject *Sender);
    void __fastcall TransparencyChange(TObject *Sender);
    void __fastcall ShowCheckerBoardClick(TObject *Sender);
    void __fastcall DrawModeClick(TObject *Sender);
    void __fastcall GradientMask1Click(TObject *Sender);
    void __fastcall StretchClick(TObject *Sender);
    void __fastcall StretchSelection(TObject *Sender);
    void __fastcall SetTransparencyClick(TObject *Sender);
    void __fastcall ClearTransparencyClick(TObject *Sender);
    void __fastcall ClearTransparentClick(TObject *Sender);
    void __fastcall StatusBar1DrawPanel(TStatusBar *StatusBar, TStatusPanel *Panel, const TRect &Rect);
    void __fastcall DiscReelEditorClick(TObject *Sender);
    void __fastcall MaskColourClick(TObject *Sender);
    void __fastcall FloodFillDiffChange(TObject *Sender);
    void __fastcall PerColourTransparencyChange(TObject *Sender);
    void __fastcall LargeViewMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall LargeViewMouseMove(TObject *Sender, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall LargeViewMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall SetBrightnessClick(TObject *Sender);
    void __fastcall SliderExit(TObject *Sender);
    void __fastcall SliderEnter(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SaveSelectionClick(TObject *Sender);
    void __fastcall Copy2Click(TObject *Sender);
    void __fastcall Delete1Click(TObject *Sender);
    void __fastcall Cut1Click(TObject *Sender);
    void __fastcall Fill1Click(TObject *Sender);
    void __fastcall ShapeMenuPopup(TObject *Sender);
    void __fastcall UndoMove1Click(TObject *Sender);
    void __fastcall ModeClick(TObject *Sender);
    void __fastcall UndoStretchScroll1Click(TObject *Sender);
    void __fastcall MaskBackground1Click(TObject *Sender);
    // V20TODO 108 bytes of private/public data at 0x5b0
private:	// User declarations
public:		// User declarations
    __fastcall TGraphicEditorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TGraphicEditorForm *GraphicEditorForm;
//---------------------------------------------------------------------------
#endif
