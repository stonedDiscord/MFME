//---------------------------------------------------------------------------
//	cctalk.cpp
//
//	Base of the devices on a ccTalk bus
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cctalk.h"
#include "systembase.h"
#include "diag.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define LOG_CCTALK	8			// bit of the message filter
#define REPLY_DELAY	40000

cctalk_settings ccTalkSettings;
int CoinMechSet;
int ValidatorSet;
int SerialHopperType[2];
int CoinMechType;
int ValidatorType;

ccTalk      *ccTalk::devices = NULL;
unsigned int ccTalk::busy_devices = 0;
unsigned int ccTalk::event_devices = 0;
unsigned int ccTalk::ready_devices = 0;
int          ccTalk::active_bus = 0;
int          ccTalk::nbr_devices = 0;
int          ccTalk::byte_timeout = 200000;

static const Byte default_bnv[6] = { 1, 2, 3, 4, 5, 6 };	// a4c3aa
static const Byte default_des[8] = {						// a4c3b0
  0x10, 0x32, 0x54, 0x76, 0x98, 0xba, 0xdc, 0xfe
};
// "Request encryption support" is never encrypted
static const Byte support_request[7] = {					// a4c3b8
  0x6f, 0xaa, 0x55, 0x00, 0x00, 0x55, 0xaa
};
static const Byte default_encryption[0x11] = { 0, 0x65, 0x18, 0x40, 0x40 };	// a4c3bf
static const Byte default_revision[3] = { 1, 4, 6 };		// a4c3d0
static const Byte feedback[10] = { 7, 4, 5, 3, 1, 2, 3, 2, 6, 1 };	// a4c7e4
//---------------------------------------------------------------------------

// Data Encryption Standard, the tables are made when the first key is set

