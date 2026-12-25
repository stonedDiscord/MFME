//---------------------------------------------------------------------------
#ifndef chreditH
#define chreditH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TChrEditor : public TForm
{
__published:	// IDE-managed Components
    TEdit *Patch1;
    TEdit *Patch2;
    TEdit *Patch3;
    TEdit *Patch4;
    TEdit *Patch5;
    TEdit *Patch6;
    TEdit *Patch7;
    TEdit *Patch8;
    TListBox *Box;
    TSpeedButton *Load;
    TOpenDialog *OpenDialog1;
    TSpeedButton *Reset;
    TSpeedButton *ClearAll;
    TSpeedButton *Save;
    TSaveDialog *SaveDialog1;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall BoxClick(TObject *Sender);
    void __fastcall PatchChange(TObject *Sender);
    void __fastcall PatchDblClick(TObject *Sender);
    void __fastcall LoadClick(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall ClearAllClick(TObject *Sender);
    void __fastcall SaveClick(TObject *Sender);
    // V20TODO 8 bytes of private/public data at 0x40c
public:		// v10 members with no published v20.1 counterpart
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
private:	// User declarations
public:		// User declarations
    __fastcall TChrEditor(TComponent* Owner);
    int index;
    void __fastcall Refresh(void);
};
//---------------------------------------------------------------------------
extern PACKAGE TChrEditor *ChrEditor;
//---------------------------------------------------------------------------
#endif
