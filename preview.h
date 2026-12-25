//---------------------------------------------------------------------------
#ifndef previewH
#define previewH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Dialogs.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TPreviewForm : public TForm
{
__published:	// IDE-managed Components
    TImage32 *Preview;
    TPrintDialog *PrintDialog;
    TPopupMenu *PopupMenu1;
    TMenuItem *Print1;
    void __fastcall Print1Click(TObject *Sender);
    void __fastcall FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled);
    void __fastcall FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 24 bytes of private/public data at 0x3e0
private:	// User declarations
public:		// User declarations
    __fastcall TPreviewForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TPreviewForm *PreviewForm;
//---------------------------------------------------------------------------
#endif
