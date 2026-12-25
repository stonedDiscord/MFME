//
//
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define NO_REEL_DEBUG

#ifdef REEL_DEBUG
#include "diag.h"
#include "systembase.h"
#else
#include "typedefs.h"
#endif
#include "JPMReels.h"


static const int newjpm[8][16] = {
  { 0,  0,  4,  0,  2,  1,  3,  0, -2, -1, -3,  0,  0,  0,  0,  0 },
  { 0, -1,  3,  0,  1,  0,  2,  0, -3, -2,  4,  0,  0,  0,  0,  0 },
  { 0, -2,  2,  0,  0, -1,  1,  0,  4, -3,  3,  0,  0,  0,  0,  0 },
  { 0, -3,  1,  0, -1, -2,  0,  0,  3,  4,  2,  0,  0,  0,  0,  0 },
  { 0,  4,  0,  0, -2, -3, -1,  0,  2,  3,  1,  0,  0,  0,  0,  0 },
  { 0,  3, -1,  0, -3, -4, -2,  0,  1,  2,  0,  0,  0,  0,  0,  0 },
  { 0,  2, -2,  0,  4,  3, -3,  0,  0,  1, -1,  0,  0,  0,  0,  0 },
  { 0,  1, -3,  0,  3,  2, -4,  0, -1,  0, -2,  0,  0,  0,  0,  0 },
};

static const Byte flip03[16] = {
  0, 8, 2, 10, 4, 12, 6, 14, 1, 9, 3, 11, 5, 13, 7
};

jpmreels::jpmreels()
{
rstruct *reel = &reels[0];
int count;

  for ( count = 0; count < 6; count++ ) {
    reel->steps = 96;
    reel->offset = 0;
    reel->inverted = false;
    reel->flag = 0;
//  steps[count] = 96;
//  offset[count] = 0;
//  inverted[count] = false;
//  flag[count] = 0;
    reel++;
  }
  reset();
}

void jpmreels::reset()
{
int count;
rstruct *reel = &reels[0];

  for ( count = 0; count < 6; count++ ) {
    reel->pos = 0;
    changed[count] = false;
    reel->inverted = false;
    reel->steps_remaining = 0;
    reel->present = false;
    reel->pat = 0;
    reel++;
  }
  scaler = 0;
  speed = 0;
  optos = 0x00;
}

void jpmreels::clear()
{
int count;

  for ( count = 0; count < 6; count++ ) {
    reels[count].pat = 0;
  }
}

void jpmreels::write(Byte x, Byte nbr)
{
  if ( x != reels[nbr].pat ) {
    state( x, nbr);
    reels[nbr].pat = x;
  }
}

void jpmreels::writex(Byte x)
{
  write( x & 0xf, 0);
  write( x >> 4, 1);
}

void jpmreels::writey(Byte x)
{
  write( x & 0xf, 2);
  write( x >> 4, 3);
}

void jpmreels::writez(Byte x)
{
  write( x & 0xf, 4);
  write( x >> 4, 5);
}

void jpmreels::write1(Word x)
{
  write( x & 0xf, 0);
  write( ( x >> 4 ) & 0x0F, 1);
  write( ( x >> 8 ) & 0x0F, 2);
  write( ( x >> 12 ) & 0x0F, 3);
}

void jpmreels::writeflip03(Word x)
{
  write( flip03[x & 0xf], 0);
  write( flip03[( x >> 4 ) & 0x0F], 1);
  write( flip03[( x >> 8 ) & 0x0F], 2);
  write( flip03[( x >> 12 ) & 0x0F], 3);
}

void jpmreels::write2(Word x)
{
  write( x & 0xf, 4);
  write( ( x >> 4 ) & 0x0F, 5);
}

bool jpmreels::tick(int cycles)
{
  if ( speed ) {
    scaler += cycles;
    if ( scaler >= speed ) {
      scaler -= speed;
      spin();
      if ( changed[0] || changed[1] || changed[2] || changed[3] )
        return true;
    }
  }
  return false;
}

