//
//
//	mc6850.h
//
//	(C) C.J.Wren 2004
//

#ifndef __mc6850_h__
#define __mc6850_h__

#define ACIA_IRQ  0x80
#define ACIA_PE   0x40
#define ACIA_OVRN 0x20
#define ACIA_FE   0x10
#define ACIA_CTS  0x08
#define ACIA_DCD  0x04
#define ACIA_TDRE 0x02
#define ACIA_RDRF 0x01

typedef void __fastcall (__closure *TACIATransmit)(Byte data);

class mc6850 {

// Internal registers

public:
	Byte			 tdr, rdr;       // 00
	Byte			 control;        // 02
    Byte             status;         // 03
    Byte             status2;        // 04 latched DCD
    Byte             frame_bits;     // 05
    int              bit_time;       // 08 cycles per bit
    Byte             tx_control;     // 0c
    Byte             rx_int;         // 0d
    bool             tx_empty;       // 0e
    Byte             rts;            // 0f
    Byte             rts_changed;    // 10
    bool             status_read;    // 11
    Byte             dcd;            // 12 0 or ACIA_DCD
    Byte             cts;            // 13 0 or ACIA_CTS
    bool             was_reset;      // 14
    bool             rx_full;        // 15
    Byte             tx_shift;       // 16
    Byte             rx_last;        // 17
    Byte             reserved18;     // 18
    Byte             tx_bits;        // 19 bits left to send
    Byte             last_status;    // 1a
    int              tx_timer;       // 1c
    int              id;             // 20
    int              clock_divide;   // 24
    TACIATransmit    OnTransmit;     // 28

// Initialisation functions
protected:
    void             check_irq();
// Read and write functions
public:
    void             reset(int Aid);
	Byte			 read(int rs);
	bool			 write(int rs, Byte data);
    void             tick(int cycles);
    void             set_clock(int cpu_clock, int baud_clock);
    void             set_cts(Byte value);
    void             set_dcd(Byte value);
    void             receive_char(Byte value);

// Public constructor and destructor

    mc6850();
};

#endif // __mc6850_h__
