//---------------------------------------------------------------------------
//#include <stdio.h>
//#include "diag.h"
#include "68307timer.h"

//---------------------------------------------------------------------------

extern char buffer[];

void timer307::write(uint offset, uint8 value)
{
  timer.memory[offset] = value;
//  sprintf(buffer, "TMR8 %02X set to %02X", offset, value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  update(offset,value);
}

void timer307::write(uint offset, uint16 value)
{
  *(uint16 *)&timer.memory[offset-1] = value;
//  sprintf(buffer, "TMR16 %02X set to %04X", offset, value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  update(offset);
}

void timer307::write(uint offset, uint value)
{
  *(uint *)&timer.memory[offset-3] = value;
//  sprintf(buffer, "TMR32 %02X set to %08X", offset, value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  update(offset);
  update(offset-2);
}

uint timer307::read8(uint offset)
{
uint value;

  value = timer.memory[offset];
  return value;
}

uint timer307::read16(uint offset)
{
uint value;

  value = *(uint16 *)&timer.memory[offset-1];
  return value;
}

uint timer307::read32(uint offset)
{
uint value;

  value = *(uint *)&timer.memory[offset-3];
  return value;
}

void timer307::update(uint base, int value)
{
uint tim;
uint base2;
struct reg *ptr;

  base = 0x1f - base;
  if ( base >= 0x10 ) {
    tim = 0;
    base2 = base - 0x10;
  } else {
    tim = 1;
    base2 = base;
  }
  ptr = &timer.regs[tim];
  base2 &= 0xfe;
  switch ( base2 ) {
    case TIMER_TMR:
//      sprintf(buffer, "TMR %d set to %04X", tim, timer.regs[tim].tmr);
      break;
    case TIMER_TRR:
//      sprintf(buffer, "TRR %d set to %04X", tim, timer.regs[tim].trr);
      break;
    case TIMER_TCR:
//      sprintf(buffer, "TCR %d set to %04X", tim, timer.regs[tim].tcr);
      break;
    case TIMER_TCN:
//      sprintf(buffer, "TCN %d set to %04X", tim, timer.regs[tim].tcn);
      break;
    case TIMER_TER:
      if ( value & 2 )
        timer.regs[tim].ter &= ~2;
      if ( value & 1 )
        timer.regs[tim].ter &= ~1;
      return;
    case TIMER_WRR:
//      sprintf(buffer, "WRR %d set to %04X", tim, timer.regs[tim].wrr);
      break;
    case TIMER_WCR:
      timer.regs[0].wcr = 0xffff;
      wdogticks = 0;
      break;
    default:
//      sprintf(buffer, "Timer address ? %04X", base);
      break;
  }
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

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
    enabled[count] = false;
  }
}

void timer307::tick(uint num_clks)
{
int count;
struct reg *ptr;

  if ( timer.regs[0].wrr & 1 ) {
    wdogticks += num_clks;
    if ( wdogticks > 256 ) {
      wdogticks -= 256;
      timer.regs[0].wcr++;
      if ( timer.regs[0].wcr == (timer.regs[0].wrr & 0xfffe) )
        ;
    }
  }
  for ( count = 0; count < 2; count++ ) {
    ptr = &timer.regs[count];
    if ( (ptr->tmr & 1) && ( ptr->tmr & ICLK ) != 0 ) {
      if ( (ptr->tmr & ICLK ) == 2 )
        ticks[count] += num_clks;
      while ( ticks[count] >= ((ptr->tmr >> 8 ) + 1) ) {
        ptr->tcn++;
        ticks[count] -= ((ptr->tmr >> 8 ) + 1);
        if ( ptr->tcn == ptr->trr ) {
          if ( ptr->tmr & FRR )
            ptr->tcn = 0;
          ptr->ter |= REF;
        }
      }
    }
  }
}

