//
//
//	alpha.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "alpha.h"

//---------------------------------------------------------------------------
void alpha_text::clear(void)
{
int i;

  for ( i = 0; i < 16; i++ )
    chs[i] = ' ';
}
// 40904c
//---------------------------------------------------------------------------
bool alpha_text::differs(const alpha_text &other) const
{
  return memcmp(chs, other.chs, sizeof(chs)) != 0;
}
// 409060
//---------------------------------------------------------------------------
alpha::alpha()
{
  char_mask = 0x3f;
  reset(0);
  queue_in = 0;
  queue_out = 0;
}
// 40ca7c
//---------------------------------------------------------------------------
void alpha::reset(int new_delay)
{
  delay = new_delay;
  clk = 0;
  ch_pos = 15;
  clks = 0;
  nbr_digits = 16;
  text.clear();
  intensity = 0;
  ch = 0;
  ptr = &text.chs[ch_pos];
  update(true);
}
// 40cb08
//---------------------------------------------------------------------------
// Bit 3 enable, bit 4 clock, bit 5 data
bool alpha::write(Byte data, int now)
{
bool changed = false;

  time = now;
  if ( data & 0x08 ) {
    if ( !enabled )
      enabled = true;
    if ( (data & 0x10) != clk ) {
      changed = write_clock(data & 0x10, (data & 0x20) >> 5, time);
      clk = data & 0x10;
    }
  } else {
    if ( enabled )
      reset(delay);
    enabled = false;
    changed = true;
  }
  return changed;
}
// 40cb4c
//---------------------------------------------------------------------------
bool alpha::write_all(Byte enable, Byte clock, Byte data, int now)
{
bool changed = false;

  clock = clock ? 1 : 0;
  time = now;
  if ( enable ) {
    if ( !enabled )
      enabled = true;
    if ( clock != clk ) {
      changed = write_clock(clock, data ? 1 : 0, time);
      clk = clock;
    }
  } else {
    if ( enabled )
      reset(delay);
    enabled = false;
    clk = clock;
    changed = true;
  }
  return changed;
}
// 40cbc0
//---------------------------------------------------------------------------
bool alpha::write_clock(Byte clock, Byte data, int now)
{
bool changed = false;

  time = now;
  if ( clock != clk && enabled && !clock ) {
    ch = (ch << 1) | (data ? 1 : 0);
    if ( ++clks == 8 ) {
      clks = 0;
      changed = writebuf(&ch, 1);
    }
  }
  clk = clock;
  return changed;
}
// 40cc48
//---------------------------------------------------------------------------
bool alpha::writejpm(Byte data, int now)
{
bool changed = false;

  time = now;
  if ( data & 0x04 ) {
    enabled = true;
    changed = write_clock(data & 1, data & 2, time);
  } else if ( enabled ) {
    reset(delay);
    enabled = false;
  }
  return changed;
}
// 40ccac
//---------------------------------------------------------------------------
// Returns whether the display was enabled before, not whether it changed
bool alpha::set_enable(Byte enable, Byte clock)
{
bool changed = false;

  if ( enable ) {
    changed = enabled;
    enabled = true;
  } else if ( enabled ) {
    changed = true;
    reset(delay);
    queue[queue_in].intensity = intensity;
    queue[queue_in].intensity_changed = true;
    queue[queue_in].text = text;
    queue[queue_in].text_changed = true;
    if ( ++queue_in >= ALPHA_QUEUE )
      queue_in = 0;
    enabled = false;
  }
  clk = clock ? 1 : 0;
  return changed;
}
// 40ccf8
//---------------------------------------------------------------------------
bool alpha::writebuf(Byte *data, int length)
{
bool changed = false;
int i;
Byte x;

  if ( !enabled )
    return false;
  for ( i = 0; i < length; i++ ) {
    x = *data++;
    switch ( x & 0xe0 ) {
      case 0x80:					// Test mode
        break;
      case 0xa0:					// Set RAM position
        ch_pos = x & 0x0f;
        ptr = &text.chs[ch_pos];
        break;
      case 0xc0:					// Number of digits
        nbr_digits = x & 0x0f;
        if ( nbr_digits == 0 )
          nbr_digits = 16;
        break;
      case 0xe0:					// Set duty period
        if ( (x & 0x1f) != intensity ) {
          intensity = x & 0x1f;
          intensity_changed = true;
          changed = true;
        }
        break;
      default:
        x &= char_mask;
        if ( x == '.' || x == ',' ) {
          if ( x != (unsigned int)*ptr >> 8 ) {
            *ptr |= x << 8;
            if ( delay == 0 )
              changed = true;
          }
        } else {
          if ( ++ch_pos < 16 )
            ptr++;
          else {
            ch_pos = 0;
            ptr = text.chs;
          }
          if ( x != (*ptr & 0xff) )
            changed = true;
          *ptr = x;
        }
        break;
    }
  }
  return changed && update(length > 1);
}
// 40cde0
//---------------------------------------------------------------------------
// Queues the display for the window, or starts the delay when now is false
bool alpha::update(bool now)
{
bool changed = text.differs(last);
change *entry;

  if ( !changed && !intensity_changed )
    return false;
  if ( delay && !now && !intensity_changed ) {
    countdown = delay;
    return false;
  }
  entry = &queue[queue_in];
  shown = time;
  countdown = 0;
  entry->intensity = intensity;
  entry->intensity_changed = intensity_changed;
  intensity_changed = false;
  if ( changed ) {
    entry->text = text;
    last = text;
  }
  entry->text_changed = changed;
  if ( ++queue_in >= ALPHA_QUEUE )
    queue_in = 0;
  return true;
}
// 40cf3c
//---------------------------------------------------------------------------
