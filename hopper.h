//
//
//	hopper.h
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __hopper__
#define __hopper__

class hopper {

// Internal registers

public:
    Byte    opto;           // 00
    Byte    opto2;          // 01
    bool    motor;          // 02
    Byte    state;          // 03
    int     unk04;          // 04
    int     unk08;          // 08
    int     on_time;        // 0c copies of the periods, taken at reset
    int     off_time;       // 10
    int     start_time;     // 14
    int     edge_time;      // 18
    int     coin_on_period;     // 1c
    int     coin_off_period;    // 20
    int     start_delay;        // 24
    int     opto_delay;         // 28 between the two optos
    bool    inverted;       // 2c
    int     sound_timer;    // 30
    bool    sounding;       // 34
    int     id;             // 38
    Word    timer;          // 3c

// Read and write functions
public:
    void    reset(void);
    void    SetTimes(int Astart_delay, int Acoin_on_period, int Acoin_off_period, int Aopto_delay);
    void    set_unk04(int value);
    void    update(void);
    void    motordrive(Byte x);
    void    optodrive(Byte x);
    Byte    optoread(Byte x);
    Byte    optoread(Byte x, Byte invert);
    Byte    optoread2(Byte x, Byte invert);

// Public constructor and destructor

    hopper(int Aid);
};

#endif // __hopper_hpp__
