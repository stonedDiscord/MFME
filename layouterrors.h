//---------------------------------------------------------------------------
#ifndef layouterrorsH
#define layouterrorsH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
//---------------------------------------------------------------------------
class TErrorsForm : public TForm
{
__published:	// IDE-managed Components
    TTreeView *TreeView1;
    void __fastcall TreeView1Click(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall TreeView1Editing(TObject *Sender, TTreeNode *Node, bool &AllowEdit);
    // V20TODO 8 bytes of private/public data at 0x3d4
private:	// User declarations
public:		// User declarations
    __fastcall TErrorsForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TErrorsForm *ErrorsForm;
//---------------------------------------------------------------------------
#endif
