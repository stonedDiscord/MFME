//---------------------------------------------------------------------------
//	coinmech.cpp
//
//	Money Controls SR5i coin acceptor on a ccTalk bus
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdlib.h>
#include <string.h>
#include "coinmech.h"
#include "systembase.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define LOG_CCTALK	8			// bit of the message filter
#define log(text)		if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text)
#define log1(text, a)	if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text, a)

struct coin_set
{
  Word        count;
  Word        scaling;
  Byte        decimals;
  char        country[2];
  const char *id[16];
};

static const coin_set coin_sets[3] = {		// ae2bcc
  { 7, 100, 2, { 'G', 'B' },
    { "GB100B", "GB050B", "GB020A", "GB010B", "TK477A", "GB200A", "GB005A" } },
  { 11, 100, 2, { 'G', 'B' },
    { "GB100A", "GB050B", "GB020A", "GB010B", "......", "GB200A", "GB005A",
      "......", "TK477A", "TK558A", "TK724A" } },
  { 4, 100, 2, { 'E', 'U' },
    { "EU005A", "EU010A", "EU020A", "EU050A" } }
};
//---------------------------------------------------------------------------

CoinMech::CoinMech(TSystem *Asystem, Byte Aaddress)
	: ccTalk(Aaddress)
{
  system = Asystem;
  Reset(false);
  strcpy(name, "Mech");
  strcpy(category, "Coin Acceptor");
  strcpy(product_code, "SR5i");
  strcpy(manufacturer, "Money Controls");
  strcpy(build_code, "STD01   ");
  strcpy(software, "CRS-F1-V1.09");
  memcpy(bnv_key, ccTalkSettings.coin_bnv, sizeof(bnv_key));
  memcpy(des_key, ccTalkSettings.coin_des, sizeof(des_key));
  des.set_key(des_key);
  encryption[0] = 1;
  serial_number = Aaddress + 0x121160;
}
// 6124b0
//---------------------------------------------------------------------------

void CoinMech::Reset(bool Ause_des)
{
  ccTalk::Reset();
  inhibit = 0;
  master_inhibit = 1;
  default_path = 4;
  use_des = Ause_des;
  trusted = ccTalkSettings.trusted & 1;
  country = CoinMechSet;
  type = CoinMechType;
  encryption[0] = 1;
  encryption[1] = use_des ? 0x65 : 0;
  has_encryption = true;
  shown_inhibit = 0x8000;
  inhibit_changed = true;
  absent = type == 0;
}
// 6125f8
//---------------------------------------------------------------------------

void CoinMech::encrypted_id(void)
{
  int         coin = (Byte)( rx[4] - 1 );
  const char *id;
  Word        value;

  challenge[0] = rx[5];
  data[1] = rx[4];
  data[5] = 0;
  data[6] = 0;
  if ( coin < coin_sets[country].count ) {
    id = coin_sets[country].id[coin];
    data[2] = '#';
    data[3] = id[0];
    data[4] = id[1];
    data[9] = '0';
    memcpy(&data[10], &id[2], 4);
    data[14] = '1';
  } else {
    memset(&data[2], '.', 3);
    memset(&data[9], '.', 6);
  }
  data[7] = challenge[0];
  data[8] = random(255);
  value = crc(&data[1], 14, false);
  data[0] = value;
  data[15] = value >> 8;
  log_data(data, 16);
  des.crypt(&data[0], 0);
  des.crypt(&data[8], 0);
  Reply(0, 16, data);
}
//---------------------------------------------------------------------------

