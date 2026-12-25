//---------------------------------------------------------------------------
#ifndef fontcheckH
#define fontcheckH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TFontCheckForm : public TForm
{
__published:	// IDE-managed Components
    TSpeedButton *okButton;
    TLabel *Label1;
    TRichEdit *FontList;
    TCheckBox *ShowFont;
    TCheckBox *LoadedFonts;
    TLabel *Label2;
    TLabel *FontCount;
    void __fastcall okButtonClick(TObject *Sender);
    void __fastcall ShowFontClick(TObject *Sender);
    void __fastcall LoadedFontsClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 4 bytes of private/public data at 0x3ec
private:	// User declarations
public:		// User declarations
    __fastcall TFontCheckForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFontCheckForm *FontCheckForm;
//---------------------------------------------------------------------------
#endif