static const Byte sboxes[8][64] = {		// a4c5d4
  { 14,  4, 13,  1,  2, 15, 11,  8,  3, 10,  6, 12,  5,  9,  0,  7,
     0, 15,  7,  4, 14,  2, 13,  1, 10,  6, 12, 11,  9,  5,  3,  8,
     4,  1, 14,  8, 13,  6,  2, 11, 15, 12,  9,  7,  3, 10,  5,  0,
    15, 12,  8,  2,  4,  9,  1,  7,  5, 11,  3, 14, 10,  0,  6, 13 },
  { 15,  1,  8, 14,  6, 11,  3,  4,  9,  7,  2, 13, 12,  0,  5, 10,
     3, 13,  4,  7, 15,  2,  8, 14, 12,  0,  1, 10,  6,  9, 11,  5,
     0, 14,  7, 11, 10,  4, 13,  1,  5,  8, 12,  6,  9,  3,  2, 15,
    13,  8, 10,  1,  3, 15,  4,  2, 11,  6,  7, 12,  0,  5, 14,  9 },
  { 10,  0,  9, 14,  6,  3, 15,  5,  1, 13, 12,  7, 11,  4,  2,  8,
    13,  7,  0,  9,  3,  4,  6, 10,  2,  8,  5, 14, 12, 11, 15,  1,
    13,  6,  4,  9,  8, 15,  3,  0, 11,  1,  2, 12,  5, 10, 14,  7,
     1, 10, 13,  0,  6,  9,  8,  7,  4, 15, 14,  3, 11,  5,  2, 12 },
  {  7, 13, 14,  3,  0,  6,  9, 10,  1,  2,  8,  5, 11, 12,  4, 15,
    13,  8, 11,  5,  6, 15,  0,  3,  4,  7,  2, 12,  1, 10, 14,  9,
    10,  6,  9,  0, 12, 11,  7, 13, 15,  1,  3, 14,  5,  2,  8,  4,
     3, 15,  0,  6, 10,  1, 13,  8,  9,  4,  5, 11, 12,  7,  2, 14 },
  {  2, 12,  4,  1,  7, 10, 11,  6,  8,  5,  3, 15, 13,  0, 14,  9,
    14, 11,  2, 12,  4,  7, 13,  1,  5,  0, 15, 10,  3,  9,  8,  6,
     4,  2,  1, 11, 10, 13,  7,  8, 15,  9, 12,  5,  6,  3,  0, 14,
    11,  8, 12,  7,  1, 14,  2, 13,  6, 15,  0,  9, 10,  4,  5,  3 },
  { 12,  1, 10, 15,  9,  2,  6,  8,  0, 13,  3,  4, 14,  7,  5, 11,
    10, 15,  4,  2,  7, 12,  9,  5,  6,  1, 13, 14,  0, 11,  3,  8,
     9, 14, 15,  5,  2,  8, 12,  3,  7,  0,  4, 10,  1, 13, 11,  6,
     4,  3,  2, 12,  9,  5, 15, 10, 11, 14,  1,  7,  6,  0,  8, 13 },
  {  4, 11,  2, 14, 15,  0,  8, 13,  3, 12,  9,  7,  5, 10,  6,  1,
    13,  0, 11,  7,  4,  9,  1, 10, 14,  3,  5, 12,  2, 15,  8,  6,
     1,  4, 11, 13, 12,  3,  7, 14, 10, 15,  6,  8,  0,  5,  9,  2,
     6, 11, 13,  8,  1,  4, 10,  7,  9,  5,  0, 15, 14,  2,  3, 12 },
  { 13,  2,  8,  4,  6, 15, 11,  1, 10,  9,  3, 14,  5,  0, 12,  7,
     1, 15, 13,  8, 10,  3,  7,  4, 12,  5,  6, 11,  0, 14,  9,  2,
     7, 11,  4,  1,  9, 12, 14,  2,  0,  6, 10, 13, 15,  3,  5,  8,
     2,  1, 14,  7,  4, 10,  8, 13, 15, 12,  9,  0,  3,  5,  6, 11 }
};
static const Byte pc1_c[28] = {			// a4cc1e
  57, 49, 41, 33, 25, 17,  9,  1, 58, 50, 42, 34, 26, 18,
  10,  2, 59, 51, 43, 35, 27, 19, 11,  3, 60, 52, 44, 36
};
static const Byte pc1_d[28] = {			// a4cc3a
  63, 55, 47, 39, 31, 23, 15,  7, 62, 54, 46, 38, 30, 22,
  14,  6, 61, 53, 45, 37, 29, 21, 13,  5, 28, 20, 12,  4
};
static const Byte shifts[16] = {		// a4cc56
  1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1
};
static const Byte pc2_c[24] = {			// a4cc66
  14, 17, 11, 24,  1,  5,  3, 28, 15,  6, 21, 10,
  23, 19, 12,  4, 26,  8, 16,  7, 27, 20, 13,  2
};
static const Byte pc2_d[24] = {			// a4cc7e
  41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
  44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32
};
static const Byte pbox[32] = {			// a4cc96
  16,  7, 20, 21, 29, 12, 28, 17,  1, 15, 23, 26,  5, 18, 31, 10,
   2,  8, 24, 14, 32, 27,  3,  9, 19, 13, 30,  6, 22, 11,  4, 25
};
static bool         tables_made = false;	// a4c7d4
static unsigned int c_high[8][16];		// b18430
static unsigned int c_low[8][8];		// b18630
static unsigned int d_high[8][16];		// b18730
static unsigned int d_low[8][8];		// b18930
static unsigned int key_c[7][16];		// b18a30
static unsigned int key_d[7][16];		// b18bf0
static unsigned int spread[0x56];		// b18db0
static unsigned int gather[16];			// b18f08
static unsigned int sp[8][64];			// b18f48
//---------------------------------------------------------------------------

ccTalk::ccTalk(Byte Aaddress)
{
  default_address = Aaddress;
  address = Aaddress;
  Reset();
  product_code[0] = 0;
  category[0] = 0;
  manufacturer[0] = 0;
  build_code[0] = 0;
  software[0] = 0;
  memcpy(comms_revision, default_revision, sizeof(comms_revision));
  memcpy(encryption, default_encryption, sizeof(encryption));
  memset(blocks, 0, sizeof(blocks));
  serial_number = 0;
  reply_delay = 0;
  name[0] = 0;
  unk292 = false;
  encrypted = false;
  reply_ready = false;
  next = devices;
  devices = this;
  use_des = false;
  trusted = 0;
  has_encryption = false;
  index = nbr_devices++;
  mask = 1 << index;
  unk292 = true;
  event_high = 0;
  event_low = 0;
  event_pending = false;
  absent = false;
  rx_timeouts = 0;
  rx_overruns = 0;
  rx_errors = 0;
  shown_inhibit = 0x8000;
  inhibit_changed = true;
  bus = 0;
  in_reset = false;
}
// 41a378
//---------------------------------------------------------------------------

ccTalk::~ccTalk()
{
  ccTalk **link = &devices;

  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next ) {
    if ( ptr == this ) {
      *link = next;
      busy_devices &= ~mask;
      ready_devices &= ~mask;
      nbr_devices--;
      break;
    }
    link = &ptr->next;
  }
}
// 41a554
//---------------------------------------------------------------------------

void ccTalk::Receive(Byte ch, int now, int Abus)
{
  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next )
    if ( Abus == ptr->bus )
      ptr->receive(ch, now);
}
// 41a5c0
//---------------------------------------------------------------------------

