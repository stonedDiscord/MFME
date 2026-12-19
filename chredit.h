//---------------------------------------------------------------------------
#ifndef chreditH
#define chreditH
//---------------------------------------------------------------------------
#include <Classes.hpp>
#include <Controls.hpp>
#include <StdCtrls.hpp>
#include <Forms.hpp>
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
    void __fastcall FormShow(TObject *Sender);
    void __fastcall BoxClick(TObject *Sender);
    void __fastcall PatchChange(TObject *Sender);
    void __fastcall PatchDblClick(TObject *Sender);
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
