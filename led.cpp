//
//
//	led.cpp
//
//  (C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include <stdio.h>
#include "led.h"
#include "diag.h"
#include "interface.h"
#include "shared.h"

static const int fade_levels[16] = {										// a9a064
  10, 50, 100, 145, 160, 170, 200, 205,
  210, 215, 220, 225, 230, 235, 242, 255
};
static const Byte bcd_full[16] = {											// a9a10e
  0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7d, 0x07,
  0x7f, 0x6f, 0x00, 0x00, 0x00, 0x00, 0xb4, 0x00
};
static const Byte bcd_short[16] = {											// a9a11e
  0x3f, 0x06, 0x5b, 0x4f, 0x66, 0x6d, 0x7c, 0x07,
  0x7f, 0x67, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
// Digit in bits 1-4, decimal point in bit 0								// a9a12e
static const Byte bcd_point[32] = {
  0x3f, 0xbf, 0x06, 0x86, 0x5b, 0xdb, 0x4f, 0xcf,
  0x66, 0xe6, 0x6d, 0xed, 0x7d, 0xfd, 0x07, 0x87,
  0x7f, 0xff, 0x6f, 0xef, 0x00, 0x80, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
static const Byte dim_levels[8] = {											// a9a14e
  0x00, 0x24, 0x48, 0x6c, 0x90, 0xb4, 0xd8, 0xff
};
// Brightness for the part of a strobe that is lit							// a9a156
static const Byte duty_levels[256] = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
  0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0, 0xa0,
  0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4, 0xb4,
  0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8, 0xc8,
  0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd, 0xcd,
  0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2, 0xd2,
  0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7, 0xd7,
  0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc, 0xdc,
  0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1, 0xe1,
  0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6, 0xe6,
  0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb, 0xeb,
  0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0,
  0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5, 0xf5,
  0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa, 0xfa,
  0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};
static Byte remap[256];			// b6c7dc

//---------------------------------------------------------------------------
// Led numbers count along the digits first: 16 digits of segment a, 16 of b...
static int digit_of(unsigned int nbr)
{
  return (nbr & 0x0f) + (nbr >> 7) * 16;
}
//---------------------------------------------------------------------------
static int segment_of(unsigned int nbr)
{
  return (nbr & 0x7f) >> 4;
}
//---------------------------------------------------------------------------
led::led()
{
int i, x;

  led_links = MainForm->LedLinks;
  digit_links = MainForm->DigitLinks;
  display = MainForm->LedDisplay;
  memset(queue, 0, sizeof(queue));
  queue_in = 0;
  queue_out = 0;
  for ( i = 0; i < 256; i++ ) {
    x = (i >> 1) | (i << 7);
    remap[i] = (x & 0x07) << 3 | (x & 0x38) >> 3 | (x & 0xc0);
  }
  reset(false);
}
// 5291d0
//---------------------------------------------------------------------------
void led_strobe::reset(void)
{
int i;

  for ( i = 0; i < 16; i++ )
    times[i] = 0;
  for ( i = 0; i < 8; i++ ) {
    writes[i].data = 0;
    writes[i].time = 0;
  }
  count = 0;
  ptr = writes;
  duration = 0;
}
// 529318
//---------------------------------------------------------------------------
void led_strobe::select(Byte col, int now)
{
unsigned int elapsed = now - time;

  if ( elapsed > 100 ) {
    duration = elapsed;
    times[col] = now;
  }
  time = now;
}
// 529350
//---------------------------------------------------------------------------
bool led_strobe::write(Byte col, Byte data, int now, bool enabled)
{
bool changed = false;

  if ( !enabled )
    data = 0;
  if ( col != column ) {
    changed = decode();
    column = col;
  }
  if ( count < 8 ) {
    ptr->time = now;
    ptr->data = data;
    count++;
    ptr++;
  }
  return changed;
}
// 529370
//---------------------------------------------------------------------------
bool led_strobe::decode(void)
{
bool changed = false;
int i, level;
int on = 0, off = 0;
unsigned int length;
Byte data = 0;

  if ( count > 1 ) {
    length = writes[count-1].time - writes[0].time;
    if ( length == 0 )
      length = 1;
    if ( duration )
      length = duration - 250;
    for ( i = 0; i < count; i++ ) {
      if ( writes[i].data ) {
        if ( !on ) {
          on = writes[i].time;
          data = writes[i].data;
        }
      } else if ( on && !off )
        off = writes[i].time;
    }
    level = (unsigned int)((off - on) * 255) / length;
    // v20.1 compares as signed here, so a digit that is never blanked can index
    // far outside the table (529451: jle)
    if ( (unsigned int)level > 255 )
      level = 255;
    changed = parent->write_level(data, column, id, data ? duty_levels[level] : 0xff);
  }
  count = 0;
  ptr = writes;
  return changed;
}
// 5293c8
//---------------------------------------------------------------------------
bool led::reset(bool redraw)
{
bool changed = false;
int i;

  for ( i = 0; i < NBR_DIGITS; i++ ) {
    if ( redraw ) {
      digits[i] = 0;
      show_digit(i, NULL);
      changed = true;
    }
    digits[i] = 0;
    memset(levels[i], 0xff, 8);
  }
  dimmed.clear();
  pending.clear();
  for ( i = 0; i < NBR_LEDS; i++ ) {
    if ( redraw ) {
      leds[i].on = false;
      show(&leds[i]);
      changed = true;
    }
    leds[i].on = false;
    leds[i].dim = false;
    leds[i].brightness = 0xff;
    leds[i].flash = 0;
    leds[i].phase = 0;
    leds[i].unk14 = 0;
    leds[i].nbr = i;
  }
  for ( i = 0; i < NBR_LED_FLASH; i++ ) {
    flash[i].count = 0;
    flash[i].period[0] = 0;
    flash[i].period[1] = 0;
    flash[i].phase = 0;
    flash[i].list.clear();
  }
  for ( i = 0; i < 16; i++ )
    latch[i] = 0;
  for ( i = 0; i < NBR_LED_STROBES; i++ )
    memset(&pwm[i], 0, sizeof(pwm[i]));
  pwm_column = 0;
  for ( i = 0; i < NBR_LED_STROBES; i++ ) {
    strobe[i].reset();
    strobe[i].id = i;
    strobe[i].parent = this;
  }
  return changed;
}
// 529494
//---------------------------------------------------------------------------
// Select has a low bit for each bank that is written
bool led::write_pwm(Byte select, Byte data, int now, Byte column)
{
bool changed = false;
int i;

  if ( column != pwm_column ) {
    changed = decode_pwm(pwm_column, now);
    pwm_column = column;
    pwm_time = now;
  }
  select = ~select & 0x1f;
  if ( !select )
    return false;
  for ( i = 0; i < NBR_LED_STROBES; i++ )
    if ( (select & (1 << i)) && pwm[i].count < 8 ) {
      pwm[i].data[pwm[i].count] = data;
      pwm[i].times[pwm[i].count] = now;
      pwm[i].count++;
    }
  return changed;
}
// 529608
//---------------------------------------------------------------------------
bool led::decode_pwm(Byte column, int now)
{
bool changed = false;
int bank, i;
unsigned int level;	// v20.1 has a signed one that can index before the table
int on, off;
Byte data;
unsigned int period = now - pwm_time - 300;

  if ( !period )
    period = 1;		// v20.1 divides by zero
  for ( bank = 0; bank < NBR_LED_STROBES; bank++ ) {
    on = 0;
    off = 0;
    data = 0;
    for ( i = 0; i < pwm[bank].count; i++ ) {
      if ( pwm[bank].data[i] && !on ) {
        on = pwm[bank].times[i];
        data = pwm[bank].data[i];
      } else if ( on && !pwm[bank].data[i] )
        off = pwm[bank].times[i];
    }
    level = (unsigned int)((off - on) * 255) / period;
    if ( level > 255 )
      level = 255;
    if ( write_level(data, column, bank, data ? duty_levels[level] : 0xff) )
      changed = true;
    pwm[bank].count = 0;
  }
  return changed;
}
// 529698
//---------------------------------------------------------------------------
bool led::write_digit(Byte data, Byte position)
{
  if ( digits[position] == data )
    return false;
  digits[position] = data;
  return show_digit(position, NULL);
}
// 529780
//---------------------------------------------------------------------------
bool led::write_segments(Byte column, Byte bank, Byte data, int mode)
{
bool changed = false;
int position = column + bank * 16;
Byte segments = data;

  switch ( mode ) {
    case 1:
      position = column + 0x28;
    case 0:
      segments = (data >> 1) | (data << 7);
      break;
    case 3:
      segments = remap[data];
      break;
  }
  if ( digits[position] != segments ) {
    digits[position] = segments;
    changed = show_digit(position, NULL);
  }
  changed |= write_bank(column, bank, data);
  return changed;
}
// 5297c0
//---------------------------------------------------------------------------
// 16 bit latches: 16 leds, and three digits when bit 15 is set
bool led::write_latch(Byte data, Byte reg, Byte bank)
{
int nbr, i;
Word value, diff, segments;

  if ( !(reg & 1) ) {
    latch_low = data;
    return false;
  }
  nbr = (reg >> 1) + bank * 8;
  value = data << 8 | latch_low;
  diff = latch[nbr] ^ value;
  if ( !diff )
    return false;
  latch[nbr] = value;
  for ( i = 0; i < 3; i++ ) {
    segments = (data & 0x80) ? bcd_point[(value >> (i * 5)) & 0x1f] : 0;
    if ( digits[nbr * 3 + i] != segments ) {
      digits[nbr * 3 + i] = segments;
      show_digit(nbr * 3 + i, NULL);
    }
  }
  for ( i = 0; i < 16; i++ )
    if ( diff & (1 << i) ) {
      leds[nbr * 16 + i].on = (value >> i) & 1;
      show(&leds[nbr * 16 + i]);
    }
  return true;
}
// 529864
//---------------------------------------------------------------------------
// Full has tails on the 6 and 9
bool led::write_bcd(Byte value, Byte position, bool full, bool point)
{
Byte segments = full ? bcd_full[value] : bcd_short[value];

  if ( point )
    segments |= 0x80;
  if ( digits[position] == segments )
    return false;
  digits[position] = segments;
  return show_digit(position, NULL);
}
// 5299d4
//---------------------------------------------------------------------------
bool led::write_bcd2(unsigned int value, Byte position)
{
bool changed = false;
int i;

  for ( i = position; i < position + 2; i++ ) {
    if ( digits[i] != bcd_short[value & 0x0f] ) {
      digits[i] = bcd_short[value & 0x0f];
      changed |= show_digit(i, NULL);
    }
    value >>= 4;
  }
  return changed;
}
// 529a44
//---------------------------------------------------------------------------
bool led::write_column(Byte data, Byte column, Byte bank)
{
Byte position = bank * 8 + 7 - column;

  if ( digits[position] == data )
    return false;
  digits[position] = data;
  return show_digit(position, NULL);
}
// 529ab8
//---------------------------------------------------------------------------
// One segment of eight digits
bool led::write_rows(Byte data, Byte mask, Byte column)
{
bool changed = false;
int i;
led_t *ptr = &leds[column];

  for ( i = 0; i < 8; i++, data >>= 1, ptr += 8 ) {
    if ( data & 1 ) {
      if ( !ptr->on ) {
        ptr->on = true;
        ptr->brightness = 0xff;
        digits[i] |= mask;
        changed |= show_digit(i, NULL);
        changed |= show(ptr);
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      ptr->brightness = 0;
      digits[i] &= ~mask;
      changed |= show_digit(i, NULL);
      changed |= show(ptr);
    }
  }
  return changed;
}
// 529b18
//---------------------------------------------------------------------------
bool led::write_level(Byte data, Byte column, Byte bank, Byte level)
{
int position = bank * 8 + 7 - column;
int i;
led_t *ptr;

  if ( digits[position] == data && level == levels[position][0] )
    return false;
  digits[position] = data;
  memset(levels[position], level, 8);
  show_digit(position, levels[position]);
  ptr = &leds[position * 8];
  for ( i = 0; i < 8; i++, data >>= 1, ptr++ )
    if ( (data & 1) != ptr->on ) {
      ptr->on = data & 1;
      show(ptr);
    }
  return true;
}
// 529bf0
//---------------------------------------------------------------------------
bool led::write_digit_level(Byte data, Byte position, Byte level)
{
  if ( digits[position] == data && levels[position][0] == level )
    return false;
  digits[position] = data;
  memset(levels[position], level, 8);
  return show_digit(position, levels[position]);
}
// 529cc4
//---------------------------------------------------------------------------
// Flashes the leds and shows the ones whose timer has run out
bool led::update(void)
{
bool changed = false;
int i, digit;
led_t *ptr;

  if ( flashing ) {
    for ( i = 0; i < NBR_LED_FLASH; i++ ) {
      if ( --flash[i].count < 0 ) {
        flash[i].phase = 1 - flash[i].phase;
        flash[i].count = flash[i].period[flash[i].phase];
        if ( flash[i].list.count && flash_group(&flash[i].list, flash[i].phase) )
          changed = true;
      }
    }
  }
  if ( pending.count ) {
    led_list::node *node = pending.first(), *next;
    do {
      ptr = node->led;
      next = node->next;
      if ( ptr->timer && --ptr->timer == 0 ) {
        if ( ptr->on ) {
          changed |= show(ptr);
          if ( ptr->nbr < NBR_LEDS ) {
            digit = digit_of(ptr->nbr);
            levels[digit][segment_of(ptr->nbr)] = ptr->brightness;
            changed |= show_digit(digit, levels[digit]);
          }
        }
        pending.remove(ptr);
      }
      node = next;
    } while ( node != pending.end() );
  }
  return changed;
}
// 529d44
//---------------------------------------------------------------------------
bool led::write16(Word data, Byte position)
{
  if ( digits[position] == data )
    return false;
  digits[position] = data;
  return show_digit(position, NULL);
}
// 529e8c
//---------------------------------------------------------------------------
bool led::write_lines(Byte data, int base, Byte nbr)
{
bool changed = false;
led_t *ptr = &leds[base];

  for ( ; nbr; nbr--, data >>= 1, ptr++ ) {
    if ( data & 1 ) {
      if ( !ptr->on ) {
        ptr->on = true;
        ptr->brightness = 0xff;
        changed |= show(ptr);
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      ptr->brightness = 0;
      changed |= show(ptr);
    }
  }
  return changed;
}
// 529ebc
//---------------------------------------------------------------------------
bool led::set_level(int level, int nbr)
{
  if ( leds[nbr].brightness == level )
    return false;
  leds[nbr].brightness = level;
  leds[nbr].on = level != 0;
  return show(&leds[nbr]);
}
// 529f3c
//---------------------------------------------------------------------------
bool led::flash_group(led_list *list, Byte phase)
{
int i, digit, nbr = 0;
Word mask;
Byte altered[NBR_DIGITS];
led_list::node *node;
led_t *ptr;

  if ( !list->count )
    return false;
  node = list->first();
  do {
    ptr = node->led;
    ptr->on = ptr->phase != phase;
    if ( (unsigned int)ptr->nbr < NBR_LEDS ) {
      digit = digit_of(ptr->nbr);
      mask = 1 << segment_of(ptr->nbr);
      if ( ((digits[digit] & mask) != 0) != ptr->on ) {
        digits[digit] ^= mask;
        for ( i = 0; i < nbr && altered[i] != digit; i++ )
          ;
        if ( i >= nbr )
          altered[nbr++] = digit;
      }
    }
    show(ptr);
    node = node->next;
  } while ( node != list->end() );
  for ( i = 0; i < nbr; i++ )
    show_digit(altered[i], NULL);
  return true;
}
// 529f70
//---------------------------------------------------------------------------
bool led::dim_group(led_list *list, Byte level)
{
int digit;
bool shown[NBR_DIGITS] = { false };
led_list::node *node;
led_t *ptr;

  if ( !list->count )
    return false;
  node = list->first();
  do {
    ptr = node->led;
    ptr->brightness = dim_levels[level];
    if ( ptr->on ) {
      if ( (unsigned int)ptr->nbr < NBR_LEDS ) {
        digit = digit_of(ptr->nbr);
        levels[digit][segment_of(ptr->nbr)] = ptr->brightness;
        if ( !shown[digit] ) {
          show_digit(digit, levels[digit]);
          shown[digit] = true;
        }
      }
      show(ptr);
    }
    node = node->next;
  } while ( node != list->end() );
  return true;
}
// 52a0dc
//---------------------------------------------------------------------------
bool led::set_dim_level(Byte level)
{
  level &= 7;
  if ( level == dim_level )
    return false;
  dim_level = level;
  return dim_group(&dimmed, level);
}
// 52a1c8
//---------------------------------------------------------------------------
void led::set_flash_rate(Byte rate, Word periods)
{
  if ( rate < NBR_LED_FLASH ) {
    flash[rate].period[1] = periods >> 8;
    flash[rate].period[0] = periods & 0xff;
  }
  flashing = true;
}
// 52a1ec
//---------------------------------------------------------------------------
// Turns the segment that goes with a led on or off
void led::set_segment(led_t *ptr, unsigned int nbr, bool on)
{
int digit;
Word mask;

  if ( nbr >= NBR_LEDS )
    return;
  digit = digit_of(nbr);
  mask = 1 << segment_of(nbr);
  if ( ((digits[digit] & mask) != 0) != on ) {
    digits[digit] ^= mask;
    levels[digit][segment_of(nbr)] = ptr->brightness;
    show_digit(digit, levels[digit]);
  }
}
//---------------------------------------------------------------------------
// Bit 0 on, bits 1-3 flash rate, bit 6 dim, bit 7 flash phase
bool led::write_serial(unsigned int nbr, Byte data)
{
bool changed = false;
led_t *ptr;
Byte diff, rate;

  if ( nbr >= NBR_LEDS + 16 )
    return false;
  ptr = &leds[nbr];
  diff = ptr->raw ^ data;
  if ( !diff )
    return false;

  ptr->raw = data;
  ptr->phase = data >> 7;
  if ( diff & 0x40 ) {
    if ( data >> 6 ) {
      dimmed.add(ptr);
      ptr->brightness = dim_levels[dim_level];
    } else {
      ptr->brightness = 0xff;
      dimmed.remove(ptr);
    }
    ptr->dim = data >> 6;
    if ( ptr->timer == 0 )
      pending.add(ptr);
    ptr->timer = 2;
  }
  if ( diff & 0x0e ) {
    rate = (data >> 1) & 7;
    if ( rate > NBR_LED_FLASH ) {
      rate = NBR_LED_FLASH;
      sprintf(buffer, "Bad Flashrate %d led %d value %02x", rate, nbr, data);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    if ( rate == 0 ) {
      if ( ptr->lit && !ptr->on ) {
        nbr_lit++;
        ptr->on = true;
        show(ptr);
        changed = true;
        set_segment(ptr, nbr, true);
      }
    } else {
      flash[rate-1].list.add(ptr);
      if ( !ptr->flash && ptr->lit ) {
        if ( flash[rate-1].phase == ptr->phase ) {
          if ( ptr->on ) {
            nbr_lit--;
            ptr->on = false;
            show(ptr);
            changed = true;
            set_segment(ptr, nbr, false);
          }
        } else if ( !ptr->on ) {
          nbr_lit++;
          ptr->on = true;
          show(ptr);
          changed = true;
          set_segment(ptr, nbr, true);
        }
      }
    }
    if ( ptr->flash )
      flash[ptr->flash-1].list.remove(ptr);
    ptr->flash = rate;
  }
  if ( diff & 1 ) {
    if ( !(data & 1) ) {
      if ( ptr->on ) {
        nbr_lit--;
        ptr->on = false;
        set_segment(ptr, nbr, false);
        show(ptr);
        changed = true;
      }
    } else if ( ( !ptr->on || changed ) &&
                ( !ptr->flash || flash[ptr->flash-1].phase != ptr->phase ) ) {
      nbr_lit++;
      ptr->on = true;
      set_segment(ptr, nbr, true);
      show(ptr);
      changed = true;
    }
    ptr->lit = data & 1;
  }
  return changed;
}
// 52a23c
//---------------------------------------------------------------------------
bool led::write_bank(int column, int bank, Byte data)
{
bool changed = false;
int nbr = bank ? column + 16 : column;
int i;
Byte old = bank_lit[nbr];
Byte dim = bank_dimmable[nbr];
led_t *ptr = &leds[(bank ? 0x80 : 0) + column * 8];

  if ( old == data )
    return false;
  for ( i = 1; i < 0x100; i <<= 1, ptr++ )
    if ( (data ^ old) & i ) {
      if ( data & i ) {
        ptr->brightness = (dim & i) ? bank_level[nbr / 2] : 0xff;
        ptr->on = true;
      } else {
        ptr->on = false;
        ptr->unk0c = 0;
      }
      changed |= show(ptr);
    }
  bank_lit[nbr] = data;
  return changed;
}
// 52a714
//---------------------------------------------------------------------------
// Always returns false
bool led::set_dimmable(int bank, Byte mask, int)
{
int i;
Byte old = bank_dimmable[bank];
Byte lit = bank_lit[bank];
Byte level;
led_t *ptr = &leds[bank * 8];

  if ( old == mask )
    return false;
  for ( i = 1; i < 0x100; i <<= 1, ptr++ )
    if ( ((mask ^ old) & i) && (lit & i) ) {
      level = (mask & i) ? bank_level[bank / 2] : 0xff;
      if ( ptr->brightness != level ) {
        ptr->brightness = level;
        ptr->unk0c = 4;
      }
    }
  bank_dimmable[bank] = mask;
  return false;
}
// 52a7e8
//---------------------------------------------------------------------------
bool led::set_brightness(int bank, Byte level)
{
bool changed = false;
int i, j;
led_t *ptr;

  if ( bank_level[bank] == level )
    return false;
  bank_level[bank] = level;
  for ( i = 0; i < 8; i++ )
    for ( j = 0; j < 2; j++ )
      if ( bank_lit[bank * 2 + j] & bank_dimmable[bank * 2 + j] & (1 << i) ) {
        ptr = &leds[(bank * 2 + j) * 8 + i];
        ptr->brightness = level;
        ptr->unk0c = 0;
        changed |= show(ptr);
      }
  return changed;
}
// 52a890
//---------------------------------------------------------------------------
// Level 0-15 of the way from the previous data to the new
bool led::write_fade(Byte bank, Byte column, Byte data, Byte previous, Byte level)
{
bool changed = false;
int position = bank + column;
int i;
Byte lit = 0, mask, brightness;
led_t *ptr = &leds[position * 8];

  for ( i = 0, mask = 1; i < 8; i++, mask <<= 1, ptr++ ) {
    brightness = 0xff;
    if ( data & mask ) {
      lit |= mask;
      if ( !(previous & mask) )
        brightness = fade_levels[level];
    } else if ( previous & mask ) {
      lit |= mask;
      brightness = fade_levels[15 - level];
    }
    if ( brightness != levels[position][i] ) {
      levels[position][i] = brightness;
      changed = true;
    }
    if ( lit & mask ) {
      if ( !ptr->on || changed ) {
        ptr->on = true;
        ptr->brightness = brightness;
        show(ptr);
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      show(ptr);
    }
  }
  if ( digits[position] == lit && !changed )
    return false;
  digits[position] = lit;
  show_digit(position, levels[position]);
  return true;
}
// 52a97c
//---------------------------------------------------------------------------
led_list::led_list()
{
int i;

  for ( i = 1; i < NBR_LEDS; i++ ) {
    nodes[i].next = NULL;
    nodes[i].prev = NULL;
    nodes[i].used = false;
    nodes[i].led = NULL;
  }
  nodes[0].next = end();
  nodes[0].prev = end();
  count = 0;
}
// 52aac4
//---------------------------------------------------------------------------
void led_list::add(led_t *led)
{
node *ptr = &nodes[led->nbr + 1];

  if ( ptr->used ) {
    sprintf(buffer, "%d already in list", led->nbr);
    DataWindow->AddMessage(buffer, 0xb0);
    return;
  }
  ptr->used = true;
  ptr->next = end();
  ptr->led = led;
  ptr->prev = nodes[0].prev;
  nodes[0].prev->next = ptr;
  nodes[0].prev = ptr;
  count++;
}
// 52ab1c
//---------------------------------------------------------------------------
void led_list::remove(led_t *led)
{
node *ptr = &nodes[led->nbr + 1];

  if ( !ptr->used ) {
    sprintf(buffer, "%d not in list", led->nbr);
    DataWindow->AddMessage(buffer, 0xb0);
    return;
  }
  ptr->used = false;
  ptr->led = NULL;
  ptr->prev->next = ptr->next;
  ptr->next->prev = ptr->prev;
  ptr->prev = NULL;
  ptr->next = NULL;
  count--;
}
// 52ab78
//---------------------------------------------------------------------------
void led_list::clear(void)
{
  if ( count ) {
    node *ptr = first(), *next;
    do {
      next = ptr->next;
      ptr->next = NULL;
      ptr->prev = NULL;
      ptr->used = false;
      ptr->led = NULL;
      ptr = next;
    } while ( ptr != end() );
    count = 0;
  }
  nodes[0].prev = end();
  nodes[0].next = end();
}
// 52abd4
//---------------------------------------------------------------------------
// Queues a led for the layout, false if nothing shows it
bool led::show(led_t *ptr)
{
change *entry;

  if ( !led_links[ptr->nbr] )
    return false;
  entry = &queue[queue_in];
  queue_in = (queue_in + 1) & (LED_QUEUE - 1);
  entry->is_digit = false;
  entry->led = ptr;
  entry->is_led = true;
  if ( queue_in == queue_out ) {
    sprintf(buffer, "LED Queue Full!");
    DataWindow->AddMessage(buffer, 0xb0);
  }
  return true;
}
// 52ac08
//---------------------------------------------------------------------------
bool led::show_digit(int digit, const Byte *segment_levels)
{
change *entry;

  if ( !digit_links[digit] && !display )
    return false;
  entry = &queue[queue_in];
  queue_in &= LED_QUEUE - 1;
  entry->is_led = false;
  entry->digit = digit;
  entry->segments = digits[digit];
  if ( segment_levels )
    memcpy(entry->levels, segment_levels, 8);
  else
    memset(entry->levels, 0xff, 8);
  entry->is_digit = true;
  if ( ++queue_in >= LED_QUEUE )
    queue_in = 0;
  if ( queue_in == queue_out ) {
    sprintf(buffer, "LED Queue Full!");
    DataWindow->AddMessage(buffer, 0xb0);
  }
  return true;
}
// 52ac80
//---------------------------------------------------------------------------
