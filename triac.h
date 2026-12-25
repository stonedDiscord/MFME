//
//
//	triac.h
//
//	(C) C.J.Wren 2000
//

#ifndef __triacs__
#define __triacs__

class triacs {

public:
    Word			value;           // 00
    Word            on;              // 02 triacs turned on by the last write
    Word            off;             // 04 triacs turned off by the last write
    Word            changed;         // 06
    int             delay;           // 08
    int             timer[16];       // 0c filters out short pulses
    Byte            reserved4c;      // 4c
    bool            active;          // 4d

	void			reset(void);
	bool			write(Word x, bool effects);
    bool            update(bool effects);
};

#endif // __triacs_h__
