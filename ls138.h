//
//
//	ls138.h
//
//	(C) C.J.Wren 2000
//

#ifndef __ls138__
#define __ls138__

class ls138 {

public:
	Byte	         column;         // 00
    bool             enabled;        // 01
    int              timer;          // 04 cycles until the outputs are disabled
    Byte             reserved8;      // 08
    int              timeout;        // 0c
    int              unk10;          // 10

	void			 reset(int Atimeout);
	void			 write_A0(Byte x);
	void			 write_A1(Byte x);
	void			 write_A2(Byte x);
};

#endif // __ls138_h__
