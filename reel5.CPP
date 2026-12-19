//
//
//	reel5.cpp
//
//	(C) C.J.Wren 2002
//

//#include <stdio.h>
#include "typedefs.h"
#include "reel5.h"
//#include "diag.h"

static const int ramps[8] = {
//  9, 1, 3, 2, 6, 4, 12, 8
    9, 8, 12, 4, 6, 2, 3, 1
};

reel5::reel5()
{
  reset();
}

reel5::~reel5()
{
}

reel5::reset(void)
{
int i;

  opto = last_opto = 0;
  lamp_changed = false;
  for ( i = 0; i < 5; i++ ) {
    reels[i].pos = 255;
    reels[i].position = 0;
    reels[i].delay = 0;
    reels[i].ramp = 0;
    reels[i].old_ramp= 0;
    reels[i].changed = false;
    reels[i].opto_seen = 0;
    reels[i].lamp = 0;
  }
}

void __fastcall reel5::Update(void)
{
struct reel *ptr = reels;
int i;
unsigned char ch;
uint8 diff;
bool finished;
int repeat;

  for ( i = 0; i < 5; i++, ptr++ ) {
    ptr->changed = false;
    if ( ptr->opto && (ptr->position & 7 ) == 0 ) {
      ptr->position = 0;
      ptr->opto_seen = 0;
    }
    last_opto |= ~opto;

    if ( ptr->pos != 255 ) {
      ptr->delay--;
      if ( ptr->delay < 0 ) {
        finished = false;
        do {
          ch = ptr->buffer[ptr->pos++];
          if ( ch & 0x80 ) { // Command !
            switch ( ch & 0x7 ) {
              case 6: // Repeat
                repeat = ptr->buffer[ptr->pos+1] + 256 * ptr->buffer[ptr->pos];
                if ( repeat ) {
                  repeat--;
                  ptr->buffer[ptr->pos] = repeat >> 8;
                  ptr->buffer[ptr->pos+1] = repeat & 0xff;
                  ch = ( ch >> 3 ) & 0xf;
                  ptr->pos--;
                  ptr->pos -= ch;
                } else
                  ptr->pos += 2;
                break;
              case 5: // Set Ramp
                ptr->last_command = ch;
                ch = ptr->buffer[ptr->pos++];
                ptr->ramp = ramps[ch & 7];
                break;
              case 7: // Finished
                ptr->pos = 0xff;
                ptr->last_command = ch;
                finished = true;
                break;
              default: // step -2, -1, 0, 1, 2
                ptr->set_delay = true;
                ptr->last_command = ch;
                diff = ( ptr->last_command & 7 ) - 2;
                ptr->position += diff;
                if ( diff > 0x80 )   // ie -ve step
                  ptr->opto_seen--;
                if ( ptr->position > 0xff )
                  ptr->opto_seen++;
                ptr->position &= 0xff;
                ptr->ramp = ramps[ptr->position & 7];
                if ( ptr->ramp != ptr->old_ramp ) {
                  ptr->changed = true;
                  ptr->old_ramp = ptr->ramp;
                }
                break;
            }
          } else {
            if ( !ptr->set_delay ) {
                diff = ( ptr->last_command & 7 ) - 2;
                ptr->position += diff;
                if ( diff > 0x80 )   // ie -ve step
                  ptr->opto_seen--;
                if ( ptr->position > 0xff )
                  ptr->opto_seen++;
                ptr->position &= 0xff;
                ptr->ramp = ramps[ptr->position & 7];
                if ( ptr->ramp != ptr->old_ramp ) {
                  ptr->changed = true;
                  ptr->old_ramp = ptr->ramp;
                }
            }
            ptr->set_delay = false;
            if ( ch & 0x40 )
              ptr->delay = ptr->buffer[ptr->pos++] + 256 * ( ch & 0x3f );
            else
              ptr->delay = ch;
            finished = true;
          }

        } while ( !finished );
      }
    }
  }
}

