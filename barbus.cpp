//---------------------------------------------------------------------------
//	barbus.cpp
//
//	Devices on the serial bus of the MPU5
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "barbus.h"
#include "systembase.h"
#include "diag.h"
#include "shared.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

static const int ramps[8] = { 9, 1, 3, 2, 6, 4, 12, 8 };	// a4a078

static Barbus *devices = NULL;			// a4a144
static int     idle = BARBUS_TIMEOUT;	// a4a148	ticks since the last byte
static int     longest_idle = 0;		// a4a14c
static int     update_count = 0;		// a4a150
static bool    escape = false;			// a4a154
int            Barbus::received = 0;			// a4a158
static int     remaining;				// b182e8	bytes to the end of the message
static Word    rx_crc;					// b182ec
Byte           Barbus::rx_buffer[0x200];		// b182f0
//---------------------------------------------------------------------------

Barbus::Barbus()
{
  lamp = NULL;
  seg7 = NULL;
  display = NULL;
  system = NULL;
  next = devices;
  devices = this;
  Reset();
}
// 410c84
//---------------------------------------------------------------------------

Barbus::~Barbus()
{
  Barbus **link = &devices;

  for ( Barbus *ptr = devices; ptr; ptr = ptr->next ) {
    if ( ptr == this ) {
      *link = next;
      break;
    }
    link = &ptr->next;
  }
}
// 410d10
//---------------------------------------------------------------------------

bool Barbus::Tick(void)
{
  if ( idle < BARBUS_TIMEOUT ) {
    idle++;
    if ( idle > longest_idle )
      longest_idle = idle;
    if ( idle == BARBUS_TIMEOUT ) {
      sprintf(buffer, "Barbus Timeout: resetting devices");
      DataWindow->AddMessage(buffer, 0xb0);
      longest_idle = 0;
      for ( Barbus *ptr = devices; ptr; ptr = ptr->next )
        if ( !ptr->was_reset )
          ptr->HardReset();
    }
  }
  if ( ++update_count > 9 ) {
    UpdateAll();
    update_count = 0;
  }
  return false;
}
// 410d50
//---------------------------------------------------------------------------

// Address f is for all devices

void Barbus::Send(int Aaddress, Byte *msg, int size)
{
  if ( devices )
    for ( Barbus *ptr = devices; ptr; ptr = ptr->next )
      if ( Aaddress == 0x0f || Aaddress == ptr->address )
        ptr->Process(msg, size);
}
// 410df0
//---------------------------------------------------------------------------

void Barbus::UpdateAll(void)
{
  if ( devices )
    for ( Barbus *ptr = devices; ptr; ptr = ptr->next )
      ptr->Update();
}
// 410e30
//---------------------------------------------------------------------------

void Barbus::Reset(void)
{
  sequence = 1;
  was_reset = true;
  lamps_changed = 0;
  leds_changed = 0;
  displays_changed = 0;
  watchdog = 0;
  watchdog_reload = 0;
}
// 410e50
//---------------------------------------------------------------------------

void Barbus::ResetReceiver(void)
{
  escape = false;
  remaining = 0;
}
// 410e74
//---------------------------------------------------------------------------

void Barbus::HardReset(void)
{
  Reset();
}
// 410e84
//---------------------------------------------------------------------------

static void ShowMessage(void)
{
  char *ptr = buffer;

  ptr += sprintf(ptr, "<- ");
  for ( int i = 0; i < Barbus::received; i++ )
    ptr += sprintf(ptr, " %02X", Barbus::rx_buffer[i]);
  if ( ( Barbus::rx_buffer[1] & 0xf0 ) == 0xf0 )
    DataWindow->AddMessage(buffer, DataWindow->Reel5->Checked ? 0x10 : 0);
  else
    DataWindow->AddMessage(buffer, Barbus::rx_buffer[1] & 0x10);
}
//---------------------------------------------------------------------------

// Returns true when a message is complete. A message starts with 7f, inside
// a message this value is sent twice.

