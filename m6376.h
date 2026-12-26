//
//
//	m6376.h
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __msm6376_h__
#define __msm6376_h__

class msm6376 {

// Internal registers

public:
    bool    playing[2];     // 00
    bool    st_changed;     // 02
    bool    ch2_changed;    // 03
    bool    unk04, unk05;   // 04
    Byte    st, ch2;        // 06
    int     unk08;          // 08
    int     next1;          // 0c phrase waiting for channel 1, -1 = none
    int     next2;          // 10 phrase latched for channel 2
    int     queued2;        // 14 phrase waiting for channel 2
    Byte    lastval;        // 18
    Byte    atten;          // 19
    Byte    atten2;         // 1a attenuation of channel 2
    Byte    pulses;         // 1b
    bool    again;          // 1c
    bool    unk1d;          // 1d
    Byte    latch;          // 1e
    Byte    nar, busy;      // 1f
    int     pause;          // 24
    Byte    tune;           // 28
    int     frequency;      // 2c 0 = as recorded

// Read and write functions
public:
    void    reset(void);
    bool    tick(int cycles);
    Byte    update(void);
    void    finished(Byte Channel);
    void    write_latch(Byte val);
    void    set_control(Byte val);
    void    write_control(Byte val);
    Byte    status(void);

// Public constructor and destructor

            msm6376();
};

#endif // __msm6376_h__
