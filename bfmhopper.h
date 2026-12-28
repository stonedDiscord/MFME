//
//
//	bfmhopper.h
//
//	C.J.Wren 2003
//
//	Two hoppers with the driver board of BFM machines
//	Offsets and addresses in comments refer to MFME v20.1
//

#ifndef __bfmhopper__
#define __bfmhopper__

class bfmhopper {				// 28 bytes hex

// Internal registers

protected:
    Word timer1;				// 00
    Word timer2;				// 02
    Byte coin1;					// 04	a coin is in front of the sensor
    Byte coin2;					// 05
    Byte opto1;					// 06	test of the sensor
    Byte opto2;					// 07
    Byte motor1;				// 08
    Byte motor2;				// 09
    Byte state1;				// 0a	0 = waiting for a coin, 1 = coin
    Byte state2;				// 0b

public:
    int  coins1;				// 0c	coins are paid while this is not 0
    int  coins2;				// 10

protected:
    bool SW24;					// 14
    bool TREN;					// 15

public:
    int  coin_on_period;		// 18
    int  coin_off_period;		// 1c
    int  start_delay;			// 20

protected:
    Byte p03;					// 24

	void statechange(void);

// Read and write functions
public:
	void reset(void);
    void writeP03(Byte x);
    void writepayen1(Byte x);
    void writepayen2(Byte x);
    Byte readpay(void);
    void update(void);

// Public constructor and destructor

    bfmhopper(void);

};

#endif // __hopper_hpp__
