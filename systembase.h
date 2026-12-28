//---------------------------------------------------------------------------
//	systembase.h
//
//	Base of every emulated machine: a thread that runs the board, and the link
//	between the board and the layout.
//	Offsets and addresses in comments refer to MFME v20.1. Virtual functions are
//	in vtable order.
//---------------------------------------------------------------------------
#ifndef systembaseH
#define systembaseH

#include <Classes.hpp>
#include "debugr.h"

#ifndef savestate
#define savestate(x,y) memcpy( x, &y, sizeof(y)); x+=sizeof(y)
#define readstate(x,y) memcpy( &y, x, sizeof(y)); x+=sizeof(y)
#endif
#define savestatesize(x,y,z) memcpy( x, &y, z); x+=z
#define readstatesize(x,y,z) memcpy( &y, x, z); x+=z

enum Arch_Types {				// numbers not listed are not known yet
  UNKNOWN,
  BARCREST_MPU3 = 1,
  BARCREST_MPU4 = 2,
  JPM_IMPACT = 3,
  MAYGAY_M1A = 4,
  JPM_MPS2 = 5,
  BFM_SCORPION2 = 7,
  BFM_DOTMATRIX = 8,
  JPM_SYS80 = 9,
  BFM_SCORPION4 = 0x10,
  ACE_SYSTEM1 = 6,
  ACE_SPACE = 0x0e,
  PROJECT_PROCONN = 0x0f,
  BFM_SCORPION1 = 0x0c,
  ACE_VIDEO = 0x1f,
  BARCREST_MPU5 = 0x12,
  ACE_MACH2000E = 0x11,
  ACE_MACH2000E_REELS = 0x15,
  ACE_MACH2000A = 0x16,
  ELECTROCOIN = 0x21,
  ELECTROCOIN_SOUND = 0x22,
  BARCREST_MPU2 = 0x18,
  BLACK_BOX = 0x27,
  MAYGAY_MMM = 0x17,
  INDER_Z80 = 0x2b,
  PCL_MAXI = 0x2c,
  IGT_SPLUS = 0x19,
  BFM_SYS83 = 0x1c,
  BFM_SYS85 = 0x0d,
  MAYGAY_VIDEO = 0x29,
  MAYGAY_VIDEO_REELS = 0x2a,
  MAYGAY_MATRIX = 0x2d
};

// Sent to the main window, which calls TSystem::Dispatch
#define WM_SYSTEM		(WM_USER + 2000)

enum System_updates {
  SU_AUTOLAMP,					// 00
  SU_METER,						// 01
  SU_TRIAC,						// 02
  SU_DEBUG,						// 03
  SU_DEBUG2,					// 04
  SU_SEC,						// 05
  SU_STATUS,					// 06
  SU_PAK,						// 07
  SU_SAMPLES,					// 08
  SU_LAMP,						// 09
  SU_REEL,						// 0a
  SU_DISPLAY,					// 0b
  SU_VIDEO,						// 0c
  SU_LED,						// 0d
  SU_MATRIX,					// 0e
  SU_MATRIX2,					// 0f
  SU_VIDEO2,					// 10
  SU_VIDEO3,					// 11
  SU_ROM_ERROR,					// 12
  SU_UNUSED13					// 13
};

class lamps;
class led;
class triacs;
class meters;
class reels;
class SEC;
class alpha;
class BFMalpha;
class BFMDotAlpha;
class TDebugForm;
class TCanvasPanel;
struct LampLink;
//---------------------------------------------------------------------------

// A coin or note that goes to a hopper instead of straight to an output

struct hopper_drive				// 10 bytes hex
{
  Word  mask;					// 00
  Word  mask2;					// 02
  int   nbr;					// 04	0 = drive is a pair of output words
  int   coins;					// 08
  void *drive;					// 0c
};

struct hopper_counter			// 18 bytes hex
{
  int  unk00;
  int  to_pay;					// 04	-0c from the end of the entry
  int  unk08;
  int  nbr;						// 0c
  int  unk10[2];
};

extern hopper_drive LampHoppers[0x270];		// b96c3c
extern hopper_drive TriacHoppers[16];		// b9933c
extern hopper_drive MeterHoppers[16];		// b9943c
extern hopper_drive SECHoppers[32];			// b9953c
extern __int64 TicksPerFrame;				// b93d28	performance counter ticks in 10ms
extern __int64 TicksPerMs;					// b93d30

