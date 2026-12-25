//---------------------------------------------------------------------------
#ifndef browserH
#define browserH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.FileCtrl.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Menus.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TGroupBrowser : public TForm
{
__published:	// IDE-managed Components
    TPanel *Panel1;
    TPanel *Panel2;
    TPanel *Panel3;
    TDirectoryListBox *DirectoryListBox1;
    TPanel *Panel4;
    TImage32 *Viewer;
    TPanel *Panel5;
    TFileListBox *FileListBox1;
    TPopupMenu *PopupMenu1;
    TMenuItem *LoadtoClip1;
    TSpeedButton *Reset;
    TEdit *Path;
    TSpeedButton *Browse;
    TMenuItem *Delete1;
    TSaveDialog *SaveDialog1;
    TPanel *Panel6;
    TLabel *Label1;
    void __fastcall DirectoryListBox1Change(TObject *Sender);
    void __fastcall FileListBox1Click(TObject *Sender);
    void __fastcall ViewerResize(TObject *Sender);
    void __fastcall LoadtoClip1Click(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall ViewerMouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y, TCustomLayer *Layer);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall BrowseClick(TObject *Sender);
    void __fastcall Delete1Click(TObject *Sender);
    void __fastcall ViewerEndDrag(TObject *Sender, TObject *Target, int X, int Y);
    void __fastcall ViewerDragOver(TObject *Sender, TObject *Source, int X, int Y, TDragState State, bool &Accept);
    // V20TODO 20 bytes of private/public data at 0x414
private:	// User declarations
public:		// User declarations
    __fastcall TGroupBrowser(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TGroupBrowser *GroupBrowser;
//---------------------------------------------------------------------------
#endif
