//---------------------------------------------------------------------------
//	asic.cpp
//
//	MPU5 lamp / led driver, inputs, meters and DSP mailbox
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "sample.h"
#include "diag.h"
#include "asic.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

// CRC-16, polynomial a001
extern const Word crc_table[256] = {
  0x0000, 0xc0c1, 0xc181, 0x0140, 0xc301, 0x03c0, 0x0280, 0xc241,
  0xc601, 0x06c0, 0x0780, 0xc741, 0x0500, 0xc5c1, 0xc481, 0x0440,
  0xcc01, 0x0cc0, 0x0d80, 0xcd41, 0x0f00, 0xcfc1, 0xce81, 0x0e40,
  0x0a00, 0xcac1, 0xcb81, 0x0b40, 0xc901, 0x09c0, 0x0880, 0xc841,
  0xd801, 0x18c0, 0x1980, 0xd941, 0x1b00, 0xdbc1, 0xda81, 0x1a40,
  0x1e00, 0xdec1, 0xdf81, 0x1f40, 0xdd01, 0x1dc0, 0x1c80, 0xdc41,
  0x1400, 0xd4c1, 0xd581, 0x1540, 0xd701, 0x17c0, 0x1680, 0xd641,
  0xd201, 0x12c0, 0x1380, 0xd341, 0x1100, 0xd1c1, 0xd081, 0x1040,
  0xf001, 0x30c0, 0x3180, 0xf141, 0x3300, 0xf3c1, 0xf281, 0x3240,
  0x3600, 0xf6c1, 0xf781, 0x3740, 0xf501, 0x35c0, 0x3480, 0xf441,
  0x3c00, 0xfcc1, 0xfd81, 0x3d40, 0xff01, 0x3fc0, 0x3e80, 0xfe41,
  0xfa01, 0x3ac0, 0x3b80, 0xfb41, 0x3900, 0xf9c1, 0xf881, 0x3840,
  0x2800, 0xe8c1, 0xe981, 0x2940, 0xeb01, 0x2bc0, 0x2a80, 0xea41,
  0xee01, 0x2ec0, 0x2f80, 0xef41, 0x2d00, 0xedc1, 0xec81, 0x2c40,
  0xe401, 0x24c0, 0x2580, 0xe541, 0x2700, 0xe7c1, 0xe681, 0x2640,
  0x2200, 0xe2c1, 0xe381, 0x2340, 0xe101, 0x21c0, 0x2080, 0xe041,
  0xa001, 0x60c0, 0x6180, 0xa141, 0x6300, 0xa3c1, 0xa281, 0x6240,
  0x6600, 0xa6c1, 0xa781, 0x6740, 0xa501, 0x65c0, 0x6480, 0xa441,
  0x6c00, 0xacc1, 0xad81, 0x6d40, 0xaf01, 0x6fc0, 0x6e80, 0xae41,
  0xaa01, 0x6ac0, 0x6b80, 0xab41, 0x6900, 0xa9c1, 0xa881, 0x6840,
  0x7800, 0xb8c1, 0xb981, 0x7940, 0xbb01, 0x7bc0, 0x7a80, 0xba41,
  0xbe01, 0x7ec0, 0x7f80, 0xbf41, 0x7d00, 0xbdc1, 0xbc81, 0x7c40,
  0xb401, 0x74c0, 0x7580, 0xb541, 0x7700, 0xb7c1, 0xb681, 0x7640,
  0x7200, 0xb2c1, 0xb381, 0x7340, 0xb101, 0x71c0, 0x7080, 0xb041,
  0x5000, 0x90c1, 0x9181, 0x5140, 0x9301, 0x53c0, 0x5280, 0x9241,
  0x9601, 0x56c0, 0x5780, 0x9741, 0x5500, 0x95c1, 0x9481, 0x5440,
  0x9c01, 0x5cc0, 0x5d80, 0x9d41, 0x5f00, 0x9fc1, 0x9e81, 0x5e40,
  0x5a00, 0x9ac1, 0x9b81, 0x5b40, 0x9901, 0x59c0, 0x5880, 0x9841,
  0x8801, 0x48c0, 0x4980, 0x8941, 0x4b00, 0x8bc1, 0x8a81, 0x4a40,
  0x4e00, 0x8ec1, 0x8f81, 0x4f40, 0x8d01, 0x4dc0, 0x4c80, 0x8c41,
  0x4400, 0x84c1, 0x8581, 0x4540, 0x8701, 0x47c0, 0x4680, 0x8641,
  0x8201, 0x42c0, 0x4380, 0x8341, 0x4100, 0x81c1, 0x8081, 0x4040
};
// a49e76
//---------------------------------------------------------------------------

asic_module::asic_module()
{
  int count;

  memset(bit_number, 0, sizeof(bit_number));
  for ( count = 0; count < 8; count++ )
    bit_number[1 << count] = count + 1;
}
// 40d6e0
//---------------------------------------------------------------------------

