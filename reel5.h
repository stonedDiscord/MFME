//---------------------------------------------------------------------------
//	reel5.h
//
//	(C) C.J.Wren 2002
//
//	MPU5 board for five reels and their lamps
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef reel5H
#define reel5H

#include "barbus.h"
//---------------------------------------------------------------------------
class Reel5 : public Barbusreel		// 130 bytes hex
{
public:
  int level[8][4];				// 70	lamp brightness for each state
  int period[8];				// f0
  int on_time[3];				// 110
  int unk11c[5];

  Reel5(Byte Aunit, TSystem *Asystem, lamps *Alamp);

  virtual void Message(Byte command, Byte *data, int nbr, int size);
  virtual void Reset(void);
  virtual void HardReset(void);

protected:
  void set_level(Byte nbr);
  void set_lamps(Byte *data);
};
//---------------------------------------------------------------------------
#endif