extern void DriveLampHopper(int nbr, bool state);
extern void DriveTriacHopper(int nbr, bool state);
extern void DriveMeterHopper(int nbr, bool state);
extern void DriveSECHopper(int nbr, bool state);
extern TStream *OpenROM(AnsiString filename);
extern void LoadFile(AnsiString filename, TMemoryStream *stream);
//---------------------------------------------------------------------------

extern int LoadBytes(AnsiString filename, Byte *ptr);
extern int LoadPairs(TStrings *list, Byte *ptr, unsigned int size, bool swap,
                     int offset, int first, int count);
//---------------------------------------------------------------------------

namespace Gr32 { class DELPHICLASS TBitmap32; }
class TSystem : public TThread	// ec bytes hex
{
friend class debugr;
public:
  int           coin_time;		// 2c	until the coin or note input changes, in ms
  int           coin_bank;		// 30	matrix column of the coin inputs, -1 = none
  int           coin_total;		// 34
  int           coin_release;	// 38
  int           coin_gap;		// 3c
  Byte          coin_state;		// 40
  int           note_time;		// 44
  int           note_bank;		// 48
  int           note_total;		// 4c
  int           note_release;	// 50
  int           note_start;		// 54	cycles when the last note was inserted
  int           coin_start;		// 58
  unsigned int  coin_value;		// 5c
  int           note_value;		// 60
  Byte          board_type;		// 64	Arch_Types
  Byte          has_debugger;	// 65	1, or 2 for the MPU 4
  debugr       *process1;		// 68
  Byte          has_debugger2;	// 6c	type of the second processor's
  debugr       *process2;		// 70
  int           sound_updates;	// 74
  int           video_updates;	// 78
  int           mouse_reads;	// 7c
  int           sample_updates;	// 80
  int           unk84;
  int           reel_updates;	// 88
  int           lamp_updates;	// 8c
  int           led_updates;	// 90
  int           alpha_updates;	// 94
  AnsiString    CurrGamePath;	// 98
  AnsiString    Game;			// 9c
  TStringList  *ROMList;		// a0
  TStringList  *ROMList2;		// a4
  TStringList  *ROMList3;		// a8
  Byte          old_state;		// ac	state before the emulation was halted
  debugr       *process;		// b0	the main one
  void         *Owner;			// b4	MainForm+3f4
  bool          no_save;		// b8	don't save the RAM on exit
  bool          busy;			// b9	the layout is being changed
  bool          mouse_input;	// ba	the machine has a trackball
  LampLink    **lamp_links;		// bc
  LampLink    **led_links;		// c0
  LampLink     *led_display;	// c4
  LampLink    **digit_links;	// c8
  LampLink    **reel_links;		// cc
  int           unkd0;
  bool          unkd4;
  int           draws;			// d8	components drawn since the last frame
  int           pending;		// dc
  int           frames;			// e0
  int           rom_error;		// e4	1 = missing, 2 = too long

  __fastcall TSystem(void *AOwner, AnsiString AGame, AnsiString AGamePath,
                     TStringList *AROMList, TStringList *AROMList2, TStringList *AROMList3);
  void __fastcall Execute(void);								// 08

