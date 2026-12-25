//---------------------------------------------------------------------------
#ifndef mpu5H
#define mpu5H
//---------------------------------------------------------------------------
//#include <vcl\Classes.hpp>
//---------------------------------------------------------------------------

//#include "systembase.h"
#include "m68kcpu.h"
#include "timer.h"
#include "dma.h"
#include "sim40.h"
#include "alpha.h"
#include "led.h"
#include "reels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "scn68681b.h"
#include "hopper.h"
#include "asic.h"
#include "pic.h"
#include "serial.h"
#include "reel5.h"
#include "sec.h"

extern char buffer[30000];

class TMPU5;

class MPU5 : public mc68340 {

public:
  int  m68k_read_immediate_8(int address, int cs);
  int  m68k_read_immediate_16(int address, int cs);
  int  m68k_read_immediate_32(int address, int cs);

/* Read an instruction (16-bit word immeditately after PC) */
  int  m68k_read_instruction(int address, int cs);

/* Write to anywhere */
  void m68k_write_memory_8(int address, int value, int cs);
  void m68k_write_memory_16(int address, int value, int cs);
  void m68k_write_memory_32(int address, int value, int cs);
  int m68k_read_memory_8(int address, int cs);
  int m68k_read_memory_16(int address, int cs);
  int m68k_read_memory_32(int address, int cs);
    int			     execute(void);
    void             setparent(TMPU5 *ptr);
    alpha			 display[3];
    led              seg7;
    reels			 reel;
    meters			 meter;
    lamps			 lamp;
    triacs			 triac;
    scn68681b        duart;
    hopper           hoppr;
    hopper           hoppr2;
    asic_module      asic;
    pic_module       pic;
    reel5            reelp;
    reel5            reel2;
    SEC              sec;
    int              refresh;
    int              sound_ref;
    int              current_sense;
    unsigned char    rom[0x800000];
    unsigned char    ram[0x10000];
    unsigned char    special[0x100];
    void  __fastcall message(Byte *ptr, Byte length);
    TMPU5            *parent;
};

class TMPU5 : public TSystem
{
public:
  MPU5 board;

  protected:
	void __fastcall Run();
//	int            execute(void);
//    void        step(void);
//    void        halt(void);
public:
	__fastcall TMPU5(String AGame, String AGamePath, TStringList *AROM_list);
    void __fastcall hard_reset(void);
    void __fastcall saveram();
    void __fastcall	load_intelhex();
    void __fastcall UpdateDisplay(void);
    void __fastcall UpdateReel(void);
    void __fastcall UpdateLamp(void);
    void __fastcall UpdateReelLamp(void);
    void __fastcall UpdateMeter(void);
    void __fastcall UpdateTriac(void);
    void __fastcall UpdateSound(void);
    void __fastcall UpdateTrace(void);
    void __fastcall UpdateStatus(void);
    void __fastcall UpdateLedDisplay(void);
    void __fastcall UpdateSEC(void);
    void __fastcall UpdateIOMeters(void);
    int  __fastcall getpc(void);
    int  __fastcall getmemory(int address);
    void __fastcall setmemory(int address, Byte value);
    int  __fastcall dasm(int pc, char *buffer);
    void __fastcall ClearRAM(void);
};
extern TMPU5 *mpu5;
//---------------------------------------------------------------------------
#endif
