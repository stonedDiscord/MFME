//---------------------------------------------------------------------------
#ifndef lampwizardH
#define lampwizardH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Dialogs.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TLampWizardForm : public TForm
{
__published:	// IDE-managed Components
    TPanel *Panel1;
    TPanel *Panel2;
    TSpeedButton *ClearSelections;
    TImgView32 *Sheet;
    TScrollBar *Scale;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TGroupBox *GroupBox1;
    TRadioButton *OnView;
    TRadioButton *OffView;
    TRadioButton *MaskView;
    TPanel *TransparentColour;
    TLabel *Label8;
    TColorDialog *ColorDialog1;
    TSpeedButton *Refresh;
    TSpeedButton *DeleteAll;
    TStatusBar *StatusBar1;
    TRadioButton *On2View;
    TGroupBox *GroupBox3;
    TSpeedButton *AutoCreate;
    TSpeedButton *CreateSelected;
    TLabel *Label5;
    TLabel *Label6;
    TLabel *Label7;
    TLabel *DrawMode;
    TLabel *Creating;
    TLabel *Label1;
    void __fastcall AutoCreateClick(TObject *Sender);
    void __fastcall CreateClick(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall ClearSelectionsClick(TObject *Sender);
    void __fastcall FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall ScaleChange(TObject *Sender);
    void __fastcall SheetMouseMove(TObject *Sender, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall SheetMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall SheetMouseLeave(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall SheetMouseUp(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall ViewClick(TObject *Sender);
    void __fastcall TransparentColourMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall RefreshClick(TObject *Sender);
    void __fastcall DeleteAllClick(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall FormKeyUp(TObject *Sender, WORD &Key, TShiftState Shift);
    // V20TODO 124 bytes of private/public data at 0x440
private:	// User declarations
public:		// User declarations
    __fastcall TLampWizardForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLampWizardForm *LampWizardForm;
//---------------------------------------------------------------------------
#endif