  virtual void __fastcall SetState(char state) = 0;				// 0c	Machine_states
  virtual char __fastcall GetState(void);						// 10
  virtual bool __fastcall HasTwoProcessors(void);				// 14
  virtual int  __fastcall load_roms(void) = 0;					// 18
  virtual void __fastcall load_ram(void) = 0;					// 1c
  virtual void __fastcall saveram(int snapshot);				// 20
  virtual int  __fastcall GetReelPosition(int nbr);				// 24
  virtual void __fastcall UpdateDebug(void);					// 28
  virtual void __fastcall UpdateDebug2(void);					// 2c
  virtual void __fastcall UpdateStatus(void);					// 30
  virtual void __fastcall UpdateDisplay(void);					// 34
  virtual void __fastcall UpdateVideo(void);					// 38
  virtual void __fastcall UpdateVideo2(void);					// 3c
  virtual void __fastcall UpdateVideo3(void);					// 40
  virtual void __fastcall UpdatePak(void);						// 44
  virtual void __fastcall Update48(void);						// 48
  virtual void __fastcall Update4c(void);						// 4c
  virtual void __fastcall UpdateMatrix(void);					// 50
  virtual void __fastcall UpdateMatrix2(void);					// 54
  virtual void __fastcall UpdateReel(void);						// 58
  virtual void __fastcall UpdateLamp(void);						// 5c
  virtual void __fastcall UpdateMeter(void);					// 60
  virtual void __fastcall UpdateTriac(void);					// 64
  virtual void __fastcall UpdateLedDisplay(void);				// 68
  virtual void __fastcall UpdateSEC(void);						// 6c
  virtual void __fastcall hard_reset(void);						// 70
  virtual void __fastcall samplefinished(int channel);			// 74
  virtual void __fastcall ClearRAM(void) = 0;					// 78
  virtual bool __fastcall AutoLamp(int nbr, int &reel, int &symbol);	// 7c
  virtual void __fastcall InitReels(bool state);				// 80
  virtual void __fastcall SetPitch(void);						// 84
  virtual void __fastcall InsertNote(int value);				// 88
  virtual void __fastcall Insert8c(int value);					// 8c
  virtual bool __fastcall Insert90(int value);					// 90
  virtual void __fastcall Set94(bool state);					// 94
  virtual bool __fastcall Get98(int value);						// 98
  virtual bool __fastcall Get9c(int value);						// 9c
  virtual bool __fastcall Geta0(TObject *item, int value);		// a0
  virtual Byte __fastcall Geta4(void);							// a4
  virtual void __fastcall Seta8(int);							// a8
  virtual void __fastcall Setac(int, int, int);						// ac
  virtual Byte __fastcall CoinCode(Byte value);					// b0
  virtual Byte __fastcall NoteCode(Byte value);					// b4
  virtual bool __fastcall CanTerminate(void);					// b8
  virtual bool __fastcall Getbc(int value);						// bc

  void SetProcess(debugr *first, debugr *second);
  void Run(void);
  void SetGame(AnsiString AGame);
  void saveram(int snapshot, Byte *ptr, int size, Byte *ptr2, int size2, AnsiString ext);
  int  LoadROMs(TStrings *list, Byte *ptr, bool at_top, unsigned int size,
                unsigned int limit, unsigned int mirror);
  void LoadRAM(AnsiString ext, Byte *ptr, int size, Byte *ptr2, int size2, bool clear);

  void do_autolamp(void);
  void do_meter(void);
  void do_triac(void);
  void do_rom_error(void);
  void do_debug(TDebugForm *form);
  void do_display(void);
  void do_led_display(void);
  void do_reel(void);
  void do_lamp(void);
  void do_matrix(void);
  void do_matrix2(void);
  void do_video2(void);
  void do_video3(void);
  void do_sec(void);
  void do_status(void);
  void do_pak(void);
  void do_unused13(void);
  void do_samples(void);

  void UpdateDisplays(alpha *alpha_ptr, int nbr, int only);
  void UpdateDisplays(BFMalpha *alpha_ptr, int nbr);
  void UpdateDotAlphas(BFMDotAlpha *alpha_ptr, int nbr);
  void UpdateMatrixs(Byte type, const Byte *data, int size);
  void UpdateLedMatrixs(Byte type, const Byte *data, const Byte *brightness);
  void UpdateScreens(Gr32::TBitmap32 *screen);	// 625f1c
  void UpdateVideos(const Word *reg, Word *ram, bool blink);
  void UpdateReels(reels *reel_ptr);
  void UpdateLamps(lamps *lamp_ptr);
  void UpdateMeters(meters *meter_ptr);
  void MeterSensed(meters *meter_ptr);
  void UpdateTriacs(triacs *triac_ptr);
  void UpdateLedDisplays(led *led_ptr);
  int  UpdateLayout(TCanvasPanel *panel);
  void Dispatch(Byte update);
  void UpdateSEC(SEC *sec);
  void UpdateStatus(Byte status);
  void SendExternal(Byte device, Byte ch, Word format);
  void SendExternal2(Byte device, Byte ch, Word format);
  void SendExternal3(Byte device, Byte ch, Byte port, Word format);
  void SaveReelPositions(void);
  void SetReels(reels *reel_ptr, int nbr, int offset, int unused);

  void SetCoinTimes(int bank, int time, int release, int gap);
  void SetNoteTimes(int bank, int time, int release, int gap);
  bool InsertCoin(unsigned int value, int button);
  void CoinTick(void);
  void NoteTick(void);

  void Decode(Byte *ptr, const Word *address_lines, unsigned int start, const Byte *data_lines);
  void Halt(void);
  void Resume(void);
  void SetNoSave(bool state);
  int  ReadMouse(void);
  void Stop(void);
protected:
  void Post(System_updates update);
};
//---------------------------------------------------------------------------
extern TSystem *Fruit;			// a86b54
//---------------------------------------------------------------------------
#endif
