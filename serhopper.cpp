//---------------------------------------------------------------------------
//	serhopper.cpp
//
//	Money Controls serial hoppers on a ccTalk bus
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdlib.h>
#include <string.h>
#include "serhopper.h"
#include "systembase.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define LOG_CCTALK	8			// bit of the message filter
#define log(text)		if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text)
#define log1(text, a)	if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text, a)
#define HOPPER_SOUND	0x10		// bit for EffectEnabled

static const Byte variable_set[6] = { 0x22, 0, 0x1e, 0, 0xbc, 0 };	// ae2994
//---------------------------------------------------------------------------

SerialHopper::SerialHopper(TSystem *Asystem, Byte Aaddress)
	: ccTalk(Aaddress)
{
  system = Asystem;
  Reset(100000, false);
  strcpy(name, "Hopper");
  strcpy(category, "Payout");
  strcpy(build_code, "Lev HiLo");
  memcpy(variables, variable_set, sizeof(variable_set));
  get_keys();
  new_cipher();
  des.set_key(des_key);
  serial_number = address + 0x121140;
  status = 0xc0;
  memcpy(blocks[1], "GB100A", 6);
}
// 610a18
//---------------------------------------------------------------------------

void SerialHopper::get_keys(void)
{
  int nbr = default_address - HOPPER_ADDRESS;

  if ( nbr == 0 || nbr == 1 ) {
    memcpy(bnv_key, ccTalkSettings.hopper_bnv[nbr], sizeof(bnv_key));
    memcpy(des_key, ccTalkSettings.hopper_des[nbr], sizeof(des_key));
  }
}
//---------------------------------------------------------------------------

void SerialHopper::Reset(int Aperiod, bool Ause_des)
{
  int nbr = default_address - HOPPER_ADDRESS;

  ccTalk::Reset();
  period = Aperiod;
  coins_left = 0;
  dispensed = 0;
  status = 0x80;
  randomize();
  options = 0;
  coin_out = false;
  use_des = Ause_des;
  payouts = 0;
  if ( nbr == 0 || nbr == 1 ) {
    type = SerialHopperType[nbr];
    absent = false;
    trusted = ccTalkSettings.trusted & ( 4 << nbr );
  } else {
    type = 0;
    absent = true;
  }
  switch ( type ) {

    case SCH2:
      strcpy(product_code, "SCH2");
      strcpy(software, "SCH2-V2.3J");
      strcpy(manufacturer, "Money Controls");
      encryption[0] = 0;
      encryption[1] = 0x0b;
      comms_revision[2] = '5';
      has_encryption = false;
      break;

    case SCH3:
      strcpy(product_code, "SCH3");
      strcpy(software, "SCH3-V2.3");
      strcpy(manufacturer, "Money Controls");
      encryption[0] = 0;
      encryption[1] = use_des ? 0x65 : 0x0b;
      comms_revision[2] = '6';
      has_encryption = use_des;
      break;

    case SCH5:
      strcpy(product_code, "SCH5");
      strcpy(software, "SCH5-V2.3J");
      strcpy(manufacturer, "Money Controls");
      encryption[0] = 0;
      encryption[1] = use_des ? 0x65 : 0x0b;
      has_encryption = use_des;
      comms_revision[2] = '6';
      break;

    default:
      absent = true;
      break;
  }
  Effects->StopEffect(0x28);
  Effects->StopEffect(0x29);
}
// 610bbc
//---------------------------------------------------------------------------

void SerialHopper::DeviceReset(void)
{
  if ( type < SCH2 || type > SCH5 )
    return;
  status = 0x80;
  options = 0;
  if ( type != SCH2 ) {
    payouts = 0;
    last_paid = 0;
    if ( type == SCH3 )
      memcpy(variables, variable_set, sizeof(variable_set));
  }
}
// 610dd8
//---------------------------------------------------------------------------

void SerialHopper::Tick(int cycles)
{
  if ( timer <= 0 )
    return;
  timer -= cycles;
  if ( timer > 0 )
    return;
  if ( !coin_out ) {
    coin_out = true;
    if ( EffectEnabled(HopperSounds, HOPPER_SOUND) ) {
      if ( default_address == HOPPER_ADDRESS )
        Effects->PlayEffect(0x15);
      else if ( default_address == HOPPER_ADDRESS + 1 )
        Effects->PlayEffect(0x22);
    }
    HopperCoin(default_address - HOPPER_ADDRESS, true);
    timer += period / 8;
    coins_left--;
    dispensed++;
    log1("Coin paid, remaining %d", coins_left);
    last_paid++;
  } else {
    coin_out = false;
    HopperCoin(default_address - HOPPER_ADDRESS, false);
    if ( coins_left == 0 ) {
      timer = 0;
      clear_busy(2);
      if ( EffectEnabled(HopperSounds, HOPPER_SOUND) )
        Effects->StopEffect(default_address + 0x25);
    } else
      timer += RandomDelay(period);
  }
}
// 610e48
//---------------------------------------------------------------------------

