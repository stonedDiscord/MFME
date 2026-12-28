//---------------------------------------------------------------------------
//	acereels.cpp
//
//	Reel controller of the ACE Space system
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "acereels.h"
#include "Diag.h"
#include "shared.h"

#define DRIVE_HOME 0
#define DRIVE_RUN  1
#define DRIVE_FEW  2			// a single symbol, or half steps

static const int few_time[4] = { 36000, 51000, 39000, 51000 };	// a47984
static const Byte coils[8] = { 0x01, 0x03, 0x02, 0x06, 0x04, 0x0c, 0x08, 0x09 };	// a47994
// Speeding up, followed by slowing down. A move of a few steps begins in the
// second half and may continue into the first one, as in v20.1.
static const int ramp[10] = {									// a4799c
  57000, 48000, 36000, 45000, 24000,
  48000, 48000, 48000, 48000, 57000
};
#define SPEED_UP  5
static const int few_forward[4]  = {  2, -1,  1,  1 };			// a479c4
static const int few_backward[4] = { -2,  1, -1, -1 };			// a479d4
static const Byte home_coils[7] = { 0x01, 0x02, 0x04, 0x08, 0x03, 0x06, 0x0c };	// a479e8
//---------------------------------------------------------------------------

ace_reels::ace_reels(reels *ptr)
{
  // v20.1 leaves the number of symbols undefined until the program sets it
  for ( int i = 0; i < ACE_REELS; i++ ) {
    drive[i].step_size = 0;
    drive[i].symbols = 0;
  }
  reel_ptr = ptr;
  reset();
}
// 40a960
//---------------------------------------------------------------------------

// The high nibble of data is valid. The low nibble of a byte comes first.
// The first nibble holds the length of the message, the last byte its sum.

void ace_reels::write(Byte data, int now)
{
  if ( count & 1 ) {
    *ptr = (Byte)((*ptr & 0x0f) | (data & 0xf0));
    if ( --length == 0 ) {
      if ( checksum == 0 )
        checksum = 0xff;
    }
    else
      checksum += *ptr;
    ptr++;
  }
  else {
    *ptr = (Byte)(data >> 4);
    if ( count == 0 ) {
      length = (Byte)(((data >> 4) + 2) & 0x0f);
      checksum = 0;
    }
  }
  count++;
  if ( length == 0 ) {
    ready = false;
    count >>= 1;
    if ( (count ? msg[count - 1] : count) == checksum )
      execute(now);
    else {
      sprintf(buffer, "Bad Reel Checksum");
      DataWindow->AddMessage(buffer, 0xb0);
    }
  }
}
// 40a998
//---------------------------------------------------------------------------