void ccTalk::UpdateAll(int cycles)
{
  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next ) {
    if ( ptr->busy )
      ptr->Update(cycles);
    if ( ptr->event_pending )
      ptr->send_event();
  }
}
// 41a5f8
//---------------------------------------------------------------------------

void ccTalk::send_event(void)
{
  events.add(event_high, event_low);
  event_pending = false;
  event_devices &= ~mask;
}
// 41a638
//---------------------------------------------------------------------------

bool ccTalk::Transmit(Byte &ch)
{
  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next )
    if ( ptr->reply_ready ) {
      ch = ptr->next_byte();
      return true;
    }
  return false;
}
// 41a66c
//---------------------------------------------------------------------------

void ccTalk::SetClock(int clock)
{
  byte_timeout = clock / 20;
}
// 41a6a0
//---------------------------------------------------------------------------

void ccTalk::Reset(void)
{
  rx_count = 0;
  tx_count = 0;
  unk128 = 0;
  remaining = 0;
  checksum = 0;
  rx_time = 0;
  enabled = false;
  events.clear();
  timer = 0;
  reply_delay = 0;
  busy = 0;
  checksum = 0;
  reply_ready = false;
  ready_devices &= ~mask;
  DeviceReset();
}
// 41a6b4
//---------------------------------------------------------------------------

void ccTalk::ResetAddresses(void)
{
  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next )
    ptr->address = ptr->default_address;
}
// 41a734
//---------------------------------------------------------------------------

// The reset line of the bus, nothing answers while it is on

void ccTalk::SetReset(bool state)
{
  DataWindow->AddMessage(0xb0, "ccTalk Hardware Reset %d", (Byte)state);
  for ( ccTalk *ptr = devices; ptr; ptr = ptr->next )
    ptr->in_reset = state;
}
// 41a754
//---------------------------------------------------------------------------

void ccTalk::ClearKeys(void)
{
  memcpy(bnv_key, default_bnv, sizeof(bnv_key));
  memcpy(des_key, default_des, sizeof(des_key));
  memcpy(old_des_key, des_key, sizeof(old_des_key));
  des.set_key(des_key);
}
// 41a794
//---------------------------------------------------------------------------

void ccTalk::set_busy(int what)
{
  busy |= what;
  busy_devices |= mask;
}
//---------------------------------------------------------------------------

void ccTalk::clear_busy(int what)
{
  busy &= ~what;
  if ( busy == 0 )
    busy_devices &= ~mask;
}
//---------------------------------------------------------------------------

void ccTalk::Update(int cycles)
{
  if ( reply_delay > 0 ) {
    reply_delay -= cycles;
    if ( reply_delay <= 0 ) {
      reply_delay = 0;
      clear_busy(1);
      reply_ready = true;
      ready_devices |= mask;
      active_bus = bus;
    }
  }
  if ( busy > 1 )
    Tick(cycles);
}
// 41a7ec
//---------------------------------------------------------------------------

void ccTalk::receive(Byte ch, int now)
{
  bool log = ( DataWindow->Filter & LOG_CCTALK ) != 0;

  if ( now - rx_time > byte_timeout && rx_count ) {
    rx_timeouts++;
    if ( log )
      DataWindow->AddMessage(0xb0, "Timeout addr %02x %d pos %d ch %02x",
                             address, now - rx_time, rx_count, ch);
    rx_count = 0;
    remaining = 0;
    checksum = 0;
  }
  if ( (unsigned int)rx_count < CCTALK_BUFFER )
    rx[rx_count++] = ch;
  else
    rx_overruns++;
  checksum += ch;
  if ( remaining == 0 ) {
    if ( rx_count == 2 )
      remaining = ch + 3;
  } else {
    remaining--;
    if ( remaining == 0 ) {
      if ( rx[0] == address )
        decode();
      rx_count = 0;
      checksum = 0;
    }
  }
  rx_time = now;
}
// 41a85c
//---------------------------------------------------------------------------

static char *print_bytes(char *ptr, const Byte *data, int size)
{
  for ( int i = 0; i < size; i++ )
    ptr += sprintf(ptr, " %02X", data[i]);
  return ptr;
}
//---------------------------------------------------------------------------

// Where the keys of a device are kept, NULL for an unknown address

static Byte *saved_des(Byte address)
{
  switch ( address ) {
    case 2:    return ccTalkSettings.coin_des;
    case 3:    return ccTalkSettings.hopper_des[0];
    case 4:    return ccTalkSettings.hopper_des[1];
    case 0x28: return ccTalkSettings.note_des;
  }
  return NULL;
}