void SerialHopper::dispense(void)
{
  int size = rx_count - 6;
  int i;

  log("Dispense Coins");
  if ( trusted ) {
    Reply(5, 0);
    return;
  }
  if ( size > 0 && size <= (int)sizeof(data) )	// not checked in v20.1
    memcpy(data, &rx[4], size);
  if ( rx_count == 14 ) {
    if ( encryption[1] == 0x65 ) {
      des.crypt(data, 1);
      for ( i = 0; i < 8; i++ )
        data[i] ^= rx[12];
    } else
      switch ( type ) {
        case SCH3:
          cipher[8] = rx[rx_count - 2];
          sch3_cipher();
          break;
        case SCH2:
        case SCH5:
          sch5_cipher(rx[rx_count - 2]);
          break;
      }
  } else if ( rx_count == 9 ) {
    for ( i = 0; i < 3; i++ )
      cipher[i] = serial_number >> ( i * 8 );
  } else
    DataWindow->AddMessage(0xd0, "Invalid Dispense Command");

  if ( size >= 0 && size <= 8 && memcmp(data, cipher, size) == 0 ) {
    if ( payouts == 0xff )
      payouts = 0;
    payouts++;
    coins_left = rx[rx_count - 2];
    log1("Dispense %d Coin(s)", coins_left);
    if ( coins_left < 2 || options == 0 ) {
      Reply(0, 1, &payouts);
      last_paid = 0;
      if ( coins_left ) {
        timer = RandomDelay(period);
        set_busy(2);
        if ( EffectEnabled(HopperSounds, HOPPER_SOUND) ) {
          if ( default_address == HOPPER_ADDRESS )
            Effects->StartEffect(0x16, 0x28);
          else if ( default_address == HOPPER_ADDRESS + 1 )
            Effects->StartEffect(0x23, 0x29);
        }
      }
    } else
      Reply(5, 0);
  } else
    Reply(5, 0);
  if ( rx_count == 14 )
    new_cipher();
}
//---------------------------------------------------------------------------

void SerialHopper::encrypted_status(void)
{
  Word value;

  challenge[0] = rx[4];
  challenge[1] = rx[5];
  challenge[2] = rx[6];
  data[1] = challenge[0];
  data[2] = payouts;
  data[3] = coins_left;
  data[4] = last_paid;
  data[5] = 0;
  data[6] = random(256);
  data[7] = challenge[1];
  data[8] = challenge[2];
  data[9] = status;
  data[10] = options;
  data[11] = 0;
  data[12] = 0x30;
  data[13] = random(256);
  data[14] = random(256);
  value = crc(&data[1], 14, false);
  data[0] = value;
  data[15] = value >> 8;
  des.crypt(&data[0], 0);
  des.crypt(&data[8], 0);
  Reply(0, 16, data);
}
//---------------------------------------------------------------------------

