//---------------------------------------------------------------------------
#ifndef spaceH
#define spaceH
//---------------------------------------------------------------------------
#include <vcl\Classes.hpp>
//---------------------------------------------------------------------------

#include "mc6800.h"
#include "mc6821.h"
#include "mc6840.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "ls138.h"
#include "rs232.h"
#include "ay8910.h"
#include "scn68681.h"
#include "various.h"

class TSPACE;

class SPACE : public mc6800 {
public:
    void          setparent(TSPACE *ptr);
    Byte	        read(Word);
    void	        write(Word, Byte);
    int	          execute(void);
    mc6821		    pia;
    ay8910        gi1;
    ay8910        gi2;
    alpha	        display;
    led           seg7;
    reels	        reel;
    meters	      meter;
    lamps	        lamp;
    triacs	      triac;
    various       misc;
    int           refresh;
    int           current_sense;
    unsigned int  cycles;
    Byte          memory[0x10000];
    TSPACE        *parent;

    // Internal HD6303 Regs
    Byte          port5;
    Byte          port6;
    Byte          port2;
    Byte          port5ddr;
    Byte          port6ddr;
    Byte          port2ddr;
};

class TSPACE : public TSystem
{
public:
    SPACE board;
protected:
	  void __fastcall Run();
public:
	  __fastcall TSPACE(String AGame, String AGamePath, TStringList *AROM_list);
    void __fastcall hard_reset(void);
    void __fastcall saveram();
    void __fastcall load_intelhex();
    void __fastcall UpdateDisplay(void);
    void __fastcall UpdateReel(void);
    void __fastcall UpdateLamp(void);
    void __fastcall UpdateMeter(void);
    void __fastcall UpdateTriac(void);
    void __fastcall UpdateTrace(void);
    void __fastcall UpdateLedDisplay(void);
    int  __fastcall getpc(void);
    int  __fastcall getmemory(int address);
    void  __fastcall setmemory(int address, Byte value);
    int  __fastcall dasm(int pc, char *buffer);
    void  __fastcall ClearRAM(void);
};

//---------------------------------------------------------------------------
#endif
