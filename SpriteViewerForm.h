//---------------------------------------------------------------------------
#ifndef SpriteViewerFormH
#define SpriteViewerFormH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
#include <Vcl.ComCtrls.hpp>
#include "Gpshape.hpp"
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TSpriteViewForm : public TForm
{
__published:	// IDE-managed Components
    TEdit *RedAddress;
    TLabel *Label1;
    TLabel *Label2;
    TEdit *GreenAddress;
    TLabel *Label3;
    TEdit *BlueAddress;
    TLabel *Label5;
    TEdit *Number;
    TImage32 *SpriteImage;
    TLabel *Label6;
    TEdit *Edit1;
    TLabel *Label7;
    TEdit *Edit2;
    TUpDown *UpDown1;
    TEdit *Edit3;
    TEdit *Edit4;
    TEdit *Edit5;
    TEdit *Edit6;
    TEdit *Edit7;
    TEdit *Edit8;
    TEdit *Edit9;
    TEdit *Edit10;
    TManyShape *Palette1;
    TManyShape *Palette2;
    TManyShape *Palette3;
    TManyShape *Palette4;
    TManyShape *Palette5;
    TManyShape *Palette6;
    TManyShape *Palette7;
    TManyShape *Palette8;
    TCheckBox *FlipX;
    TCheckBox *FlipY;
    TCheckBox *Rotate;
    TLabel *Label4;
    TLabel *Label8;
    TLabel *Label9;
    TLabel *Label10;
    TLabel *Label11;
    TLabel *Label12;
    TLabel *Label13;
    TLabel *Label14;
    TLabel *Label15;
    TEdit *ROMSize;
    TColorDialog *ColorDialog1;
    TLabel *Label16;
    TEdit *Edit11;
    TUpDown *UpDown2;
    TImage32 *CharImage;
    TLabel *Label17;
    TEdit *CharAddress;
    void __fastcall EditChange(TObject *Sender);
    void __fastcall CheckBoxClick(TObject *Sender);
    void __fastcall PaletteClick(TObject *Sender);
    // V20TODO 72 bytes of private/public data at 0x498
private:	// User declarations
public:		// User declarations
    __fastcall TSpriteViewForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSpriteViewForm *SpriteViewForm;
//---------------------------------------------------------------------------
#endif
