//---------------------------------------------------------------------------
#ifndef volumeH
#define volumeH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ExtCtrls.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TVolumeForm : public TForm
{
__published:	// IDE-managed Components
    TLabel *VolumeLabel;
    TTimer *Timer1;
    TImage32 *Bar1;
    TLabel *Label1;
    TLabel *Label2;
    void __fastcall Timer1Timer(TObject *Sender);
    void __fastcall FormClose(TObject *Sender, TCloseAction &Action);
    void __fastcall FormKeyDown(TObject *Sender, WORD &Key, TShiftState Shift);
    // V20TODO 4 bytes of private/public data at 0x3e4
private:	// User declarations
public:		// User declarations
    __fastcall TVolumeForm(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TVolumeForm *VolumeForm;
//---------------------------------------------------------------------------
#endif
