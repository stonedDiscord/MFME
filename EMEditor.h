//---------------------------------------------------------------------------
#ifndef EMEditorH
#define EMEditorH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TEMEditorForm : public TForm
{
__published:	// IDE-managed Components
    TMainMenu *MainMenu1;
    TPopupMenu *TreeViewMenu;
    TMenuItem *Delete;
    TMenuItem *File1;
    TMenuItem *View1;
    TMenuItem *CollapseAll1;
    TMenuItem *ExpandAll1;
    TMenuItem *Add;
    TMenuItem *AddContact;
    TMenuItem *AddCam;
    TMenuItem *Expand;
    TMenuItem *Collapse;
    TMenuItem *Save1;
    TMenuItem *Load1;
    TPopupMenu *ListBoxMenu;
    TMenuItem *Find1;
    TMenuItem *FindRefs1;
    TMenuItem *AddReel;
    TMenuItem *AddWiper;
    TMenuItem *Layout1;
    TMenuItem *Clear1;
    TMenuItem *Check1;
    TMenuItem *Disconnect;
    TMenuItem *SaveNode;
    TMenuItem *SaveAs1;
    TMenuItem *Simulator1;
    TMenuItem *FindNode;
    TMenuItem *AddReelWiper;
    TMenuItem *AddMotor;
    TMenuItem *Exit;
    TMenuItem *N1;
    TMenuItem *CopyCurrentGame1;
    TMenuItem *Debug1;
    TMenuItem *FixReels1;
    TMenuItem *FindTerminal;
    TPanel *Panel2;
    TPanel *Panel3;
    TLabel *Label1;
    TTreeView *TreeView1;
    TPanel *Panel4;
    TLabel *Label2;
    TListBox *ListBox1;
    TSpeedButton *Connect;
    TSplitter *Splitter1;
    TMenuItem *AddCapacitor;
    TMenuItem *AddResistor;
    TMenuItem *AddDiode;
    TMenuItem *AttachToCurrentGame;
    TMenuItem *AddReelMotor;
    TMenuItem *Options1;
    TMenuItem *DoubleClicktoConnect;
    TPanel *Panel1;
    TSpeedButton *CamProfileClear;
    TSpeedButton *CamProfileAdd;
    TLabel *CamDetails;
    TSpeedButton *SetColour;
    TSpeedButton *CamProfileInvert;
    TLabel *Label16;
    TSpeedButton *SoundPlayOff;
    TSpeedButton *SoundStopOff;
    TSpeedButton *SoundStopOn;
    TSpeedButton *SoundPlayOn;
    TLabel *DirectionLabel;
    TLabel *SoundOnLabel;
    TLabel *SoundOffLabel;
    TLabel *Label17;
    TLabel *PropertiesLabel;
    TLabel *MainLabel;
    TLabel *StripeLabel;
    TSpeedButton *CamProfileApply;
    TLabel *Label18;
    TLabel *Label19;
    TLabel *Label20;
    TLabel *CamDetails2;
    TLabel *Label21;
    TLabel *Label22;
    TLabel *Label23;
    TImage32 *Cam;
    TEdit *CamProfile;
    TLabeledEdit *Volts;
    TLabeledEdit *Resistance;
    TLabeledEdit *RevsPerMin;
    TLabeledEdit *ReelStops;
    TLabeledEdit *Current;
    TComboBox *ColourMain;
    TComboBox *ColourStripe;
    TLabeledEdit *Studs;
    TLabeledEdit *Range;
    TCheckBox *Inverted;
    TEdit *AllConnections;
    TComboBox *SoundFileOff;
    TComboBox *SoundFileOn;
    TComboBox *Direction;
    TLabeledEdit *CamSpacing;
    TLabeledEdit *CamWidth;
    TLabeledEdit *CamRepeatCount;
    TLabeledEdit *CamStart;
    TLabeledEdit *InitialAngle;
    TLabeledEdit *StepperPositions;
    TCheckBox *StepperLimit;
    TLabeledEdit *Capacitance;
    TPanel *Panel5;
    TPanel *Panel6;
    TEdit *ConnectionGroups;
    TLabel *Label3;
    TLabel *RangeType;
    TLabel *StudSpacing;
    void __fastcall FormShow(TObject *Sender);
    void __fastcall ExpandAll1Click(TObject *Sender);
    void __fastcall CollapseAll1Click(TObject *Sender);
    void __fastcall AddClick(TObject *Sender);
    void __fastcall AddContactClick(TObject *Sender);
    void __fastcall AddCamClick(TObject *Sender);
    void __fastcall DeleteClick(TObject *Sender);
    void __fastcall TreeView1MouseDown(TObject *Sender, TMouseButton Button, TShiftState Shift, int X, int Y);
    void __fastcall TreeViewMenuPopup(TObject *Sender);
    void __fastcall TreeView1Editing(TObject *Sender, TTreeNode *Node, bool &AllowEdit);
    void __fastcall TreeView1Edited(TObject *Sender, TTreeNode *Node, UnicodeString &S);
    void __fastcall ListBox1Click(TObject *Sender);
    void __fastcall CollapseClick(TObject *Sender);
    void __fastcall ExpandClick(TObject *Sender);
    void __fastcall SaveAsClick(TObject *Sender);
    void __fastcall CamProfileClick(TObject *Sender);
    void __fastcall CamProfileClearClick(TObject *Sender);
    void __fastcall VoltsChange(TObject *Sender);
    void __fastcall ResistanceChange(TObject *Sender);
    void __fastcall RevsPerMinChange(TObject *Sender);
    void __fastcall ConnectClick(TObject *Sender);
    void __fastcall Find1Click(TObject *Sender);
    void __fastcall FindRefs1Click(TObject *Sender);
    void __fastcall AddReelClick(TObject *Sender);
    void __fastcall AddWiperClick(TObject *Sender);
    void __fastcall ReelStopsChange(TObject *Sender);
    void __fastcall Clear1Click(TObject *Sender);
    void __fastcall Check1Click(TObject *Sender);
    void __fastcall Load1Click(TObject *Sender);
    void __fastcall DisconnectClick(TObject *Sender);
    void __fastcall CurrentChange(TObject *Sender);
    void __fastcall SaveNodeClick(TObject *Sender);
    void __fastcall SetColourClick(TObject *Sender);
    void __fastcall CamProfileInvertClick(TObject *Sender);
    void __fastcall StudsChange(TObject *Sender);
    void __fastcall RangeChange(TObject *Sender);
    void __fastcall Save1Click(TObject *Sender);
    void __fastcall Simulator1Click(TObject *Sender);
    void __fastcall FindNodeClick(TObject *Sender);
    void __fastcall InvertedClick(TObject *Sender);
    void __fastcall AddReelWiperClick(TObject *Sender);
    void __fastcall SoundPlayClick(TObject *Sender);
    void __fastcall SoundStopClick(TObject *Sender);
    void __fastcall SoundFileSelect(TObject *Sender);
    void __fastcall AddMotorClick(TObject *Sender);
    void __fastcall DirectionSelect(TObject *Sender);
    void __fastcall ExitClick(TObject *Sender);
    void __fastcall CamProfileApplyClick(TObject *Sender);
    void __fastcall CopyCurrentGame1Click(TObject *Sender);
    void __fastcall FixReels1Click(TObject *Sender);
    void __fastcall FindTerminalClick(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall InitialAngleChange(TObject *Sender);
    void __fastcall StepperPositionsChange(TObject *Sender);
    void __fastcall StepperLimitClick(TObject *Sender);
    void __fastcall AddDiscreteClick(TObject *Sender);
    void __fastcall CapacitanceChange(TObject *Sender);
    void __fastcall AttachToCurrentGameClick(TObject *Sender);
    void __fastcall ListBox1DblClick(TObject *Sender);
    void __fastcall TreeView1DblClick(TObject *Sender);
    void __fastcall AddReelMotorClick(TObject *Sender);
    void __fastcall DoubleClicktoConnectClick(TObject *Sender);
    void __fastcall FormDestroy(TObject *Sender);
    void __fastcall TreeView1Change(TObject *Sender, TTreeNode *Node);
    // V20TODO 80 bytes of private/public data at 0x57c
private:	// User declarations
public:		// User declarations
    __fastcall TEMEditorForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TEMEditorForm *EMEditorForm;
//---------------------------------------------------------------------------
#endif
