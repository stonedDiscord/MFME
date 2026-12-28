//
//
//	lamp.cpp
//
//  (C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include <stdio.h>
#include <stdlib.h>
#include "lamp.h"
#include "diag.h"
#include "interface.h"
#include "shared.h"
#include "systembase.h"

// brightness for the last three strobes of a lamp, for each level_table	// a97376
static const Byte strobe_levels[2][8] = {
  { 0x00, 0xff, 0x80, 0xff, 0x00, 0x80, 0x00, 0xff },
  { 0x00, 0x80, 0x80, 0xc0, 0x80, 0x80, 0xc0, 0xff }
};
static const int fade_levels[16] = {										// a97388
  0x32, 0x50, 0x64, 0x78, 0x8c, 0xa0, 0xb4, 0xcd,
  0xd2, 0xd7, 0xdc, 0xe1, 0xe6, 0xeb, 0xf2, 0xff
};
static const Byte dim_levels[8] = {											// a973f2
  0x28, 0x46, 0x64, 0x82, 0xa0, 0xbe, 0xdc, 0xff
};
// 0 off, 1 on, 2 dim for the last four strobes								// a973fa
static const Byte history_state[16] = {
  0, 0, 0, 1, 0, 2, 1, 1, 0, 0, 2, 1, 0, 1, 1, 1
};
//---------------------------------------------------------------------------
lamps::lamps()
{
  links = MainForm->LampLinks;
  queue_out = 0;
  queue_in = 0;
  level_table = 0;
  reset(false);
}
// 51eba8
//---------------------------------------------------------------------------
void lamp_strobe8::reset(void)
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
// 51ec5c
//---------------------------------------------------------------------------
void lamp_strobe8::select(int col, int now)
{
unsigned int elapsed = now - time;

  if ( elapsed > 100 ) {
    duration = elapsed;
    times[col] = now;
  }
  time = now;
}
// 51ec94
//---------------------------------------------------------------------------
bool lamp_strobe8::write(int col, Byte data, int now, bool enabled)
{
bool changed = false;

  if ( !enabled )
    data = 0;
  if ( col != column ) {
    if ( count ) {
      if ( count == 1 ) {
        ptr->time = now;
        ptr->data = 0;
        count++;
        ptr++;
      }
      changed = decode();
      count = 0;
      ptr = writes;
    }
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
// 51ecac
//---------------------------------------------------------------------------
bool lamp_strobe8::write_overscan(int col, Byte data, int now, int)
{
bool changed = false;

  if ( count < 8 ) {
    ptr->time = now;
    ptr->data = data;
    count++;
    ptr++;
  }
  if ( col == -1 || ( column != -1 && col != column ) ) {
    int length = writes[count-1].time - writes[0].time;
    if ( length < 28000 )
      changed = decode();
    else if ( writes[0].data ) {
      sprintf(buffer, "Overscan strobe %d writes %d duration %d data %02x", column, count, length, writes[0].data);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    count = 0;
    ptr = writes;
  }
  column = col;
  return changed;
}
// 51ed18
//---------------------------------------------------------------------------
bool lamp_strobe8::decode(void)
{
bool changed = false;
unsigned int length = 0;
Byte mask = 1;
lamp_t *lamp;

  if ( count )
    length = writes[count-1].time - writes[0].time;
  if ( duration )
    length = duration - 250;
  if ( length == 0 )
    length = 1;
  lamp = &parent->lamp[base + (Byte)column * 8];
  do {
    unsigned int start = 0, end = 0, level;
    bool alternate;

    for ( unsigned int i = 0; i < count; i++ ) {
      if ( writes[i].data & mask ) {
        if ( start == 0 )
          start = writes[i].time;
      } else if ( start ) {
        if ( writes[i].time - start > 24 ) {
          end = writes[i].time;
          break;
        }
        start = 0;
      }
    }
    lamp->history <<= 1;
    int lit = end - start;
    if ( lit ) {
      lamp->history |= 1;
      level = (unsigned int)(lit * 0xff) / length;
      if ( level > 0xff )
        level = 0xff;
    } else
      level = 0;
    // a lamp driven on every other strobe is shown at half brightness
    alternate = (lamp->history & 15) == 5 || (lamp->history & 15) == 10;
    if ( alternate )
      level = 0x80;
    if ( lit ) {
      if ( !lamp->on || abs((int)(lamp->brightness - level)) >= 7 ) {
        lamp->brightness = level;
        if ( !lamp->on )
          lamp->pulse = 1;
        lamp->on = true;
        changed |= parent->show(lamp);
      }
    } else if ( lamp->on && !alternate ) {
      lamp->on = false;
      lamp->pulse = 0;
      changed |= parent->show(lamp);
    }
    mask <<= 1;
    lamp++;
  } while ( mask );
  return changed;
}
// 51edbc
//---------------------------------------------------------------------------
void lamp_strobe16::reset(void)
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
  last = 0;
  super = false;
  levels = strobe_levels[parent->level_table];
}
// 51ef4c
//---------------------------------------------------------------------------
bool lamp_strobe16::write_low(int col, int data, int now)
{
bool changed = false;

  if ( col != column ) {
    changed = decode(-1);
    halves = 0;
    column = col;
  }
  if ( (halves & 1) && count < 8 ) {
    count++;
    ptr++;
    halves = 0;
  }
  if ( count < 8 ) {
    ptr->time = now;
    ptr->data = (ptr->data & 0xff00) | data;
    halves |= 1;
    if ( halves & 2 ) {
      count++;
      ptr++;
      halves = 0;
    }
  }
  return changed;
}
// 51efb0
//---------------------------------------------------------------------------
bool lamp_strobe16::write_high(int col, int data, int now)
{
bool changed = false;

  if ( col != column ) {
    changed = decode(-1);
    column = col;
    halves = 0;
  }
  if ( (halves & 2) && count < 8 ) {
    count++;
    ptr++;
    halves = 0;
  }
  if ( count < 8 ) {
    ptr->time = now;
    ptr->data = (ptr->data & 0xff) | (data << 8);
    halves |= 2;
    if ( halves & 1 ) {
      count++;
      ptr++;
      halves = 0;
    }
  }
  return changed;
}
// 51f028
//---------------------------------------------------------------------------
bool lamp_strobe16::write(int col, int data, int now, int level)
{
bool changed = false;

  if ( col != column ) {
    if ( super ) {
      count = 0;
      ptr = writes;
      super = false;
    }
    if ( count ) {
      if ( count == 1 ) {
        ptr->time = now;
        ptr->data = 0;
        count++;
        ptr++;
        changed = decode(level);
      } else if ( count > 2 )
        changed = decode(level);
      count = 0;
      ptr = writes;
    }
    column = col;
    halves = 0;
    last = 0;
  }
  if ( halves && count < 8 ) {
    count++;
    ptr++;
    halves = 0;
  }
  if ( count < 8 ) {
    ptr->time = now;
    ptr->data = data;
    count++;
    ptr++;
    last = data;
  }
  return changed;
}
// 51f0dc
//---------------------------------------------------------------------------
// The column is switched off
bool lamp_strobe16::stop(int col, int now)
{
unsigned int time = now - unk54;

  if ( time > 100 ) {
    duration = time;
    times[col] = now;
  }
  if ( col == column && count == 8 && !super ) {
    super_bright();
    return true;
  }
  unk54 = now;
  return false;
}
// 51f0a4
//---------------------------------------------------------------------------
// The strobe has stopped, so the lamps in this column are overdriven
bool lamp_strobe16::super_bright(void)
{
bool changed = false;
int col, i, mask;
lamp_t *lamp;

  super = true;
  for ( col = 0; col < 16; col++ ) {
    lamp = &parent->lamp[col * 16];
    if ( col == column ) {
      for ( i = 0, mask = 1; i < 16; i++, mask <<= 1, lamp++ ) {
        if ( last & mask ) {
          lamp->on = true;
          lamp->brightness = 0x1ff;
          changed |= parent->show(lamp);
          sprintf(buffer, "Lamp %d Super Bright", lamp->nbr);
          DataWindow->AddMessage(buffer, 0xb0);
        } else if ( lamp->on ) {
          lamp->on = false;
          changed |= parent->show(lamp);
        }
      }
    } else {
      for ( i = 0; i < 16; i++, lamp++ )
        if ( lamp->on ) {
          lamp->on = false;
          changed |= parent->show(lamp);
        }
    }
  }
  return changed;
}
// 51f198
//---------------------------------------------------------------------------
bool lamp_strobe16::decode(int level)
{
bool changed = false;
int length = 0;
Word mask = 1;
lamp_t *lamp;

  if ( count )
    length = writes[count-1].time - writes[0].time;
  if ( length == 0 )
    length = 1;
  lamp = &parent->lamp[(Byte)column * 16 + base];
  do {
    unsigned int start = 0, end = 0;
    int value = 0xff;

    for ( unsigned int i = 0; i < count; i++ ) {
      if ( writes[i].data & mask ) {
        if ( start == 0 )
          start = writes[i].time;
      } else if ( start ) {
        end = writes[i].time;
        break;
      }
    }
    lamp->history <<= 1;
    int lit = end - start;
    if ( lit ) {
      lamp->history |= 1;
      if ( level < 0 ) {
        value = lit * 0xff / length;
        if ( value > 0xff )
          value = 0xff;
      } else
        value = level;
    }
    value = levels[lamp->history & 7] * value / 0xff;
    if ( abs(value - lamp->brightness) > 2 ) {
      lamp->brightness = value;
      lamp->on = value != 0;
      changed |= parent->show(lamp);
    }
    mask <<= 1;
    lamp++;
  } while ( mask );
  return changed;
}
// 51f290
//---------------------------------------------------------------------------
bool lamps::reset(bool redraw)
{
bool changed = false;
int i;

  for ( i = 0; i < NBR_LAMPS; i++ ) {
    lamp[i].timer = 0;
    lamp[i].unk1c = 0;
    if ( redraw ) {
      lamp[i].on = false;
      show(&lamp[i]);
      changed = true;
    }
    lamp[i].on = false;
    lamp[i].hopper = 0;
    lamp[i].dim = 0;
    lamp[i].pulse = 0;
    lamp[i].brightness = 0;
    lamp[i].flash = 0;
    lamp[i].phase = 0;
    lamp[i].raw = 0;
    lamp[i].lit = 0;
    lamp[i].history = 0;
    lamp[i].nbr = i;
  }
  dimmed.clear();
  pending.clear();
  pwm.clear();
  for ( i = 0; i < NBR_FLASH; i++ ) {
    flash[i].count = 0;
    flash[i].period[0] = 0;
    flash[i].period[1] = 0;
    flash[i].phase = 0;
    flash[i].list.clear();
  }
  for ( i = 0; i < 16; i++ )
    brightness[i] = 0xff;
  for ( i = 0; i < 0x20; i++ ) {
    lit[i] = 0;
    lit[i + 0x20] = 0;
    dimmable[i] = 0;
  }
  for ( i = 0; i < 4; i++ ) {
    strobe8[i].parent = this;
    strobe8[i].reset();
    strobe8[i].base = i * 64;
    strobe8[i].id = i + 1;
  }
  for ( i = 0; i < 2; i++ ) {
    strobe16[i].parent = this;
    strobe16[i].reset();
    strobe16[i].base = i * 128;
    strobe16[i].id = i + 1;
  }
  flashing = false;
  show_brightness = true;
  return changed;
}
// 51f3d4
//---------------------------------------------------------------------------
// Fixes the state of PWM lamps that have not been written for a whole period
bool lamps::settle(int now)
{
bool changed = false;
lamp_list::node *node = pwm.first, *next;

  do {
    next = node->next;
    lamp_t *lamp = node->lamp;
    if ( now - lamp->expires >= 0 ) {
      lamp->on = lamp->target;
      lamp->brightness = lamp->target ? 0xff : 0;
      changed |= show(lamp);
      pwm.remove(lamp);
    }
    node = next;
  } while ( node != pwm.end() );
  return changed;
}
// 51f54c
//---------------------------------------------------------------------------
bool lamps::update(void)
{
bool changed = false;
int i;

  if ( flashing ) {
    for ( i = 0; i < NBR_FLASH; i++ ) {
      if ( --flash[i].count < 0 ) {
        flash[i].phase = 1 - flash[i].phase;
        flash[i].count = flash[i].period[flash[i].phase];
        if ( flash[i].list.count )
          if ( flash_group(&flash[i]) )
            changed = true;
      }
    }
  }
  if ( pending.count ) {
    lamp_list::node *node = pending.first;
    do {
      lamp_t *lamp = node->lamp;
      node = node->next;
      if ( lamp->timer > 0 && --lamp->timer == 0 ) {
        changed |= show(lamp);
        pending.remove(lamp);
      }
    } while ( node != pending.end() );
  }
  return changed;
}
// 51f5b8
//---------------------------------------------------------------------------
bool lamps::flash_group(lamp_flash *group)
{
bool changed = false;
Byte phase = group->phase;
lamp_list::node *node = group->list.first;

  do {
    lamp_t *lamp = node->lamp;
    if ( lamp->lit && lamp->timer == 0 ) {
      bool on = phase != lamp->phase;
      if ( on != lamp->on ) {
        lamp->on = on;
        changed |= show(lamp);
      }
    }
    node = node->next;
  } while ( node != group->list.end() );
  return changed;
}
// 51f668
//---------------------------------------------------------------------------
bool lamps::dim_group(lamp_list *list, Byte level)
{
bool changed = false;
int value = dim_levels[level];
lamp_list::node *node = list->first;

  do {
    lamp_t *lamp = node->lamp;
    if ( lamp->dim && lamp->brightness != value ) {
      lamp->brightness = value;
      if ( lamp->on && !lamp->flash )
        changed |= show(lamp);
    }
    node = node->next;
  } while ( node != list->end() );
  return changed;
}
// 51f6dc
//---------------------------------------------------------------------------
bool lamps::set_dim_level(Byte level)
{
  level &= 7;
  if ( level == dim_level )
    return false;
  dim_level = level;
  return dimmed.count && dim_group(&dimmed, level);
}
// 51f740
//---------------------------------------------------------------------------
void lamps::set_flash_rate(Byte rate, Word periods)
{
int on, off;

  if ( rate < NBR_FLASH ) {
    on = periods >> 8;
    if ( on == 1 )
      on = 2;
    flash[rate].period[1] = on * 12;
    off = periods & 0xff;
    if ( off == 1 )
      off = 2;
    flash[rate].period[0] = off * 12;
  }
  flashing = true;
}
// 51f784
//---------------------------------------------------------------------------
bool lamps::write_history(Byte data, Byte column, Byte bank)
{
bool changed = false;
lamp_t *ptr = &lamp[bank + column * 8];
int i;

  for ( i = 0; i < 8; i++, ptr++, data >>= 1 ) {
    ptr->history = (ptr->history << 1) | (data & 1);
    switch ( history_state[ptr->history & 15] ) {
      case 0:
        if ( ptr->on ) {
          ptr->on = false;
          ptr->brightness = 0xff;
          changed |= show(ptr);
        }
        break;
      case 1:
        if ( !ptr->on || ptr->brightness == 0x3c ) {
          ptr->on = true;
          ptr->brightness = 0xff;
          changed |= show(ptr);
        }
        break;
      case 2:
        if ( ptr->brightness != 0x3c ) {
          ptr->on = true;
          ptr->brightness = 0x3c;
          changed |= show(ptr);
        }
        break;
    }
  }
  return changed;
}
// 51f80c
//---------------------------------------------------------------------------
bool lamps::write16(Word data, Byte column, Byte persistance)
{
bool changed = false;
lamp_t *ptr = &lamp[column * 16];
int i;

  for ( i = 0; i < 16; i++, ptr++, data >>= 1 ) {
    if ( data & 1 ) {
      if ( !ptr->on ) {
        ptr->on = true;
        ptr->brightness = 0xff;
        changed |= show(ptr);
      }
      if ( persistance )
        ptr->timer = persistance;
    } else if ( ptr->on ) {
      ptr->on = false;
      changed |= show(ptr);
    }
  }
  return changed;
}
// 51f8e8
//---------------------------------------------------------------------------
bool lamps::write16_dim(Word data, Byte column, Word dim)
{
bool changed = false;
lamp_t *ptr = &lamp[column * 16];
int i;

  for ( i = 0; i < 16; i++, ptr++, data >>= 1, dim >>= 1 ) {
    int level = (dim & 1) ? 0x7f : 0xff;
    if ( (data | dim) & 1 ) {
      if ( !ptr->on || ptr->brightness != level ) {
        ptr->on = true;
        ptr->brightness = level;
        changed |= show(ptr);
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      changed |= show(ptr);
    }
  }
  return changed;
}
// 51f974
//---------------------------------------------------------------------------
// One lamp driven on and off faster than it can follow
bool lamps::write_pwm(Word nbr, int state, int now, unsigned int period)
{
bool changed = false;
lamp_t *ptr = &lamp[nbr];
int value = state ? 0xff : 0;

  if ( value != ptr->timer ) {
    ptr->timer = value;
    if ( value ) {
      ptr->on = true;
      ptr->target = true;
      ptr->off_time = now - ptr->changed;
    } else {
      ptr->on = false;
      ptr->target = false;
      ptr->on_time = now - ptr->changed;
    }
    ptr->expires = period + now;
    time = now;
    if ( (unsigned int)(now - ptr->changed) < period ) {
      ptr->on = true;
      int level = (unsigned int)(ptr->on_time * 100) / (unsigned int)(ptr->on_time + ptr->off_time) * 0xff / 100;
      pwm.to_end(ptr);
      if ( ptr->brightness != level ) {
        ptr->brightness = level;
        changed = show(ptr);
      }
    } else if ( period == 0 ) {
      ptr->brightness = ptr->on ? 0xff : 0;
      changed = show(ptr);
    } else
      pwm.add(ptr);
    ptr->changed = now;
  }
  return changed;
}
// 51fa10
//---------------------------------------------------------------------------
// MPU5 style lamp byte: bit 7 phase, bit 6 dimmable, bits 3-1 flash rate, bit 0 on.
// The change is shown by update()
bool lamps::write_serial(int nbr, Byte data, int now)
{
lamp_t *ptr;
Byte diff, rate;

  if ( nbr >= 0x200 )
    return false;
  ptr = &lamp[nbr];
  diff = ptr->raw ^ data;
  ptr->changed = now;
  if ( !diff )
    return false;

  ptr->raw = data;
  ptr->phase = data >> 7;
  if ( diff & 0x40 ) {
    if ( data & 0x40 ) {
      dimmed.add(ptr);
      ptr->brightness = dim_levels[dim_level];
    } else {
      dimmed.remove(ptr);
      ptr->brightness = 0xff;
    }
    if ( ptr->timer == 0 )
      pending.add(ptr);
    ptr->timer = 1;
    ptr->dim = (data >> 6) & 1;
  }
  if ( diff & 0x0e ) {
    rate = (data >> 1) & 7;
    if ( rate > NBR_FLASH ) {
      rate = NBR_FLASH;
      sprintf(buffer, "Bad Flashrate %d lamp %d value %02x", rate, nbr, data);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    if ( rate ) {
      flash[rate-1].list.add(ptr);
      if ( !ptr->flash && (data & 1) ) {
        bool on = flash[rate-1].phase != ptr->phase;
        if ( on != ptr->on ) {
          ptr->on = on;
          if ( ptr->timer == 0 )
            pending.add(ptr);
          ptr->timer = 10;
        }
      }
    } else if ( (data & 1) && !ptr->on ) {
      ptr->on = true;
      if ( ptr->timer == 0 )
        pending.add(ptr);
      ptr->timer = 10;
    }
    if ( ptr->flash )
      flash[ptr->flash-1].list.remove(ptr);
    ptr->flash = rate;
  }
  if ( diff & 1 ) {
    if ( data & 1 ) {
      ptr->brightness = ptr->dim ? dim_levels[dim_level] : 0xff;
      if ( !ptr->on && ( !ptr->flash || flash[ptr->flash-1].phase != ptr->phase ) ) {
        ptr->on = true;
        if ( ptr->timer == 0 )
          pending.add(ptr);
        ptr->timer = 10;
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      if ( ptr->timer == 0 )
        pending.add(ptr);
      ptr->timer = 10;
    }
    ptr->lit = data & 1;
  }
  return false;
}
// 51fb24
//---------------------------------------------------------------------------
// Unmultiplexed outputs shown as lamps
bool lamps::write_lines(Word data, int base, Byte nbr)
{
bool changed = false;
lamp_t *ptr = &lamp[base];

  for ( ; nbr; nbr--, ptr++, data >>= 1 ) {
    if ( data & 1 ) {
      if ( ptr->timer == 0 ) {
        ptr->on = true;
        ptr->timer = 0xff;
        ptr->brightness = 0xff;
        changed |= show(ptr);
      }
    } else if ( ptr->timer == 0xff ) {
      ptr->on = false;
      ptr->timer = 0;
      ptr->brightness = 0;
      changed |= show(ptr);
    }
  }
  return changed;
}
// 51fde0
//---------------------------------------------------------------------------
bool lamps::write_bank(int column, int bank, Byte data)
{
bool changed = false;
int index = bank ? column + 16 : column;
lamp_t *ptr = &lamp[(bank ? 0x80 : 0) + column * 8];
Byte dims = dimmable[index];
Byte state = lit[index];
Byte mask;

  for ( mask = 1; mask; mask <<= 1, ptr++ ) {
    ptr->history = (ptr->history << 1) | ((data & mask) != 0);
    if ( data & mask ) {
      int level = (dims & mask) ? brightness[index >> 1] : 0xff;
      if ( !ptr->on || ptr->brightness != level ) {
        ptr->brightness = level;
        ptr->on = true;
        state |= mask;
        changed |= show(ptr);
      }
    } else if ( ptr->on ) {
      ptr->on = false;
      state &= ~mask;
      changed |= show(ptr);
    }
  }
  lit[index] = state;
  return changed;
}
// 51fe70
//---------------------------------------------------------------------------
bool lamps::set_brightness(int bank, int level)
{
bool changed = false;
Byte lit1, lit2, dim1, dim2, mask;
lamp_t *ptr;

  if ( brightness[bank] == level )
    return false;
  brightness[bank] = level;
  lit1 = lit[bank * 2];
  lit2 = lit[bank * 2 + 1];
  if ( !lit1 && !lit2 )
    return false;
  dim1 = dimmable[bank * 2];
  dim2 = dimmable[bank * 2 + 1];
  ptr = &lamp[bank * 16];
  for ( mask = 1; mask; mask <<= 1, ptr++ ) {
    if ( lit1 & dim1 & mask ) {
      ptr[0].brightness = level;
      changed |= show(&ptr[0]);
    }
    if ( lit2 & dim2 & mask ) {
      ptr[8].brightness = level;
      changed |= show(&ptr[8]);
    }
  }
  return changed;
}
// 51ff68
//---------------------------------------------------------------------------
// Lamps fading between two patterns, level 0-15
bool lamps::write_fade(Byte bank, Byte column, Byte data, Byte previous, Byte level)
{
bool changed = false;
lamp_t *ptr = &lamp[bank + column * 8];
Byte mask;

  for ( mask = 1; mask; mask <<= 1, ptr++ ) {
    bool on = false;
    int value = 0xff;
    if ( data & mask ) {
      on = true;
      if ( !(previous & mask) )
        value = (Byte)fade_levels[level];
    } else if ( previous & mask ) {
      on = true;
      value = (Byte)fade_levels[15 - level];
    }
    if ( on == ptr->on && ( value == ptr->brightness || !ptr->on ) )
      ptr->lit = 2;
    else {
      ptr->brightness = value;
      ptr->on = on;
      changed |= show(ptr);
    }
  }
  return changed;
}
// 520030
//---------------------------------------------------------------------------
lamp_list::lamp_list()
{
int i;

  for ( i = 0; i < NBR_LAMPS; i++ ) {
    nodes[i].next = NULL;
    nodes[i].prev = NULL;
    nodes[i].used = false;
    nodes[i].lamp = NULL;
  }
  last = end();
  first = end();
  count = 0;
}
// 5200dc
//---------------------------------------------------------------------------
void lamp_list::add(lamp_t *lamp)
{
node *ptr = &nodes[lamp->nbr];

  if ( ptr->used ) {
    sprintf(buffer, "%d already in list", lamp->nbr);
    DataWindow->AddMessage(buffer, 0xb0);
    return;
  }
  ptr->used = true;
  ptr->lamp = lamp;
  ptr->next = end();
  ptr->prev = last;
  last->next = ptr;
  last = ptr;
  count++;
}
// 520134
//---------------------------------------------------------------------------
void lamp_list::remove(lamp_t *lamp)
{
node *ptr = &nodes[lamp->nbr];

  if ( !ptr->used ) {
    sprintf(buffer, "%d not in list", lamp->nbr);
    DataWindow->AddMessage(buffer, 0xb0);
    return;
  }
  ptr->used = false;
  ptr->prev->next = ptr->next;
  ptr->next->prev = ptr->prev;
  ptr->prev = NULL;
  ptr->next = NULL;
  ptr->lamp = NULL;
  count--;
}
// 52018c
//---------------------------------------------------------------------------
void lamp_list::to_end(lamp_t *lamp)
{
node *ptr = &nodes[lamp->nbr];

  if ( ptr->used && count > 1 ) {
    ptr->prev->next = ptr->next;
    ptr->next->prev = ptr->prev;
    ptr->next = end();
    ptr->prev = last;
    last->next = ptr;
    last = ptr;
  }
}
// 5201e8
//---------------------------------------------------------------------------
void lamp_list::clear(void)
{
  if ( count ) {
    node *ptr = first, *next;
    do {
      next = ptr->next;
      ptr->next = NULL;
      ptr->prev = NULL;
      ptr->lamp = NULL;
      ptr->used = false;
      ptr = next;
    } while ( ptr != end() );
    count = 0;
  }
  last = end();
  first = end();
}
// 520220
//---------------------------------------------------------------------------
void lamps::clear(int base, int nbr)
{
int i;

  for ( i = base; i < base + nbr; i++ ) {
    if ( lamp[i].on ) {
      lamp[i].on = false;
      lamp[i].timer = 0;
      lamp[i].brightness = 0;
      lamp[i].pulse = 0;
      show(&lamp[i]);
    }
    lamp[i].history = 0;
  }
}
// 520254
//---------------------------------------------------------------------------
// Reports and clears new pulses on a column, numbered from 1
bool lamps::pulsed(Byte mask, Byte column)
{
bool ret = false;
lamp_t *ptr = &lamp[column * 8 - 8];
Byte bit;

  for ( bit = 1; bit; bit <<= 1, ptr++ )
    if ( (mask & bit) && ptr->pulse ) {
      ptr->pulse = 0;
      ret = true;
    }
  return ret;
}
// 5202ac
//---------------------------------------------------------------------------
// Shows the first lamps with or without their brightness
void lamps::set_show_brightness(int nbr, bool state)
{
int i;

  if ( state != show_brightness ) {
    show_brightness = state;
    for ( i = 0; i < nbr; i++ )
      show(&lamp[i]);
  }
}
// 5202e8
//---------------------------------------------------------------------------
// Queues a lamp for the window if the layout shows it, and drives lamp hoppers
bool lamps::show(lamp_t *ptr)
{
bool queued = false;
int nbr = ptr->nbr;
LampLink *link;

  for ( link = links[nbr]; link; link = link->next ) {
    if ( link->lamp->Visible || DesignMode ) {
      change *entry = &queue[queue_in];
      entry->lamp = ptr;
      entry->on = ptr->on;
      entry->nbr = nbr;
      entry->brightness = show_brightness ? ptr->brightness : 0;
      if ( ++queue_in >= LAMP_QUEUE )
        queue_in = 0;
      if ( queue_in == queue_out ) {
        sprintf(buffer, "Lamp Queue Full!");
        DataWindow->AddMessage(buffer, 0xb0);
      }
      queued = true;
      break;
    }
  }
  if ( LampHoppers[nbr].drive && ptr->on != ptr->hopper ) {
    DriveLampHopper(nbr, ptr->on);
    ptr->hopper = ptr->on;
  }
  return queued;
}
// 52031c
//---------------------------------------------------------------------------
// Two groups of three lamps in one column, taken from bits 2-0 and 6-4
bool lamps::write_triple(Byte data, int column)
{
bool changed = false;
lamp_t *ptr = &lamp[0x100 + column];
Byte mask = 4;
int i, j;

  for ( i = 0; i < 3; i++, mask >>= 1, ptr += 8 )
    for ( j = 0; j < 2; j++ ) {
      if ( data & (mask << (j * 4)) ) {
        if ( !ptr[j].on ) {
          ptr[j].on = true;
          ptr[j].brightness = 0xff;
          changed |= show(&ptr[j]);
        }
      } else if ( ptr[j].on ) {
        ptr[j].on = false;
        changed |= show(&ptr[j]);
      }
    }
  return changed;
}
// 520418
//---------------------------------------------------------------------------
