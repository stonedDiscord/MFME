//
//
//	pic.h
//
//	C.J.Wren 2001
//
//	MPU5 security PIC
//  Offsets and addresses in comments refer to MFME v20.1
//

#ifndef picH
#define picH

#include "typedefs.h"

class pic_module {
public:
    Byte clock;             // 00
    Byte bit;               // 01
    Byte data;              // 02
    bool start;             // 03
    Byte in;                // 04
    Byte in_bit;            // 05
    Byte *ptr;              // 08 next byte to send
    Byte map_count;         // 0c
    Byte key_map[5];        // 0d
    Byte bytes_left;        // 12 of the current command
    Byte command;           // 13
    Byte address;           // 14
    bool started;           // 15
    bool finished;          // 16
    bool changed;           // 17 keys changed during a transfer
    Byte code_reads;        // 18
    bool timed_out;         // 19
    int  last_clock;        // 1c
    int  time_now;          // 20
    int  time_offset;       // 24 1900 to 1970
    Byte reply[0x32];       // 28
    Byte ram[0x1f];         // 5a
    Byte old_DIP2;          // 79
    Byte old_JPkey;         // 7a
    Byte old_STkey;         // 7b
    Byte old_PCkey;         // 7c
    Byte clocks;            // 7d

    pic_module();
    void reset(void);
    void write(int offset, int value, int now);
    Byte read(int offset);
    void release(bool force);
    void update(int now);

protected:
    void set_key_map(void);
    void send(Byte value);
    void receive(Byte value);
};

#endif
