//
//
//	sec.h
//
//	Starpoint Electronic Counter
//  Offsets and addresses in comments refer to MFME v20.1
//

#ifndef __secH__
#define __secH__

#include "typedefs.h"

#define SEC_DATA 0x60
#define SEC_ACK  0x61
#define SEC_NAK  0x62

class SEC {

// Internal registers

private:
    Byte             clk;               // 00
    Byte             ch;                // 01
    Byte             clks;              // 02
    Byte             data1;             // 03
    Byte             command[60];       // 04
    Byte             response[60];      // 40
    Byte             pos;               // 7c
    Byte             rx_pos;            // 7d
    Byte             rx_clk;            // 7e
    Byte             rx_data;           // 7f
    Byte             rx_length;         // 80
    Byte             bytes_left;        // 81
    Byte             last_id;           // 82
    Byte             status;            // 83
    Byte             market_type;       // 84
    Byte             last_error;        // 85
    Byte             nbr_of_counters;   // 86
    Byte             checksum;          // 87
    int              fingerprint;       // 88
    int              last_clock;        // 8c
    int              timeout;           // 90
    bool             enabled;           // 94
    void             Processcommand(void);
    void             Buildresponse(Byte code, Byte id, const void *data, Byte len);
    void             Acknowledge(void) { Buildresponse(SEC_ACK, last_id, NULL, 0); }
    void             AddToCounter(void);
    void             do_char(Byte ch);
    bool             shift(void);

// Read and write functions
public:
    Byte             meter;             // 95
    int              value;             // 98
    bool             updated;           // 9c
    void             enable(Byte e);
    void             reset(Byte Aclk);
    void             setdata(Byte x);
    void             setclock(Byte x, int now);
    void             write(Byte Adata, Byte Aclk, int now);
    Byte             readdata(Byte bit);

    SEC();
};

#endif // __secH__
