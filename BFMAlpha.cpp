//---------------------------------------------------------------------------
//	BFMAlpha.cpp
//
//	(C) C.J.Wren 2003
//	Addresses in comments refer to MFME v20.1
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include "BFMAlpha.h"
#include "diag.h"

extern char buffer[];
//---------------------------------------------------------------------------

BFMalpha::BFMalpha()
{
  reset(10000);
  queue_in = 0;
  queue_out = 0;
}
// 4119cc
//---------------------------------------------------------------------------

// Flashes the characters that are marked. Returns true if the last one of
// them has to be drawn.

bool BFMalpha::update(int time)
{
  bool changed = false;
  int i;

  if ( flashtimer ) {
    flashtimer -= time;
    if ( flashtimer <= 0 ) {
      flashtimer += period * flashrate;
      flash = !flash;
      for ( i = 0; i < 16; i++ )
        if ( text.chs[i] & BFM_FLASH ) {
          if ( flash )
            text.chs[i] |= BFM_FLASH_OFF;
          else
            text.chs[i] &= ~BFM_FLASH_OFF;
          changed = show(false);
        }
    }
  }
  return changed;
}
// 411a58
//---------------------------------------------------------------------------

void BFMalpha::reset(int new_period)
{
  period = new_period;
  clk = 0;
  ch_pos = 0;
  clks = 0;
  nbr_digits = 16;
  text.clear();
  last.clear();
  intensity = 31;
  ch = 0;
  intensity_next = false;
  clearmode = 0;
  window_start = 0;
  window_end = 15;
  mode = 0;
  flashrate = 0;
  flashcontrol = 0;
  flash = false;
  flashtimer = 0;
  enabled = false;
  scroll_left = false;
  scroll_right = false;
}
// 411ad8
//---------------------------------------------------------------------------

bool BFMalpha::enable(Byte state, Byte clock)
{
  bool changed = false;

  if ( state )
    enabled = true;
  else if ( enabled ) {
    enabled = false;
    reset(period);
    changed = true;
  }
  clk = clock;
  return changed;
}
// 411b5c
//---------------------------------------------------------------------------

bool BFMalpha::write_all(int Reset, int Clock, int Data)
{
  bool changed = false;
  bool clock = Clock != 0;

  if ( Reset ) {
    if ( enabled ) {
      reset(period);
      enabled = false;
      clk = clock;
    }
    changed = true;
  } else {
    enabled = true;
    if ( clock != (bool)clk ) {
      changed = write_clock(clock, Data == 0);
      clk = clock;
    }
  }
  return changed;
}
// 411b94
//---------------------------------------------------------------------------

bool BFMalpha::write_clock(int c, int data)
{
  bool changed = false;
  bool clock = c != 0;

  if ( clock != (bool)clk ) {
    if ( !clock ) {
      ch = (ch << 1) | (data != 0);
      clks++;
      if ( clks == 8 ) {
        clks = 0;
        changed = do_char(ch);
      }
    }
    clk = clock;
  }
  return changed;
}
// 411c0c
//---------------------------------------------------------------------------

// Returns true if there is something to draw

bool BFMalpha::do_char(int x)
{
  bool changed = false, intensity_changed = false;
  int *ptr;
  int i;

  if ( !enabled )
    return false;
  if ( intensity_next ) {
    x &= 7;
    old_intensity = intensity;
    intensity = x ? (7 - x) * 4 : 31;
    if ( intensity != old_intensity )
      changed = intensity_changed = true;
    intensity_next = false;
  } else if ( clearmode ) {
    if ( clearmode == 0xb8 ) {
      for ( i = 0; i < window_start; i++ )
        text.chs[i] = x;
      for ( i = window_end + 1; i < 16; i++ )
        text.chs[i] = x;
    } else {
      sprintf(buffer, "Unknown Clear Mode %02X", clearmode);
      DataWindow->AddMessage(buffer, 0xb0);
    }
    clearmode = 0;
    return true;
  } else if ( (x & 0x80) && !skip ) {
    changed = command(x);
    has_last = false;
  } else {
    if ( skip ) {
      custom = (custom >> 8) | (x << 8);
      skip--;
      if ( skip )
        return false;
      x = custom | BFM_CUSTOM;
      if ( custom & 0x100 )
        x |= BFM_FLASH;
    }
    if ( x == '%' || x == '&' || x == ';' ) {
      if ( x == '%' )
        text.chs[last_pos] |= BFM_FLASH;
      x = -1;
    } else if ( x == ':' ) {
      skip = 2;
      custom = 0;
      return false;
    }
    if ( x >= 0 ) {
      if ( x == '.' || x == ',' ) {
        if ( !(text.chs[last_pos] & BFM_POINT) )
          changed = true;
        text.chs[last_pos] |= x << 8;
        has_last = false;
      } else {
        // a new character is written without point: remove that of the last one
        if ( has_last && (text.chs[last_pos] & BFM_POINT) && !(text.chs[last_pos] & BFM_CUSTOM) ) {
          text.chs[last_pos] &= ~BFM_POINT;
          changed = true;
        }
        last_pos = ch_pos;
        has_last = true;
        if ( mode == 2 && ch_pos >= window_end && scroll_left ) {
          for ( i = window_start; i < window_end; i++ )
            text.chs[i] = text.chs[i + 1];
          text.chs[window_end] = 0;
        }
        if ( mode == 3 && ch_pos <= window_start && scroll_right ) {
          for ( i = window_end; i > window_start; i-- )
            text.chs[i] = text.chs[i - 1];
          text.chs[window_start] = 0;
        }
        ptr = &text.chs[ch_pos];
        if ( (*ptr & (BFM_FLASH | BFM_CUSTOM | 0xffff)) != x )
          changed = true;
        *ptr &= ~(BFM_FLASH | BFM_FLASH_OFF | BFM_CUSTOM | 0xffff);
        *ptr |= x;
        switch ( mode ) {
          case 0:				// left rotate
            ch_pos = (ch_pos + 1) & 0x0f;
            break;
          case 1:				// right rotate
            ch_pos = (ch_pos - 1) & 0x0f;
            break;
          case 2:				// left scroll
            if ( ch_pos < window_end ) {
              ch_pos++;
              scroll_left = false;
            } else
              scroll_left = true;
            break;
          case 3:				// right scroll
            if ( ch_pos > window_start ) {
              ch_pos--;
              scroll_right = false;
            } else
              scroll_right = true;
            break;
        }
      }
    }
  }
  return changed ? show(intensity_changed) : false;
}
// 411c68
//---------------------------------------------------------------------------

