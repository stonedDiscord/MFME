//---------------------------------------------------------------------------
//	vsdd.h
//
//	Video chip of the Maygay M1 video board. The registers match the Intel
//	82716 video storage and display device.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef vsddH
#define vsddH

#include "typedefs.h"

#define VSDD_RAM		0x40000		// words
#define VSDD_WIDTH		640
#define VSDD_HEIGHT		300

enum {							// registers
  VSDD_CONTROL     = 0,			// bit 0 load all registers, bit 3 display on, 8-15 blinking
  VSDD_REG_WINDOW  = 2,			// address of the registers for the processor
  VSDD_DATA_WINDOW = 3,			// address of the memory, and last column of the display
  VSDD_DATA_MASK   = 4,
  VSDD_SEGMENT     = 5,
  VSDD_OBJECTS     = 7,			// addresses of the three tables
  VSDD_ACCESS      = 8,
  VSDD_COLOURS     = 9,
  VSDD_LINE        = 11
};

class vsdd						// 24 bytes hex
{
public:
  Word  reg[16];				// 00
  int   unk20;

  vsdd();
  void reset(void);
  bool in_registers(unsigned int address);
  bool in_window(unsigned int address);
  unsigned int map(unsigned int address);	// index into the memory
};
//---------------------------------------------------------------------------

// Part of the layout component that shows the picture (unit grmaygayvideo)

class vsdd_display
{
public:
  unsigned int palette[16];		// 154
  Byte  line[0x200];			// 194	two pixels each
  bool  rotated;				// 398

  vsdd_display() : rotated(false) {}
  // bits: 640 * 300 pixels, or 300 * 640 when rotated
  void draw(const Word *reg, Word *ram, bool blink, unsigned int *bits);
protected:
  void draw_line(Word *objects, const Word *ram, Word hidden, int limit, bool blink);
  void draw_4bit(const Byte *data, int x, int end, bool transparent);
  void draw_2bit(const Byte *data, int x, int end, bool transparent, Byte bank);
};
//---------------------------------------------------------------------------
#endif