void jpmreels::state(Byte x, Byte nbr)
{
Byte phase;
int old_pos;
Byte opto;
rstruct *reel = &reels[nbr];

  old_pos = reel->pos;
  phase = reel->pos % 8;
#ifdef REEL_DEBUG
  if ( newjpm[phase][x] ) {
          char buffer[50];
          sprintf( buffer, "%d Added %d phase %d drive %d",nbr,newjpm[phase][x], phase, x);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
  reel->pos = (reel->pos + newjpm[phase][x] + reel->steps ) % reel->steps;
  if ( old_pos != reel->pos ) {
    changed[nbr] = true;
  }
  reel->reelpos = (reel->steps + reel->adjust - reel->pos ) % reel->steps;
  opto = 1 << nbr;
  if ( reel->pos > reel->startopto && reel->pos < reel->endopto ) {
    if ( reel->inverted )
      optos &= ~opto;
    else
      optos |= opto;
  } else {
    if ( reel->inverted )
      optos |= opto;
    else
      optos &= ~opto;
  }
}
void jpmreels::spin(void)
{
int i, direction;
rstruct *reel = &reels[0];

  for ( i = 0; i < 6; i++ ) {
    if ( reel->steps_remaining != 0 && reel->present ) {
      direction = reel->steps_remaining < 0 ? -1 : 1;
      reel->steps_remaining -= direction;
      reel->pos = (reel->pos + direction + reel->steps) % reel->steps;
      reel->reelpos = (reel->pos + reel->adjust ) % reel->steps;
      changed[i] = true;
    }
    reel++;
  }
}

void jpmreels::write_sys1(Byte x)
{
int i, direction;
rstruct *reel = &reels[0];

  for (i=0; i<4; i++) {
    direction=( ((x & (1 << (4+i)) ) == 0) ? -1 : 1);
    if (x&(1<<i)) {
      reel->pos = (reel->pos + direction + 120) % 120 ;
      reel->reelpos = ((reel->pos - reel->adjust) + 120 ) % 120;
      changed[i] = true;
    }
    if ( reel->pos > 118 || reel->pos < 2 )
      optos |= (1 << i);
    else
      optos &= ~(1 << i);
    reel++;
  }
}

char * jpmreels::RxMessage(char *msg)
{
Byte code = msg[strlen(msg)-1];
char *ptr = reply, *ptr2;
char busy = 0;
int i, direction, value;
int spd;

  switch ( code ) {
    case 0x66:
      *ptr++ = 0x76;
      ptr2 = &msg[1];
      for ( i = 0; i < 4; i++, ptr2+=2 ) {
        value = (ptr2[0] & 0xf ) + 16 * (ptr2[1] & 0xf);
        if ( value == 1 )
          reels[i].present = true;
        else
          reels[i].present = false;
      }
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "present %d %d %d %d",reels[0].present,reels[1].present,
                                                reels[2].present,reels[3].present);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
      break;
    case 0x6a:
      *ptr++ = 0x76;
      ptr2 = &msg[1];
      spd = (ptr2[0] & 0xf) + 16 * (ptr2[1] & 0xf);
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "speed %d",spd);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
      switch ( spd ) {
        case 134:
          speed = 36000;
          break;
        case 135:
          speed = 52000; // 24000
          break;
        case 136:
          speed = 60000;
          break;
        case 137:
          speed = 72000;
          break;
        case 138:
          speed = 84000;
          break;
        case 139:
          speed = 150000;
          break;
        default:
          speed = 60000;
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "Unknown speed! %d",spd);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
          break;
      }
      break;
    case 0x67:
      *ptr++ = 0x41;
      for ( i = 0; i < 4; i++ ) {
        if ( reels[i].steps_remaining != 0 )
          busy |= ( 1 << i );
      }
      *ptr++ = 0x50 | busy;
      *ptr++ = 0x50;
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "busy %d",busy);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
      break;
    case 0x68:
      *ptr++ = 0x44;
      for ( i = 0; i < 4; i++ ) {
        *ptr++ = 0x50 | ( reels[i].pos & 0xf );
        *ptr++ = 0x50 | ( reels[i].pos >> 4 );
      }
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "pos %d %d %d %d",reels[0].pos, reels[1].pos, reels[2].pos, reels[3].pos);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
      break;
    case 0x69:
      *ptr++ = 0x41;
      *ptr++ = 0x57;
      *ptr++ = 0x50;
      break;
    case 0x62:
      *ptr++ = 0x76;
      ptr2 = &msg[1];
      for ( i = 0; i < 4; i++, ptr2+=4 ) {
        direction = (ptr2[1] & 0x8) ? -1 : 1;
        reels[i].steps_remaining = (ptr2[2] & 0xf) + 16 * (ptr2[3] & 0xf) + 256 * (ptr2[0] & 0xf);
        reels[i].steps_remaining *= direction;
      }
      scaler = 0;
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "Steps %d %d %d %d",reels[0].steps_remaining,
                                               reels[1].steps_remaining,
                                               reels[2].steps_remaining,
                                               reels[3].steps_remaining);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          sprintf( buffer, "Stop @ %d %d %d %d",(reels[0].pos + reels[0].steps_remaining) % 200,
                                                (reels[1].pos + reels[1].steps_remaining) % 200,
                                                (reels[2].pos + reels[2].steps_remaining) % 200,
                                                (reels[3].pos + reels[3].steps_remaining) % 200);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
      break;
    default:
#ifdef REEL_DEBUG
          {
          char buffer[50];
          sprintf( buffer, "unknown reel cmd %02x",code);
          DataWindow->AddMessage(AnsiString(buffer), 0xb0);
          }
#endif
          break;
  }
  *ptr = 0;
  return reply;
}

void __fastcall jpmreels::SaveToStream(Byte *&ptr)
{
  savestate(ptr,reels);
//  ptr->WriteBuffer(&pos, 24);
//  ptr->WriteBuffer(&reelpos, 24);
//  ptr->WriteBuffer(&inverted, 24);
}

void __fastcall jpmreels::LoadFromStream(Byte *&ptr)
{
int i;

  readstate(ptr,reels);
//  ptr->ReadBuffer(&pos, 24);
//  ptr->ReadBuffer(&reelpos, 24);
//  ptr->ReadBuffer(&inverted, 24);
  for ( i = 0; i < 6; i++ )
    changed[i] = true;
}


