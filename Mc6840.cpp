//
//
//	mc6840.cpp
//
//	(C) C.J.Wren 1998
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "mc6840.h"

#define CR_RESET     0x01     // timer 1 only, holds all timers
#define CR_PRESCALE  0x01     // timer 3 only, divide by 8
#define CR_INTERNAL  0x02
#define CR_DUAL8     0x04
#define CR_MODE      0x08
#define CR_NOINIT    0x10
#define CR_ONESHOT   0x20
#define CR_IRQ       0x40
#define CR_OUTPUT    0x80

//---------------------------------------------------------------------------
mc6840::mc6840()                                                    // 5b5c08
{
  for ( int i = 0; i < 3; i++ ) {
    timer[i].clock_link = NULL;
    timer[i].gate_link = NULL;
  }
  reset(1720000);
}
//---------------------------------------------------------------------------
void mc6840::reset(unsigned int Aclock_speed)                       // 5b5c50
{
  for ( int i = 0; i < 3; i++ ) {
    timer[i].lat = 0xffff;
    timer[i].cnt = 0xffff;
    timer[i].fired = 0;
    timer[i].gate = 0;
    timer[i].out = 0;
    timer[i].output = 0;
    timer[i].cycled = 0;
    timer[i].nbr = i;
    timer[i].mask = 1 << i;
  }
  timer[0].cr = CR_RESET;
  timer[1].cr = 0;
  timer[2].cr = 0;
  sr = 0;
  status_read = 0;
  prescaler = 0;
  output = 0;
  irq_mask = 0;
  clock_speed = Aclock_speed;
}
//---------------------------------------------------------------------------
Byte mc6840::read(Word offset)                                      // 5b5cd4
{
Byte ret;
mc6840_timer *t;

  switch ( offset & 7 ) {
    case 0:
      ret = 0xff;
      break;
    case 1:
      status_read = sr;
      ret = sr;
      break;
    case 2:
    case 4:
    case 6:
      t = &timer[((offset & 7) - 2) / 2];
      if ( t->mask & status_read ) {
        status_read &= ~t->mask;
        sr &= ~t->mask;
        if ( sr & irq_mask )
          sr |= 0x80;
        else
          sr &= ~0x80;
      }
      ret = t->cnt >> 8;
      LSB = t->cnt & 0xff;
      break;
    case 3:
    case 5:
    case 7:
      ret = LSB;
      break;
  }
  return ret;
}
//---------------------------------------------------------------------------
void mc6840::write(Word offset, Byte val)                           // 5b5d80
{
mc6840_timer *t;

  switch ( offset & 7 ) {
    case 0:
    case 1:
      if ( (offset & 7) == 1 )
        t = &timer[1];
      else if ( timer[1].cr & 1 )
        t = &timer[0];
      else
        t = &timer[2];
      t->cr = val;
      if ( val & CR_IRQ )
        irq_mask |= t->mask;
      else
        irq_mask &= ~t->mask;
      if ( !(val & CR_OUTPUT) ) {
        t->out = 0;
        t->output = 0;
      }
      if ( sr & irq_mask )
        sr |= 0x80;
      else
        sr &= ~0x80;
      if ( t->nbr == 0 && (t->cr & CR_RESET) ) {
        sr = 0;
        for ( int i = 0; i < 3; i++ ) {
          timer[i].cnt = timer[i].lat;
          timer[i].out = 0;
          timer[i].output = 0;
        }
      }
      break;
    case 2:
    case 4:
    case 6:
      MSB = val;
      break;
    case 3:
    case 5:
    case 7:
      t = &timer[((offset & 7) - 3) / 2];
      t->lat = (MSB << 8) | val;
      if ( !(t->cr & (CR_NOINIT | CR_MODE)) ) {
        t->cnt = t->lat;
        t->out = 0;
        t->output = 0;
        t->fired = 0;
      }
      sr &= ~t->mask;
      if ( sr & irq_mask )
        sr |= 0x80;
      else
        sr &= ~0x80;
      break;
  }
}
//---------------------------------------------------------------------------
void mc6840::tick(int clocks)                                       // 5b5eb8
{
  if ( timer[0].cr & CR_RESET )
    return;
  for ( ; clocks; clocks-- )
    for ( int i = 0; i < 3; i++ )
      if ( (timer[i].cr & (CR_MODE | CR_INTERNAL)) == CR_INTERNAL )
        tick_timer(&timer[i]);
}
//---------------------------------------------------------------------------
void mc6840::tick(void)                                             // 5b5ef8
{
  output = 0;
  if ( timer[0].cr & CR_RESET )
    return;
  for ( int i = 0; i < 3; i++ ) {
    if ( (timer[i].cr & (CR_MODE | CR_INTERNAL)) == CR_INTERNAL )
      tick_timer(&timer[i]);
    output ^= timer[i].output;
  }
}
//---------------------------------------------------------------------------
void mc6840::tick_timer(mc6840_timer *t)                            // 5b5f3c
{
unsigned int cr = t->cr;

  if ( t->nbr == 0 ) {
    if ( ++t->ticks >= clock_speed ) {
      t->freq = t->timeouts / 16;
      t->ticks = 0;
      t->timeouts = 0;
    }
  }
  if ( t->gate && !(cr & CR_ONESHOT) )
    return;
  if ( (cr & CR_PRESCALE) && t->nbr == 2 ) {
    if ( ++prescaler < 8 )
      return;
    prescaler = 0;
  }
  if ( !(cr & CR_DUAL8) ) {
    if ( t->cnt ) {
      t->cnt--;
      return;
    }
    t->cnt = t->lat;
    t->timeouts++;
    if ( t->fired )
      return;
    sr |= ((cr & CR_IRQ) << 1) | t->mask;
    t->out ^= 1;
    set_output(t);
    if ( (cr & (CR_ONESHOT | CR_MODE)) == CR_ONESHOT && t->out )
      t->fired = 1;
  } else {
    if ( t->cnt & 0xff ) {
      t->cnt--;
      return;
    }
    if ( !(t->cnt & 0xff00) ) {
      t->cnt = t->lat;
      t->timeouts++;
      sr |= ((cr & CR_IRQ) << 1) | t->mask;
      if ( (cr & (CR_ONESHOT | CR_MODE)) == CR_ONESHOT && t->out )
        t->fired = 1;
      if ( t->cnt & 0xff )
        t->out = 0;
      else if ( !(t->cnt & 0xff00) )
        t->out ^= 1;
      set_output(t);
      return;
    }
    t->cnt = ((t->cnt & 0xff00) - 0x100) | (t->lat & 0xff);
    if ( !(t->cnt & 0xff00) && !t->fired ) {
      t->out = 1;
      set_output(t);
    }
  }
}
//---------------------------------------------------------------------------
void mc6840::set_output(mc6840_timer *t)                            // 5b609c
{
  if ( !(t->cr & CR_OUTPUT) ) {
    t->output = 0;
    return;
  }
  if ( t->out != t->output ) {
    t->output = t->out;
    if ( t->gate_link )
      set_gate(t->gate_link, t->out);
    if ( !t->output ) {
      t->cycled = 1;
      if ( t->clock_link )
        clock_timer(t->clock_link);
    }
  }
}
//---------------------------------------------------------------------------
void mc6840::link_clock(int from, int to)                           // 5b60f0
{
  timer[from].clock_link = &timer[to];
}
//---------------------------------------------------------------------------
void mc6840::link_gate(int from, int to)                            // 5b6100
{
  timer[from].gate_link = &timer[to];
}
//---------------------------------------------------------------------------
void mc6840::set_gate(mc6840_timer *t, unsigned int state)          // 5b6110
{
  if ( t->gate != state ) {
    if ( !state && !(timer[0].cr & CR_RESET) && !(t->cr & CR_MODE) ) {
      t->cnt = t->lat;
      t->out = 0;
      t->output = 0;
      t->fired = 0;
    }
    t->gate = state;
  }
}
//---------------------------------------------------------------------------
void mc6840::clock(int nbr)                                         // 5b6144
{
  if ( !(timer[0].cr & CR_RESET) && !(timer[nbr].cr & CR_INTERNAL) )
    tick_timer(&timer[nbr]);
}
//---------------------------------------------------------------------------
void mc6840::clock_timer(mc6840_timer *t)                           // 5b6164
{
  if ( !(timer[0].cr & CR_RESET) && !(t->cr & CR_INTERNAL) )
    tick_timer(t);
}
//---------------------------------------------------------------------------
// Frequency of the tone made by timer 3 (dual 8 bit mode) chopping timer 1
unsigned int mc6840::tone_frequency(void)                           // 5b6178
{
int msb = (int)timer[2].lat >> 8;
int lsb = (timer[2].lat & 0xff) + 1;
int period = (msb + 1) * lsb;
float ratio;
int pulses;

  ratio = (float)(unsigned int)(msb * lsb + 1) / (float)(int)(timer[0].lat * 2 + 2);
  pulses = ratio;
  if ( ratio - pulses > 0.5f )
    pulses = ratio + 0.5f;
  return ((clock_speed / period) * pulses) >> 3;
}
//---------------------------------------------------------------------------