void asic_module::write(Byte offset, Byte value)
{
  Byte changed;

  highside_changed = false;
  leds_changed = false;
  lowside_changed = false;
  coin_changed = false;
  meters_changed = 0;
  lowside_written = false;
  highside_written = false;

  switch ( offset ) {
    case 0x1:
      if ( highside != value ) {
        highside_changed = true;
        highside = value;
      }
      highside_written = true;
      break;
    case 0x3:
      if ( leds != value ) {
        leds_changed = true;
        leds = value;
        ledselect = bit_number[value];
      }
      break;
    case 0x5:
      if ( lowside != value ) {
        lowside_changed = true;
        lowside = value;
        lowselect = bit_number[(Byte)~value];
      }
      lowside_written = true;
      break;
    case 0x7:
      if ( coin != value ) {
        coin_changed = true;
        coin = value;
      }
      break;
    case 0x9:
      if ( meters != value ) {
        meters_changed = meters ^ value;
        meters = value;
      }
      break;
    case 0xb:
      if ( value & 0x40 ) // Command !! @ vector ?
        dsp_command = true;
      changed = control ^ value;
      if ( changed ) {
        if ( changed & 0x30 ) {
          status_led = value & 0x30;
          status_led_changed = true;
        }
        if ( changed & 0x80 ) {
          sprintf(buffer, "BBClock %d", value >> 7);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        control = value;
      }
      break;
    case 0xd:
      total = crc_table[(total ^ value) & 0xff] ^ (total >> 8);
      break;
    default:
      sprintf(buffer, "Write (BYTE) to ASIC %d(%d)", offset, value);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 40d26c
//---------------------------------------------------------------------------

void asic_module::write16(Byte offset, Word value)
{
  if ( offset == 0xe )
    sprintf(buffer, "Write (WORD) to DSP  %d(%d)", offset, value);
  else
    sprintf(buffer, "Write (WORD) to ASIC %d(%d)", offset, value);
  DataWindow->AddMessage(buffer, 0xe0);
}
// 40d420
//---------------------------------------------------------------------------

void asic_module::write32(Byte offset, unsigned int value)
{
  sprintf(buffer, "Write (DWORD) to ASIC %d(%d)", offset, value);
  DataWindow->AddMessage(buffer, 0xe0);
}
// 40d48c
//---------------------------------------------------------------------------

Byte asic_module::read(Byte offset)
{
  Byte value;

  switch ( offset ) {
    case 0x1: // Result code from DSP
      value = dsp_result;
      break;
    case 0x2: // DSP status & type and Version number
      if ( (dsp_last & 0xf) == 0 )
        dsp_status = 0x85;
      else if ( (dsp_last & 0xf) == 0xc )
        dsp_status = dsp_last == 0xc ? 0 : 1;
      else
        dsp_status = Effects->StatusMPU5();
      value = dsp_status;
      break;
    case 0x5:
      value = lowside;
      break;
    case 0x8:
    case 0xa:
      value = total & 0xff;
      break;
    case 0xb:  // Status 0x80 or 0x20
      value = 0;
      break;
    case 0xd:
      value = 0;
      if ( lowselect >= 1 && lowselect <= 4 )
        value = matrix[lowselect - 1] << 4;
      value |= pin;
      break;
    case 0xf:  // Coins and mechanism type
      value = ~((MechType << 2) | matrix[10]);
      break;
    default:
      value = 0;
      sprintf(buffer, "Read (BYTE) from ASIC %d", offset);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  return value;
}
// 40d4bc
//---------------------------------------------------------------------------

Word asic_module::read16(Byte offset)
{
  sprintf(buffer, "Read (WORD) from ASIC %d", offset);
  DataWindow->AddMessage(buffer, 0xb0);
  return 0;
}
// 40d5f0
//---------------------------------------------------------------------------

// v20.1 returns whatever is in EBX for offset 4

unsigned int asic_module::read32(Byte offset)
{
  if ( offset != 4 ) {
    sprintf(buffer, "Read (DWORD) from ASIC %d", offset);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  return 0;
}
// 40d624
//---------------------------------------------------------------------------

void asic_module::reset(void)
{
  meters = 0;
  pin = 0;
  dsp_command = false;
  dsp_result = 0x99;
  dsp_status = 0x85;
  init = true;
  highside = 0;
  lowside = 0xff;
  lowselect = 0;
  leds = 0;
  dsp_state = 0;
  total = 0;
  dsp_last = 0;
  control = 0;
  highside_changed = false;
  leds_changed = false;
  lowside_changed = false;
  coin_changed = false;
  meters_changed = 0;
  lowside_written = false;
  highside_written = false;
  memset(led_data, 0, sizeof(led_data));
}
// 40d660
//---------------------------------------------------------------------------

// True when the leds of the active strobe differ from its last pass.
// Only valid while a strobe is active.

bool asic_module::update_leds(void)
{
  if ( led_data[lowselect - 1] == leds )
    return false;
  led_data[lowselect - 1] = leds;
  return true;
}
// 40d730
//---------------------------------------------------------------------------