static Byte *saved_bnv(Byte address)
{
  switch ( address ) {
    case 2:    return ccTalkSettings.coin_bnv;
    case 3:    return ccTalkSettings.hopper_bnv[0];
    case 4:    return ccTalkSettings.hopper_bnv[1];
    case 0x28: return ccTalkSettings.note_bnv;
  }
  return NULL;
}
//---------------------------------------------------------------------------

void ccTalk::decode(void)
{
  bool  log = ( DataWindow->Filter & LOG_CCTALK ) != 0;
  int   i;
  Byte *ptr;
  Word  value;

  if ( !encrypted || memcmp(&rx[3], support_request, sizeof(support_request)) == 0 ) {
    if ( checksum ) {
      print_bytes(buffer + sprintf(buffer, "-> ccTalk "), rx, rx_count + 1);
      DataWindow->AddMessage(buffer, 0xd0);
      rx_errors++;
      if ( log )
        DataWindow->AddMessage(0xb0, "ccTalk Address %02x Bad Checksum %02x",
                               address, checksum);
      return;
    }
  } else {
    if ( log ) {
      print_bytes(buffer + sprintf(buffer, "-> Encrypted ccTalk "), rx, rx_count);
      DataWindow->AddMessage(0xd0, buffer);
    }
    bnv_decrypt(&rx[2], rx_count - 2);
    value = crc(rx, rx_count - 1, true);
    if ( (Byte)value != rx[2] || rx[rx_count - 1] != value >> 8 ) {
      rx_errors++;
      if ( log )
        DataWindow->AddMessage(0xb0, "ccTalk Address %02x Bad Checksum %04x v %04x",
                               address, value, rx[rx_count - 1] * 256 + rx[2]);
      return;
    }
  }
  if ( log ) {
    print_bytes(buffer + sprintf(buffer, "-> %s", name), rx, rx_count);
    DataWindow->AddMessage(buffer, 0xd0);
  }
  if ( absent || in_reset ) {
    if ( log )
      DataWindow->AddMessage(0xb0, "device %d not present", address);
    return;
  }

  switch ( rx[3] ) {

    case 1:
      Reset();
      if ( log )
        DataWindow->AddMessage(0xd0, "Reset");
      Reply(0, 0);
      address = default_address;
      break;

    case 2:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Comms Status");
      data[0] = rx_timeouts;
      data[1] = rx_overruns;
      data[2] = rx_errors;
      Reply(0, 3, data);
      break;

    case 3:
      if ( log )
        DataWindow->AddMessage(0xd0, "Clear Comms Status");
      rx_timeouts = 0;
      rx_overruns = 0;
      rx_errors = 0;
      Reply(0, 0);
      break;

    case 4:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Comms Revision");
      Reply(0, 3, comms_revision);
      break;

    case 0x6e:		// The old and the new key, their bytes alternate
      if ( log )
        DataWindow->AddMessage(0xd0, "Switch Encryption Key");
      des.crypt(&rx[4], 1);
      des.crypt(&rx[12], 1);
      ptr = &rx[4];
      for ( i = 0; i < 8; i++ ) {
        data[i] = *ptr++;
        data[i + 8] = *ptr++;
      }
      DataWindow->AddMessage(0xb0, "Switch Key from %02x%02x%02x%02x%02x%02x%02x%02x"
                             " to %02x%02x%02x%02x%02x%02x%02x%02x",
                             data[0], data[1], data[2], data[3],
                             data[4], data[5], data[6], data[7],
                             data[8], data[9], data[10], data[11],
                             data[12], data[13], data[14], data[15]);
      DataWindow->AddMessage(0xb0, "Current Key %02x%02x%02x%02x%02x%02x%02x%02x",
                             des_key[0], des_key[1], des_key[2], des_key[3],
                             des_key[4], des_key[5], des_key[6], des_key[7]);
      if ( memcmp(data, des_key, 8) == 0 ) {
        if ( memcmp(data, &data[8], 8) ) {
          ptr = saved_des(default_address);
          if ( ptr )
            memcpy(ptr, &data[8], 8);
          memcpy(des_key, &data[8], 8);
          des.set_key(des_key);
          DataWindow->AddMessage(0xb0, "%s %d - DES Key Changed", name, address);
        } else
          DataWindow->AddMessage(0xb0, "%s %d - DES Key Valid", name, address);
        Reply(0, 0);
        reply_delay = byte_timeout * 2;
      } else
        DataWindow->AddMessage(0xb0, "%s %d - Invalid DES Key", name, address);
      break;

    case 0x6f:		// In trusted mode the keys are part of the reply
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Encryption Support");
      if ( !has_encryption )
        break;
      encryption[5] = trusted ? 0xff : 0;
      if ( trusted ) {
        if ( encryption[0] ) {
          encryption[6] = bnv_key[1] * 16 + bnv_key[0];
          encryption[7] = bnv_key[3] * 16 + bnv_key[2];
          encryption[8] = bnv_key[5] * 16 + bnv_key[4];
        } else
          memset(&encryption[6], 0, 3);
        if ( encryption[1] == 0x65 ) {
          for ( i = 0; i < 8; i++ )
            des_key[i] = random(256);
          memcpy(old_des_key, des_key, 8);
          ptr = saved_des(default_address);
          if ( ptr )
            memcpy(ptr, des_key, 8);
          des.set_key(des_key);
          memcpy(&encryption[9], des_key, 8);
          DataWindow->AddMessage(0xb0, "%s %d - Trusted Mode key %02x%02x%02x%02x%02x%02x%02x%02x",
                                 name, address,
                                 des_key[0], des_key[1], des_key[2], des_key[3],
                                 des_key[4], des_key[5], des_key[6], des_key[7]);
          ccTalkSettings.trusted &= ~trusted;
          system->do_unused13();
        } else
          memset(&encryption[9], 0, 8);
        trusted = 0;
        DataWindow->AddMessage(0xb0, "%s %d - Trusted Mode cleared", name, address);
      } else
        memset(&encryption[6], 0, 11);
      Reply(0, sizeof(encryption), encryption, false);
      if ( encryption[0] == 1 )
        encrypted = true;
      break;

    case 0x88:
      if ( log )
        DataWindow->AddMessage(0xd0, "Store BNV Key");
      ptr = saved_bnv(default_address);
      if ( ptr )
        memcpy(ptr, bnv_key, 6);
      Reply(0, 0);
      break;

    case 0x89:		// The reply still uses the old key
      if ( log )
        DataWindow->AddMessage(0xd0, "Update BNV Key");
      Reply(0, 0);
      for ( i = 0; i < 3; i++ ) {
        bnv_key[i * 2] = rx[4 + i] & 0x0f;
        bnv_key[i * 2 + 1] = rx[4 + i] >> 4;
      }
      if ( log )
        DataWindow->AddMessage(0xd0, "Validator new key %02x %02x %02x %02x %02x %02x",
                               bnv_key[0], bnv_key[1], bnv_key[2],
                               bnv_key[3], bnv_key[4], bnv_key[5]);
      break;

    case 0xc0:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Build Code");
      Reply(0, build_code);
      break;

    case 0xd6:		// v20.1 checks neither the block nor the length
      if ( log )
        DataWindow->AddMessage(0xd0, "Write Data Block %d len %d", rx[4], rx[1] - 1);
      for ( i = 0; i < rx[1] - 1; i++ )
        if ( rx[4] * 8 + i < (int)sizeof(blocks) )
          blocks[0][rx[4] * 8 + i] = rx[5 + i];
      Reply(0, 0);
      break;

    case 0xd7:
      if ( log )
        DataWindow->AddMessage(0xd0, "Read Data Block %d", rx[4]);
      Reply(0, 8, blocks[rx[4] % 4]);
      break;

    case 0xe8:
      if ( log )
        DataWindow->AddMessage(0xd0, "Perform Self Check");
      data[0] = 0;
      Reply(0, 1, data);
      break;

    case 0xf1:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Software Revision");
      Reply(0, software);
      break;

    case 0xf2:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Serial Number");
      for ( i = 0; i < 3; i++ )
        data[i] = serial_number >> ( i * 8 );
      Reply(0, 3, data);
      break;

    case 0xf4:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Product Code");
      Reply(0, product_code);
      break;

    case 0xf5:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Equipment Category Id");
      Reply(0, category);
      break;

    case 0xf6:
      if ( log )
        DataWindow->AddMessage(0xd0, "Request Manufacturer ID");
      Reply(0, manufacturer);
      break;

    case 0xfb:
      if ( log )
        DataWindow->AddMessage(0xd0, "Address Change %02x to %02x", address, rx[4]);
      Reply(0, 0);
      address = rx[4];
      break;

    case 0xfc:
      if ( log )
        DataWindow->AddMessage(0xd0, "Address Clash");
      break;

    case 0xfd:
      if ( log )
        DataWindow->AddMessage(0xd0, "Address Poll");
      break;

    case 0xfe:
      if ( log )
        DataWindow->AddMessage(0xd0, "Simple Poll");
      Reply(0, 0);
      break;

    default:
      Message();
      break;
  }
}
// 41a97c
//---------------------------------------------------------------------------

