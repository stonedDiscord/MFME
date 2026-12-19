//
//
//	pic.hpp
//
//	C.J.Wren 2001
//

#ifndef __pic__
#define __pic__

class pic_module {

// Internal registers

public:
    Byte clock;
    Byte bit;
    Byte data;
    bool start;
    Byte buffer[4];
    Byte in;
    Byte in_bit;
    Byte *ptr;
    Byte map_count;
    Byte key_map[5];
// Initialisation functions

protected:
   Byte clocks;

// Read and write functions
public:
	void			 reset(void);
    void             tick(int num_clks);
    void             write(int offset, int value);
    int              read(Byte addr);

};

#endif // __pic_hpp__
