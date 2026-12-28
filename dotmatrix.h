//---------------------------------------------------------------------------
//	dotmatrix.h
//
//	BFM dot matrix board. It is a part of the machines that use it.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef dotmatrixH
#define dotmatrixH

#include "mc6809.h"
#include "debugr.h"

#define MATRIX_BYTES	(9 * 21)
#define MATRIX_FRAMES	16
#define MATRIX_INPUT	10
//---------------------------------------------------------------------------

class DOTMATRIX : public mc6809, public debugr	// 794134 bytes hex
{
public:
  int        nmi_timer;			// 78103c
  bool       irq;				// 781040
  bool       nmi;				// 781041
  bool       updated;			// 781042
  Byte       unk781043;
  int        pos;				// 781044
  int        bcount;			// 781048
  int        blocks;			// 78104c
  int        status;			// 781050
  int        latch;				// 781054	a character is waiting
  Byte       memory[0x10000];	// 781058
  Byte       ram[0x2000];		// 791058
  Byte       map[MATRIX_BYTES];	// 793058
  Byte       input[MATRIX_INPUT];	// 793115	characters from the machine
  int        readpos;			// 793120
  int        writepos;			// 793124
  Byte       frames[MATRIX_FRAMES][0x100];	// 793128	pictures to show
  int        frame_out;			// 794128
  int        frame_in;			// 79412c
  Byte       machine;			// 794130	Arch_Types of the machine

  DOTMATRIX(Byte machine_type);
  void receive(Byte chr);
  virtual Byte __fastcall read(int addr);				// 10
  virtual void __fastcall write(int addr, Byte value);	// 18
  virtual int  execute(void);							// 40
  virtual int  getmemory(unsigned int address, int space, int page);	// 44
  virtual int  getpc(void);								// 48
  virtual void setmemory(int address, Byte value, int space);	// 4c
  virtual int  memory_size(Byte space);					// 50
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 54
  virtual void hard_reset(Byte mode);					// 58
  virtual void trace_text(const trace_t *ptr, char *text);	// 5c
  virtual void ClearRAM(void);							// 60
protected:
  void set_busy(bool state);
};
//---------------------------------------------------------------------------
#endif
