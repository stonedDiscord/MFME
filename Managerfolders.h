//---------------------------------------------------------------------------
#ifndef ManagerfoldersH
#define ManagerfoldersH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TFoldersForm : public TForm
{
__published:	// IDE-managed Components
    TListBox *Folders;
    TSpeedButton *AddFolder;
    TSpeedButton *DeleteFolder;
    TSpeedButton *ClearList;
    TSpeedButton *CloseButton;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall AddFolderClick(TObject *Sender);
    void __fastcall FoldersClick(TObject *Sender);
    void __fastcall ClearListClick(TObject *Sender);
    void __fastcall DeleteFolderClick(TObject *Sender);
    void __fastcall CloseButtonClick(TObject *Sender);
    // V20TODO 4 bytes of private/public data at 0x3e4
private:	// User declarations
public:		// User declarations
    __fastcall TFoldersForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFoldersForm *FoldersForm;
//---------------------------------------------------------------------------
#endif
