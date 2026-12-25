//---------------------------------------------------------------------------
#ifndef ManagerFilterH
#define ManagerFilterH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TFilterForm : public TForm
{
__published:	// IDE-managed Components
    TGroupBox *IncludedTechs;
    TGroupBox *GroupBox1;
    TLabel *Label1;
    TEdit *FilterName;
    TTimer *RefreshTimer;
    TSpeedButton *ClearAllButton;
    TSpeedButton *SelectAllButton;
    TSpeedButton *ResetButton;
    TSpeedButton *RefreshButton;
    TGroupBox *GroupBox2;
    TCheckBox *ShowWIPs;
    TCheckBox *ShowNonRunners;
    TGroupBox *GroupBox3;
    TCheckBox *DXs;
    TCheckBox *NotDXs;
    TCheckBox *LoTechs;
    TCheckBox *NotLoTechs;
    TCheckBox *NotMultiPlayers;
    TCheckBox *MultiPlayers;
    TLabel *Label2;
    TComboBox *FilterTags;
    void __fastcall ClearAllButtonClick(TObject *Sender);
    void __fastcall SelectAllButtonClick(TObject *Sender);
    void __fastcall FilterChange(TObject *Sender);
    void __fastcall RefreshClick(TObject *Sender);
    void __fastcall RefreshTimerTimer(TObject *Sender);
    void __fastcall ResetButtonClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall RefreshButtonClick(TObject *Sender);
    void __fastcall FilterTagsChange(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall FilterTagsCloseUp(TObject *Sender);
    // V20TODO 12 bytes of private/public data at 0x424
private:	// User declarations
public:		// User declarations
    __fastcall TFilterForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TFilterForm *FilterForm;
//---------------------------------------------------------------------------
#endif
