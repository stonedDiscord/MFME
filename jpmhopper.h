//
//
//	jpmhopper.h
//
//	C.J.Wren 2002
//
//	Offsets and addresses in comments refer to MFME v20.1
//

#ifndef __jpmhopper__
#define __jpmhopper__

#include "typedefs.h"

class jpmhopper {			// 18 bytes hex

public:
    int   number;           // 00	1 = first
    int   timer;            // 04
    Byte  coin;             // 08	a coin is in front of the opto
    Byte  motor;            // 09
    int   coin_on;          // 0c	length of a coin
    int   coin_off;         // 10	average time between two of them
    Byte  last;             // 14	value returned by opto
    bool  opto_test;        // 15

    jpmhopper(int Anumber, int on, int off);

    void  reset(void);
    void  update(void);
    void  enable(Byte enable, Byte test);
    Byte  opto(Byte shift, bool inverted);
    bool  clear(void);                      // no coin at the opto
    void  drive(Byte on, Byte test);        // for a motor and an opto test that exclude each other
    Byte  sense(void);
};

#endif // __jpmhopper_h__
