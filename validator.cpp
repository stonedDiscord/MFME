//---------------------------------------------------------------------------
//	validator.cpp
//
//	Bank note validators on a ccTalk bus
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdlib.h>
#include <string.h>
#include "validator.h"
#include "systembase.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define LOG_CCTALK	8			// bit of the message filter
#define log(text)		if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text)
#define log1(text, a)	if ( DataWindow->Filter & LOG_CCTALK ) DataWindow->AddMessage(0xd0, text, a)
#define NOTE_SOUND		0x10		// bit for EffectEnabled
#define RETURN_TAG		0x8ae		// EffectDone, others are the note + 1

struct note_set
{
  Word        count;
  Word        scaling;
  Byte        decimals;
  char        country[2];
  const char *id[4];
};

static const note_set note_sets[3] = {		// a4a98c
  { 3, 100, 2, { 'G', 'B' }, { "GB0005A", "GB0010A", "GB0020A" } },
  { 3, 100, 2, { 'G', 'B' }, { "GB0005A", "GB0010A", "GB0020A" } },
  { 4, 100, 2, { 'E', 'U' }, { "EU0005A", "EU0010A", "EU0020A", "EU0050A" } }
};

// Commands 13 to 24 of the note recycler, most are only acknowledged

static const char *recycler_names[0x12] = {
  "RC Force Empty NV11 Store To Cashbox",
  "RC Request Expanded NV11 Status",
  "RC Clear Total Count",
  "RC Pump RNG",
  "RC Request Cypher Key",
  "RC Request Variable Set",
  "RC Modify Variable Set",
  "RC equest Total Count",
  NULL,
  "RC Dispense NV11 Notes",
  "RC Request Status",
  "RC Emergency Stop",
  "RC Empty Store to CashBox",
  "RC Modify Variable MC Set",
  "RC Request RC Version",
  "RC Request RC Count",
  "RC Modify RC Count",
  "RC Request Current Count"
};
//---------------------------------------------------------------------------

NoteValidator::NoteValidator(TSystem *Asystem, Byte Aaddress)
	: ccTalk(Aaddress)
{
  system = Asystem;
  Reset(false);
  strcpy(name, "Validator");
  strcpy(category, "Bill Validator");
  strcpy(product_code, "EBA-22-PB2");
  strcpy(manufacturer, "JCM");
  strcpy(build_code, "Standard");
  strcpy(software, "V4.03-07");
  serial_number = Aaddress + 0x121140;
  memcpy(bnv_key, ccTalkSettings.note_bnv, sizeof(bnv_key));
  memcpy(des_key, ccTalkSettings.note_des, sizeof(des_key));
  des.set_key(des_key);
  encrypted = true;
  escrow_timer = 0;
}
// 413e08
//---------------------------------------------------------------------------

void NoteValidator::Reset(bool Ause_des)
{
  ccTalk::Reset();
  encrypted = true;
  mode = 2;
  inhibit = 0;
  master_inhibit = 0;
  note_present = false;
  ready = true;
  randomize();
  timer = 0;
  payout_enabled = false;
  use_des = Ause_des;
  trusted = ccTalkSettings.trusted & 2;
  country = ValidatorSet;
  type = ValidatorType;
  switch ( type ) {
    case EBA_22:
      strcpy(product_code, "EBA-22-PB2");
      strcpy(manufacturer, "JCM");
      strcpy(software, "V4.03-07");
      break;
    case VEGA:
      strcpy(product_code, "VEGA");
      strcpy(manufacturer, "JCM");
      strcpy(software, "V4.03-07");
      break;
    case NV11:
      strcpy(product_code, "NV11");
      strcpy(manufacturer, "ITL");
      strcpy(software, "V4.03-07");
      break;
  }
  encryption[0] = 1;
  encryption[1] = use_des ? 0x65 : 0;
  has_encryption = true;
  shown_inhibit = 0x8000;
  inhibit_changed = true;
  absent = type == 0;
  stacking = false;
}
// 413f8c
//---------------------------------------------------------------------------

void NoteValidator::return_note(void)
{
  if ( !EffectEnabled(HopperSounds, NOTE_SOUND) ||
       !Effects->PlayEffect(0x1e, RETURN_TAG, EffectDone) ) {
    note_present = false;
    ready = true;
  }
}
//---------------------------------------------------------------------------

