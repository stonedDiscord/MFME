//
//
//	reels.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include <vcl.h>
#pragma hdrstop

#include <stdio.h>

#include "reels.h"
#include "systembase.h"
#include "shared.h"
#include "sample.h"
#include "diag.h"

//---------------------------------------------------------------------------
// Half steps to move for the present phase and the coils that are energised
static const int steps[8][16] = {
  {  0,  0,  2,  1,  0,  0,  3,  0, -2, -1,  0,  0, -3,  0,  0,  0 },
  {  0, -1,  1,  0,  3,  0,  2,  0, -3, -2,  0,  0,  0,  0,  0,  0 },
  {  0, -2,  0, -1,  2,  0,  1,  0,  0, -3,  0,  0,  3,  0,  0,  0 },
  {  0, -3, -1, -2,  1,  0,  0,  0,  3,  0,  0,  0,  2,  0,  0,  0 },
  {  0,  0, -2, -3,  0,  0, -1,  0,  2,  3,  0,  0,  1,  0,  0,  0 },
  {  0,  3, -3,  0, -1,  0, -2,  0,  1,  2,  0,  0,  0,  0,  0,  0 },
  {  0,  2,  0,  3, -2,  0, -3,  0,  0,  1,  0,  0, -1,  0,  0,  0 },
  {  0,  1,  3,  2, -3,  0,  0,  0, -1,  0,  0,  0, -2,  0,  0,  0 }
};
// ae5ab8
// Coil orders
static const int swapped[16]  = { 0, 1, 4, 5, 2, 3, 6, 7, 8, 9, 12, 13, 10, 11, 14, 15 };	// ae5cb8
static const int reversed[16] = { 0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15 };	// ae5cf8
// Two bit drives
static const int coils_a[4] = { 3, 9, 6, 12 };		// ae5d38
static const int coils_b[4] = { 12, 6, 9, 3 };		// ae5d48
static const int coils_c[4] = { 6, 3, 12, 9 };		// ae5d58
// Optic tabs of a 200 step reel, 0 = tab
static const Byte tabs[200] = {
  1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1,
  1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
  0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0,
  1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1,
  1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0,
  0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1,
  1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0,
  0, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1
};
// ae5d74
// Optic marks of a 400 step reel, bit 0 stops, bit 1 index
static Byte marks[400];		// ba0b6c

