//
//
//	serialhopper.h
//

#ifndef __serialhopperH__
#define __serialhopperH__

#define ccACK    0x0
#define ccNAK    0x5
#define ccBUSY   0x6

class SerialHopper {

// Internal registers

private:

    Byte             command[60];
    Byte             response[60];
    Byte             pos;
    Byte             rx_pos;
    Byte             rx_length;
    Byte             bytes_left;
    Byte             coins_remaining;
    Byte             enabled;
    Byte             status;
    Byte             address;
    Byte             event_counter;
    Byte             last_payout;
    int              tx_delay;
    int              payout_delay;
    void             Processcommand(void);
    void             BuildResponse(Byte code, Byte len, Byte *data);
// Initialisation functions

protected:

// Read and write functions
public:
    bool             data;
    Byte             txchar;
	void			 reset(void);
	void			 dochar(Byte ch);
    void             tick(int cycles);
    void __fastcall  SaveToStream(Byte *&ptr);
    void __fastcall  LoadFromStream(Byte *&ptr);
// Public constructor and destructor

    SerialHopper();
};

#endif // __serialhopperH__
