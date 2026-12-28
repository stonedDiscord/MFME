//---------------------------------------------------------------------------
//	serhopper.h
//
//	Money Controls serial hoppers on a ccTalk bus
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef serhopperH
#define serhopperH

#include "cctalk.h"
//---------------------------------------------------------------------------
#define HOPPER_ADDRESS	3		// of the first of two hoppers

enum { SCH2 = 1, SCH3, SCH5 };	// SerialHopperType

class SerialHopper : public ccTalk	// 370 bytes hex
{
public:
  Byte coins_left;				// 34c
  Byte status;					// 34d	80 = payout disabled, 40 = power up
  Byte payouts;					// 34e	number of the payout, 1 to ff
  Byte last_paid;				// 34f
  Byte cipher[9];				// 350	has to come back to start a payout, then the coins
  Byte unk359[7];
  Byte options;					// 360	2 = one coin at a time
  int  period;					// 364	cycles for a coin
  int  dispensed;				// 368
  bool coin_out;				// 36c	the coin is at the exit

  SerialHopper(TSystem *Asystem, Byte Aaddress);

  void Reset(int Aperiod, bool Ause_des);
  virtual void Message(void);
  virtual void Tick(int cycles);
  virtual void DeviceReset(void);
  virtual void LoadKeys(void);

private:
  void get_keys(void);
  void new_cipher(void);
  void dispense(void);
  void encrypted_status(void);
  void sch5_cipher(Byte coins);
  void sch3_cipher(void);
// Steps of the ciphers
  void xor_bytes(Byte first, Byte count, Byte value);
  void swap(Byte a, Byte b);
  void swap_bits(Byte nbr);
  void rotate_pair(Byte a, Byte b, Byte count);
  void rotate_pairs(Byte count);
  void rotate_right(Byte count);
  void rotate_left(Byte count);
  void rotate_words(Byte count);
  void feedback(Byte count);
};
//---------------------------------------------------------------------------
#endif
