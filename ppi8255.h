//
//
//	ppp8255.h
//
//	(C) C.J.Wren 2000
//
//	Offsets and addresses in comments refer to MFME v20.1
//

#ifndef __ppi8255_h__
#define __ppi8255_h__

#include "typedefs.h"

class PPI8255 {				// 17 bytes hex

public:
   Byte groupA_mode;        // 00
   Byte groupB_mode;        // 01
   Byte io[3];              // 02	bits that are inputs
   Byte io_changed[3];      // 05	added to the changes of the next write
   Byte latch[3];           // 08
   Byte	porta, portb, portc;            // 0b
   Byte	porta_in, portb_in, portc_in;   // 0e
   Byte	porta_changed, portb_changed, portc_changed;    // 11
   bool	porta_updated, portb_updated, portc_updated;    // 14

	Byte			 read(Word offset);
	void			 write(Word offset, Byte val);
	void			 reset(void);

				 PPI8255();

private:
   void writea(void);
   void writeb(void);
   void writec(void);
};

#endif // __ppi8255_h__
