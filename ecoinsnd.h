//---------------------------------------------------------------------------
#ifndef ecoinsndH
#define ecoinsndH
//---------------------------------------------------------------------------
#include <vcl\Classes.hpp>
//---------------------------------------------------------------------------

#include "systembase.h"
#include "z80\z80.h"
#include "sn76496.h"

class TECOINSND;

class ECOINSND : public z80cpu {

public:
  byte      Z80_In (word Port);              // Input byte from Port
  void      Z80_Out (word Port,byte Value);  // Output byte to Port
  unsigned  Z80_RDMEM(word A);          // Read byte from given Mem Location
  void      Z80_WRMEM(word A,byte V);       // Write byte to Memory
  unsigned  Z80_RDSTACK(word A);          // Read byte from given Mem Location
  void      Z80_WRSTACK(word A,byte V);       // Write byte to Memory
  void      Z80_Patch (Z80_Regs *Regs);   /* Called when ED FE occurs. Can be used */
                                     /* to emulate disk access etc.           */
  void      Z80_Reti (void);              /* Called when RETI occurs               */
  void      Z80_Retn (void);              /* Called when RETN occurs               */
  int       Z80_Interrupt(void);
  bool      Z80_InstHook(int PC);      /* Called prior each instruction */

  int       dasm(int pc, char *buffer);
  int			  execute(void);
  void      setparent(TECOINSND *ptr);
  int       refresh;
  bool      irq;
  bool      nmi;
  bool      innmi;
  bool      inirq;
  int       nmicnt;
  int       irqcnt;
  unsigned long cycles;
  sn76496   snd1;
  sn76496   snd2;
  Byte             memory[0x10000];
  TECOINSND       *parent;
};

class TECOINSND  : public TSystem
{
public:
  ECOINSND board;

  protected:
	void __fastcall Run();
public:
	__fastcall TECOINSND (String AGame, String AGamePath, TStringList *AROM_list);
    void __fastcall hard_reset(void);
    void __fastcall load_intelhex();
    void __fastcall UpdateTrace(void);
    void __fastcall UpdateDebug(void);
    void __fastcall UpdateMatrix(void);
    int  __fastcall getpc(void);
    int  __fastcall getmemory(int address);
    void  __fastcall setmemory(int address, Byte value);
    int  __fastcall dasm(int pc, char *buffer);
    void  __fastcall ClearRAM(void);
    void __fastcall SaveToStream(Byte *&ptr);
    void __fastcall LoadFromStream(Byte *&ptr);
};
extern TECOINSND  *ecoinsnd;
//---------------------------------------------------------------------------
#endif