void ccTalk::Message(void)
{
  Reply(5, 0);
}
// 41b8ac
//---------------------------------------------------------------------------

void ccTalk::Reply(Byte header, const char *str)
{
  Reply(header, strlen(str), str);
}
// 41b8bc
//---------------------------------------------------------------------------

void ccTalk::Reply(Byte header, int size, const void *ptr, bool crypt)
{
  Byte sum;
  int  i;

  tx[0] = 1;
  tx[1] = size;
  tx[2] = address;
  tx[3] = header;
  unk128 = 0;
  tx_pos = 0;
  tx_count = size + 5;
  reply_delay = REPLY_DELAY;
  set_busy(1);
  if ( size && ptr )
    memcpy(&tx[4], ptr, size);
  if ( encrypted && crypt )
    encrypt_reply(size);
  else {
    sum = 0;
    for ( i = 0; i < size + 4; i++ )
      sum += tx[i];
    tx[i] = -sum;
    if ( DataWindow->Filter & LOG_CCTALK ) {
      print_bytes(buffer + sprintf(buffer, "<- Response "), tx, tx_count);
      DataWindow->AddMessage(buffer, 0xd0);
    }
  }
}
// 41b904
//---------------------------------------------------------------------------

// The CRC takes the place of the sender and of the checksum

