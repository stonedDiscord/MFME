#ifndef v20cmp_FormsH
#define v20cmp_FormsH
#include <vcl.h>
#include <Forms.hpp>
// fields of a v20.1 form start at 0x3d0
class TForm20 : public TForm
{
    char pad[0x3d0 - sizeof(TForm)];
public:
    __fastcall virtual TForm20(TComponent *Owner) : TForm(Owner) {}
};
namespace Forms { typedef ::TForm20 TForm20; }
#define TForm TForm20
#endif
