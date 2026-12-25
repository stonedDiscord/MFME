//---------------------------------------------------------------------------
#ifndef compsH
#define compsH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Menus.hpp>
//---------------------------------------------------------------------------
class TComponentsForm : public TForm
{
__published:	// IDE-managed Components
    TListView *ListView;
    TPopupMenu *PopupMenu;
    TMenuItem *Delete;
    TMenuItem *Visible1;
    TMenuItem *Properties;
    TMenuItem *AddToGroup1;
    TMenuItem *SendToBack1;
    TMenuItem *BringToFront1;
    TMenuItem *N1;
    TMenuItem *DeleteNotInView;
    void __fastcall Visible1Click(TObject *Sender);
    void __fastcall PropertiesClick(TObject *Sender);
    void __fastcall DeleteClick(TObject *Sender);
    void __fastcall AddToGroup1Click(TObject *Sender);
    void __fastcall PopupMenuPopup(TObject *Sender);
    void __fastcall SendToBack1Click(TObject *Sender);
    void __fastcall BringToFront1Click(TObject *Sender);
    void __fastcall DeleteNotInViewClick(TObject *Sender);
    void __fastcall ListViewColumnClick(TObject *Sender, TListColumn *Column);
    // V20TODO 16 bytes of private/public data at 0x3f8
public:		// v10 members with no published v20.1 counterpart
    TListView *ListView1;
private:	// User declarations
public:		// User declarations
    __fastcall TComponentsForm(TComponent* Owner);
    void __fastcall CompView(void);
};
//---------------------------------------------------------------------------
extern PACKAGE TComponentsForm *ComponentsForm;
//---------------------------------------------------------------------------
#endif
