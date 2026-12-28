//---------------------------------------------------------------------------
//	acevideo.h
//
//	Ace video
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef acevideoH
#define acevideoH

#include "GR32.hpp"
#include "z80.h"
#include "debugr.h"
#include "systembase.h"
#include "meter.h"
#include "lamp.h"
#include "triac.h"

#define ACE_ROWS		32
#define ACE_LINES		32
#define ACE_WIDTH		256		// of the picture, it is drawn on its side
#define ACE_HEIGHT		512
//---------------------------------------------------------------------------

class ACEVIDEO : public z80cpu, public debugr	// 7b6240 bytes hex
{
public:
  meters        meter;			// 7813e4
  lamps         lamp;			// 781400
  triacs        triac;			// 7a389c
  int           refresh;		// 7a38ec
  Byte          outputs;		// 7a38f0
  Byte          outputs2;		// 7a38f1
  Byte          payout;			// 7a38f2
  bool          nmi;			// 7a38f3	never set
  bool          irq;			// 7a38f4
  int           blank_timer;	// 7a38f8
  bool          blank;			// 7a38fc
  int           line;			// 7a3900	of characters
  int           line_timer;		// 7a3904
  int           unk7a3908;
  Byte          memory[0x10000];	// 7a390c
  Byte          ram[0x100];		// 7b390c
  Byte          chars[0x400];	// 7b3a0c
  Byte          colours[0x400];	// 7b3e0c
  Byte          gfx[0x2000];	// 7b420c	three planes, then the characters
  Byte          bank[8];		// 7b620c	of the picture generator
  int           sound_timer;	// 7b6214
  int           sound_period;	// 7b6218
  Byte          enable;			// 7b621c
  short         sound_level;	// 7b621e
  // Picture generator
  Byte          position;		// 7b6220
  Byte          divider;		// 7b6221
  Byte          plane0;			// 7b6222
  Byte          plane2;			// 7b6223
  Byte          plane1;			// 7b6224
  Byte         *bank_ptr;		// 7b6228
  Byte         *gfx_ptr;		// 7b622c
  Byte          offset;			// 7b6230
  int           colour;			// 7b6234
  int           changed;		// 7b6238	number of pixels
  Gr32::TBitmap32 *screen;		// 7b623c

  ACEVIDEO();
  ~ACEVIDEO();
  virtual byte __fastcall Z80_In(word Port);				// 00
  virtual void __fastcall Z80_Out(word Port, byte Value);	// 04
  virtual byte __fastcall Z80_RDMEM(word A);				// 08
  virtual void __fastcall Z80_WRMEM(word A, byte V);		// 0c
  virtual int  __fastcall Z80_Interrupt(void);				// 1c
  virtual int  execute(void);								// 20
  virtual int  getmemory(unsigned int address, int space, int page);	// 24
  virtual int  getpc(void);									// 28
  virtual void setmemory(int address, Byte value, int space);	// 2c
  virtual int  getstack(void);								// 30
  virtual int  getstacktop(void);							// 34
  virtual int  memory_size(Byte space);						// 38
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 3c
  virtual void hard_reset(Byte mode);						// 40
  virtual void ClearRAM(void);								// 44
  virtual void trace_text(const trace_t *ptr, char *text);	// 48

protected:
  int  draw_line(void);
  void shift(int count, Byte column);
  void plot(unsigned int *pixel, unsigned int value);
};
//---------------------------------------------------------------------------

class TACEVIDEO : public TSystem	// 7b632c bytes hex
{
public:
  ACEVIDEO board;				// e8

  __fastcall TACEVIDEO(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                       TStringList *AROM_list, TStringList *AROM_list2);
  virtual void __fastcall SetState(char state);
  virtual char __fastcall GetState(void);
  virtual int  __fastcall load_roms(void);
  virtual void __fastcall load_ram(void);
  virtual void __fastcall saveram(int snapshot);
  virtual void __fastcall UpdateVideo2(void);
  virtual void __fastcall UpdateLamp(void);
  virtual void __fastcall UpdateMeter(void);
  virtual void __fastcall UpdateTriac(void);
  virtual void __fastcall hard_reset(void);
  virtual void __fastcall ClearRAM(void);
};
//---------------------------------------------------------------------------
#endif
