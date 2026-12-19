//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop
USERES("dtools.res");
USEPACKAGE("vcl50.bpi");
USEUNIT("AnaClock.pas");
USERES("AnaClock.dcr");
USEUNIT("balloon.pas");
USEUNIT("Custbtn.pas");
USEUNIT("Dtmisc.pas");
USEUNIT("Dtools.pas");
USEUNIT("DTUtil.pas");
USEUNIT("Feedback.pas");
USEUNIT("Ledgadgt.pas");
USEUNIT("MMGadget.pas");
USEUNIT("toggler.pas");
USEUNIT("Visapp.pas");
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------

//   Package source.
//---------------------------------------------------------------------------

#pragma argsused
int WINAPI DllEntryPoint(HINSTANCE hinst, unsigned long reason, void*)
{
        return 1;
}
//---------------------------------------------------------------------------
