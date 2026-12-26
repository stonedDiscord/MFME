//
//
//	bwbchr.h
//
//	BWB characteriser
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __bwbchr__
#define __bwbchr__

class bwbchr {
public:
    Byte    value;          // 00 last call
    int     index;          // 04 position in the reply
    bool    replying;       // 08
    bool    complete;       // 09
    Byte    zeros;          // 0a zeros received in a row
    Byte    learned;        // 0b number of calls taken from the program
    Byte    calls[8];       // 0c

    bwbchr();
    void    write(Byte val);
    Byte    read(void);
};

#endif