void ccTalk::encrypt_reply(Byte size)
{
  bool log = ( DataWindow->Filter & LOG_CCTALK ) != 0;
  Word value;

  if ( log ) {
    print_bytes(buffer + sprintf(buffer, "<- Response "), tx, tx_count - 1);
    DataWindow->AddMessage(buffer, 0xd0);
  }
  value = crc(tx, size + 4, true);
  tx[2] = value;
  tx[4 + size] = value >> 8;
  bnv_encrypt(&tx[2], size + 3);
  if ( log ) {
    print_bytes(buffer + sprintf(buffer, "<- Encrypted Response "), tx, tx_count);
    DataWindow->AddMessage(buffer, 0xd0);
  }
}
// 41ba2c
//---------------------------------------------------------------------------

Byte ccTalk::next_byte(void)
{
  if ( tx_count == 0 )
    return 0;
  if ( --tx_count == 0 ) {
    reply_ready = false;
    ready_devices &= ~mask;
  }
  return tx[tx_pos++];
}
// 41bb54
//---------------------------------------------------------------------------

// CRC-CCITT, skip leaves the sender out. v20.1 has a table for it at a4c3d4.

Word ccTalk::crc(const Byte *ptr, int size, bool skip)
{
  Word value = 0;

  for ( int i = 0; i < size; i++, ptr++ )
    if ( !skip || i != 2 ) {
      value ^= *ptr << 8;
      for ( int j = 0; j < 8; j++ )
        value = value & 0x8000 ? ( value << 1 ) ^ 0x1021 : value << 1;
    }
  return value;
}
// 41bb9c
//---------------------------------------------------------------------------

static Byte reverse(Byte value)
{
  Byte result = 0;

  for ( int i = 0; i < 8; i++ )
    if ( value & ( 1 << i ) )
      result += 0x80 >> i;
  return result;
}
//---------------------------------------------------------------------------

void ccTalk::bnv_encrypt(Byte *ptr, int size)
{
  Byte value = ~( bnv_key[0] * 16 + bnv_key[4] );
  Byte control = bnv_key[5] ^ 0x63;
  Byte carry, next, bit;
  int  i, round;

  for ( i = 0; i < size; i++ )
    ptr[i] ^= value;
  for ( i = 0; i < size; i++ )
    if ( bnv_key[3] & ( 1 << ( i & 3 ) ) )
      ptr[i] = reverse(ptr[i]);
  for ( round = 0; round < 12; round++ ) {
    carry = ptr[size - 1] & 1 ? 0x80 : 0;
    for ( i = 0; i < size; i++ )
      if ( ptr[i] & ( 1 << feedback[(Byte)( bnv_key[1] + i ) % 10] ) )
        carry ^= 0x80;
    bit = round;
    for ( i = 0; i < size; i++ ) {
      next = ptr[i] & 1 ? 0x80 : 0;
      if ( control & ( 1 << ( bit & 7 ) ) )
        next ^= 0x80;
      ptr[i] = ( ptr[i] >> 1 ) + carry;
      carry = next;
      bit++;
    }
  }
  for ( i = 0; i < size; i++ )
    ptr[i] ^= bnv_key[2] * 0x11;
}
// 41bc08
//---------------------------------------------------------------------------

