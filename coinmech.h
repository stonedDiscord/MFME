//---------------------------------------------------------------------------
//	coinmech.h
//
//	Money Controls SR5i coin acceptor on a ccTalk bus
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef coinmechH
#define coinmechH

#include "cctalk.h"
//---------------------------------------------------------------------------
#define COIN_MECH_ADDRESS	2
#define NBR_SORTER_COINS	17

class CoinMech : public ccTalk	// 394 bytes hex
{
public:
  Byte country;					// 34c	CoinMechSet
  Byte default_path;			// 34d
  Byte sorter_paths[NBR_SORTER_COINS][4];	// 34e	for each coin from 1
  Byte sorter_override;			// 392	one bit for each path

  CoinMech(TSystem *Asystem, Byte Aaddress);

  void Reset(bool Ause_des);
  bool Insert(Byte coin);
  virtual void Message(void);
  virtual void LoadKeys(void);

private:
  void encrypted_id(void);
};
//---------------------------------------------------------------------------
#endif
