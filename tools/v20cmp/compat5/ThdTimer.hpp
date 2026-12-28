#ifndef v20cmp_ThdTimerH
#define v20cmp_ThdTimerH
#include <vcl.h>
class PACKAGE TThreadedTimer : public TTimer
{
public:
    __fastcall virtual TThreadedTimer(TComponent *Owner) : TTimer(Owner) {}
};
#endif
