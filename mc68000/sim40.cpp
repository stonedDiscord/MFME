//---------------------------------------------------------------------------
#include <stdio.h>
#include "m68kcpu.h"
#include "sim40.h"

//---------------------------------------------------------------------------

void sim40_module::write(uint offset, uint8 value)
{
  sim40.memory[offset] = value;
  update(offset);
}

void sim40_module::write(uint offset, uint16 value)
{
  *(uint16 *)&sim40.memory[offset-1] = value;
  update(offset);
}

void sim40_module::write(uint offset, uint value)
{
  *(uint *)&sim40.memory[offset-3] = value;
  update(offset);
}

uint sim40_module::read8(uint offset)
{
uint value;

  value = sim40.memory[offset];
  return value;
}

uint sim40_module::read16(uint offset)
{
uint value;

  value = *(uint16 *)&sim40.memory[offset-1];
  return value;
}
uint sim40_module::read32(uint offset)
{
uint value;

  value = *(uint *)&sim40.memory[offset-3];
  return value;
}

void sim40_module::update(uint base)
{
uint base2;

  base = 0x5f - base;
  base2 = base & 0xfe;

  switch ( base2 ) {
    case MCR:
      break;
    case SYNCR:
      sim40.reg.syncr |= 8;   // Set SLOCK Bit
      break;
    case AVR:
      printf("avr = %d\n", sim40.reg.avr);
      break;
    case PORTA-1:
      break;
    case DDRA-1:
      break;
    case PPRA1-1:
      break;
    case PPRA2-1:
      break;
    case PORTB-1:
      break;
    case PORTB1-1:
      break;
    case DDRB-1:
      break;
    case PPARB-1:
      break;
    case SWIV:
      if ( base == SWIV ) {
        printf("Write %d to swiv\n",sim40.reg.swiv);
      } else {
        printf("Write %d to sypcr\n",sim40.reg.sypcr);
      }
      break;
    case PICR:
//      printf("Set picr to %d\n", sim40.reg.picr);
      break;
    case PITR:
      prescale = sim40.reg.pitr & 0x100 ? 2048 * 400 : 4 * 400;  // 400
//      printf("Set pitr to %d\n", sim40.reg.pitr);
      break;
    case SWSR-1:
      break;
    case CS0AM:
    case CS0AM+2:
      cs0amaddr = ~((sim40.reg.cs0am&0xffffff00)+0xff);
      cs0amfc = ~(sim40.reg.cs0am & 0xf0);
      cs0fcmask = (sim40.reg.cs0ba & 0xf0) & ~(sim40.reg.cs0am & 0xf0);
      break;
    case CS0BA:
    case CS0BA+2:
      cs0baaddr = sim40.reg.cs0ba & 0xffffff00;
      cs0fcmask = (sim40.reg.cs0ba & 0xf0) & ~(sim40.reg.cs0am & 0xf0);
      break;
    case CS1AM:
    case CS1AM+2:
      cs1amaddr = ~((sim40.reg.cs1am&0xffffff00)+0xff);
      cs1amfc = ~(sim40.reg.cs1am & 0xf0);
      cs1fcmask = (sim40.reg.cs1ba & 0xf0) & ~(sim40.reg.cs1am & 0xf0);
      break;
    case CS1BA:
    case CS1BA+2:
      cs1baaddr = sim40.reg.cs1ba & 0xffffff00;
      cs1fcmask = (sim40.reg.cs1ba & 0xf0) & ~(sim40.reg.cs1am & 0xf0);
      break;
    case CS2AM:
    case CS2AM+2:
      cs2amaddr = ~((sim40.reg.cs2am&0xffffff00)+0xff);
      cs2amfc = ~(sim40.reg.cs2am & 0xf0);
      cs2fcmask = (sim40.reg.cs2ba & 0xf0) & ~(sim40.reg.cs2am & 0xf0);
      break;
    case CS2BA:
    case CS2BA+2:
      cs2baaddr = sim40.reg.cs2ba & 0xffffff00;
      cs2fcmask = (sim40.reg.cs2ba & 0xf0) & ~(sim40.reg.cs2am & 0xf0);
      break;
    case CS3AM:
    case CS3AM+2:
      cs3amaddr = ~((sim40.reg.cs3am&0xffffff00)+0xff);
      cs3amfc = ~(sim40.reg.cs3am & 0xf0);
      cs3fcmask = (sim40.reg.cs3ba & 0xf0) & ~(sim40.reg.cs3am & 0xf0);
      break;
    case CS3BA:
    case CS3BA+2:
      cs3baaddr = sim40.reg.cs3ba & 0xffffff00;
      cs3fcmask = (sim40.reg.cs3ba & 0xf0) & ~(sim40.reg.cs3am & 0xf0);
      break;
    default:
      printf("Writing to %d\n",  base);
  }
}

void sim40_module::tick(uint num_clks)
{

  if ( sim40.reg.pitr & 0xff ) {
    if ( !modulus )
      modulus = sim40.reg.pitr & 0xff;
    ticks += num_clks;
    while ( ticks >= prescale ) {
      modulus--;
      ticks -= prescale;
      if ( !modulus ) {
        if ( sim40.reg.picr & 0x700 )
          interrupt = true;
        modulus = sim40.reg.pitr & 0xff;
      }
    }
  }

}

void sim40_module::reset(void)
{
   sim40.reg.mcr = 0x608f;
   sim40.reg.swiv = 0xf;
   sim40.reg.sypcr = 0;
   sim40.reg.picr = 0xf;
   sim40.reg.pitr = 0;
   sim40.reg.syncr = (sim40.reg.syncr & 0xffe7) | 0x3f00;
   sim40.reg.ppra1 = 0xf;
   sim40.reg.ppra2 = 0;
   sim40.reg.ddra = 0;
   sim40.reg.pparb = 0xf;
   sim40.reg.ddrb = 0;
   modulus = 0;
   interrupt = false;
}

void sim40_module::ext_signal_interrupt(uint mask, uint vector)
{
  if ( sim40.reg.avr & (1 << mask) )
    vector = 24 + mask;
  parent->signal_interrupt( mask, vector);
}

sim40_module::sim40_module(mc68000 *ptr)
{
  parent = ptr;
}