void CoinMech::Message(void)
{
  Byte coin;
  int  i;

  switch ( rx[3] ) {

    case 0x6c:
      log1("Read Encrypted Monetary ID %d", rx[4]);
      encrypted_id();
      break;

    case 0x70:
      log("Read Encrypted Mech Events");
      if ( encryption[5] != 0xff ) {
        challenge[0] = rx[4];
        ReplyEncryptedEvents();
      }
      break;

    case 0xb1:
      log("HandHeld Function");
      Reply(0, 0);
      break;

    case 0xb8:
      coin = rx[4] - 1;
      log1("Request Coin ID %02x", coin + 1);
      Reply(0, 6, coin < coin_sets[country].count ? coin_sets[country].id[coin] : "......");
      break;

    case 0xbc:
      log("Request Default Sorter Path");
      data[0] = default_path;
      Reply(0, 1, data);
      break;

    case 0xbd:
      log("Modify Default Sorter Path");
      default_path = rx[4];
      Reply(0, 0);
      break;

    case 0xd1:		// v20.1 does not check the coin here or below
      log1("Request Sorter Paths %02x", rx[4]);
      if ( rx[4] < NBR_SORTER_COINS )
        memcpy(data, sorter_paths[rx[4]], 4);
      else
        memset(data, 0, 4);
      Reply(0, 4, data);
      break;

    case 0xd2:
      log1("Modify Sorter Paths %02x", rx[4]);
      for ( i = 0; i < rx[1] - 1; i++ )
        if ( rx[4] * 4 + i < NBR_SORTER_COINS * 4 )
          sorter_paths[0][rx[4] * 4 + i] = rx[5 + i];
      Reply(0, 0);
      break;

    case 0xdd:
      log1("Request Sorter Override Status %02x", sorter_override);
      Reply(0, 1, &sorter_override);
      break;

    case 0xde:
      sorter_override = rx[4];
      log1("Modify Sorter Override Status %02x", sorter_override);
      Reply(0, 0);
      break;

    case 0xe3:
      log1("Request Master Inhibit Status %02x", master_inhibit);
      data[0] = master_inhibit;
      Reply(0, 1, data);
      break;

    case 0xe4:
      master_inhibit = rx[4];
      inhibits_changed();
      log1("Modify Master Inhibit Status %02x", master_inhibit);
      Reply(0, 0);
      break;

    case 0xe5:
      log("Read Buffered credit/error codes");
      ReplyEvents();
      if ( events.count == 0 )
        events.add(2, 0);
      break;

    case 0xe7:
      inhibit = rx[4] + rx[5] * 256;
      inhibits_changed();
      log1("Modify inhibit Status %04x", inhibit);
      Reply(0, 0);
      break;

    case 0xf8:
      log("Request Acceptor Status");
      data[0] = 0;
      Reply(0, 1, data);
      break;

    case 0xf9:
      log("Request Polling Priority");
      data[0] = 1;
      data[1] = 200;
      Reply(0, 2, data);
      break;

    default:
      DataWindow->AddMessage(0xb0, "Serial coin mech unrecognised command %d(%02x) len %d",
                             rx[3], rx[3], rx_count);
      break;
  }
}
// 6126a8
//---------------------------------------------------------------------------

// Queue the event for a coin, from 1. Returns false if it is rejected.

bool CoinMech::Insert(Byte coin)
{
  int  bit = 1 << ( coin - 1 );
  bool accepted = false;

  if ( !master_inhibit ) {
    event_low = 0;
    event_high = 2;
  } else if ( inhibit & bit ) {
    event_high = sorter_paths[coin][sorter_override & bit ? 0 : 1];
    event_low = coin;
    accepted = true;
  } else {
    event_low = 0;
    event_high = coin + 0x7f;
  }
  event_pending = true;
  event_devices |= mask;
  return accepted;
}
// 612ee4
//---------------------------------------------------------------------------

// V20TODO v20.1 takes the keys of the note validator here, unlike the constructor

void CoinMech::LoadKeys(void)
{
  memcpy(bnv_key, ccTalkSettings.note_bnv, sizeof(bnv_key));
  memcpy(des_key, ccTalkSettings.note_des, sizeof(des_key));
  des.set_key(des_key);
}
// 612f78
//---------------------------------------------------------------------------