void ccTalk::bnv_decrypt(Byte *ptr, int size)
{
  Byte value = ~( bnv_key[0] * 16 + bnv_key[4] );
  Byte control = bnv_key[5] ^ 0x63;
  Byte carry, next;
  int  i, round;

  for ( i = 0; i < size; i++ )
    ptr[i] ^= bnv_key[2] * 0x11;
  for ( round = 11; round >= 0; round-- ) {
    carry = ( ptr[0] & 0x80 ) != 0;
    for ( i = 0; i < size; i++ )
      if ( ptr[i] & ( 1 << ( feedback[( bnv_key[1] + i ) % 10] - 1 ) ) )
        carry ^= 1;
    for ( i = size - 1; i >= 0; i-- ) {
      next = ( ptr[i] & 0x80 ) != 0;
      if ( control & ( 1 << ( ( round + i - 1 ) & 7 ) ) )
        next ^= 1;
      ptr[i] = ptr[i] * 2 + carry;
      carry = next;
    }
  }
  for ( i = 0; i < size; i++ )
    if ( bnv_key[3] & ( 1 << ( i & 3 ) ) )
      ptr[i] = reverse(ptr[i]);
  for ( i = 0; i < size; i++ )
    ptr[i] ^= value;
}
// 41bddc
//---------------------------------------------------------------------------

void cctalk_events::clear(void)
{
  count = 0;
  for ( int i = 0; i < 5; i++ )
    event[i] = 0;
}
// 41bfa8
//---------------------------------------------------------------------------

void cctalk_events::add(Byte high, Byte low)
{
  for ( int i = 4; i > 0; i-- )
    event[i] = event[i - 1];
  event[0] = high * 256 + low;
  if ( ++count == 0 )
    count = 1;
}
// 41bfec
//---------------------------------------------------------------------------

void ccTalk::ReplyEvents(void)
{
  data[0] = events.count;
  memcpy(&data[1], events.event, 10);
  Reply(0, 11, data);
}
// 41c02c
//---------------------------------------------------------------------------

void ccTalk::ReplyEncryptedEvents(void)
{
  Word value;

  data[1] = random(256);
  data[2] = events.count;
  memcpy(&data[3], &events.event[0], 4);
  data[7] = challenge[0];
  data[8] = random(256);
  memcpy(&data[9], &events.event[2], 6);
  value = crc(&data[1], 14, false);
  data[0] = value;
  data[15] = value >> 8;
  log_data(data, 16);
  des.crypt(&data[0], 0);
  des.crypt(&data[8], 0);
  Reply(0, 16, data);
}
// 41c06c
//---------------------------------------------------------------------------

void ccTalk::log_data(const Byte *ptr, int size)
{
  if ( DataWindow->Filter & LOG_CCTALK ) {
    print_bytes(buffer + sprintf(buffer, "<- Pre DES Response "), ptr, size);
    DataWindow->AddMessage(buffer, 0xd0);
  }
}
// 41c14c
//---------------------------------------------------------------------------

void ccTalk::inhibits_changed(void)
{
  if ( master_inhibit )
    shown_inhibit = ( ( inhibit == 0 ) << 15 ) | inhibit;
  else
    shown_inhibit = 0x8000;
  inhibit_changed = true;
}
//---------------------------------------------------------------------------

void des_cipher::make_tables(void)
{
  unsigned int c_bits[64], d_bits[64], c_key[28], d_key[28], p_bits[32];
  unsigned int bit;
  int          i, j, k, value;

  memset(c_bits, 0, sizeof(c_bits));
  memset(d_bits, 0, sizeof(d_bits));
  bit = 1;
  for ( i = 27; i >= 0; i-- ) {
    c_bits[pc1_c[i] - 1] = bit;
    d_bits[pc1_d[i] - 1] = bit;
    bit <<= 1;
  }
  for ( i = 0; i < 64; i++ ) {
    value = 8 >> ( i & 3 );
    for ( j = 0; j < 16; j++ )
      if ( value & j ) {
        c_high[i >> 3][j] |= c_bits[i];
        d_high[i >> 3][j] |= d_bits[i];
        if ( j < 8 ) {
          c_low[i >> 3][j] |= c_bits[i + 3];
          d_low[i >> 3][j] |= d_bits[i + 3];
        }
      }
    if ( value == 1 )
      i += 4;
  }

  memset(c_key, 0, sizeof(c_key));
  memset(d_key, 0, sizeof(d_key));
  bit = 1;
  for ( i = 23; i >= 0; i-- ) {
    c_key[pc2_c[i] - 1] = bit;
    d_key[pc2_d[i] - 29] = bit;
    bit <<= i % 6 ? 1 : 3;			// six bits in each byte
  }
  for ( i = 0; i < 28; i++ )
    for ( j = 0; j < 16; j++ )
      if ( j & ( 8 >> ( i & 3 ) ) ) {
        key_c[i >> 2][j] |= c_key[i];
        key_d[i >> 2][j] |= d_key[i];
      }

  for ( i = 0; i < 0x56; i++ )
    spread[i] = ( i & 0x40 ? 0x1000000 : 0 ) | ( i & 0x10 ? 0x10000 : 0 ) |
                ( i & 4 ? 0x100 : 0 ) | ( i & 1 );
  for ( i = 0; i < 16; i++ )
    gather[i] = ( i & 1 ? 0x1000000 : 0 ) | ( i & 2 ? 0x10000 : 0 ) |
                ( i & 4 ? 0x100 : 0 ) | ( i & 8 ? 1 : 0 );

  bit = 1;
  for ( i = 31; i >= 0; i-- ) {
    p_bits[pbox[i] - 1] = bit;
    bit <<= 1;
  }
  for ( i = 0; i < 8; i++ )
    for ( j = 0; j < 64; j++ ) {
      value = sboxes[i][( j & 0x20 ) | ( ( j & 1 ) << 4 ) | ( ( j & 0x1e ) >> 1 )];
      for ( k = 0; k < 4; k++ )
        if ( value & ( 8 >> k ) )
          sp[i][j] |= p_bits[i * 4 + k];
    }
}
// 41c1bc
//---------------------------------------------------------------------------

