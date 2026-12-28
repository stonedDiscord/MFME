//---------------------------------------------------------------------------

#ifndef sharedH
#define sharedH
//---------------------------------------------------------------------------

enum sys80type {
  S80_LAMP,
  S80_UNUSED,
  S80_METER,
  S80_TRIAC,
  S80_SEG,
  S80_BCD,
  S80_SEG_DIGIT,
  S80_BCD_DIGIT,
  S80_SOUND,
  S80_HOPPER,
  S80_EXT_CLOCK,				// the extender is not used
  S80_EXT_DATA,
  S80_EXT_ADDRESS,
  S80_EXT_RESET,
  S80_REEL,
  S80_DISP_CLOCK,
  S80_DISP_DATA,
  S80_DISP_STROBE,
  S80_DEBUG,
  S80_TRIAC_LAMP,
  S80_PAGE
};

struct sys80_io {				// 2 bytes, saved with the layout
  char type;					// sys80type
  Byte value;
};

extern struct sys80_io sys80io[512];		// b936cb
extern Byte matrix[20];
extern Byte Character[72];
extern bool HasSampledSound;
extern bool CharLoaded;
extern bool loading;
extern Byte Stake;
extern Byte Jackpot;
extern Byte Percent;
extern int M1SampType;
extern int Speed;
extern int Speed2;
extern int CharAddr;
extern int Hopper_Type;
extern int Extender_Type;
extern int Program_Type;
extern int Reel_Type;
extern int LED_Type;
extern int Sound_Type;
extern int Volume_Type;
extern int Char_Type;
extern int LVD_Type;
extern int DoorSwitch;
extern int CashSwitch;
extern int MPU3_AUX;
extern int TotalIn;
extern int TotalOut;
extern int Percentage;
extern int CashDrift;
extern int STotalIn;
extern int STotalOut;
extern int SCashDrift;
extern int VTP;
extern int ReelLampX;
extern int ReelLampY;
extern int ReelLamp2;
extern int Auxinvert;
extern int DoorInvert;
extern int IRQType;
extern int HopperMPU5;
extern int RotaryMPS2;
extern int TotalInTriacMult[16];
extern int TotalOutTriacMult[16];
extern int TotalInMeterMult[16];
extern int TotalOutMeterMult[16];
extern int TotalInSECMult[32];
extern int TotalOutSECMult[32];
extern int MeterSense;
extern int TriacSense;
extern int MeterMask;
extern int TriacMask;
extern int SampleFreq;
extern bool MonitorActive;
extern bool NoSound;
extern Byte DIP1;
extern Byte DIP2;
extern Byte DIP3;
extern Byte PCkey;
extern Byte STkey;
extern Byte JPkey;
extern int Hoppers;
extern int MechType;
extern int SampleRate;
extern int SECFitted;
extern int Stereo;
extern int cointimer;
extern int coinTag;
#define SEC_COUNTERS 31
extern char SEC_Strings[31][8];		// b93418
extern int SEC_Counters[31];		// b93510
extern char GameName[101];
extern char GameVersion[8];
extern bool MonitorActive;

