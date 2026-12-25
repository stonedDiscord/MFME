//---------------------------------------------------------------------------
#ifndef scratchpadviewerH
#define scratchpadviewerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TScratchPadForm : public TForm
{
__published:	// IDE-managed Components
    TPanel *Panel1;
    TSpeedButton *Reset;
    TSpeedButton *Browse;
    TEdit *Path;
    TImgView32 *Strips;
    TSpeedButton *Refresh;
    TBitmap32List *BitmapList;
    void __fastcall BrowseClick(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall RefreshClick(TObject *Sender);
    void __fastcall FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall StripsDblClick(TObject *Sender);
    void __fastcall StripsMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall FormDestroy(TObject *Sender);
    // V20TODO 24 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TScratchPadForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TScratchPadForm *ScratchPadForm;
//---------------------------------------------------------------------------
#endif
