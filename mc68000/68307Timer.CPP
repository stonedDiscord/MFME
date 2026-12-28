//---------------------------------------------------------------------------
//  68307 timers and watchdog
//
//  The registers are stored backwards, the offsets are 1f - register address.
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "typedefs.h"
#include "Diag.h"
#include "shared.h"
#include "68307timer.h"

//---------------------------------------------------------------------------

#define TIMER_TMR 0x0
#define TIMER_TRR 0x2
#define TIMER_TCR 0x4
#define TIMER_TCN 0x6
#define TIMER_TER 0x8
#define TIMER_WRR 0xa
#define TIMER_WCR 0xc

#define TMR_RST 1
#define TMR_ICLK 6
#define TMR_FRR 8

#define TER_CAP 1
#define TER_REF 2

void timer307::write(uint32 offset, uint8 value)
{
  // the event registers are cleared by writing ones
  if ( offset != 0x06 && offset != 0x26 )
    timer.memory[offset] = value;
  update(offset, value);
}
// 54c55c
//---------------------------------------------------------------------------

void timer307::write(uint32 offset, uint16 value)
{
  *(uint16 *)&timer.memory[offset-1] = value;
  update(offset, value);
}
// 54c578
//---------------------------------------------------------------------------

void timer307::write(uint32 offset, uint32 value)
{
  *(uint32 *)&timer.memory[offset-3] = value;
  update(offset, value);
  update(offset-2, value);
}
// 54c588
//---------------------------------------------------------------------------

uint8 timer307::read8(uint32 offset)
{
  return timer.memory[offset];
}
// 54c5b8
//---------------------------------------------------------------------------

uint16 timer307::read16(uint32 offset)
{
  return *(uint16 *)&timer.memory[offset-1];
}
// 54c5c0
//---------------------------------------------------------------------------

uint32 timer307::read32(uint32 offset)
{
  return *(uint32 *)&timer.memory[offset-3];
}
// 54c5c8
//---------------------------------------------------------------------------

void timer307::update(uint32 base, uint32 value)
{
uint32 tim;
struct reg *ptr;

  base = 0x1f - base;
  if ( base >= 0x10 ) {
    tim = 0;
    base -= 0x10;
  } else
    tim = 1;
  ptr = &timer.regs[tim];
  base &= 0xfe;
  switch ( base ) {
    case TIMER_TMR:
      state[tim].divider = (ptr->tmr >> 8) + 1;
      if ( (ptr->tmr & TMR_RST) == 0 ) {
        ptr->tmr = 0;
        ptr->trr = 0xffff;
        ptr->tcr = 0;
        ptr->tcn = 0;
        ptr->ter = 0;
        ptr->wrr = 0xffff;
        ptr->wcr = 0xffff;
        state[tim].enabled = false;
        state[tim].ticks = 0;
      }
      break;
    case TIMER_TRR:
    case TIMER_TCR:
      break;
    case TIMER_TCN:
      ptr->tcn = 0;
      state[tim].ticks = 0;
      break;
    case TIMER_TER:
      if ( value & TER_REF )
        ptr->ter &= ~TER_REF;
      if ( value & TER_CAP )
        ptr->ter &= ~TER_CAP;
      break;
    case TIMER_WRR:
      if ( (ptr->wrr & 1) == 0 )
        ptr->wcr = 0xffff;
      break;
    case TIMER_WCR:
      ptr->wcr = 0;
      wdogcount = 0;
      wdogticks = 0;
      break;
    default:
      sprintf(buffer, "Timer address ? %04X", base);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 54c5d0
//---------------------------------------------------------------------------

void timer307::reset(void)
{
int count;
struct reg *ptr;

  for ( count = 0; count < 2; count++ ) {
    ptr = &timer.regs[count];
    ptr->tmr = 0x0;
    ptr->trr = 0xffff;
    ptr->tcr = 0x0;
    ptr->tcn = 0x0;
    ptr->ter = 0x0;
    ptr->wrr = 0xffff;
    ptr->wcr = 0xffff;
    state[count].enabled = false;
    state[count].ticks = 0;
    state[count].divider = 1;
  }
  wdogticks = 0;
  clocks = 0;
  wdogcount = 0;
  wdog_expired = false;
}
// 54c704
//---------------------------------------------------------------------------

void timer307::tick(int num_clks)
{
int count;
uint32 clocks16;
struct reg *ptr;

  clocks += num_clks;
  clocks16 = clocks >> 4;
  clocks &= 0xf;

  // v20.1 counts in the first register block but compares the second one
  if ( timer.regs[1].wrr & 1 ) {
    wdogticks += num_clks;
    if ( wdogticks > 0xf ) {
      wdogcount += wdogticks >> 4;
      wdogticks &= 0xf;
      if ( wdogcount > 0x100 ) {
        wdogcount &= 0xff;
        timer.regs[0].wcr++;
        if ( timer.regs[1].wcr == (timer.regs[1].wrr & 0xfffe) )
          wdog_expired = true;
      }
    }
  }

  for ( count = 0; count < 2; count++ ) {
    ptr = &timer.regs[count];
    if ( (ptr->tmr & TMR_RST) == 0 )
      continue;
    if ( (ptr->tmr & TMR_ICLK) == 2 )
      state[count].ticks += num_clks;
    else if ( (ptr->tmr & TMR_ICLK) == 4 )
      state[count].ticks += clocks16;
    else
      continue;
    if ( state[count].ticks >= state[count].divider ) {
      if ( state[count].divider == 1 ) {
        ptr->tcn += (uint16)state[count].ticks;
        state[count].ticks = 0;
      } else {
        ptr->tcn += (uint16)(state[count].ticks / state[count].divider);
        state[count].ticks %= state[count].divider;
      }
      if ( ptr->tcn >= ptr->trr ) {
        if ( ptr->tmr & TMR_FRR )
          ptr->tcn -= ptr->trr;
        ptr->ter |= TER_REF;
      }
    }
  }
}
// 54c768
//---------------------------------------------------------------------------