void SerialHopper::Message(void)
{
  switch ( rx[3] ) {

    case 0x6d:
      log("Request Encrypted Hopper Status");
      encrypted_status();
      break;

    case 0xa0:
      log("Request Cipher Key");
      memcpy(data, cipher, 8);
      if ( encryption[1] == 0x65 )
        des.crypt(data, 0);
      Reply(0, 8, data);
      break;

    case 0xa1:
      log("Pump RNG");
      randomize();
      Reply(0, 0);
      break;

    case 0xa3:
      log("Test Hopper");
      data[0] = status;
      data[1] = options;
      data[2] = 0;
      Reply(0, type < SCH5 ? 2 : 3, data);
      break;

    case 0xa4:
      enabled = rx[4] == 0xa5;
      log1("Enable Hopper %d", enabled);
      status &= 0x7f;
      if ( !enabled )
        status |= 0x80;
      Reply(0, 0);
      break;

    case 0xa5:
      log("Modify Variable Set");
      memcpy(variables, &rx[4], 3);
      if ( rx_count > 8 && options == 0 )
        options = rx[7] ? 2 : 0;
      Reply(0, 0);
      break;

    case 0xa6:
      if ( DataWindow->Filter & LOG_CCTALK )
        DataWindow->AddMessage(0xd0, "Hopper Status remaining %d last payout %d",
                               coins_left, last_paid);
      data[0] = payouts;
      data[1] = coins_left;
      data[2] = last_paid;
      data[3] = 0;
      Reply(0, 4, data);
      break;

    case 0xa7:
      dispense();
      break;

    case 0xa8:
      log("Request Dispense count");
      for ( int i = 0; i < 3; i++ )
        data[i] = dispensed >> ( i * 8 );
      Reply(0, 3, data);
      break;

    case 0xa9:
      data[0] = 0x4a;
      Reply(0, 1, data);
      break;

    case 0xab:
      log("Request Hopper Coin");
      Reply(0, 6, blocks[1]);
      break;

    case 0xac:
      log("Emergency Stop");
      timer = 0;
      coin_out = false;
      HopperCoin(default_address - HOPPER_ADDRESS, false);
      clear_busy(2);
      Reply(0, 1, &coins_left);
      break;

    case 0xd9:
      log("Request Payout high/low status");
      data[0] = 0x30;
      Reply(0, 1, data);
      break;

    case 0xf7:
      log("Request Variable Set");
      Reply(0, 6, variables);
      break;

    default:
      DataWindow->AddMessage(0xb0, "Serial hopper unrecognised command %d(%02x) len %d",
                             rx[3], rx[3], rx_count);
      break;
  }
}
// 610fdc
//---------------------------------------------------------------------------

// The answer that the SCH2 and the SCH5 expect for the cipher key

void SerialHopper::sch5_cipher(Byte coins)
{
  xor_bytes(0, 8, ( ( coins & 0xaa ) >> 1 ) | ( ( coins & 0x55 ) << 1 ));
  xor_bytes(5, 1, 0xa5); xor_bytes(0, 1, 0x84); rotate_pairs(5);
  xor_bytes(3, 1, 2); xor_bytes(2, 1, 0x90); swap_bits(3); rotate_pairs(2);
  cipher[7] ^= 0xff; cipher[0] ^= 0xff; cipher[5] ^= 0xff; swap(7, 1);
  swap(2, 0); swap(0, 7); swap(3, 5); swap(0, 1); swap(5, 4);
  cipher[1] ^= 0xff; cipher[6] ^= 0xff; swap(7, 1); swap(2, 0); swap(0, 7);
  swap(3, 5); swap(7, 3); swap(2, 1); xor_bytes(1, 1, 0xf2);
  xor_bytes(3, 1, 2); xor_bytes(2, 1, 0x90); rotate_right(3); swap(3, 4);
  swap(0, 6); swap(0, 1); swap(4, 5); xor_bytes(6, 1, 0x33);
  xor_bytes(5, 1, 0xa5); xor_bytes(0, 1, 0x84); cipher[0] ^= 0xff;
  cipher[5] ^= 0xff; cipher[1] ^= 0xff; cipher[6] ^= 0xff; cipher[2] ^= 0xff;
  cipher[3] ^= 0xff; rotate_right(2); rotate_pairs(6); rotate_right(3);
  cipher[7] ^= 0xff; cipher[4] ^= 0xff; cipher[0] ^= 0xff; cipher[5] ^= 0xff;
  cipher[2] ^= 0xff; cipher[3] ^= 0xff; swap_bits(3); swap_bits(2);
  swap_bits(7); swap_bits(6); rotate_right(2); swap_bits(3); swap_bits(5);
  swap_bits(0); swap_bits(6);
}
// 611930
//---------------------------------------------------------------------------

void SerialHopper::xor_bytes(Byte first, Byte count, Byte value)
{
  for ( int i = first; i < first + count; i++ )
    cipher[i] ^= value;
}
// 611bc0
//---------------------------------------------------------------------------

void SerialHopper::rotate_pair(Byte a, Byte b, Byte count)
{
  Byte old = cipher[a];

  cipher[a] = ( cipher[a] << count ) | ( cipher[b] >> ( 8 - count ) );
  cipher[b] = ( cipher[b] << count ) | ( old >> ( 8 - count ) );
}
// 611bf8
//---------------------------------------------------------------------------

void SerialHopper::rotate_pairs(Byte count)
{
  rotate_pair(6, 1, count);
  rotate_pair(7, 4, count);
  rotate_pair(3, 0, count);
  rotate_pair(2, 5, count);
}
// 611c90
//---------------------------------------------------------------------------