void des_cipher::set_key(const Byte *key)
{
  unsigned int c = 0, d = 0;
  int          i, ch;

  if ( !tables_made ) {
    make_tables();
    tables_made = true;
  }
  for ( i = 0; i < 8; i++ ) {
    ch = key[i];
    c |= c_high[i][ch >> 4] | c_low[i][( ch >> 1 ) & 7];
    d |= d_high[i][ch >> 4] | d_low[i][( ch >> 1 ) & 7];
  }
  for ( i = 0; i < 16; i++ ) {
    c <<= shifts[i];
    c = ( ( c >> 28 ) & 3 ) | ( c & 0xfffffff );
    d <<= shifts[i];
    d = ( ( d >> 28 ) & 3 ) | ( d & 0xfffffff );
    schedule[i * 2] = schedule[i * 2 + 1] = 0;
    for ( int j = 0; j < 7; j++ ) {
      schedule[i * 2] |= key_c[j][( c >> ( 24 - j * 4 ) ) & 0x0f];
      schedule[i * 2 + 1] |= key_d[j][( d >> ( 24 - j * 4 ) ) & 0x0f];
    }
  }
}
// 41c57c
//---------------------------------------------------------------------------

static unsigned int join(unsigned int left, unsigned int right, int shift)
{
  unsigned int value = 0;

  for ( int i = 0; i < 4; i++ )
    value |= ( gather[( left >> ( i * 8 + shift ) ) & 0x0f] * 2 |
               gather[( right >> ( i * 8 + shift ) ) & 0x0f] ) << ( i * 2 );
  return value;
}
//---------------------------------------------------------------------------

void des_cipher::crypt(Byte *block, int decrypt)
{
  unsigned int  left = 0, right = 0, old, rotated;
  unsigned int *key = decrypt ? &schedule[30] : schedule;
  int           i;

  for ( i = 7; i >= 0; i-- ) {
    left = ( left << 1 ) | spread[block[i] & 0x55];
    right = ( right << 1 ) | spread[( block[i] >> 1 ) & 0x55];
  }
  for ( i = 0; i < 16; i++ ) {
    old = right;
    rotated = ( old >> 15 ) | ( old << 17 );
    right = left ^ ( sp[0][( ( rotated >> 12 ) ^ ( key[0] >> 24 ) ) & 0x3f] |
                     sp[1][( ( rotated >> 8 ) ^ ( key[0] >> 16 ) ) & 0x3f] |
                     sp[2][( ( rotated >> 4 ) ^ ( key[0] >> 8 ) ) & 0x3f] |
                     sp[3][( rotated ^ key[0] ) & 0x3f] |
                     sp[4][( ( old >> 11 ) ^ ( key[1] >> 24 ) ) & 0x3f] |
                     sp[5][( ( old >> 7 ) ^ ( key[1] >> 16 ) ) & 0x3f] |
                     sp[6][( ( old >> 3 ) ^ ( key[1] >> 8 ) ) & 0x3f] |
                     sp[7][( ( rotated >> 16 ) ^ key[1] ) & 0x3f] );
    left = old;
    key += decrypt ? -2 : 2;
  }
  old = join(left, right, 0);
  right = join(left, right, 4);
  for ( i = 0; i < 4; i++ ) {
    block[3 - i] = old >> ( i * 8 );
    block[7 - i] = right >> ( i * 8 );
  }
}
// 41c764
//---------------------------------------------------------------------------