bool Barbus::Receive(Byte ch)
{
  idle = 0;
  if ( ch == BARBUS_ESCAPE && !escape ) {
    escape = true;
    return false;
  }
  if ( escape ) {
    escape = false;
    if ( ch != BARBUS_ESCAPE ) {
      if ( remaining ) {
        sprintf(buffer, "Message Aborted! Rem %d len %d\n", remaining, received);
        DataWindow->AddMessage(buffer, 0x10);
        ShowMessage();
      }
      remaining = 0;
      received = 2;
      rx_buffer[0] = BARBUS_ESCAPE;
      rx_buffer[1] = ch;
      rx_crc = crc_table[( 0xffff ^ ch ) & 0xff] ^ 0xff;
      return false;
    }
  }
  if ( remaining == 0 ) {
    if ( received == 2 && ( ch & 0x0f ) != 0x0f )
      remaining = ( ch & 0x0f ) + 3;
    else if ( received == 3 )
      remaining = ch + 3;
  }
  rx_crc = crc_table[( rx_crc ^ ch ) & 0xff] ^ ( rx_crc >> 8 );
  rx_buffer[received++] = ch;
  if ( remaining )
    if ( --remaining == 0 ) {
      if ( DataWindow->Filter & 0x10 )
        ShowMessage();
      if ( rx_crc == 0 )
        return true;
      sprintf(buffer, "Barbus Message Checksum failure\n");
      DataWindow->AddMessage(buffer, 0x10);
    }
  return false;
}
// 410e8c
//---------------------------------------------------------------------------

// msg: 7f, address and sequence bit, command and length, data

Byte Barbus::Process(Byte *msg, int)
{
  int  offset;
  Byte size;

  message = msg;
  if ( msg[1] != 0xff ) {
    if ( ( msg[1] & 1 ) == sequence && !was_reset ) {
      sprintf(buffer, "Duplicate Message Unit %d %02x", unit, msg[1]);
      DataWindow->AddMessage(buffer, msg[1]);
      Reply(last_length);
      return length;
    }
    sequence = msg[1] & 1;
  }
  size = msg[2] & 0x0f;
  if ( size == 0x0f ) {
    offset = 4;
    size = msg[3];
  } else
    offset = 3;
  length = 0;
  switch ( msg[2] >> 4 ) {
    case 0:
      reply[0] = 0;
      Reply(1);
      break;
    case 1:
      watchdog = watchdog_reload = msg[3] * 256 + msg[4];
      return 0;
    case 2:
      reply[0] = 0;
      Reply(1);
      break;
    case 0xf:
      switch ( msg[3] ) {
        case 0x10:
          reply[0] = 0;
          Reply(1);
          HardReset();
          break;
        case 0x11:
        case 0x13:
        case 0x14:
        case 0x16:
        case 0x17:
          break;
        case 0x15:
          reply[0] = 0;
          Reply(1);
          break;
        case 0x18:
          user_flags = msg[4];
          reply[0] = 0;
          Reply(1);
          break;
        case 0x19:
          reply[0] = 1;
          reply[1] = 0x50;
          Reply(2);
          break;
        default:
          Message(msg[2], &msg[offset], unit, size);
          break;
      }
      break;
    default:
      Message(msg[2], &msg[offset], unit, size);
      break;
  }
  if ( leds_changed ) {
    system->do_led_display();
    leds_changed = 0;
  }
  if ( lamps_changed ) {
    system->do_lamp();
    lamps_changed = 0;
  }
  if ( displays_changed ) {
    system->do_display();
    displays_changed = 0;
  }
  return length;
}
// 411198
//---------------------------------------------------------------------------

void Barbus::Reply(int size)
{
  char *ptr;

  if ( ( message[1] & 0xf0 ) == 0xf0 )		// no reply to a broadcast
    return;
  if ( was_reset ) {
    message[2] = 0xf1;
    message[3] = 0xf0;
    length = 6;
    was_reset = false;
  } else {
    memcpy(&message[2], reply, size);
    length = size + 4;
    last_length = size;
  }
  add_crc(message, length);
  if ( DataWindow->Filter & 0x10 ) {
    ptr = buffer;
    ptr += sprintf(ptr, ">- ");
    for ( int i = 0; i < length; i++ )
      ptr += sprintf(ptr, " %02X", message[i]);
    DataWindow->AddMessage(buffer, message[1]);
  }
}
// 4113a0
//---------------------------------------------------------------------------