void SerialHopper::rotate_right(Byte count)
{
  Byte low[8];
  int  i;

  for ( i = 0; i < 8; i++ )
    low[i] = cipher[i] >> count;
  for ( i = 0; i < 8; i++ )
    cipher[i] = ( cipher[i] << ( 8 - count ) ) | low[( i + 1 ) & 7];
}
// 611ccc
//---------------------------------------------------------------------------

void SerialHopper::swap_bits(Byte nbr)
{
  cipher[nbr] = ( ( cipher[nbr] & 0xaa ) >> 1 ) | ( ( cipher[nbr] & 0x55 ) << 1 );
}
// 611d3c 6123c0
//---------------------------------------------------------------------------

void SerialHopper::swap(Byte a, Byte b)
{
  Byte old = cipher[a];

  cipher[a] = cipher[b];
  cipher[b] = old;
}
// 611d54 612300
//---------------------------------------------------------------------------

void SerialHopper::new_cipher(void)
{
  for ( int i = 0; i < 8; i++ )
    cipher[i] = random(256);
}
// 611d8c
//---------------------------------------------------------------------------

void SerialHopper::LoadKeys(void)
{
  get_keys();
  new_cipher();
  des.set_key(des_key);
}
// 611dac
//---------------------------------------------------------------------------

// The same for the SCH3

void SerialHopper::sch3_cipher(void)
{
  xor_bytes(0, 8, 4 - cipher[8]);		// 612130
  feedback(31); rotate_words(5); swap(1, 7); swap(2, 0); swap(0, 7);
  swap(3, 5); swap(1, 0); swap(4, 5); rotate_words(4); swap(3, 4);
  swap(6, 0); swap(3, 7); swap(1, 2); swap(1, 0); swap(4, 5);
  cipher[7] ^= 0xff; cipher[4] ^= 0xff; cipher[0] ^= 0xff; cipher[5] ^= 0xff;
  cipher[2] ^= 0xff; cipher[3] ^= 0xff; rotate_left(5); rotate_words(2);
  swap_bits(1); swap_bits(4); swap_bits(3); swap_bits(2); swap_bits(7);
  swap_bits(5); swap_bits(0); swap(1, 7); swap(2, 0); swap(0, 7); swap(3, 5);
  swap(1, 0); swap(4, 5); swap_bits(6); rotate_words(2); swap_bits(3);
  swap_bits(2); swap_bits(7); swap_bits(5); swap_bits(0); cipher[7] ^= 0xff;
  cipher[4] ^= 0xff; cipher[2] ^= 0xff; cipher[3] ^= 0xff; swap_bits(2);
  swap_bits(7); feedback(41); rotate_left(6); cipher[7] ^= 0xff;
  cipher[2] ^= 0xff; cipher[3] ^= 0xff; swap(1, 7); swap(2, 0); swap(3, 4);
  swap(6, 0); swap(1, 0); swap(4, 5); feedback(27); swap_bits(6);
}
// 611e40
//---------------------------------------------------------------------------

void SerialHopper::feedback(Byte count)
{
  bool carry, next;

  while ( count-- ) {
    carry = ( ( cipher[5] >> 7 ) ^ ( cipher[0] >> 3 ) ^
              ( cipher[3] >> 6 ) ^ ( cipher[7] >> 7 ) ) & 1;
    for ( int i = 0; i < 8; i++ ) {
      next = ( cipher[i] & 0x80 ) != 0;
      cipher[i] = ( cipher[i] << 1 ) | carry;
      carry = next;
    }
  }
}
// 612168
//---------------------------------------------------------------------------

void SerialHopper::rotate_words(Byte count)
{
  static const Byte high[4] = { 1, 4, 0, 5 };
  static const Byte low[4] = { 6, 7, 3, 2 };

  for ( int i = 0; i < 4; i++ ) {
    unsigned int value = cipher[high[i]] * 256 + cipher[low[i]];
    value = ( value << count ) | ( value >> ( 16 - count ) );
    cipher[high[i]] = value >> 8;
    cipher[low[i]] = value;
  }
}
// 6121f4
//---------------------------------------------------------------------------

void SerialHopper::rotate_left(Byte count)
{
  Byte carry, next;

  while ( count-- ) {
    carry = cipher[0] >> 7;
    for ( int i = 7; i >= 0; i-- ) {
      next = cipher[i] >> 7;
      cipher[i] = ( cipher[i] << 1 ) | carry;
      carry = next;
    }
  }
}
// 612344
//---------------------------------------------------------------------------
