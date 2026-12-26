//
//
//	serlatch.h
//
//	Collects bytes from a clock and a data line. The name of the original
//	unit is not known.
//
//  Addresses in comments refer to MFME v20.1
//

#ifndef __serlatch__
#define __serlatch__

class serial_latch {
public:
    int     clock;          // 00
    int     count;          // 04 bits received
    Byte    shift;          // 08
    Byte    selected;       // 09
    Byte    data;           // 0a last complete byte
    bool    ready;          // 0b
    bool    unk0c;          // 0c

    serial_latch();
    void    reset(int Aclock);
    void    write(int select, int Aclock, int Adata);
    void    write(int Aclock, int Adata);

protected:
    void    shift_in(Byte bit);
};

#endif
