//---------------------------------------------------------------------------
//	maymatrix.h
//
//	Maygay dot matrix board with an 80C52. It is a part of the machines
//	that use it.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef maymatrixH
#define maymatrixH

#include "mcs51.h"
#include "debugr.h"

#define MAYMATRIX_BYTES		(7 * 35)	// seven modules of 35 columns
#define MAYMATRIX_FRAMES	16

class TM1A;
//---------------------------------------------------------------------------

class MAYMATRIX : public i80c52, public debugr	// 794878 bytes hex
{
public:
  Byte   memory[0x10000];		// 781808
  Byte   ram[0x2000];			// 791808
  Byte   map[MAYMATRIX_BYTES];	// 793808	picture being received
  Byte  *map_ptr;				// 793900
  Byte   count;					// 793904	bytes since the start
  Byte   block;					// 793905	highest bits of the data at the start
  bool   changed;				// 793906
  Byte   port1;					// 793907	data
  Byte   port3;					// 793908	bit 2 = start, bit 5 = strobe, bit 4 = first
  int    unk79390c;
  int    unk793910;
  Byte   frames[MAYMATRIX_FRAMES][MAYMATRIX_BYTES];	// 793914	pictures to show
  int    frame_out;				// 794864
  int    frame_in;				// 794868
  Byte   machine;				// 79486c	Arch_Types of the machine
  TM1A  *parent;				// 794870

  MAYMATRIX(Byte machine_type);
  void receive(Byte data, bool bit9);
  virtual Byte read_code(unsigned int address);			// 00
  virtual Byte read_port(int port);						// 04
  virtual void write_port(int port, Byte value);		// 08
  virtual Byte read_data(unsigned int address);			// 0c
  virtual void write_data(unsigned int address, Byte value);	// 10
  virtual void ram_read(int address, Byte value);		// 14
  virtual void ram_write(int address, Byte value);		// 18
  virtual int  execute(void);							// 28
  virtual int  getmemory(unsigned int address, int space, int page);	// 2c
  virtual int  getpc(void);								// 30
  virtual void setmemory(int address, Byte value, int space);	// 34
  virtual int  memory_size(Byte space);					// 38
  virtual int  disasm(int pc, char *buff, char **labels, int page);	// 3c
  virtual void hard_reset(Byte mode);					// 40
  virtual void ClearRAM(void);							// 44
  virtual void trace_text(const trace_t *ptr, char *text);	// 48
};
//---------------------------------------------------------------------------
#endif