//---------------------------------------------------------------------------
static unsigned int shown_pos(const reel_t *ptr)
{
  return (ptr->steps + ptr->offset - ptr->pos + ptr->steps) % ptr->steps;
}
//---------------------------------------------------------------------------
reels::reels()
{
int i, j, pos;

  parent = NULL;
  profile = NULL;
  for ( i = 0; i < NBR_REELS; i++ ) {
    reel[i].steps = 96;
    reel[i].opto_invert = false;
    reel[i].unk08 = 0;
    reel[i].pos = 0;
    reel[i].phase = 0;
    reel[i].locked = false;
    reel[i].nbr = i;
    reel[i].mask = 1 << i;
  }
  unk4f0 = 0;
  memset(marks, 0, sizeof(marks));
  pos = 0;
  for ( i = -7; i < 7; i++ )
    marks[(i + pos + 400) % 400] |= 2;
  for ( j = 0; j < 8; j++ ) {
    for ( i = -5; i < 6; i++ )
      marks[(i + pos + 400) % 400] |= 1;
    pos += 17;
    for ( i = -5; i < 6; i++ )
      marks[(i + pos + 400) % 400] |= 1;
    pos += 17;
    for ( i = -5; i < 6; i++ )
      marks[(i + pos + 400) % 400] |= 1;
    pos += 16;
  }
  profile = NULL;
  reset();
}
// 61b668
//---------------------------------------------------------------------------
void reels::reset(void)
{
int i;
reel_t *ptr = reel;

  for ( i = 0; i < NBR_REELS; i++, ptr++ ) {
    ptr->unk4a = 0;
    ptr->step_timer = 0;
    ptr->opto_invert = false;
    ptr->steps_left = 0;
    ptr->accelerate = 1;
    ptr->speed = 0;
    ptr->unk14 = 1;
    ptr->enabled = 0;
    ptr->old = 0;
    ptr->stopped = true;
    ptr->unk4e = 0;
    ptr->moving = false;
    ptr->bounce_timer = 0;
    ptr->bounce_pos = 0;
    ptr->step_count = 0;
    ptr->bounce_ptr = NULL;
    ptr->bounce_type = 0;
    ptr->type = 0;
    ptr->parity = -1;
  }
  optos = 0;
  not_optos = 0xff;
  opto_mask = 0xff;
  mux = 0;
  started = 0;
  finished = 0;
  active = 0;
  queue_in = 0;
  queue_out = 0;
}
// 61b7ac
//---------------------------------------------------------------------------
void reels::set_profile(const reel_profile *ptr)
{
  profile = ptr;
}
// 61b858
//---------------------------------------------------------------------------
// Finds the reels that have stopped, bounces them and plays their sounds
bool reels::update(void)
{
bool changed = false;
int now = parent->process->cycles;
int bits = active;
int i, next;
reel_t *ptr;
change *entry;

  for ( i = 0; bits && i < NBR_REELS; i++, bits >>= 2 ) {
    if ( !(bits & 3) )
      continue;
    ptr = &reel[i];
    if ( ptr->moving ) {
      if ( profile && ReelBounce ) {
        if ( now - ptr->time > profile->settle[ptr->type] ) {
          ptr->moving = false;
          active &= ~(1 << (i * 2));
          finished |= ptr->mask;
          if ( ptr->bounce_type && ptr->bounce_type <= profile->nbr &&
               ptr->step_count > profile->min_steps ) {
            ptr->bounce_pos = 0;
            ptr->bounce_timer = 1;
            active |= 1 << (i * 2 + 1);
            ptr->bounce_ptr = &profile->bounce[ptr->bounce_type - 1];
          }
        }
      } else if ( now - ptr->time > 50000 ) {
        ptr->moving = false;
        active &= ~(1 << (i * 2));
        finished |= ptr->mask;
      }
    }
    if ( ptr->bounce_timer && --ptr->bounce_timer == 0 ) {
      if ( ptr->bounce_pos < ptr->bounce_ptr->count ) {
        ptr->bounce = ptr->last_direction * ptr->bounce_ptr->amount[ptr->bounce_pos];
        ptr->bounce_timer = ptr->bounce_ptr->time[ptr->bounce_pos];
        ptr->bounce_pos++;
        changed = true;
        next = queue_in + 1;
        entry = &queue[queue_in];
        entry->nbr = ptr->nbr;
        entry->is_bounce = true;
        entry->bounce = ptr->bounce;
        if ( next >= REEL_QUEUE )
          next = 0;
        queue_in = next;
        if ( queue_in == queue_out ) {
          sprintf(buffer, "Reel Queue Full!");
          DataWindow->AddMessage(buffer, 0xb0);
        }
      }
      if ( ptr->bounce_timer )
        active |= 1 << (i * 2 + 1);
      else
        active &= ~(1 << (i * 2 + 1));
    }
  }
  if ( started ) {
    if ( EffectEnabled(ReelSounds, 1) ) {
      i = 0x20;
      for ( started &= opto_mask; started; started >>= 1, i++ )
        if ( started & 1 )
          Effects->StartEffect(0x15, i);
    }
  } else if ( finished ) {
    i = 0x20;
    for ( finished &= opto_mask; finished; finished >>= 1, i++ )
      if ( finished & 1 )
        Effects->StopEffect(i);
  }
  return changed;
}
// 61b860
//---------------------------------------------------------------------------
// Four reels with two bits each, first reel in the top bits
bool reels::write(Byte x)
{
bool changed = false;
int i;

  for ( i = 0; i < 4; i++ ) {
    changed |= coils(coils_c[x >> 6], &reel[i]);
    x <<= 2;
  }
  return changed;
}
// 61bb18
//---------------------------------------------------------------------------
// Ignores a pattern that is the same as the last one, or the inverse of it
bool reels::coils(Byte x, reel_t *ptr)
{
bool changed = false;
int diff = (ptr->old ^ x) & 0x0f;

  if ( x && diff != 0 && diff != 0x0f ) {
    changed = state(x, ptr);
    ptr->old = x;
  }
  return changed;
}
// 61bb5c
//---------------------------------------------------------------------------
bool reels::write_nibble(Byte x, Byte nbr)
{
  return coils(x & 0x0f, &reel[nbr]);
}
// 61bb90
//---------------------------------------------------------------------------
bool reels::write_swapped(Byte x, Byte nbr)
{
  if ( reel[nbr].type == 3 )
    return state_type3(x & 0x0f, &reel[nbr]);
  return coils(swapped[x & 0x0f], &reel[nbr]);
}
// 61bbb0
//---------------------------------------------------------------------------
bool reels::write_reversed(Byte x, Byte nbr)
{
  return coils(reversed[x & 0x0f], &reel[nbr]);
}
// 61bbf0
//---------------------------------------------------------------------------
bool reels::write_swapped2(Byte x, Byte nbr)
{
bool changed;

  changed = write_swapped(x, nbr);
  if ( reel[nbr + 1].type == 3 )
    changed |= state_type3(x >> 4, &reel[nbr + 1]);
  else
    changed |= coils(swapped[x >> 4], &reel[nbr + 1]);
  return changed;
}
// 61bc20
//---------------------------------------------------------------------------
bool reels::write_pair(Byte x, Byte nbr)
{
bool changed;

  changed = coils(x & 0x0f, &reel[nbr]);
  changed |= coils(x >> 4, &reel[nbr + 1]);
  return changed;
}
// 61bcb0
//---------------------------------------------------------------------------
bool reels::write_reversed2(Byte x, Byte nbr)
{
bool changed;

  changed = coils(reversed[x & 0x0f], &reel[nbr]);
  changed |= coils(reversed[x >> 4], &reel[nbr + 1]);
  return changed;
}
// 61bcf8
//---------------------------------------------------------------------------
bool reels::write_pair_high(Byte x, Byte nbr)
{
bool changed;

  changed = coils(x >> 4, &reel[nbr]);
  changed |= coils(x & 0x0f, &reel[nbr + 1]);
  return changed;
}
// 61bd50
//---------------------------------------------------------------------------
bool reels::write_swapped2_high(Byte x, Byte nbr)
{
bool changed;

  changed = coils(swapped[x >> 4], &reel[nbr]);
  changed |= coils(swapped[x & 0x0f], &reel[nbr + 1]);
  return changed;
}
// 61bd98
//---------------------------------------------------------------------------
bool reels::write_swapped4(Word x)
{
bool changed = false;
int i;

  for ( i = 0; i < 4; i++, x >>= 4 )
    changed |= coils(swapped[x & 0x0f], &reel[i]);
  return changed;
}
// 61bdf0
//---------------------------------------------------------------------------
bool reels::write_swapped8(unsigned int x)
{
bool changed = false;
int i;

  for ( i = 0; i < 8; i++, x >>= 4 )
    changed |= coils(swapped[x & 0x0f], &reel[i]);
  return changed;
}
// 61be34
//---------------------------------------------------------------------------
bool reels::write_reversed4(Word x)
{
bool changed = false;
int i;

  for ( i = 0; i < 4; i++, x >>= 4 )
    changed |= coils(reversed[x & 0x0f], &reel[i]);
  return changed;
}
// 61be74
//---------------------------------------------------------------------------
// Four reels with two bits each, first reel in the bottom bits
bool reels::write_2bit(Byte x)
{
bool changed = false;
int i;

  for ( i = 0; i < 4; i++, x >>= 2 )
    changed |= coils(coils_a[x & 3], &reel[i]);
  return changed;
}
// 61beb8
//---------------------------------------------------------------------------
bool reels::write_2bit_pair(Byte x, Byte nbr)
{
bool changed;

  changed = coils(coils_b[x & 3], &reel[nbr]);
  changed |= coils(coils_b[(x >> 4) & 3], &reel[nbr + 1]);
  return changed;
}
// 61befc
//---------------------------------------------------------------------------
bool reels::write_2bit4(Word x, Byte nbr)
{
bool changed = false;
int i;

  for ( i = 0; i < 4; i++, x >>= 4 )
    changed |= coils(coils_b[x & 3], &reel[nbr + i]);
  return changed;
}
// 61bf58
//---------------------------------------------------------------------------
// Every reel shares opto 3
void reels::check_opto(Byte nbr)
{
  update_opto(&reel[nbr], 3);
}
// 61bfa8
//---------------------------------------------------------------------------
bool reels::state(Byte x, reel_t *ptr)
{
int step = steps[ptr->phase][x];
int direction;

  if ( step == 0 )
    return false;
  if ( !ptr->moving ) {
    ptr->moving = true;
    active |= 1 << (ptr->nbr * 2);
    ptr->step_count = 0;
  } else if ( ++ptr->step_count == 3 )
    started |= ptr->mask;
  direction = step > 0 ? -1 : 1;
  ptr->pos = (ptr->pos + step + ptr->steps) % ptr->steps;
  ptr->phase = ptr->pos & 7;
  ptr->reelpos = shown_pos(ptr);
  if ( Reel_Type == 0 )
    update_opto(ptr, ptr->nbr);
  if ( !ReelSmoothing || direction == ptr->last_direction || ptr->step_count == 0 )
    post(ptr);
  ptr->last_direction = direction;
  ptr->time = parent->process->cycles;
  return true;
}
// 61bfcc
//---------------------------------------------------------------------------
void reels::set_position(int nbr, int pos)
{
reel_t *ptr = &reel[nbr];

  if ( pos >= 0 ) {
    ptr->pos = pos;
    ptr->phase = pos & 7;
    ptr->reelpos = shown_pos(ptr);
  }
  if ( Reel_Type == 0 )
    update_opto(ptr, nbr);
}
// 61c0b4
//---------------------------------------------------------------------------
void reels::update_opto(reel_t *ptr, Byte bit)
{
unsigned int mask = 1 << bit;
bool on;

  if ( ptr->opto_start == ptr->opto_end )
    return;
  if ( ptr->opto_start < ptr->opto_end )
    on = ptr->pos > ptr->opto_start && ptr->pos < ptr->opto_end;
  else
    on = ptr->pos < ptr->opto_end || ptr->pos > ptr->opto_start;
  if ( on != ptr->opto_invert )
    optos |= mask;
  else
    optos &= ~mask;
  optos &= opto_mask;
  not_optos = ~optos;
}
// 61c108
//---------------------------------------------------------------------------
// Low bits step the reels, bit 4 upwards the direction of each
bool reels::step(Byte x, Byte nbr)
{
bool changed = false;
int size = 2 - SYS1Stepper;
int bit, move;
reel_t *ptr = &reel[nbr];

  optos = 0;
  for ( bit = 1; bit <= 8; bit <<= 1, x >>= 1, ptr++ ) {
    if ( x & 1 ) {
      if ( ptr->type == 3 )
        size = 1;
      move = size - ((x & 0x10) >> (4 - size));
      ptr->last_direction = move > 0 ? -1 : 1;
      ptr->pos = (ptr->pos + move + ptr->steps) % ptr->steps & ~(size - 1);
      ptr->reelpos = shown_pos(ptr);
      ptr->time = parent->process->cycles;
      changed = true;
      post(ptr);
      if ( !ptr->moving ) {
        ptr->moving = true;
        active |= 1 << (ptr->nbr * 2);
        ptr->step_count = 0;
      } else if ( ++ptr->step_count == 3 )
        started |= ptr->mask;
    }
    if ( ptr->pos == (ptr->type == 3 ? 2 : 0) )
      optos |= bit;
  }
  optos <<= nbr;
  return changed;
}
// 61c18c
//---------------------------------------------------------------------------
// Five reels, each moves when its bit falls
bool reels::step_mask(Byte x, int size)
{
bool changed = false;
int i;
reel_t *ptr = reel;

  optos = 0;
  for ( i = 0; i < 5; i++, ptr++ ) {
    if ( (ptr->old ^ x) & ~x & ptr->mask ) {
      ptr->pos = (ptr->pos + size + ptr->steps) % ptr->steps;
      ptr->reelpos = shown_pos(ptr);
      changed = true;
      post(ptr);
    }
    if ( !tabs[ptr->pos >> 1] )
      optos |= ptr->mask;
    ptr->old = x;
  }
  return changed;
}
// 61c2c0
//---------------------------------------------------------------------------
bool reels::write_tabs(Byte x, reel_t *ptr)
{
bool changed;

  changed = coils(swapped[x], ptr);
  optos &= ~ptr->mask;
  if ( !tabs[199 - (ptr->pos >> 1)] )
    optos |= ptr->mask;
  return changed;
}
// 61c350
//---------------------------------------------------------------------------
// Reels that run from stop to stop once started, with two optos each
bool reels::run(unsigned int start, int reverse)
{
bool changed = false;
int i;
int direction = reverse ? -1 : 1;
unsigned int size;
unsigned int index = 1, stop = 2;
reel_t *ptr = reel;

  for ( i = 0; i < 4; i++, ptr++ ) {
    if ( start & ptr->mask )
      ptr->stopped = false;
    if ( !ptr->stopped ) {
      size = ptr->steps / ptr->stops;
      ptr->pos = (ptr->pos + direction + ptr->steps) % ptr->steps;
      ptr->reelpos = shown_pos(ptr);
      if ( ptr->pos % size == 0 )
        ptr->stopped = true;
      if ( ptr->pos % size - 4 < 3 ) {
        optos |= stop;
        if ( 6 - (ptr->steps - ptr->pos) < 3 )
          optos |= index;
      } else
        optos &= ~(index | stop);
      changed = true;
      if ( !(ptr->reelpos & 1) )
        post(ptr);
    }
    stop <<= 2;
    index <<= 2;
  }
  return changed;
}
// 61c390
//---------------------------------------------------------------------------
// Bit 0 step, bits 1 and 2 the reel. Reels have a direction and a half step line
bool reels::step_one(Byte x, Byte lines)
{
int move;
unsigned int mark;
Byte index;
reel_t *ptr;

  if ( !(x & 1) )
    return false;
  ptr = &reel[(x >> 1) & 3];
  index = ptr->mask << 4;
  if ( (index & lines) || (ptr->pos & 1) )
    move = -1;
  else
    move = -2;
  if ( lines & ptr->mask )
    move = -move;
  ptr->pos = (ptr->pos + move + ptr->steps) % ptr->steps;
  ptr->reelpos = shown_pos(ptr);
  mark = (ptr->steps - ptr->pos) % ptr->steps;
  if ( marks[mark] & 2 )
    optos &= ~index;
  else
    optos |= index;
  if ( marks[mark] & 1 )
    optos &= ~ptr->mask;
  else
    optos |= ptr->mask;
  if ( !(ptr->pos & 1) )
    post(ptr);
  return true;
}
// 61c49c
//---------------------------------------------------------------------------
bool reels::advance(reel_t *ptr)
{
  if ( ++ptr->reelpos >= ptr->steps )
    ptr->reelpos = 0;
  ptr->pos = (ptr->steps - ptr->reelpos) % ptr->steps;
  post(ptr);
  if ( ((ptr->reelpos / 12) & 1) && (ptr->reelpos < 0x56 || ptr->reelpos > 0x5a) )
    optos |= ptr->mask;
  else
    optos &= ~ptr->mask;
  return true;
}
// 61c56c
//---------------------------------------------------------------------------
void reels::show_position(Byte nbr, int pos)
{
reel_t *ptr = &reel[nbr];

  if ( ptr->locked )
    return;
  ptr->pos = (ptr->steps - pos) % ptr->steps;
  ptr->reelpos = shown_pos(ptr);
  if ( ptr->pos % 3 == 0 )
    post(ptr);
}
// 61c5cc
//---------------------------------------------------------------------------
bool reels::run_mask(int start, int direction)
{
bool changed = false;
int i;
unsigned int size;
reel_t *ptr = reel;

  start >>= 1;
  for ( i = 0; i < 3; i++, ptr++ ) {
    if ( ptr->mask & start ) {
      if ( ptr->stopped )
        ptr->direction = direction;
      ptr->stopped = false;
    }
    if ( !ptr->stopped ) {
      size = ptr->steps / ptr->stops;
      ptr->pos = (ptr->pos + ptr->direction + ptr->steps) % ptr->steps;
      ptr->reelpos = shown_pos(ptr);
      if ( ptr->pos % size == 0 )
        ptr->stopped = true;
      post(ptr);
      changed = true;
    }
  }
  return changed;
}
// 61c62c
//---------------------------------------------------------------------------
// Moves one step each time the coils alternate between 6 and 9
bool reels::state_type3(Byte x, reel_t *ptr)
{
bool changed = false;

  if ( x != ptr->old && (x == 6 || x == 9) && ((x ^ ptr->pos) & 1) ) {
    ptr->pos = (ptr->pos + ptr->steps + 1) % ptr->steps;
    ptr->reelpos = (ptr->steps - ptr->pos + ptr->steps) % ptr->steps;
    post(ptr);
    changed = true;
  }
  ptr->old = x;
  if ( ptr->pos == 0 )
    optos |= ptr->mask;
  else
    optos &= ~ptr->mask;
  return changed;
}
// 61c6c0
//---------------------------------------------------------------------------
void reels::post(reel_t *ptr)
{
change *entry = &queue[queue_in];

  entry->nbr = ptr->nbr;
  entry->pos = ptr->reelpos;
  entry->is_bounce = false;
  if ( ++queue_in >= REEL_QUEUE )
    queue_in = 0;
  if ( queue_out == queue_in ) {
    sprintf(buffer, "Reel Queue Full!");
    DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 61c73c
//---------------------------------------------------------------------------
