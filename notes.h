//---------------------------------------------------------------------------
#ifndef notesH
#define notesH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Menus.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TLayoutNotes : public TForm
{
__published:	// IDE-managed Components
    TRichEdit *Notes;
    TImage32 *Image;
    TPopupMenu *NotesMenu;
    TMenuItem *LoadNotes1;
    TMenuItem *LoadImage1;
    TMenuItem *ClearNotes;
    TOpenDialog *OpenDialog1;
    TMenuItem *Toggle;
    TMenuItem *ClearImage;
    TMenuItem *Exit1;
    TMenuItem *N1;
    void __fastcall NotesChange(TObject *Sender);
    void __fastcall FormCanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize);
    void __fastcall FormResize(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall LoadNotes1Click(TObject *Sender);
    void __fastcall LoadImage1Click(TObject *Sender);
    void __fastcall ClearNotesClick(TObject *Sender);
    void __fastcall ToggleClick(TObject *Sender);
    void __fastcall ClearImageClick(TObject *Sender);
    void __fastcall Exit1Click(TObject *Sender);
    void __fastcall FormKeyPress(TObject *Sender, System::WideChar &Key);
    // V20TODO 12 bytes of private/public data at 0x3fc
private:	// User declarations
public:		// User declarations
    __fastcall TLayoutNotes(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TLayoutNotes *LayoutNotes;
//---------------------------------------------------------------------------
#endif
