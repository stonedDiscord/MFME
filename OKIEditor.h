//---------------------------------------------------------------------------
#ifndef OKIEditorH
#define OKIEditorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TOKIEditorForm : public TForm
{
__published:	// IDE-managed Components
    TOpenDialog *OpenDialog1;
    TSaveDialog *SaveDialog1;
    TMainMenu *MainMenu1;
    TMenuItem *File1;
    TMenuItem *LoadROM;
    TMenuItem *SaveROM;
    TMenuItem *N1;
    TMenuItem *Exit1;
    TListView *ListView2;
    TListView *ListView3;
    TLabel *Label1;
    TSpeedButton *Remove;
    TSpeedButton *Insert;
    TLabel *Label2;
    TLabel *Samples;
    TLabel *AvailableSamples;
    TSpeedButton *Rebuild;
    TMenuItem *Sample1;
    TMenuItem *LoadWav1;
    void __fastcall LoadROMClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall RemoveClick(TObject *Sender);
    void __fastcall ListView2SelectItem(TObject *Sender, TListItem *Item, bool Selected);
    void __fastcall ListView3SelectItem(TObject *Sender, TListItem *Item, bool Selected);
    void __fastcall RebuildClick(TObject *Sender);
    void __fastcall LoadWav1Click(TObject *Sender);
    void __fastcall ListView3DblClick(TObject *Sender);
    void __fastcall ListView2DblClick(TObject *Sender);
    // V20TODO 80 bytes of private/public data at 0x41c
private:	// User declarations
public:		// User declarations
    __fastcall TOKIEditorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TOKIEditorForm *OKIEditorForm;
//---------------------------------------------------------------------------
#endif