void Barbus::add_crc(Byte *msg, int size)
{
  crc = 0xaaaa;
  for ( size -= 3; size > 0; size-- ) {
    msg++;
    crc = crc_table[( crc ^ *msg ) & 0xff] ^ ( crc >> 8 );
  }
  msg[1] = crc;
  crc = ( crc >> 8 ) ^ crc_table[0];
  msg[2] = crc;
}
// 411478
//---------------------------------------------------------------------------

Barbusreel::Barbusreel()
{
  for ( int i = 0; i < 5; i++ )
    reel[i] = NULL;
}
// 4114ec
//---------------------------------------------------------------------------

Barbusreel::~Barbusreel()
{
  for ( int i = 0; i < 5; i++ ) {
    delete reel[i];
    reel[i] = NULL;
  }
}
// 41155c
//---------------------------------------------------------------------------

void barbus_reel::reset(void)
{
  pos = 0xff;
  position = 0;
  delay = 0;
  ramp = 0;
  old_ramp = 0;
  changed = false;
  opto_seen = 0;
  opto_middle = false;
  opto_enabled = false;
  lamps = 0;
  for ( int i = 0; i < 3; i++ ) {
    lamp_state[i] = 0;
    level[i] = 0;
    lamp_used[i] = false;
  }
}
// 411614
//---------------------------------------------------------------------------

void Barbusreel::Reset(void)
{
  Barbus::Reset();
  opto_enabled = 0;
  last_opto = 0;
  opto = 0;
  for ( int i = 0; i < count; i++ )
    reel[i]->reset();
  strobe = 0;
}
// 411664
//---------------------------------------------------------------------------

void Barbusreel::HardReset(void)
{
  Reset();
}
// 41169c
//---------------------------------------------------------------------------

// Commands 0 to 4 move by -2 to 2 half steps

void barbus_reel::step(void)
{
  Byte diff = ( last_command & 7 ) - 2;

  position += diff;
  if ( diff > 0x7f )
    opto_seen--;
  if ( position > 0xff )
    opto_seen++;
  position &= 0xff;
  ramp = ramps[position & 7];
  if ( ramp != old_ramp ) {
    changed = true;
    old_ramp = ramp;
  }
}
//---------------------------------------------------------------------------

// Runs the reel programs, returns true when a reel has moved

bool Barbusreel::Run(void)
{
  int moved = 0;

  for ( int i = 0; i < count; i++ ) {
    barbus_reel *ptr = reel[i];

    ptr->changed = false;
    if ( ptr->opto ) {
      int phase = ptr->position & 7;
      if ( !ptr->opto_middle ) {
        if ( phase == 0 ) {
          ptr->position = 0;
          ptr->opto_seen = 0;
        }
      } else if ( phase > 4 ) {
        ptr->position |= 0xf8;
        ptr->opto_seen = 0xff;
      } else if ( phase < 4 ) {
        ptr->position &= 7;
        ptr->opto_seen = 0;
      }
    }
    if ( ptr->pos != 0xff && --ptr->delay <= 0 ) {
      Byte *code = &ptr->program[ptr->pos];
      bool  finished = false;
      do {
        Byte ch = *code++;
        if ( ch & 0x80 ) {
          switch ( ch & 7 ) {
            case 5:								// set ramp
              ptr->last_command = ch;
              ptr->ramp = ramps[*code++ & 7];
              break;
            case 6: {							// repeat
              Word repeat = code[0] * 256 + code[1];
              if ( repeat ) {
                repeat--;
                code[0] = repeat >> 8;
                code[1] = repeat;
                code -= ( ( ch >> 3 ) & 0x0f ) + 1;
              } else
                code += 2;
              break;
            }
            case 7:								// finished
              ptr->pos = 0xff;
              ptr->last_command = ch;
              finished = true;
              break;
            default:
              ptr->repeat_step = false;
              ptr->last_command = ch;
              ptr->step();
              break;
          }
        } else {
          if ( ptr->repeat_step )
            ptr->step();
          ptr->repeat_step = true;
          if ( ch & 0x40 )
            ptr->delay = *code++ + ( ch & 0x3f ) * 256;
          else
            ptr->delay = ch;
          finished = true;
        }
      } while ( !finished );
      if ( ptr->pos != 0xff )
        ptr->pos = code - ptr->program;
    }
    if ( ptr->changed )
      moved |= 1 << i;
  }
  return moved != 0;
}
// 4116a4
//---------------------------------------------------------------------------