void NoteValidator::Tick(int cycles)
{
  if ( timer > 0 ) {
    timer -= cycles;
    if ( timer <= 0 ) {
      timer = 0;
      clear_busy(2);
      events.add(10, 0);
      note_present = false;
      ready = true;
      stacking = false;
    }
  }
  if ( escrow_timer > 0 ) {
    escrow_timer -= cycles;
    if ( escrow_timer <= 0 ) {
      escrow_timer = 0;
      clear_busy(4);
      return_note();
    }
  }
}
// 414128
//---------------------------------------------------------------------------

void NoteValidator::route_note(void)
{
  route = rx[4];
  log1("Route bill %02x", route);
  escrow_timer = 0;
  clear_busy(4);
  if ( route == 0 )
    return_note();
  else if ( route == 0xff ) {
    escrow_timer = byte_timeout * 600;
    set_busy(4);
  } else if ( !stacking ) {
    stacking = true;
    if ( EffectEnabled(HopperSounds, NOTE_SOUND) &&
         Effects->PlayEffect(0x1a, note + 1, EffectDone) ) {
      Reply(0, 0);
      events.add(0, note);
    } else {
      events.add(0, note);
      timer = 100000;
      set_busy(2);
    }
  }
  Reply(0, 0);
}
//---------------------------------------------------------------------------

void NoteValidator::encrypted_id(void)
{
  int         nbr = (Byte)( rx[4] - 1 );
  const char *id;
  Word        value;

  challenge[0] = rx[5];
  data[1] = rx[4];
  data[6] = 0;
  if ( nbr < note_sets[country].count ) {
    id = note_sets[country].id[nbr];
    data[2] = '#';
    data[3] = id[0];
    data[4] = id[1];
    data[5] = 2;
    memcpy(&data[9], &id[2], 5);
    data[14] = '1';
  } else {
    memset(&data[2], '.', 3);
    data[5] = 0;
    memset(&data[9], '.', 6);
  }
  data[7] = challenge[0];
  data[8] = random(256);
  value = crc(&data[1], 14, false);
  data[0] = value;
  data[15] = value >> 8;
  des.crypt(&data[0], 0);
  des.crypt(&data[8], 0);
  Reply(0, 16, data);
}
//---------------------------------------------------------------------------

// Returns false if it is not a command of the recycler

bool NoteValidator::recycler(void)
{
  if ( rx[3] < 0x13 || rx[3] > 0x24 )
    return false;
  if ( recycler_names[rx[3] - 0x13] ) {
    log(recycler_names[rx[3] - 0x13]);
  }
  switch ( rx[3] ) {

    case 0x18:
      data[0] = recycler_variables[0];
      data[1] = recycler_variables[1];
      Reply(0, 2, data);
      break;

    case 0x19:
    case 0x1a:
      recycler_variables[0] = rx[4];
      recycler_variables[1] = rx[5];
      Reply(0, 0);
      break;

    case 0x1b:
      log1("RC Enable Payout %02x", rx[4]);
      payout_enabled = rx[4] == 0xa5;
      Reply(0, 0);
      break;

    case 0x1d:
      memset(data, 0, 7);
      data[0] = 0x80;
      Reply(0, 7, data);
      break;

    case 0x24:
      data[0] = 0;
      data[1] = 0x1e;
      data[2] = 0;
      Reply(0, 2, data);
      break;

    default:
      Reply(0, 0);
      break;
  }
  return true;
}
//---------------------------------------------------------------------------

