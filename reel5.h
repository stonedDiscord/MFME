//
//
//	reel5.h
//
//	(C) C.J.Wren 2002
//

#ifndef __reel5__
#define __reel5__

class reel5 {
// Internal registers
public:

  struct reel {
    int delay;
    int pos;
    Byte buffer[50];
    uint16 position;
    uint8 last_command;
    uint8 ramp;
    uint8 old_ramp;
    bool set_delay;
    bool opto;
    bool changed;
    uint8 opto_seen;
    uint8 lamp;
  } reels[5];
  uint8 last_opto;
  uint8 opto;
  uint8 lamp_changed;
  int __fastcall Message(uint8 *ptr, int length);
  reel5::reset(void);

protected:
    uint16 total;
    void cksum(uint8 *buff, int length);
    void roll(uint8 value);

// Read and write functions
public:
  void __fastcall Update(void);

// Public constructor and destructor

				 reel5();
				~reel5();

};

#endif // __reel5_h__
