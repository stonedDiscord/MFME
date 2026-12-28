// C++Builder 5 compatibility for the comparison build: the VCL of 2000 seen
// through the names of the current one. System::Byte and System::Word clash
// with typedefs.h, so they get other names here.
#ifndef v20cmp_vclH
#define v20cmp_vclH
#define Byte SysByte
#define Word SysWord
#include <vcl\vcl.h>
#undef Byte
#undef Word
#pragma option -a4         // the headers leave -a8; v20.1 aligns method pointers to 4
#include "typedefs.h"
typedef AnsiString UnicodeString;
#endif
