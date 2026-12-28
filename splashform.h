//---------------------------------------------------------------------------
#ifndef splashformH
#define splashformH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include "CustomPanel.hpp"
#include <Vcl.ExtCtrls.hpp>
#include "GR32_Image.hpp"
//---------------------------------------------------------------------------
class TSplashScreen : public TForm
{
__published:	// IDE-managed Components
    TCustomCaptionPanel *CustomCaptionPanel1;
    TImage *Image1;
    TLabel *Label1;
    TImage32 *Bar1;
    void __fastcall FormDestroy(TObject *Sender);
public:
    int Max;				// 3e0
    int Position;			// 3e4
    // V20TODO 4 bytes at 0x3e8
private:	// User declarations
public:		// User declarations
    void __fastcall Step(int nbr);
    void __fastcall SetPercent(int percent);
    void __fastcall StartManager(void);
    __fastcall TSplashScreen(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TSplashScreen *SplashScreen;
//---------------------------------------------------------------------------
#endif