// Added in v20.1
extern int ReelPositions[10];		// b93b9c	positions to restore, -1 = none
extern int ReelTags[10];		// b93bc4
extern int TriacSenses[10];		// b93bec	input switched by each payout triac, 0xff = none
extern bool BackDoorOpen;		// b93b88	state of the button in the main window
extern int PCLReelType;		// b93c90	0 = three reels, 1 = four reels, 2 = none
extern int ReelSmoothing;		// b93d18
extern int SYS1Stepper;		// b93c94
extern int EffectMask;		// b93c68
extern bool EffectsEnabled;		// b93ca3
extern bool EffectsMuted;		// b93cac
extern int EffectsMuteType;		// b93ca8
extern bool ReelSounds;		// b93ca0
extern bool ReelBounce;		// b93ca4
extern bool HopperSounds;		// b93ca2
extern int AceExtender;		// b933c8
extern int Sys1ReelType;		// b933b8	1 = the reels and lamps are latched, 2 = eight reels
extern int SpaceDongleType;		// b93c9c
extern const int digit_segments[0x40];	// ae0524	segments for the characters of an alpha display
extern int SampleBanks;		// b933c4
extern Byte SampleMap[8][256];		// b71b94	phrase numbers of the banks
extern int UPDType;		// b933dc	2 = two ROMs follow each other
extern int OKIClock;		// b93d10	clock of the MSM6376
extern int StereoMode;		// b933b4	0 = both channels, 1 = left, 2 = right
extern int MasterVolume;		// b93cbc	in percent
extern int EffectVolume;		// b93c98	0 .. ff
extern int TriacEffects[16][2];		// b93d38	effect + 1 for on and off, 0 = none
extern int MeterEffects[16][2];		// b93db8
extern int MPU4Type;		// b933b0	1 = with the video board
extern int Paging_Type;		// b933c0
extern int PCKeyLoc;		// b933d4
extern int EncryptionType;		// b933d8
extern int MPU4Alpha;		// b93c60	1 = data and enable lines swapped
extern int MODType;		// b93c8c
extern int VolumeControl;		// b93cc4
extern int AutoLampTest;		// b93188
extern int SEC_ShowText;		// b9358c	counter + 1 whose text is shown
extern int SEC_ShowCounter;		// b93590	counter + 1 whose value is shown
extern int PICType;		// b93184	0 = only sends the keys
extern char PICCode[5];		// b93190
extern int TrackballStep;		// b933e0	mouse movement for one step
extern int TrackballFast;		// b933e4
extern const Byte BitReverse[256];	// ae30fc	bits in reverse order
extern const Word crc_table[256];	// a49e76	CRC-16
struct reel5_jumpers {
  int mask, value, mask2, value2;
};
extern reel5_jumpers Reel5Jumpers[2];	// b93ad8, b93aec
extern int Reel5Version;		// b93ae8	one bit for each board
extern int Mux5Type;		// b93180	1 = extended board with more lamps
extern int Mux5Absent;		// b93ce0	number of a board that is not fitted, 0 = none
extern int ExtendedRAM;		// b93d1c	MPU 5 with 128K
extern int AuxFitted;		// b93ad4	MPU 5 with something on the AUX inputs
extern int M1ADongle;		// b93d24	the machine has a security device
extern int HopperOptoLine;		// b93118	input of the hopper opto, ff = none
extern int MatrixBusyLine;		// b93138	input used by the dot matrix board, ff = default
extern int M1SampleType;		// b930e4	1 = the samples are selected by a single write
extern int DatapakPort;		// b930f4	1 = on the DUART, 2 = on the processor's port
extern int ExternalSerial;		// b93148	port B: 0 = devices, 1 and 2 = outside
extern int RNGType;		// b9318c	random number generator of the Scorpion 4, 0 = none
extern Byte DESDevices;		// b93b94	encrypted devices: 2 = validator, 4 and 8 = hoppers
extern int ProconnType;		// b933cc	0 = PC92, 1 = PC90, 2 = PC Plus
extern int ProconnDisplay;		// b93c64	0 = VFD, 1 = LCD
extern int MPU2Triac;			// b93b70	number of the triac with the lamp relay, 0 = none
extern int BBNVRam;			// b93c14	Black Box: 1 = with a non-volatile RAM
extern int BBReelType;		// b93c18	0 = solenoid, 1 = stepper, also for the MPU2
extern int BBSoundType;		// b93c38	0 = NE566, 1 = NE555, 2 = NE555 on other outputs
extern int BBMotorType;		// b93c6c	output of the reel motor
extern int BBRelayType;		// b93c70	1 = the reels can turn backwards
extern int BBTestRunType;		// b93c74	output that selects the test switch
extern int ECoinLED;			// b93c1c	1 = both banks of digits are selected by port 8
extern int ECoinMotor1;		// b93c20	output line of the hopper, ff = none
extern int ECoinOpto1;		// b93c24	input line
extern int ECoinMotor2;		// b93c28
extern int ECoinOpto2;		// b93c2c
extern int MotorReel;		// b933ec	1 = the MPS2 has a reel 5 turned by a motor
extern int S4LEDType;		// b933bc	1 = LED board, 2 = Reflex, 3 = upside down
extern int S4SerialPort;		// b93d00	0 = datapak, 1 = LJpot
extern int Sys85Irq;				// b93d08	1 = a protection device answers at 6000
extern int RotaryCtl;		// b93090	the machine has a rotary switch
extern Byte RotaryPos;		// b9308e
extern int CabinetType;		// b93ccc	1 = Rio, 2 = Genesis
extern int CursorX;		// b93afc
extern int CursorY;		// b93b00
extern bool CursorUp;		// b93b89	keys that move the trackball
extern bool CursorDown;		// b93b8a
extern bool CursorLeft;		// b93b8b
extern bool CursorRight;		// b93b8c
extern bool DesignMode;		// ae2fa0
extern char buffer[];

// A coin tube of the layout
struct CoinTube {
  Word mask;		// 00	output that pays it
  int total;		// 04
  int unk8;		// 08
  int number;		// 0c
  Byte kind;		// 10	2 = hopper
  Byte unk11[3];
  Byte empty;		// 14
};

struct CoinOutput {
  Word state;		// 00
  int unk4;		// 04
  CoinTube tube[16];		// 08
  int count;		// 188
};

// Where the coins of a hopper are counted, filled in from the layout
struct HopperOutput {
  Word mask;		// 00
  int tube;		// 04	1 = first
  int value;		// 08	coin value + 1
  CoinOutput *output;		// 0c	NULL = not used
};
extern HopperOutput HopperOutputs[2];		// b9953c
extern void HopperCoin(int hopper, bool on);
extern int RandomDelay(int delay);

extern void CountIn(int value);
extern void CountOut(int value);
extern bool EffectEnabled(bool enabled, int type);
extern const char *BitsToText(unsigned int value, unsigned int changed);

extern void LayoutChanged(void);
extern void UpdateMeters(void);
extern Byte StrToBin(char * s);
extern int StrToHex(char * s);
extern void __fastcall UpdateSoundBuffermpu4(unsigned int cycles);
extern void __fastcall UpdateSoundBuffermpu3(unsigned int cycles);
extern void __fastcall UpdateSoundBufferm1a(unsigned int cycles);
extern void __fastcall UpdateSoundBuffermps2(unsigned int cycles);
extern void __fastcall UpdateSoundBuffersys1(unsigned int cycles);
extern void __fastcall UpdateSoundBufferscorp2(unsigned int cycles);
extern void __fastcall UpdateSoundBuffersys80(unsigned int cycles);
extern void __fastcall UpdateSoundBufferEcoin(unsigned int cycles);
extern void LoadMPU5Sound(int length);

#endif