bool BFMalpha::command(int x)
{
  bool changed = false;
  int i;

  switch ( x & 0xf0 ) {
    case 0x80:					// display blanking
      switch ( x ) {
        case 0x80:
          for ( i = 0; i < 16; i++ )
            text.chs[i] |= BFM_BLANK;
          changed = true;
          break;
        case 0x81:
          for ( i = 0; i < window_start; i++ )
            text.chs[i] |= BFM_BLANK;
          for ( i = window_end + 1; i < 16; i++ )
            text.chs[i] |= BFM_BLANK;
          changed = true;
          break;
        case 0x82:
          for ( i = window_start; i < window_end + 1; i++ )
            text.chs[i] |= BFM_BLANK;
          changed = true;
          break;
        case 0x83:
          for ( i = 0; i < 16; i++ )
            text.chs[i] &= ~BFM_BLANK;
          changed = true;
          break;
        case 0x84:
          intensity_next = true;
          break;
      }
      break;
    case 0x90:					// buffer pointer
      ch_pos = x & 0x0f;
      if ( ch_pos >= window_end && mode == 2 )
        scroll_left = true;
      if ( ch_pos <= window_start && mode == 3 )
        scroll_right = true;
      break;
    case 0xa0:					// display mode
      if ( x <= 0xa3 )
        mode = x & 3;
      break;
    case 0xb0:					// clear display
      switch ( x ) {
        case 0xb1:
          for ( i = window_start; i < window_end; i++ )
            text.chs[i] = 0x20;
          changed = true;
          break;
        case 0xb2:
          for ( i = 0; i < window_start; i++ )
            text.chs[i] = 0x20;
          for ( i = window_end + 1; i < 16; i++ )
            text.chs[i] = 0x20;
          changed = true;
          break;
        case 0xb3:
          for ( i = 0; i < 16; i++ )
            text.chs[i] = 0x20;
          changed = true;
          break;
        case 0xb8:				// the next byte is written outside the window
          clearmode = x;
          break;
      }
      break;
    case 0xc0:					// flash rate
      flashrate = x & 0x0f;
      if ( flashrate )
        flashtimer = period * flashrate;
      else {
        flashtimer = 0;
        if ( flash ) {
          flash = false;
          changed = true;
        }
      }
      break;
    case 0xd0:					// flash control
      flashcontrol = x & 0x0f;
      switch ( flashcontrol ) {
        case 0:
          for ( i = 0; i < 16; i++ )
            text.chs[i] &= ~(BFM_FLASH | BFM_FLASH_OFF);
          changed = true;
          break;
        case 1:					// inside the window
          for ( i = 0; i < 16; i++ )
            if ( i >= window_start && i <= window_end )
              text.chs[i] |= BFM_FLASH;
            else
              text.chs[i] &= ~BFM_FLASH;
          changed = true;
          break;
        case 2:					// outside the window
          for ( i = 0; i < 16; i++ )
            if ( i < window_start || i > window_end )
              text.chs[i] |= BFM_FLASH;
            else
              text.chs[i] &= ~BFM_FLASH;
          changed = true;
          break;
        case 3:
          for ( i = 0; i < 16; i++ )
            text.chs[i] |= BFM_FLASH;
          changed = true;
          break;
      }
      break;
    case 0xe0:
      window_start = x & 0x0f;
      break;
    case 0xf0:
      window_end = x & 0x0f;
      break;
  }
  return changed;
}
// 412064
//---------------------------------------------------------------------------

// Queues the display for the window if it is different from what was sent last

bool BFMalpha::show(bool intensity_changed)
{
  alpha::change *ptr;
  bool text_changed = text.differs(last);

  if ( !intensity_changed && !text_changed )
    return false;
  ptr = &queue[queue_in];
  ptr->intensity = intensity;
  ptr->intensity_changed = intensity_changed;
  if ( text_changed )
    ptr->text = text;
  ptr->text_changed = text_changed;
  if ( ++queue_in >= ALPHA_QUEUE )
    queue_in = 0;
  last = text;
  return true;
}
// 412434
//---------------------------------------------------------------------------
