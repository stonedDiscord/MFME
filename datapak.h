//
//
//	datapak.h
//
//	Datapak protocol
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __datapak__
#define __datapak__

typedef void __fastcall (__closure *TDatapakTransmit)(Byte data);
// Fills in the reply and returns its length, 0 = message not known
typedef Byte __fastcall (__closure *TDatapakMessage)(Byte *msg, Byte length, Byte *reply);

class datapak {
public:
    Byte    command;        // 00
    Byte    msg[0x100];     // 01 message being received
    Byte    reply[20];      // 101
    Byte    reply_pos;      // 115
    Byte    reply_length;   // 116
    Byte    unk117;
    Byte    unk118;
    Byte    unk119;
    bool    replied;        // 11a a repeated message is only acknowledged
    Byte    checksum;       // 11b
    Byte    unk11c;
    int     unk120;
    int     last_time;      // 124 of the last byte
    Byte    count;          // 128 bytes received
    int     timer;          // 12c until the next byte of the reply
    int     delay;          // 130 between the bytes of the reply
    bool    idle;           // 134 not sending
    bool    ready;          // 135 out_data holds a byte, when there is no OnTransmit
    Byte    out_data;       // 136
    unsigned int timeout;   // 138
    TDatapakTransmit OnTransmit;    // 13c
    TDatapakMessage OnMessage;      // 144

            datapak();
    void    reset(void);
    void    set_clock(unsigned int clock);
    void    tick(int cycles);
    void    receive(Byte ch, int time);

protected:
    void    process(void);
    void    log_header(void);
    void    log_reply(void);
    void    send(Byte cmd, Byte length, Byte *data);
};

#endif
