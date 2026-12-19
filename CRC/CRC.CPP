//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop
USERES("crc.res");
USEPACKAGE("VCLX35.bpi");
USEPACKAGE("VCL35.bpi");
USEPACKAGE("VCLDB35.bpi");
USEPACKAGE("VCLDBX35.bpi");
USEPACKAGE("bcbsmp35.bpi");
USEPACKAGE("dclocx35.bpi");
USEPACKAGE("QRPT35.bpi");
USEPACKAGE("TEEUI35.bpi");
USEPACKAGE("TEEDB35.bpi");
USEPACKAGE("TEE35.bpi");
USEPACKAGE("ibsmp35.bpi");
USEPACKAGE("NMFAST35.bpi");
USEPACKAGE("INETDB35.bpi");
USEPACKAGE("INET35.bpi");
USEUNIT("CRCcomp.pas");
USERES("CRCcomp.dcr");
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
//   Package source.
//---------------------------------------------------------------------------
int WINAPI DllEntryPoint(HINSTANCE hinst, unsigned long reason, void*)
{
    return 1;
}
//---------------------------------------------------------------------------
