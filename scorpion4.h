//---------------------------------------------------------------------------
#ifndef scorpion4H
#define scorpion4H

#include "m68kcpu.h"
#include "bfmalpha.h"
#include "BFMColourLED.h"
#include "led.h"
#include "jpmreels.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"
#include "scn68681b.h"
#include "bfmhopper.h"
#include "serialhopper.h"
#include "sec.h"

class TSCORPION4;

class SCORPION4 : public mc68307 {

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
  void padat_updated(unsigned int changed, unsigned int value);
  void pbdat_updated(unsigned int changed, unsigned int value);
  void mbus_write(int device, int address, Byte data);
  Byte mbus_read(int device, int address);
    int		     execute(void);
    void	     setparent(TSCORPION4 *Aparent);
    BFMalpha         display;
    BFMColourLED     display2;
    led              seg7;
    jpmreels	     reel;
    meters           meter;
    lamps	         lamp;
    triacs	         triac;
    scn68681b        duart;
    bfmhopper        hopper;
    SEC              sec;
    SerialHopper     serialhopper;
    int              refresh;
    unsigned char    rom[0x200000];
    unsigned char    ram[0x10000];
    unsigned char    eeram[0x400];
    Byte             TestSW;
    Byte             Meter;
    Byte             coin;
    int              volume;
    Byte             vcn;
    bool             mux_int;
    TSCORPION4       *parent;
};

class TSCORPION4 : public TSystem
{
public:
  SCORPION4 board;

  protected:
	void __fastcall Run();
//	int            execute(void);
public:
	__fastcall TSCORPION4(String AGame, String AGamePath, TStringList *AROM_list);
    void __fastcall hard_reset(void);
    void __fastcall saveram();
    void __fastcall load_intelhex();
    void __fastcall UpdateDisplay(void);
    void __fastcall UpdateReel(void);
    void __fastcall UpdateLamp(void);
    void __fastcall UpdateMeter(void);
    void __fastcall UpdateTriac(void);
    void __fastcall UpdateSound(void);
    void __fastcall UpdateTrace(void);
    void __fastcall UpdateLedDisplay(void);
    void __fastcall UpdateWave(void);
    void __fastcall UpdateIOMeters(void);
    void __fastcall UpdateSEC(void);
    int  __fastcall getpc(void);
    int  __fastcall getmemory(int address);
    void __fastcall setmemory(int address, Byte value);
    int  __fastcall dasm(int pc, char *buffer);
    void __fastcall ClearRAM(void);
};
extern TSCORPION4 *scorpion4;
//---------------------------------------------------------------------------
#endif
