//---------------------------------------------------------------------------
//	mux5.h
//
//	MPU5 board for multiplexed lamps, leds and an alpha display
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef mux5H
#define mux5H

#include "barbus.h"
//---------------------------------------------------------------------------
struct mux5_column				// 14 bytes hex
{
  Byte on_time;					// 00
  Byte period;					// 01
  int  level[4];				// 04	brightness for each lamp state
};

#define MUX5_DISPLAYS	3		// only the first boards have one
//---------------------------------------------------------------------------
class Mux5 : public Barbusmux	// 11c bytes hex
{
public:
  int         first_lamp;		// 54
  int         nbr_lamps;		// 58
  bool        unk5c;
  Byte        unk5d[3];
  bool        extended;			// 60
  mux5_column column[8];		// 64
  Byte        lamp_banks;		// 104	banks of 64 lamps
  int         update_column;	// 108
  Byte        on_time[8];		// 10c	new values, used by Update
  Byte        period[8];		// 114

  Mux5(int Aunit, int type, int first, TSystem *Asystem, lamps *Alamp,
       led *Aled, alpha *Adisplay);

  virtual void Update(void);
  virtual void Message(Byte command, Byte *data, int nbr, int size);
  virtual void Reset(void);
  virtual void HardReset(void);

protected:
  void set_times(Byte size, Byte *data);
  void set_level(Byte nbr);
  int  write_lamps(Byte *data, int bank);
  int  write_leds(Byte *data, int digit);
};
//---------------------------------------------------------------------------
#endif