void NoteValidator::Message(void)
{
  const note_set *set = &note_sets[country];
  bool            known;
  Byte            nbr;
  int             value;

  if ( rx[3] < 0x25 ) {
    if ( type < NV11 ) {
      log("RC Command Ignored");
      return;
    }
    if ( recycler() )
      return;
  }

  switch ( rx[3] ) {

    case 0x6c:
      log1("Read Encrypted Monetary ID %d", rx[4]);
      encrypted_id();
      break;

    case 0x70:
      log("Read Encrypted Bill Events");
      if ( encryption[5] != 0xff ) {
        challenge[0] = rx[4];
        ReplyEncryptedEvents();
      }
      break;

    case 0x91:
      log("Request currency revision");
      memcpy(data, "001", 3);
      Reply(0, 3, data);
      break;

    case 0x98:
      data[0] = mode;
      log1("Request bill operating mode %02x", mode);
      Reply(0, 1, data);
      break;

    case 0x99:
      mode = rx[4];
      log1("Modify bill operating mode %02x", mode);
      Reply(0, 0);
      break;

    case 0x9a:
      route_note();
      break;

    case 0x9b:
      known = rx[4] == set->country[0] && rx[5] == set->country[1];
      value = known ? ( 1 << set->count ) - 1 : 0;
      data[0] = value;
      data[1] = value >> 8;
      if ( DataWindow->Filter & LOG_CCTALK )
        DataWindow->AddMessage(0xd0, "Request bill position %c%c", rx[4], rx[5]);
      Reply(0, 2, data);
      break;

    case 0x9c:
      known = rx[4] == set->country[0] && rx[5] == set->country[1];
      data[0] = known ? set->scaling : 0;
      data[1] = known ? set->scaling >> 8 : 0;
      data[2] = known ? set->decimals : 0;
      if ( DataWindow->Filter & LOG_CCTALK )
        DataWindow->AddMessage(0xd0, "Request country scaling factor %c%c", rx[4], rx[5]);
      Reply(0, 3, data);
      break;

    case 0x9d:		// v20.1 crashes on the first note after the last
      nbr = rx[4] - 1;
      log1("Request bill id %d", nbr + 1);
      Reply(0, nbr < set->count ? set->id[nbr] : ".......");
      break;

    case 0x9f:
      log("Read Buffered bill events");
      ReplyEvents();
      break;

    case 0xe3:
      data[0] = master_inhibit;
      log1("Request master inhibit status %04x", master_inhibit);
      Reply(0, 1, data);
      break;

    case 0xe4:
      master_inhibit = rx[4];
      inhibits_changed();
      log1("Modify master inhibit status %02x", master_inhibit);
      Reply(0, 0);
      if ( master_inhibit == 0 )
        events.add(0, 0);
      break;

    case 0xe6:
      data[0] = inhibit;
      data[1] = inhibit >> 8;
      log1("Request inhibit status %04x", inhibit);
      Reply(0, 2, data);
      break;

    case 0xe7:
      inhibit = rx[4] + rx[5] * 256;
      inhibits_changed();
      log1("Modify inhibit status %04x", inhibit);
      Reply(0, 0);
      break;

    case 0xf9: {	// v20.1 wants to send 3, 2 but Reply overwrites it
      static const Byte interval[2] = { 1, 2 };

      log("Request Polling Interval");
      Reply(0, 2, interval);
      break;
    }

    default:
      DataWindow->AddMessage(0xb0, "Validator unrecognised command %d(%02x) len %d",
                             rx[3], rx[3], rx_count);
      break;
  }
}
// 41421c
//---------------------------------------------------------------------------

void NoteValidator::Insert(Byte Anote)
{
  int bit = 1 << ( Anote - 1 );

  ready = false;
  if ( !note_present && master_inhibit && ( inhibit & bit ) ) {
    event_high = HasEscrow();
    event_low = Anote;
    note = Anote;
    event_pending = true;
    event_devices |= mask;
    note_present = true;
    if ( HasEscrow() ) {
      escrow_timer = byte_timeout * 600;
      set_busy(4);
    }
  } else if ( !EffectEnabled(HopperSounds, NOTE_SOUND) ||
              !Effects->PlayEffect(0x1e, RETURN_TAG, EffectDone) )
    ready = true;
}
// 415254
//---------------------------------------------------------------------------

void __fastcall NoteValidator::EffectDone(int tag)
{
  stacking = false;
  if ( tag != RETURN_TAG )
    events.add(10, 0);
  ready = true;
  note_present = false;
}
// 415344
//---------------------------------------------------------------------------

void NoteValidator::LoadKeys(void)
{
  memcpy(bnv_key, ccTalkSettings.note_bnv, sizeof(bnv_key));
  memcpy(des_key, ccTalkSettings.note_des, sizeof(des_key));
  des.set_key(des_key);
}
// 415378
//---------------------------------------------------------------------------

bool NoteValidator::HasEscrow(void)
{
  return ( mode & 2 ) != 0;
}
// 4153b8
//---------------------------------------------------------------------------
