//---------------------------------------------------------------------------
//	debugr.h
//
//	Base of every emulated board: runs the processor in real time, keeps the
//	trace, checks breakpoints for the debugger and collects the sound.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef debugrH
#define debugrH

#include "typedefs.h"
#include "Blip_Buffer.h"

#define TRACE_LENGTH		0x10000
#define SOUND_BUFFERS		32		// frames of 20ms

class TSystem;
class TDebugForm;

enum Machine_states {
  MS_RUNNING,
  MS_STEPPING,
  MS_READ_BP,
  MS_WRITE_BP,
  MS_EXECUTE_BP,				// also set when an error is caught
  MS_RESET,
  MS_RESUME,
  MS_HALTED,
  MS_UNUSED,
  MS_RESET2,
  MS_CLEAR_RAM,
  MS_SNAPSHOT,
  MS_RELOAD_RAM
};
//---------------------------------------------------------------------------

struct Breakpoint				// 3c bytes hex
{
  Breakpoint  *next;			// 00
  Breakpoint  *prev;			// 04
  unsigned int address;			// 08
  unsigned int mask;			// 0c
  unsigned int value;			// 10
  unsigned int value_mask;		// 14
  unsigned int last_value;		// 18
  unsigned int last_address;	// 1c
  bool         invert;			// 20	stop when the value differs
  bool         on_change;		// 21	stop when the value changes
  bool         port;			// 22
  int          page;			// 24	-1 = any
  int          hits;			// 28
  unsigned int time;			// 2c	time of the last hit
  bool         stop;			// 30
  bool         log;				// 31
  int          size;			// 34	of the last access
  Byte         type;			// 38

  Breakpoint(Byte Atype);
};
//---------------------------------------------------------------------------

class BreakpointList			// 10 bytes hex
{
public:
  Breakpoint *next;				// 00
  Breakpoint *prev;				// 04
  int         count;			// 08
  bool        busy;				// 0c	the list must not be used

  BreakpointList();
  ~BreakpointList();
  void add(const Breakpoint *bp);
  void remove(int index);
  void set(int index, const Breakpoint *bp);
  void enable(bool state);
  void clear(void);
protected:
  Breakpoint *end(void) { return (Breakpoint *)this; }
  void unlink(Breakpoint *bp);
};
//---------------------------------------------------------------------------

struct trace_t					// 74 bytes hex
{
  unsigned int pc;				// 00
  Byte         page;			// 04
  Byte         regs[0x5b];		// 05	differs for each processor
  int          cycles;			// 60	taken by the instruction
  unsigned int total;			// 64
  int          unk68[3];
};
//---------------------------------------------------------------------------

class debugr					// 780d84 bytes hex
{
public:
  int            read_index;	// 04	breakpoint that stopped us
  Breakpoint    *read_bp;		// 08
  int            write_index;	// 0c
  Breakpoint    *write_bp;		// 10
  int            execute_index;	// 14
  Breakpoint    *execute_bp;	// 18
  bool           has_labels;	// 1c
  char           label_file[0x17];	// 1d
  unsigned int   trace_index;	// 34
  trace_t        trace[TRACE_LENGTH];	// 38
  BreakpointList execute_list;	// 740038
  BreakpointList read_list;		// 740048
  BreakpointList write_list;	// 740058
  char           state;			// 740068	Machine_states
  char          *labels[0x10000];	// 74006c
  volatile int   sound_read;	// 78006c
  int            sound_write;	// 780070
  Blip_Buffer    blip;			// 780074
  Blip_Synth     synth[3];		// 7800a0
  int            sound_cycles;	// 780d0c	since the start of the sound frame
  int            sound_frames;	// 780d10
  int            slack;			// 780d14	time left in the last frame
  int            busy_time;		// 780d18
  bool           errors;		// 780d1c	stop on errors
  bool           no_breakpoints;	// 780d1d
  bool           trace_on;		// 780d1e	store the registers in the trace
  int            time_to_live;	// 780d20	frames until we stop, 0 = for ever
  unsigned int   cycles;		// 780d24	total
  int            unk780d28;
  int            last_cycles;	// 780d2c	of the last instruction
  unsigned int   execute_time;	// 780d30	time of the last execute breakpoint
  int            rom_size;		// 780d34
  void          *unk780d38;
  int            channel;		// 780d3c	sound channel, ff = none
  int            clock;			// 780d40
  int            frame_cycles;	// 780d44	used when there are two processors
  int            reel_timer;	// 780d48
  int            slice_cycles;	// 780d4c	used when there is one
  int            coin_timer;	// 780d50
  int            note_timer;	// 780d54
  int            ms_cycles;		// 780d58
  TSystem       *system;		// 780d5c
  TDebugForm    *form;			// 780d60
  int            unk780d64;
  int            sleeps;		// 780d68
  unsigned int   frame_samples;	// 780d6c
  int            frame_bytes;	// 780d70
  short         *samples;		// 780d74
  int            sound_queued;	// 780d78
  int            unk780d7c;
  trace_t       *trace_ptr;		// 780d80

  debugr();
  ~debugr();

  virtual int  execute(void) = 0;								// 00
  virtual void ClearRAM(void) = 0;								// 04
  virtual int  getmemory(unsigned int address, int space, int page) = 0;	// 08
  virtual void setmemory(int address, Byte value, int space) = 0;	// 0c
  virtual int  getpc(void) = 0;									// 10
  virtual int  getpage(void);									// 14
  virtual int  getstack(void);									// 18
  virtual int  getstacktop(void);								// 1c
  virtual int  memory_size(Byte space);							// 20
  virtual void trace_text(const trace_t *ptr, char *text);		// 24	adds the registers
  virtual int  disasm(int pc, char *buff, char **labels, int page) = 0;	// 28
  virtual void hard_reset(Byte mode) = 0;						// 2c

  void load_labels(String filename);
  void run(void);
  static void run_both(debugr *first, debugr *second);
  void set_clock(int new_clock);
  int  run_one(void);
  void end_frame(int time);

  void check_read32(unsigned int address, unsigned int value, unsigned int pc);
  void check_read16(unsigned int address, Word value, unsigned int pc);
  void check_read(unsigned int address, Byte value, unsigned int pc);
  void check_readport(unsigned int address, Byte value, unsigned int pc);
  void check_write32(unsigned int address, unsigned int value, unsigned int pc);
  void check_write16(unsigned int address, Word value, unsigned int pc);
  void check_write(unsigned int address, Byte value, unsigned int pc);
  void check_writeport(unsigned int address, Byte value, unsigned int pc);
  void check_execute(unsigned int address, int page);

  void start_coin_timer(void) { coin_timer += ms_cycles; }		// 456e30
  void stop_coin_timer(void) { coin_timer = 0; }				// 456e40
  void start_note_timer(void) { note_timer += ms_cycles; }		// 456e4c
  void stop_note_timer(void) { note_timer = 0; }				// 456e5c
protected:
  bool check(BreakpointList *list, unsigned int address, unsigned int value,
             unsigned int pc, int size, bool port, const char *text,
             int *index, Breakpoint **ptr);
};
//---------------------------------------------------------------------------

extern int gcd(int a, int b);
extern int lcm(int a, int b);
//---------------------------------------------------------------------------
#endif