void ace_reels::execute(int now)
{
  Byte cmd = msg[0];
  Byte turn;
  int i, steps;
  const Byte *data = msg + 1;
  drive_t *d = drive;

  reply[0] = checksum;
  reply[1] = (Byte)((cmd & 0xf0) + 1);
  reply[2] = 0;
  reply[3] = reply[1];
  reply_ptr = reply;
  reply_length = 8;

  switch ( cmd >> 4 ) {
    case 0x01 :								// move
      time = now;
      for ( i = 0; i < ACE_REELS; i++, data += 2 ) {
        steps = ((data[0] & 0x7f) << 8) + data[1];
        if ( steps )
          move((Byte)i, steps * 2, 9064, (data[0] & 0x80) ? -1 : 1);
      }
      unk40 = 0;
      break;
    case 0x02 :								// type of the reels
      drive[0].symbols = 16;
      drive[1].symbols = 16;
      drive[2].symbols = 16;
      drive[3].symbols = data[0] == 0x62 ? 12 : 16;
      break;
    case 0x04 :								// positions
      for ( i = 0; i < ACE_REELS; i++ )
        reply[2 + i] = (Byte)(reel_ptr->reel[i].pos ? reel_ptr->reel[i].pos >> 1 : 0x30);
      reply_length = 14;
      break;
    case 0x07 :
      break;
    case 0x08 :								// move to a position
      time = now;
      for ( i = 0; i < ACE_REELS; i++, d++, data += 2 ) {
        steps = ((((data[0] & 0x0f) << 8) + data[1]) * 2) % 96;
        if ( d->symbols )					// v20.1 divides by zero
          d->offset = steps % (96 / d->symbols);
        if ( data[0] & 0x80 )
          move((Byte)i, (reel_ptr->reel[i].pos - steps + 96) % 96, 36000, -1);
        else
          move((Byte)i, (96 - reel_ptr->reel[i].pos + steps) % 96, 36000, 1);
      }
      break;
    case 0x09 :								// moving reels
      for ( i = 0; i < ACE_REELS; i++, d++ )
        if ( d->steps )
          reply[2] |= (Byte)(1 << i);
      break;
    case 0x0c :								// stop at the next symbol
      turn = (Byte)(data[1] * 2);
      for ( i = 0; i < ACE_REELS; i++, d++ )
        if ( (data[0] & (1 << i)) && turn ) {	// v20.1 divides by zero
          d->steps = (turn - (reel_ptr->reel[i].pos - d->offset + 96) % 96 % turn) % turn;
          if ( d->steps == 0 )
            d->timer = 0;
        }
      break;
    case 0x0f :
      switch ( data[0] ) {
        case 0 :
          reply[2] = 0x10;
          break;
        case 1 :
          break;
        case 2 :
          find_home();
          time = now;
          break;
        case 7 :
          for ( i = 0; i < ACE_REELS; i++, d++ )
            d->step_size = data[1] ? 1 : 2;
          break;
        default :
          sprintf(buffer, "Unknown command %02x %02x", cmd, data[0]);
          DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    default :
      sprintf(buffer, "Unknown reel command %02x", cmd >> 4);
      DataWindow->AddMessage(buffer, 0xb0);
  }

  reply[1] = (Byte)((cmd & 0xf0) + ((reply_length - 6) >> 1));
  checksum = 0;
  for ( i = 1; i < (reply_length - 2) / 2; i++ )
    checksum += reply[i];
  reply[i] = checksum;
}
//---------------------------------------------------------------------------

void ace_reels::reset(void)
{
  ready = false;
  reply_length = 0;
  count = 0;
  unk3c = 15000;
  unk40 = 0;
  active = 0;
  for ( int i = 0; i < ACE_REELS; i++ ) {
    drive[i].steps = 0;
    drive[i].direction = 0;
    drive[i].timer = 0;
    drive[i].unk0c = false;
    drive[i].mode = DRIVE_HOME;
    drive[i].phase = 0;
    drive[i].offset = 0;
  }
}
// 40ae1c
//---------------------------------------------------------------------------

void ace_reels::select(void)
{
  ready = true;
  count = 0;
  ptr = msg;
  length = 0;
}
// 40ae68
//---------------------------------------------------------------------------

Byte ace_reels::read(void)
{
  Byte value = 0;

  if ( reply_length ) {
    if ( reply_length & 1 )
      value = (Byte)(*reply_ptr++ & 0xf0);
    else
      value = (Byte)(*reply_ptr << 4);
    reply_length--;
  }
  return value;
}
// 40ae7c
//---------------------------------------------------------------------------

// Returns true when a reel has moved

bool ace_reels::update(int cycles)
{
  bool changed = false;
  drive_t *d = drive;
  int i, step, half;

  for ( i = 0; i < ACE_REELS; i++, d++ ) {
    if ( d->timer == 0 )
      continue;
    d->timer -= cycles;
    if ( d->timer > 0 )
      continue;
    d->timer = 0;
    half = reel_ptr->reel[i].pos & 7;
    switch ( d->mode ) {
      case DRIVE_HOME :
        reel_ptr->write_nibble(home_coils[d->phase++], (Byte)i);
        if ( d->phase < 7 )
          d->timer = 321000;
        else
          d->steps = 0;
        changed = true;
        break;
      case DRIVE_RUN :
        if ( d->steps > 0 ) {
          step = d->steps >= 2 ? d->step_size : 1;
          reel_ptr->write_nibble(coils[(d->direction == 1 ? half + step : half - step) & 7], (Byte)i);
          d->steps -= step;
        }
        if ( d->steps > 6 ) {
          if ( d->phase < 0 )				// v20.1 reads outside of the table
            d->phase = 0;
          d->timer = ramp[d->phase];
          if ( d->phase < 4 )
            d->phase++;
        }
        else if ( d->steps > 0 ) {
          if ( d->phase < -SPEED_UP )		// the same
            d->phase = -SPEED_UP;
          d->timer = ramp[SPEED_UP + d->phase--];
        }
        changed = true;
        break;
      case DRIVE_FEW :
        step = (d->direction > 0 ? few_forward : few_backward)[d->phase];
        reel_ptr->write_nibble(coils[(half + step) & 7], (Byte)i);
        d->timer = few_time[d->phase];
        if ( d->phase > 0 )
          d->steps--;
        if ( d->phase < 3 )
          d->phase++;
        else
          d->phase--;
        if ( d->steps == 1 )
          d->timer = 120000;
        else if ( d->steps == 0 )
          d->timer = 0;
        changed = true;
        break;
    }
    if ( d->timer == 0 )
      active &= ~(1 << i);
  }
  return changed;
}
// 40aea8
//---------------------------------------------------------------------------

void ace_reels::find_home(void)
{
  for ( int i = 0; i < ACE_REELS; i++ ) {
    drive[i].timer = 27000;
    drive[i].steps = 7;
    drive[i].phase = 0;
    drive[i].mode = DRIVE_HOME;
  }
  active = 0x0f;
}
// 40b0b0
//---------------------------------------------------------------------------

void ace_reels::move(Byte nbr, int steps, int delay, int direction)
{
  drive_t *d = &drive[nbr];

  d->steps = steps;
  d->direction = direction;
  if ( steps == 8 || steps == 6 || d->step_size == 1 )
    d->mode = DRIVE_FEW;
  else
    d->mode = DRIVE_RUN;
  d->timer = delay;
  active |= 1 << nbr;
  d->phase = 0;
}
// 40b0e0
//---------------------------------------------------------------------------
