//
//
//	mc6840.h
//
//	(C) C.J.Wren 2000
//

#ifndef __mc6840_h__
#define __mc6840_h__

struct mc6840_timer {
    unsigned int     out;            // 00 internal output state
    unsigned int     fired;          // 04 single shot has completed
    unsigned int     gate;           // 08 gate input, high = stopped
    unsigned int     reserved;       // 0c
    mc6840_timer     *clock_link;    // 10 timer clocked by our output
    mc6840_timer     *gate_link;     // 14 timer gated by our output
    unsigned int     ticks;          // 18 cycles in the current frequency sample
    unsigned int     timeouts;       // 1c timeouts in the current frequency sample
    unsigned int     cnt;            // 20
    unsigned int     lat;            // 24
    unsigned int     cr;             // 28
    unsigned int     output;         // 2c output pin
    unsigned int     freq;           // 30 measured output frequency
    unsigned int     cycled;         // 34 output has completed a cycle
    unsigned int     mask;           // 38 status register bit
    unsigned int     nbr;            // 3c
};

class mc6840 {

// Internal registers

public:
    unsigned int     MSB;            // 00
    unsigned int     LSB;            // 04
    unsigned int     status_read;    // 08
    unsigned int     irq_mask;       // 0c timers with interrupts enabled
    unsigned int     sr;             // 10
    mc6840_timer     timer[3];       // 14
    unsigned int     clock_speed;    // d4
    unsigned int     output;         // d8 exclusive or of the output pins
    int              prescaler;      // dc

protected:
    void             tick_timer(mc6840_timer *t);
    void             set_output(mc6840_timer *t);
    void             clock_timer(mc6840_timer *t);

// Read and write functions
public:
    void             set_gate(mc6840_timer *t, unsigned int state);
	Byte			 read(Word offset);
	void			 write(Word offset, Byte val);
	void			 tick(int clocks);
	void			 tick(void);
	void			 reset(unsigned int Aclock_speed);
    void             link_clock(int from, int to);
    void             link_gate(int from, int to);
    void             clock(int nbr);
    unsigned int     tone_frequency(void);

// Public constructor and destructor

				 mc6840();
};

#endif // __mc6840_h__
