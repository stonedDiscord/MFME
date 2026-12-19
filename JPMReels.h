//
//
//	jpmreels.h
//
//	(C) C.J.Wren 2000
//

#ifndef __jpmreels__
#define __jpmreels__

class jpmreels {
public:
// Internal registers
struct rstruct {
  int offset;
  int flag;
  int steps;
  int stops;
  int pos;
  int reelpos;
  int startopto;
  int endopto;
  int steps_remaining;
  int adjust;
  bool inverted;
  bool present;
  Byte pat;
};

protected:
    Word            x1, x2, x3;
    char            reply[50];
    int             scaler;
public:
	Byte			optos;
    int             speed;
    bool            changed[6];
    rstruct         reels[6];
protected:
	void			state(Byte x, Byte nbr);

// Read and write functions
public:
    void            write(Byte x, Byte nbr);
    void            write1(Word x);
    void            write2(Word x);
    void            writex(Byte x);
    void            writey(Byte x);
    void            writez(Byte x);
    void            writeflip03(Word x);
	void		    reset(void);
	void		    clear(void);
    bool            tick(int cycles);
    void            spin(void);
    void            write_sys1(Byte x);
    char *          RxMessage(char *ptr);
    void __fastcall SaveToStream(Byte *&ptr);
    void __fastcall LoadFromStream(Byte *&ptr);

// Public constructor and destructor

				    jpmreels();
};

#endif // __reels_h__
