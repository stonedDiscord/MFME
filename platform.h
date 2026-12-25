//---------------------------------------------------------------------------
#ifndef platformH
#define platformH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Dialogs.hpp>
//---------------------------------------------------------------------------
class TPlatformForm : public TForm
{
__published:	// IDE-managed Components
    TGroupBox *ProgramROMs;
    TListBox *Program;
    TGroupBox *SoundROMs;
    TListBox *Sound;
    TSpeedButton *LoadProgram;
    TSpeedButton *LoadSound;
    TSpeedButton *ProgramMoveUp;
    TSpeedButton *ProgramMoveDown;
    TSpeedButton *SoundMoveUp;
    TSpeedButton *SoundMoveDown;
    TOpenDialog *OpenDialog;
    TSpeedButton *ClearProgram;
    TSpeedButton *ClearSound;
    TGroupBox *VideoROMs;
    TSpeedButton *LoadVideo;
    TSpeedButton *VideoMoveUp;
    TSpeedButton *VideoMoveDown;
    TSpeedButton *ClearVideo;
    TListBox *Video;
    TSpeedButton *Start;
    TSpeedButton *Stop;
    TGroupBox *SlaveROMs;
    TSpeedButton *LoadSlave;
    TSpeedButton *SlaveMoveUp;
    TSpeedButton *SlaveMoveDown;
    TSpeedButton *ClearSlave;
    TListBox *Slave;
    TEdit *Path;
    TLabel *Label2;
    TSpeedButton *Browse;
    TSpeedButton *ProgramDelete;
    TSpeedButton *SoundDelete;
    TSpeedButton *VideoDelete;
    TSpeedButton *SlaveDelete;
    TComboBox *TechList;
    TLabel *Label1;
    void __fastcall LoadClick(TObject *Sender);
    void __fastcall ClearClick(TObject *Sender);
    void __fastcall MoveUpClick(TObject *Sender);
    void __fastcall MoveDownClick(TObject *Sender);
    void __fastcall StartClick(TObject *Sender);
    void __fastcall StopClick(TObject *Sender);
    void __fastcall FormShow(TObject *Sender);
    void __fastcall BrowseClick(TObject *Sender);
    void __fastcall RemoveClick(TObject *Sender);
    void __fastcall TechListChange(TObject *Sender);
    // V20TODO 8 bytes of private/public data at 0x460
private:	// User declarations
public:		// User declarations
    __fastcall TPlatformForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TPlatformForm *PlatformForm;
//---------------------------------------------------------------------------
#endif
