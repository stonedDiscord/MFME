#include <vcl.h>
#pragma hdrstop
//---------------------------------------------------------------------------


#include "typedefs.h"
#include "shared.h"
#include "diag.h"
#include <ctype.h>
#include <stdio.h>
#include "interface.h"

//---------------------------------------------------------------------------

Byte matrix[20];
Byte Character[72];
bool HasSampledSound;
bool CharLoaded;
bool loading;
Byte Stake;
Byte Jackpot;
Byte Percent;
int M1SampType;
int Speed;
int Speed2;
int CharAddr;
int Hopper_Type;
int Extender_Type;
int Program_Type;
int Reel_Type;
int LED_Type;
int Sound_Type;
int Volume_Type;
int Char_Type;
int LVD_Type;
int DoorSwitch;
int CashSwitch;
int MPU3_AUX;
int TotalIn;
int TotalOut;
int Percentage;
int CashDrift;
int STotalIn;
int STotalOut;
int SCashDrift;
int VTP;
int ReelLampX;
int ReelLampY;
int ReelLamp2;
int Auxinvert;
int DoorInvert;
int IRQType;
int HopperMPU5;
int RotaryMPS2;
int TotalInTriacMult[16];
int TotalOutTriacMult[16];
int TotalInMeterMult[16];
int TotalOutMeterMult[16];
int TotalInSECMult[32];
int TotalOutSECMult[32];
int MeterSense;
int TriacSense;
int MeterMask;
int TriacMask;
int SampleFreq;
bool MonitorActive;
bool NoSound;
Byte DIP1;
Byte DIP2;
Byte DIP3;
Byte PCkey;
Byte STkey;
Byte JPkey;
int Hoppers;
int MechType;
int SampleRate;
int SECFitted;
int Stereo;
int cointimer;
int coinTag;
char SEC_Strings[31][8];
int SEC_Counters[31];
char GameName[101];
char GameVersion[8];
struct sys80_io sys80io[512];
int ReelPositions[10];
int ReelTags[10];
int TriacSenses[10];
int PCLReelType;
bool BackDoorOpen;
int ReelSmoothing;
int SYS1Stepper;
int EffectMask;
bool EffectsEnabled;
bool EffectsMuted;
int EffectsMuteType;
bool ReelSounds;
bool ReelBounce;
bool HopperSounds;
int SampleBanks;
Byte SampleMap[8][256];
int UPDType;
int OKIClock;
int StereoMode;
int MasterVolume = 100;
int EffectVolume = 0xff;
int TriacEffects[16][2];
int MeterEffects[16][2];
const Byte BitReverse[256] = {
  0x00, 0x80, 0x40, 0xc0, 0x20, 0xa0, 0x60, 0xe0, 0x10, 0x90, 0x50, 0xd0, 0x30, 0xb0, 0x70, 0xf0,
  0x08, 0x88, 0x48, 0xc8, 0x28, 0xa8, 0x68, 0xe8, 0x18, 0x98, 0x58, 0xd8, 0x38, 0xb8, 0x78, 0xf8,
  0x04, 0x84, 0x44, 0xc4, 0x24, 0xa4, 0x64, 0xe4, 0x14, 0x94, 0x54, 0xd4, 0x34, 0xb4, 0x74, 0xf4,
  0x0c, 0x8c, 0x4c, 0xcc, 0x2c, 0xac, 0x6c, 0xec, 0x1c, 0x9c, 0x5c, 0xdc, 0x3c, 0xbc, 0x7c, 0xfc,
  0x02, 0x82, 0x42, 0xc2, 0x22, 0xa2, 0x62, 0xe2, 0x12, 0x92, 0x52, 0xd2, 0x32, 0xb2, 0x72, 0xf2,
  0x0a, 0x8a, 0x4a, 0xca, 0x2a, 0xaa, 0x6a, 0xea, 0x1a, 0x9a, 0x5a, 0xda, 0x3a, 0xba, 0x7a, 0xfa,
  0x06, 0x86, 0x46, 0xc6, 0x26, 0xa6, 0x66, 0xe6, 0x16, 0x96, 0x56, 0xd6, 0x36, 0xb6, 0x76, 0xf6,
  0x0e, 0x8e, 0x4e, 0xce, 0x2e, 0xae, 0x6e, 0xee, 0x1e, 0x9e, 0x5e, 0xde, 0x3e, 0xbe, 0x7e, 0xfe,
  0x01, 0x81, 0x41, 0xc1, 0x21, 0xa1, 0x61, 0xe1, 0x11, 0x91, 0x51, 0xd1, 0x31, 0xb1, 0x71, 0xf1,
  0x09, 0x89, 0x49, 0xc9, 0x29, 0xa9, 0x69, 0xe9, 0x19, 0x99, 0x59, 0xd9, 0x39, 0xb9, 0x79, 0xf9,
  0x05, 0x85, 0x45, 0xc5, 0x25, 0xa5, 0x65, 0xe5, 0x15, 0x95, 0x55, 0xd5, 0x35, 0xb5, 0x75, 0xf5,
  0x0d, 0x8d, 0x4d, 0xcd, 0x2d, 0xad, 0x6d, 0xed, 0x1d, 0x9d, 0x5d, 0xdd, 0x3d, 0xbd, 0x7d, 0xfd,
  0x03, 0x83, 0x43, 0xc3, 0x23, 0xa3, 0x63, 0xe3, 0x13, 0x93, 0x53, 0xd3, 0x33, 0xb3, 0x73, 0xf3,
  0x0b, 0x8b, 0x4b, 0xcb, 0x2b, 0xab, 0x6b, 0xeb, 0x1b, 0x9b, 0x5b, 0xdb, 0x3b, 0xbb, 0x7b, 0xfb,
  0x07, 0x87, 0x47, 0xc7, 0x27, 0xa7, 0x67, 0xe7, 0x17, 0x97, 0x57, 0xd7, 0x37, 0xb7, 0x77, 0xf7,
  0x0f, 0x8f, 0x4f, 0xcf, 0x2f, 0xaf, 0x6f, 0xef, 0x1f, 0x9f, 0x5f, 0xdf, 0x3f, 0xbf, 0x7f, 0xff,
};
// ae30fc

