//
//
//	mc6821.h
//
//	(C) C.J.Wren 2000
//

#ifndef __mc6821_h__
#define __mc6821_h__

class mc6821 {

// Internal registers

public:
	Byte			 cra, crb;                   // 00
	Byte			 ora, orb;                   // 02
	Byte			 ora_in, orb_in;             // 04
	Byte			 ora_changed, orb_changed;   // 06
	Byte			 Dda, Ddb;                   // 08
	Byte			 ca1, ca2, cb1, cb2;         // 0a
	Byte			 ca2_in, cb2_in;             // 0e
	bool			 ca2_changed, cb2_changed;   // 10
    bool             ca2_updated, cb2_updated;   // 12
    bool             ora_updated, orb_updated;   // 14
    bool             ca2_strobed, cb2_strobed;   // 16
    Byte             irq;                        // 18 bit 0 = irq A, bit 1 = irq B
    bool             irqa, irqb;                 // 19
    unsigned int     *irq_ptr;                   // 1c shared interrupt mask, 2 bits per PIA
    Byte             id;                         // 20

protected:
    void             update_irqa(void);
    void             update_irqb(void);

// Read and write functions
public:
	Byte			 read(Word offset);
	void			 write(Word offset, Byte val);
    void             set_ca1(Byte val);
    void             set_ca2(Byte val);
    void             set_cb1(Byte val);
    void             set_cb2(Byte val);
	void			 reset(void);
    void             set_irq(Byte Aid, unsigned int *Airq_ptr);

// Public constructor and destructor

				 mc6821();
};

#endif // __mc6821_h__
