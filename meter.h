//
//
//	meter.h
//
//	(C) C.J.Wren 2000
//

#ifndef __meters__
#define __meters__

class meters {

// Internal registers
public:
	Byte			meter_on;        // 00
    Word            state;           // 02
    Word            on;              // 04 meters turned on by the last write
    Word            off;             // 06 meters turned off by the last write
    Byte            delay[16];       // 08
    Word            active;          // 18 meters being timed
    Word            pulsed;          // 1a meters that have completed a pulse

// Read and write functions
public:
	void			 reset(void);
	bool			 update(void);
	bool			 write(Word x);
};

#endif // __meters_h__
