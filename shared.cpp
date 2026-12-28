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

Byte matrix[16];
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
int MatrixBusyLine = 0xff;
int ExternalSerial;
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
