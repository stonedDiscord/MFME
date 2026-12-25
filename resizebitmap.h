//---------------------------------------------------------------------------
#ifndef resizebitmapH
#define resizebitmapH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
//---------------------------------------------------------------------------
class TResizeBitmapForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *ResizeWidth;
    TLabel *Label31;
    TEdit *ResizeHeight;
    TLabel *Label32;
    TButton *Apply;
    void __fastcall ApplyClick(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3e4
private:	// User declarations
public:		// User declarations
    __fastcall TResizeBitmapForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TResizeBitmapForm *ResizeBitmapForm;
//---------------------------------------------------------------------------
#endif
