//
//
//	rs232.h
//
//	Serial receiver and transmitter
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __rs232__
#define __rs232__

class rs232 {

// Internal registers

public:
    Byte    parity;         // 00 received parity bit
    Byte    state;          // 01
    Byte    in_data;        // 02
    bool    in;             // 03
    int     bit_time;       // 04 cycles
    Byte    bits;           // 08
    Byte    unk09;
    Byte    stop_bits;      // 0a
    Byte    out_data;       // 0b
    bool    has_parity;     // 0c
    int     tx_state;       // 10 bit number, 8 = parity, 9 = stop, 10 = idle, 11 = start
    bool    out;            // 14
    int     rx_timer;       // 18
    int     tx_timer;       // 1c

// Read and write functions
public:
    void    reset(void);
    void    set_bit_time(int cycles);
    void    set_parity(bool on);
    int     update(int cycles);     // returns a received byte or -1
    bool    write(Byte bit);
    void    transmit(Byte data);

// Public constructor and destructor

            rs232();
};

#endif // __rs232_hpp__
