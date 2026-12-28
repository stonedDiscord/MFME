//---------------------------------------------------------------------------
//  68340 timer modules
//
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "timer.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

static const uint32 pot[] = { 8, 1, 2, 3, 4, 5, 6, 7 };	// aa46d8

void timer_module::write(uint32 offset, uint8 value)
{
  timer.memory[offset] = value;
  update(offset);
}
// 54ed6c
//---------------------------------------------------------------------------

void timer_module::write(uint32 offset, uint16 value)
{
struct reg *ptr;

  if ( offset == 0x79 || offset == 0x39 ) {
    ptr = &timer.regs[offset == 0x79];
    if ( (ptr->cr & SWR) && !(value & SWR) ) {
      ptr->sr |= SR_PREL;
      ptr->cntr = 0;
      ptr->sr &= ~SR_COM;
    } else if ( !(ptr->cr & SWR) && (value & SWR) ) {
      ptr->cntr = ptr->prel1;
      state[offset == 0x79].ticks = 0;
    }
  }
  if ( offset == 0x77 || offset == 0x37 ) {
    ptr = &timer.regs[offset == 0x77];
    value = ~(value & (SR_TO | SR_TG | SR_TC)) & ptr->sr; // Clear TO/TG/TC
    if ( ptr->cr & value & (SR_TO | SR_TG | SR_TC) )
      value |= SR_IRQ;
    else
      value &= ~SR_IRQ;
  }
  *(uint16 *)&timer.memory[offset-1] = value;
  update(offset);
}
// 54ed78
//---------------------------------------------------------------------------

void timer_module::write(uint32 offset, uint32 value)
{
  *(uint32 *)&timer.memory[offset-3] = value;
  update(offset);
  update(offset+2);
}
// 54ee20
//---------------------------------------------------------------------------

uint8 timer_module::read8(uint32 offset)
{
  return timer.memory[offset];
}
// 54ee40
//---------------------------------------------------------------------------

uint16 timer_module::read16(uint32 offset)
{
  return *(uint16 *)&timer.memory[offset-1];
}
// 54ee48
//---------------------------------------------------------------------------

uint32 timer_module::read32(uint32 offset)
{
  return *(uint32 *)&timer.memory[offset-3];
}
// 54ee50
//---------------------------------------------------------------------------

void timer_module::update(uint32 base)
{
int tim;
uint32 total;
struct reg *ptr;

  base = 0x7f - base;
  if ( base >= 0x40 ) {
    tim = 0;
    base -= 0x40;
  } else
    tim = 1;
  ptr = &timer.regs[tim];

  switch ( base & 0xfe ) {
    case TIMER_CR:
      state[tim].mode = (ptr->cr & 0x1c) >> 2;
      if ( !(ptr->cr & (CLK | PCLK)) )
        state[tim].shift = 1;
      else if ( (ptr->cr & (CLK | PCLK)) == PCLK )
        state[tim].shift = pot[POT(ptr->cr)];
      state[tim].mask = (1 << state[tim].shift) - 1;
      if ( ptr->sr & ptr->cr & (SR_TO | SR_TG | SR_TC) )
        ptr->sr |= SR_IRQ;
      else
        ptr->sr &= ~SR_IRQ;
      if ( (ptr->cr & (SWR | TGE | CPE)) == (SWR | CPE) )
        ptr->sr |= SR_ON;
      else
        ptr->sr &= ~SR_ON;
      if ( !(ptr->cr & SWR) )
        switch ( ptr->cr & 3 ) {	// Output control while stopped
          case 1:
            state[tim].output = false;
            state[tim].phase = false;
            break;
          case 2:
            state[tim].output = false;
            break;
          case 3:
            state[tim].output = true;
            break;
        }
      break;
    case TIMER_PREL1:
    case TIMER_PREL2:
      // v20.1 divides by zero when both are 0
      total = ptr->prel1 + ptr->prel2;
      if ( total )
        state[tim].duty = ptr->prel1 * 0xff / total;
      break;
  }
}
// 54ee58
//---------------------------------------------------------------------------

void timer_module::reset(bool warm)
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
    if ( !warm )
      ptr->mcr = 0x0080;
    state[count].enabled = false;
    state[count].ticks = 0;
    state[count].unk13 = 0xff;
    state[count].shift = 1;
    state[count].mask = 1;
    state[count].phase = false;
    state[count].mode = 0;
    state[count].duty = 0;
  }
}
// 54f058
//---------------------------------------------------------------------------

void timer_module::tick(int num_clks)
{
int num;
int count;
uint32 steps;
struct reg *ptr;

  for ( num = 0; num < 2; num++ ) {
    ptr = &timer.regs[num];
    if ( !(ptr->sr & SR_ON) || (ptr->cr & (TGE | CPE | CLK)) != CPE )
      continue;

    switch ( state[num].mode ) {
      case 1:  // Square-wave Generator
        if ( !ptr->cntr )
          ptr->cntr = ptr->prel1;
        state[num].ticks += num_clks;
        steps = state[num].ticks >> state[num].shift;
        if ( steps ) {
          count = ptr->cntr - steps;
          state[num].ticks &= state[num].mask;
          if ( count <= ptr->com )
            ptr->sr |= (SR_COM | SR_TC);
          if ( count <= 0 ) {
            ptr->sr |= SR_TO;
            ptr->sr &= ~SR_COM;
            switch ( ptr->cr & 3 ) {
              case 1:
                state[num].output = !state[num].output;
                if ( state[num].output )
                  ptr->sr |= SR_OUT;
                else
                  ptr->sr &= ~SR_OUT;
                break;
              case 2:
                state[num].output = false;
                ptr->sr &= ~SR_OUT;
                break;
              case 3:
                state[num].output = true;
                ptr->sr |= SR_OUT;
                break;
            }
            // v20.1 loops forever with a preload of 0
            if ( !ptr->prel1 )
              count = 0;
            else
              while ( count <= 0 )
                count += ptr->prel1;
          }
          ptr->cntr = count;
          if ( ptr->sr & ptr->cr & (SR_TO | SR_TG | SR_TC) )
            ptr->sr |= SR_IRQ;
          else
            ptr->sr &= ~SR_IRQ;
        }
        break;
      case 2:  // Variable Duty-Cycle Square-Wave Generator
        if ( !ptr->cntr )
          ptr->cntr = ptr->prel1;
        state[num].ticks += num_clks;
        while ( state[num].ticks >> state[num].shift ) {
          ptr->cntr--;
          state[num].ticks -= 1 << state[num].shift;
          if ( ptr->cntr == ptr->com || !ptr->cntr ) {
            if ( ptr->cntr == ptr->com )
              ptr->sr |= (SR_COM | SR_TC);
            if ( !ptr->cntr ) {
              ptr->sr |= SR_TO;
              ptr->sr &= ~SR_COM;
              ptr->cntr = state[num].phase ? ptr->prel2 : ptr->prel1;
              state[num].phase = !state[num].phase;
              ptr->sr ^= SR_OUT;
            }
            if ( ptr->sr & ptr->cr & (SR_TO | SR_TG | SR_TC) )
              ptr->sr |= SR_IRQ;
            else
              ptr->sr &= ~SR_IRQ;
          }
        }
        break;
    }
  }
}
// 54f0d8
//---------------------------------------------------------------------------
