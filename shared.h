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
  S80_BCD_DIGIT
};

struct sys80_io {
  enum sys80type type;
  Byte value;
};

extern struct sys80_io sys80io[512];
extern Byte matrix[16];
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
extern int TotalInTriacMult[10];
extern int TotalOutTriacMult[10];
extern int TotalInMeterMult[10];
extern int TotalOutMeterMult[10];
extern int TotalInSECMult[10];
extern int TotalOutSECMult[10];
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
extern char SEC_Strings[31][8];
extern int SEC_Counters[31];
extern char GameName[101];
extern char GameVersion[8];
extern bool MonitorActive;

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
