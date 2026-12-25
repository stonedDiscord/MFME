//---------------------------------------------------------------------------
#ifndef backupH
#define backupH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TBackupForm : public TForm
{
__published:	// IDE-managed Components
    TImage32 *Bar1;
    TLabel *Size;
    TLabel *Backups;
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    // V20TODO 20 bytes of private/public data at 0x3dc
private:	// User declarations
public:		// User declarations
    __fastcall TBackupForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TBackupForm *BackupForm;
//---------------------------------------------------------------------------
#endif
