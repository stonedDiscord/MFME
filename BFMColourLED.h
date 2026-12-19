//
//
//	BFMalpha.h
//

#ifndef __bfmcolourled__
#define __bfmcolourled__

class BFMColourLED {

// Internal registers

protected:

	Byte			 clk;
	Byte			 ch_pos;
    Byte             last_pos;
	Byte			 ch;
	Byte			 clks;
    Byte             nbr_digits;
    bool             intensity_next;
    Byte             skip;
    int              custom;
    Byte             user_defined;
    Byte             scroll_pos;
// Initialisation functions

protected:

// Read and write functions
public:
	int 	         chs[16];
    Byte             user_def[7];
    Byte             user_def_pos;
    Byte             window_start;
    Byte             window_end;
    Byte             window_size;
    Byte             mode;
    bool             enabled;
    char             intensity;
    Byte             display_changed;
    Byte             intensity_changed;
    bool             char_changed;
//    FILE             *stream;
	void			 do_char(int x);
	void			 enable(Byte e);
	void			 reset(void);
    void             write_all(int Reset, int Clock, int Data);
    void             write_clock(int c, int data);
    void __fastcall  SaveToStream(Byte *&ptr);
    void __fastcall  LoadFromStream(Byte *&ptr);
// Public constructor and destructor

    BFMColourLED();
    ~BFMColourLED();
};

#endif // __bfmcolourled_h__