HopperOutput HopperOutputs[2];
int MPU4Type;
int Paging_Type;
int PCKeyLoc;
int EncryptionType;
int MPU4Alpha;
int MODType;
int VolumeControl;
int AutoLampTest;
int SEC_ShowText;
int SEC_ShowCounter;
int PICType;
char PICCode[5];
int TrackballStep;
int TrackballFast;
reel5_jumpers Reel5Jumpers[2];
int Reel5Version;
int Mux5Type;
int Mux5Absent;
int ExtendedRAM;
int AuxFitted;
int DatapakPort;
int M1ADongle;
int AceExtender;
int Sys1ReelType;
int SpaceDongleType;
int M1SampleType;
int ProconnType;
int ProconnDisplay;
int MPU2Triac;
int BBNVRam;
int BBReelType;
int BBSoundType;
int BBMotorType;
int BBRelayType;
int BBTestRunType;
int ECoinLED;
int ECoinMotor1;
int ECoinOpto1;
int ECoinMotor2;
int ECoinOpto2;
int HopperOptoLine = 0xff;
int MatrixBusyLine = 0xff;
int ExternalSerial;
int RNGType;
Byte DESDevices;
int MotorReel;
int S4LEDType;
int S4SerialPort;
int Sys85Irq;
int RotaryCtl;
Byte RotaryPos;
int CabinetType;
int CursorX;
int CursorY;
bool CursorUp;
bool CursorDown;
bool CursorLeft;
bool CursorRight;
bool DesignMode;

//---------------------------------------------------------------------------
Byte StrToBin(char * s)
{
Byte value;
char *ch_ptr;
Byte mask;

  value = 0;
  mask = 1;
  ch_ptr = s;
  while ( *ch_ptr ) {
    if ( *ch_ptr == '1' || *ch_ptr == '0' )
        value += mask * (*ch_ptr - '0');
        mask = mask << 1;
    ch_ptr++;
  }
  return value;
}
//---------------------------------------------------------------------------
int StrToHex(char * s)
{
int count;
char *ch_ptr;

  count = 0;
  ch_ptr = s;
  if ( *ch_ptr ) {
    while ( *ch_ptr ) {
      if ( isxdigit(*ch_ptr) )
        count = count * 16 + ( *ch_ptr >= '0' &&
                               *ch_ptr <= '9' ? *ch_ptr-'0' :
                               toupper(*ch_ptr)-'A' + 10);
      ch_ptr++;
    }
    return count;
  } else
    return -1;
}
//---------------------------------------------------------------------------
// Add to the coins paid in

void CountIn(int value)
{
  if ( value ) {
    TotalIn += value;
    STotalIn += value;
    VTP += value;
    MainForm->UpdateMeters();
  }
}
//---------------------------------------------------------------------------

void CountOut(int value)
{
  if ( value ) {
    TotalOut += value;
    STotalOut += value;
    MainForm->UpdateMeters();
  }
}
//---------------------------------------------------------------------------

bool EffectEnabled(bool enabled, int type)
{
  return enabled && (type & EffectMask) && !( EffectsMuted && EffectsMuteType );
}
// 6132c0
//---------------------------------------------------------------------------

// Mostly the delay itself, sometimes a multiple of it

int RandomDelay(int delay)
{
  int chance = random(100);

  if ( chance >= 98 )
    delay *= 4;
  else if ( chance >= 95 )
    delay *= 3;
  else if ( chance >= 90 )
    delay *= 2;
  return delay;
}
// 613288
//---------------------------------------------------------------------------

// Takes a coin that a hopper pays from its tube in the layout

void HopperCoin(int hopper, bool on)
{
  HopperOutput *ptr = &HopperOutputs[hopper];
  CoinTube *tube;

  if ( ptr->output && on ) {
    tube = &ptr->output->tube[ptr->tube - 1];
    tube->total += ptr->value - 1;
    DataWindow->AddMessage(0xb0, "Hopper %d Add Coin(s) %d To Pay %d Empty %d",
                           tube->number, ptr->value - 1, tube->total, tube->empty);
  }
}
// 627c08
//---------------------------------------------------------------------------

// List the bits of value for the log, first the ones in changed, then the others

const char *BitsToText(unsigned int value, unsigned int changed)
{
  static char text[256];
  char *ptr = text;
  unsigned int mask = changed;
  unsigned int bit, left;
  int pass, nbr, count;

  text[0] = 0;
  for ( pass = 0; pass < 2; pass++ ) {
    count = 0;
    nbr = 1;
    bit = 1;
    for ( left = value; left; left = (int)left >> 1 ) {
      if ( value & mask & bit ) {
        value ^= bit;
        if ( count )
          ptr += sprintf(ptr, ", ");
        ptr += sprintf(ptr, "%d", nbr);
        count++;
      }
      nbr++;
      bit <<= 1;
    }
    if ( count )
      ptr += sprintf(ptr, pass ? " Off" : " On ");
    mask = ~changed;
  }
  return text;
}
// 6132f0
//---------------------------------------------------------------------------
