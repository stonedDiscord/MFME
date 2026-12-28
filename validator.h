//---------------------------------------------------------------------------
//	validator.h
//
//	Bank note validators on a ccTalk bus
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef validatorH
#define validatorH

#include "cctalk.h"
//---------------------------------------------------------------------------
#define VALIDATOR_ADDRESS	0x28

enum { EBA_22 = 1, VEGA, NV11 };	// ValidatorType

class NoteValidator : public ccTalk	// 360 bytes hex
{
public:
  Byte country;					// 34c	ValidatorSet
  Byte mode;					// 34d	1 = stacker, 2 = escrow
  Byte note;					// 34e	in the escrow, from 1
  Byte unk34f[2];
  Byte route;					// 351	0 = return, 1 = stack, ff = more time
  bool stacking;				// 352
  bool payout_enabled;			// 353
  Byte recycler_variables[2];	// 354
  int  escrow_timer;			// 358
  bool note_present;			// 35c
  bool ready;					// 35d

  NoteValidator(TSystem *Asystem, Byte Aaddress);

  void Reset(bool Ause_des);
  void Insert(Byte Anote);
  bool HasEscrow(void);
  virtual void Message(void);
  virtual void Tick(int cycles);
  virtual void LoadKeys(void);

private:
  void route_note(void);
  void return_note(void);
  void encrypted_id(void);
  bool recycler(void);
  void __fastcall EffectDone(int tag);
};
//---------------------------------------------------------------------------
#endif
