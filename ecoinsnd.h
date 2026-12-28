//---------------------------------------------------------------------------
//	ecoinsnd.h
//
//	Electrocoin sound board
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef ecoinsndH
#define ecoinsndH

#include "z80.h"
#include "debugr.h"
#include "systembase.h"
#include "sn76496.h"
//---------------------------------------------------------------------------

class ECOINSND : public z80cpu, public debugr	// 7859d8 bytes hex
{
public:
  int           refresh;		// 7813e4
  bool          irq;			// 7813e8
  bool          nmi;			// 7813e9
  int           irqcnt;			// 7813ec
  Byte          command[2];		// 7813f0	written by the main board
  sn76496       snd1;			// 7813f4
  sn76496       snd2;			// 7814e4
  Byte          memory[0x4000];	// 7815d4
  Byte          ram[0x400];		// 7855d4

  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual int  __fastcall Z80_Interrupt(void);				// 1c
  virtual int  execute(void);								// 20
  virtual void hard_reset(Byte mode);						// 24
  virtual int  getmemory(unsigned int address, int space, int page);	// 28
  virtual int  getpc(void);									// 2c
  virtual int  memory_size(Byte space);						// 30
  virtual void setmemory(int address, Byte value, int space);	// 34
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 38
  virtual void ClearRAM(void);								// 3c
};
//---------------------------------------------------------------------------
#endif
