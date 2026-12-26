//
//
//	scn68681.h
//
//	C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __scn68681__
#define __scn68681__

// IMR/ISR Register

#define TxRDYA 0x1
#define RxRDYA 0x2
#define DBA    0x4
#define CNTRDY 0x8
#define TxRDYB 0x10
#define RxRDYB 0x20
#define DBB    0x40
#define IPC    0x80

// SR Register

#define RxRDY  0x1
#define FFULL  0x2
#define TxRDY  0x4
#define TxEMT  0x8
#define OVR    0x10
#define PE     0x20
#define FE     0x40
#define RB     0x40

// Bits in active, the second channel uses the next bit

#define TX_SHIFTING 0x01
#define RX_QUEUED   0x04
#define TX_LOADED   0x10
#define TIMER_ON    0x40

#define DUART_QUEUE 100

typedef void __fastcall (__closure *TDuartTransmit)(Byte data);

class scn68681 {

// Internal registers, [0] is channel A and [1] channel B

public:
    Byte    mr1[2];         // 00
    Byte    sr[2];          // 02
    Byte    mr2[2];         // 04
    Byte    csr[2];         // 06
    Byte    cr[2];          // 08
    Byte    opr;            // 0a
    int     prescaler;      // 0c
    bool    timer_out;      // 10
    Byte    unk11;
    Byte    fifo[2][3];     // 12
    Byte    fifo_count[2];  // 18
    Byte    tx_shift[2];    // 1a
    Byte    ip;             // 1c
    Byte    old_ip;         // 1d
    bool    escaped;        // 1e channel B: hold back a 7f that follows another byte
    bool    escape_done;    // 1f
    Byte    ipcr;           // 20
    Byte    opcr;           // 21
    Byte    acr;            // 22
    Byte    ctur, ctlr;     // 23
    Byte    isr, imr, ivr;  // 25
    Byte    op;             // 28 output pins, inverted opr
    Byte    tx_hold[2];     // 29
    int     tx_pending[2];  // 2c -1 = holding register empty
    Byte    tx_data[2];     // 34 last byte sent
    Byte    op_changed;     // 36
    int     counter;        // 38
    Byte    queue[2][DUART_QUEUE];  // 3c bytes on their way to the receivers
    bool    tx_ready[2];    // 104 tx_data is valid, when there is no OnTransmit
    int     baud[2];        // 108
    int     char_time[2];   // 110
    int     unk118[2];
    bool    rx_enabled[2];  // 120
    bool    tx_enabled[2];  // 122
    struct {
      unsigned int read, write;
    }       queue_pos[2];   // 124
    unsigned int active;    // 134
    int     id;             // 138
    TDuartTransmit OnTransmit[2];   // 13c
    Byte    mr_pointer[2];  // 14c
    bool    counter_running;    // 14e
    Byte    unk14f[2];
    int     ratio;          // 154 cpu clock : baud rate generator clock, 6 bits fraction
    int     tx_timer[2];    // 158
    int     rx_timer[2];    // 160

// Read and write functions
public:
            scn68681();
    void    set_clock(int clock);
    void    reset(Byte Aid);
    void    tick(int cycles);
    void    write(Byte offset, int value, int unused = 0);
    int     read(Byte addr);
    void    write_ip(Byte value);
    void    set_ip(Byte bits);
    void    clear_ip(Byte bits);
    void    ReceiveCharA(Byte ch);
    void    ReceiveCharB(Byte ch);
    void    DelayA(int chars);
    void    DelayB(int chars);
    void    QueueA(const Byte *data, Byte length);
    void    QueueA(Byte ch);
    void    QueueB(const Byte *data, Byte length, Byte escape);
    void    QueueB(Byte ch);

protected:
    void    set_baud(void);
    void    disable_tx(int channel);
    void    count_down(int amount);
    void    receive(int channel, Byte ch);
    void    transmit(int channel, int amount);
    void    queue_bytes(int channel, const Byte *data, Byte length);
    void    queue_byte(int channel, Byte ch);
};

#endif // __scn68681_h__