void reel5::cksum(uint8 *buff, int length)
{
int loop;

  total = 0;
  buff++;
  roll(0x9b);
  roll(0xd9);
  for ( loop = 0; loop < length - 3; loop++ )
    roll(*buff++);
  *buff++ = total & 0xff;
  roll(total & 0xff);
  *buff = total & 0xff;
}

void reel5::roll(uint8 value)
{
int count;

    for ( count = 0; count < 8; count++ ) {
      if ( ( total ^ value) & 0x1 )
        total = (total >> 1) ^ 0xa001;
      else
        total = total >> 1;
      value = value >> 1;
    }
}

int __fastcall reel5::Message(uint8 *ptr, int length)
{
int reply;
int offset;
struct reel *rptr;
int steps, repeat, pos;
int total_steps = 0;
uint8 ch;

  switch ( ptr[2] & 0xf0 ) {
    case 0x00:  // Ignored
      reset();
      ptr[2] = 0xf1;
      ptr[3] = 0xf0;
      reply = 6;
      cksum(ptr, reply);
      break;
    case 0x10:  // ?
      break;
    case 0x20: // Invalid
    case 0x30: // Invalid
    case 0x40: // Invalid
      ptr[2] = 0xf1;
      ptr[3] = 0xf1;
      reply = 6;
      cksum(ptr, reply);
      break;
    case 0x50:
      break;
    case 0x60:
      break;
    case 0x70: // Opto command
      ptr[2] = 0x02;
      ptr[3] = opto >> 3;
      ptr[4] = last_opto >> 3;
      reply = 7;
      cksum(ptr, reply);
      break;
    case 0x80: // Adjust repeat count command
      offset = 3;
      if ( (ptr[2] & 0xf ) == 0xf )
        offset = 4;
      rptr = &reels[ptr[offset++]];
      pos = rptr->pos;
//      sprintf( buffer, "%d - %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
//                       pos, rptr->buffer[0], rptr->buffer[1], rptr->buffer[2],
//                            rptr->buffer[3], rptr->buffer[4], rptr->buffer[5],
//                            rptr->buffer[6], rptr->buffer[7], rptr->buffer[8],
//                            rptr->buffer[9]);
//      DataWindow->Data->Lines->Add(AnsiString(buffer));
      if ( pos != 0xff ) {
        ch = rptr->buffer[pos];
        while ( (ch & 0x7) != 0x6 && (ch & 0x7) != 0x7 ) {
          if ( (ch & 0x80) == 0 ) {
            if ( ch & 0x40 )
              pos++;
            pos++;
          } else {
            if ( (ch & 0x7) == 0x5 )
              pos++;
            pos++;
          }
          ch = rptr->buffer[pos];
        }
        if ( (ch & 0x7) != 0x7 ) {
          pos++; // Step over repeat command
          steps = ptr[offset+1] + 256 * ptr[offset];
          steps *= 2;
          repeat = rptr->buffer[pos+1] + 256 * rptr->buffer[pos];
          while ( steps < repeat ) {
            repeat = repeat - steps;
            total_steps += steps;
            rptr->buffer[pos+1] = repeat & 0xff;
            rptr->buffer[pos] = repeat >> 8;
          }
          offset += 2;
          while ( offset < length ) {
            repeat = rptr->buffer[pos+1] + 256 * rptr->buffer[pos];
            steps = ptr[offset+1] + 256 * ptr[offset];
            if ( steps < repeat ) {
              repeat -= steps;
              rptr->buffer[pos+1] = repeat & 0xff;
              rptr->buffer[pos] = repeat >> 8;
              total_steps += steps;
              break;
            }
            offset += 2;
          }
        }
      }
//      sprintf( buffer, "%d - %02X %02X %02X %02X %02X %02X %02X %02X %02X %02X",
//                       pos, rptr->buffer[0], rptr->buffer[1], rptr->buffer[2],
//                            rptr->buffer[3], rptr->buffer[4], rptr->buffer[5],
//                            rptr->buffer[6], rptr->buffer[7], rptr->buffer[8],
//                            rptr->buffer[9]);
//      DataWindow->Data->Lines->Add(AnsiString(buffer));
      ptr[2] = 2;
      ptr[3] = total_steps >> 8;
      ptr[4] = total_steps & 0xff;
      reply = 7;
      cksum(ptr, reply);
      break;
    case 0x90: // Reel Command
      offset = 3;
      if ( (ptr[2] & 0xf ) == 0xf )
        offset = 4;
      rptr = &reels[ptr[offset]];
      memcpy( rptr->buffer, &ptr[offset+1], length - offset - 2);
      rptr->pos = 0;
      rptr->set_delay = true;
      last_opto &= ~(8 << ptr[3]);
      ptr[2] = 0;
      reply = 5;
      cksum(ptr, reply);
      break;
    case 0xa0: // Reel position
      rptr = &reels[ptr[3]];
      ptr[3] = rptr->pos;
      ptr[2] = 0x2;
      offset = 4;
      if ( rptr->position < 0x7f ) {
        if ( rptr->opto_seen ) {
          ptr[4] = rptr->opto_seen;
          offset++;
        }
      } else if ( rptr->opto_seen != 255 ) {
          ptr[4] = rptr->opto_seen;
          offset++;
      }
      ptr[offset] = rptr->position;
      ptr[2] = offset - 2;
      reply = offset + 3;
      cksum(ptr, reply);
      break;
    case 0xb0:
      offset = 3;
      rptr = &reels[0];
      for ( int i = 2; i >= 0; i-- ) {
        Byte mask = 0x08;
        rptr = &reels[0];
        for ( int j = 0; j < 5; j++ ) {
          if ( ptr[offset] & mask )
            rptr->lamp |= (1 << i);
          else
            rptr->lamp &= ~(1 << i);
          mask <<= 1;
          rptr++;
        }
        offset += 2;
      }
      lamp_changed = true;
      ptr[2] = 0;
      reply = 5;
      cksum(ptr, reply);
      break;
    case 0xc0:
      ptr[2] = 0;
      reply = 5;
      cksum(ptr, reply);
      break;
    case 0xd0:
      ptr[2] = 1;
      ptr[3] = 0x00;   // A0 for ISense
      reply = 6;
      cksum(ptr, reply);
      break;
    case 0xe0:
      ptr[2] = 0;
      reply = 5;
      cksum(ptr, reply);
      break;
    case 0xf0: // Specials
      switch ( ptr[3] ) {
        case 0x12: // Version Number
          reply = 8;
          ptr[2] = 0x03;
          ptr[3] = 0x01;
          ptr[4] = 0x00;
          ptr[5] = 0x03;
          cksum(ptr, reply);
          break;
        case 0x13:
          break;
        case 0x14: // return regs 4 & 5
          break;
        case 0x15: // Set USER flags
          ptr[2] = 0;
          reply = 5;
          cksum(ptr, reply);
          break;
        case 0x16: // Read a byte
          break;
        case 0x17: // write a byte
          break;
        case 0x18: // Ignore
          ptr[2] = 0;
          reply = 5;
          cksum(ptr, reply);
          break;
        case 0xfa:
          ptr[2] = 0x04;
          ptr[3] = 0x00;
          ptr[4] = 0xe0;
          ptr[5] = 0xd8;
          ptr[6] = 0xe0;
          reply = 9;
          cksum(ptr, reply);
          break;
        case 0xfb:
          ptr[2] = 0;
          reply = 5;
          cksum(ptr, reply);
          break;
        case 0xfc:
          ptr[2] = 0;
          reply = 5;
          cksum(ptr, reply);
          break;
        case 0xfd:
          ptr[2] = 0x2;
          ptr[3] = 0x0;
          ptr[4] = 0x12;
          reply = 7;
          cksum(ptr, reply);
          break;
        case 0xfe:
          ptr[2] = 0;
          reply = 5;
          cksum(ptr, reply);
          break;
        case 0xff:
          break;
        default:
          break;
      }
  }
  return reply;
}
