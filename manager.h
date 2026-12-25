//---------------------------------------------------------------------------
#ifndef managerH
#define managerH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>
#include "GR32_Image.hpp"
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TManagerForm : public TForm
{
__published:	// IDE-managed Components
    TMainMenu *ManagerMenu;
    TMenuItem *RunGame;
    TMenuItem *AddNotes1;
    TMenuItem *Filter;
    TMenuItem *Scan1;
    TMenuItem *SetGameDirectory;
    TMenuItem *N21;
    TMenuItem *AddCurrent;
    TMenuItem *ScanDirectory;
    TMenuItem *Tools1;
    TMenuItem *SetVTP1;
    TMenuItem *BackupRAM1;
    TMenuItem *ExportGameList;
    TMenuItem *ExitManager;
    TPanel *Panel2;
    TLabel *Label14;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label6;
    TLabel *Label5;
    TLabel *Label7;
    TLabel *Label8;
    TLabel *Manufacturer;
    TLabel *ReleaseDate;
    TLabel *Technology;
    TLabel *MachineType;
    TLabel *Stakes;
    TLabel *Prizes;
    TLabel *Name;
    TPanel *Panel1;
    TPageControl *ManagerTab;
    TTabSheet *GameTab;
    TPanel *Panel5;
    TTabSheet *CabinetTab;
    TImgView32 *Cabinet;
    TTabSheet *FlyerTab;
    TImgView32 *Flyer;
    TTabSheet *NotesTab;
    TMemo *Notes;
    TPanel *Manager;
    TPanel *GameListPanel;
    TListView *GameList;
    TTimer *PictureTimer;
    TPopupMenu *GameListMenu;
    TMenuItem *OpenExplorer1;
    TMenuItem *N22;
    TMenuItem *RefreshEntry;
    TMenuItem *RemoveEntry1;
    TSaveDialog *SaveDialog;
    TImageList *ImageList1;
    TSplitter *Splitter1;
    TSplitter *Splitter2;
    TStatusBar *StatusBar;
    TMenuItem *SelectCurrentGame;
    TPopupMenu *ImageMenu;
    TMenuItem *DeleteImage;
    TMenuItem *Preview1;
    TMenuItem *AddEditNotes;
    TMenuItem *RunGame1;
    TMenuItem *ResetWindow1;
    TMenuItem *ResetColumns1;
    TLabel *ImageNumber;
    TCheckBox *Frozen;
    TMenuItem *RotateClockwise;
    TMenuItem *RotateAntiClockwise;
    TMenuItem *Find;
    TMenuItem *Display1;
    TMenuItem *ShowFileNames1;
    TMenuItem *RemoveAndHide1;
    TMenuItem *RuninnewInstance1;
    TMenuItem *ClearVTP1;
    TMenuItem *CopyFolder;
    TMenuItem *SetMainFolder1;
    TMenuItem *RemoveTags1;
    void __fastcall PictureSwitchTimeout(TObject *Sender);
    void __fastcall GameListColumnClick(TObject *Sender, TListColumn *Column);
    void __fastcall RunGameClick(TObject *Sender);
    void __fastcall BackupRAM1Click(TObject *Sender);
    void __fastcall SetGameDirectoryClick(TObject *Sender);
    void __fastcall ScanDirectoryClick(TObject *Sender);
    void __fastcall AddNotes1Click(TObject *Sender);
    void __fastcall GameListSelectItem(TObject *Sender, TListItem *Item, bool Selected);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall OpenExplorer1Click(TObject *Sender);
    void __fastcall RemoveEntry1Click(TObject *Sender);
    void __fastcall ManagerTabChange(TObject *Sender);
    void __fastcall RescanEntryClick(TObject *Sender);
    void __fastcall Panel5Resize(TObject *Sender);
    void __fastcall FilterItemClick(TObject *Sender);
    void __fastcall CabinetDblClick(TObject *Sender);
    void __fastcall FlyerDblClick(TObject *Sender);
    void __fastcall SetVTP1Click(TObject *Sender);
    void __fastcall ExitManagerClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall GameListDrawItem(TCustomListView *Sender, TListItem *Item, TRect &Rect, TOwnerDrawState State);
    void __fastcall GameListKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall StatusBarDrawPanel(TStatusBar *StatusBar, TStatusPanel *Panel, const TRect &Rect);
    void __fastcall Splitter2CanResize(TObject *Sender, int &NewWidth, int &NewHeight, bool &Resize);
    void __fastcall AddCurrentClick(TObject *Sender);
    void __fastcall SelectCurrentGameClick(TObject *Sender);
    void __fastcall ImageMenuPopup(TObject *Sender);
    void __fastcall DeleteImageClick(TObject *Sender);
    void __fastcall DeleteGameClick(TObject *Sender);
    void __fastcall Preview1Click(TObject *Sender);
    void __fastcall ResetWindow1Click(TObject *Sender);
    void __fastcall ResetColumns1Click(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FrozenClick(TObject *Sender);
    void __fastcall Panel1Resize(TObject *Sender);
    void __fastcall ManagerTabDrawTab(TCustomTabControl *Control, int TabIndex, const TRect &Rect, bool Active);
    void __fastcall Rotate(TObject *Sender);
    void __fastcall FindClick(TObject *Sender);
    void __fastcall ShowFileNames1Click(TObject *Sender);
    void __fastcall RemoveAndHide1Click(TObject *Sender);
    void __fastcall RuninnewInstance1Click(TObject *Sender);
    void __fastcall FilterClick(TObject *Sender);
    void __fastcall ExportGameListClick(TObject *Sender);
    void __fastcall ClearVTP1Click(TObject *Sender);
    void __fastcall CopyFolderClick(TObject *Sender);
    void __fastcall SetMainFolder1Click(TObject *Sender);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    void __fastcall RemoveTags1Click(TObject *Sender);
    // V20TODO 192 bytes of private/public data at 0x4f8
public:		// v10 members with no published v20.1 counterpart
    TListView *ListView1;
    TButton *Scan;
    TEdit *RootDir;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *TotalIn;
    TLabel *TotalOut;
    TLabel *NbrGames;
    TLabel *PAndL;
    TLabel *TotPercentage;
    TLabel *GamePath;
    TButton *Button1;
    TButton *BackupRAM;
    TButton *Setvtp;
    TButton *Browse;
    TCheckBox *SubDirs;
    void __fastcall ScanClick(TObject *Sender);
    void __fastcall ListView1DblClick(TObject *Sender);
    void __fastcall ListView1ColumnClick(TObject *Sender, TListColumn *Column);
    void __fastcall ListView1Click(TObject *Sender);
    void __fastcall Button1Click(TObject *Sender);
    void __fastcall SetvtpClick(TObject *Sender);
    void __fastcall BackupRAMClick(TObject *Sender);
    void __fastcall BrowseClick(TObject *Sender);
private:	// User declarations
    int Total_In;
    int Total_Out;
    int Total_Games;
public:		// User declarations
    void __fastcall Search(String Path, int Attributes, int depth);
    void __fastcall CheckFile(String Path);
    __fastcall TManagerForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TManagerForm *ManagerForm;
//---------------------------------------------------------------------------
#endif
