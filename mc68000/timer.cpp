//---------------------------------------------------------------------------
#include <stdio.h>
#include "timer.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)
static const int pot[] = { 256, 2, 4, 8, 16, 32, 64, 128 };

void timer_module::write(uint offset, uint8 value)
{
  timer.memory[offset] = value;
  update(offset);
}

void timer_module::write(uint offset, uint16 value)
{
uint16 old_value;
struct reg *ptr;

  if ( offset == 0x79 || offset == 0x39 ) {
    if ( offset == 0x79 )
      ptr = &timer.regs[1];
    else
      ptr = &timer.regs[0];
    if ( (ptr->cr & 0x8000) && !( value & 0x8000 ) ) {
      ptr->sr |= 0xff;
      ptr->cntr = 0;
      ptr->sr &= ~SR_COM;
    } else if ( !(ptr->cr & 0x8000) && ( value & 0x8000 ) )
      ptr->cntr = ptr->prel1;
  }
  if ( offset == 0x77 || offset == 0x37 ) {
    if ( offset == 0x77 )
      old_value = timer.regs[1].sr;
    else
      old_value = timer.regs[0].sr;
    value = old_value & ~(value & ( SR_TO + SR_TG + SR_TC )); // Clear TO/TG/TC
  }
  *(uint16 *)&timer.memory[offset-1] = value;
  update(offset);
}

void timer_module::write(uint offset, uint value)
{
  *(uint *)&timer.memory[offset-3] = value;
  update(offset);
  update(offset+2);
}

uint timer_module::read8(uint offset)
{
uint value;

  value = timer.memory[offset];
  return value;
}

uint timer_module::read16(uint offset)
{
uint value;

  value = *(uint16 *)&timer.memory[offset-1];
  return value;
}

uint timer_module::read32(uint offset)
{
uint value;

  value = *(uint *)&timer.memory[offset-3];
  return value;
}

void timer_module::update(uint base)
{
uint tim;
uint base2;
struct reg *ptr;

  base = 0x7f - base;
  if ( base >= 0x40 ) {
    tim = 0;
    base2 = base - 0x40;
  } else {
    tim = 1;
    base2 = base;
  }
  base2 &= 0xfe;
  ptr = &timer.regs[tim];
  switch ( base2 ) {
    case TIMER_MCR:
      break;
    case TIMER_IR:
      break;
    case TIMER_CR:
      if ( !(ptr->cr & (CLK | PCLK)) )
        prescale = 2;
      else if ( !(ptr->cr & CLK) && (ptr->cr & PCLK) )
        prescale = 2 * pot[(ptr->cr & 0xe0) >> 5];
      if ( ptr->sr & ptr->cr & ( SR_TO | SR_TG | SR_TC ) )
        ptr->sr |= SR_IRQ;
      else
        ptr->sr &= ~SR_IRQ;
      if ( ptr->cr & ( SWR | CPE ) )
        ptr->sr |= SR_ON;
      else
        ptr->sr &= ~SR_ON;
      break;
    case TIMER_SR:
      break;
    case TIMER_CNTR:
      break;
    case TIMER_PREL1:
      break;
    case TIMER_PREL2:
      break;
    case TIMER_COM:
      ptr->sr &= ~SR_COM;
      break;
  }
}

void timer_module::reset(void)
{
int count;
struct reg *ptr;

  for ( count = 0; count < 2; count++ ) {
    ptr = &timer.regs[count];
    ptr->ir = 0x000f;
    ptr->cr = 0;
    ptr->sr = 0x00ff;
    ptr->cntr = 0;
    ptr->prel1 = 0xffff;
    ptr->prel2 = 0xffff;
    ptr->com = 0x0;
    enabled[count] = false;
  }
}

void timer_module::tick(uint num_clks)
{
int count;
struct reg *ptr;

  for ( count = 0; count < 2; count++ ) {
    ptr = &timer.regs[count];
    if ( ptr->cr & SWR ) {
      switch ( ptr->cr & 0x1c ) {
        case 0:    // Input Capture/Output Compare
          printf("Not supported\r\n");
          break;
        case 0x4:  // Square-wave Generator
          if ( (ptr->cr & ( TGE | CPE | CLK)) == CPE ) {
            if ( ptr->cntr == 0 )
              ptr->cntr = ptr->prel1;
            ticks += num_clks;
            while ( ticks >= prescale ) {
              ptr->cntr--;
              ticks -= prescale;
              if ( (ptr->cntr == ptr->com) || (ptr->cntr == 0) ) {
                if ( ptr->cntr == ptr->com )
                  ptr->sr |= ( SR_COM | SR_TC);
                if ( ptr->cntr == 0 ) {
                  ptr->sr |= SR_TO;
                  ptr->sr &= ~SR_COM;
                  ptr->cntr = ptr->prel1;
                }
                if ( ptr->sr & ptr->cr & (SR_TO | SR_TG | SR_TC) ) {
                  ptr->sr |= SR_IRQ;
//                  break;
                } //else
//                  ptr->sr &= ~SR_IRQ;
              }
            }
          }
          break;
        case 0x8:  // Variable Duty-Cycle Square-Wave Generator
          printf("Not supported\r\n");
          break;
        case 0xc:  // Variable-Width Single-Shot Pulse Generator
          printf("Not supported\r\n");
          break;
        case 0x10: // Pulse-Width Measurement
          printf("Not supported\r\n");
          break;
        case 0x14: // Period Measurement
          printf("Not supported\r\n");
          break;
        case 0x18: // Event Count
          printf("Not supported\r\n");
          break;
        case 0x1c: // Timer Bypass (Simple Test Mode)
          printf("Not supported\r\n");
          break;
      }
    }
  }
}

