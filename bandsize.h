//---------------------------------------------------------------------------
#ifndef bandsizeH
#define bandsizeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TBandSizeForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *Label4;
    TLabel *CurrentDimension;
    TSpeedButton *Shrink;
    TComboBox *ComboBox1;
    TLabel *Label5;
    TLabel *ShrunkDimension;
    TLabel *Label7;
    TLabel *CurrentSize;
    TLabel *ShrunkSize;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall ShrinkClick(TObject *Sender);
    void __fastcall ComboBox1Change(TObject *Sender);
    void __fastcall FormatInt(TObject *Sender);
    // V20TODO 20 bytes of private/public data at 0x3f4
private:	// User declarations
public:		// User declarations
    __fastcall TBandSizeForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TBandSizeForm *BandSizeForm;
//---------------------------------------------------------------------------
#endif
