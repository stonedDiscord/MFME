//
//
//	bfmhopper.h
//
//	C.J.Wren 2003
//

#ifndef __bfmhopper__
#define __bfmhopper__

class bfmhopper {

// Internal registers

protected:
    Word timer1;
    Word timer2;
    Byte coin1;
    Byte coin2;
    Byte opto1;
    Byte opto2;
    Byte motor1;
    Byte motor2;
    Byte p03;
    Byte state1;
    Byte state2;
    bool SW24;
    bool TREN;

public:
    int coin_on_period;
    int coin_off_period;
    int start_delay;
    bool opto_drive;

// Initialisation functions

protected:
	void statechange(void);

// Read and write functions
public:
	void reset(void);
    void writeP03(Byte x);
    void writepayen1(Byte x);
    void writepayen2(Byte x);
    Byte readpay(void);
    void update(void);
    void SaveToStream(Byte *&ptr);
    void LoadFromStream(Byte *&ptr);

// Public constructor and destructor

    bfmhopper(void);

};

#endif // __hopper_hpp__
