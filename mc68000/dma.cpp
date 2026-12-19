//---------------------------------------------------------------------------
#include <stdio.h>
#include "m68kcpu.h"
#include "dma.h"
#include "serial.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

uint inc[4] = {
  4, 1, 2, 0
};

void dma_module::write(uint offset, uint8 value)
{
  dma.memory[offset] = value;
  update(offset, value);
}

void dma_module::write(uint offset, uint16 value)
{
  *(uint16 *)&dma.memory[offset-1] = value;
  update(offset, value);
}

void dma_module::write(uint offset, uint value)
{
  *(uint *)&dma.memory[offset-3] = value;
  update(offset, value);
}

uint dma_module::read8(uint offset)
{
uint value;

  value = dma.memory[offset];
  return value;
}

uint dma_module::read16(uint offset)
{
uint value;

  value = *(uint16 *)&dma.memory[offset-1];
  return value;
}
uint dma_module::read32(uint offset)
{
uint value;

  value = *(uint *)&dma.memory[offset-3];
  return value;
}

void dma_module::update(uint base, uint value)
{
uint chan;
uint base2;

  base = 0x3f - base;
  if ( base >= 0x20 ) {
    chan = 0;
    base2 = base - 0x20;
  } else {
    chan = 1;
    base2 = base;
  }
  switch ( base2 ) {
    case DMA_MCR:
      break;
    case DMA_IR:
      break;
    case DMA_CCR:
      break;
    case DMA_CSR:
      if ( value == 0x7c )
        dma.regs[chan].csr = 0;
      break;
    case DMA_FCR:
      break;
    case DMA_SAR:
    case DMA_SAR+2:
      printf("DMA sar %d\n", dma.regs[chan].sar);
      break;
    case DMA_DAR:
    case DMA_DAR+2:
      break;
    case DMA_BTC:
    case DMA_BTC+2:
      printf("DMA btc %d\n", dma.regs[chan].btc);
      break;
  }
}
void dma_module::reset(void)
{
int count;
struct reg *ptr;

  for ( count = 0; count < 2; count++ ) {
    ptr = &dma.regs[count];
    ptr->csr = 0;
    ptr->ccr &= 0xfffe;
    ptr->intr = 0x000f;
    ptr->mcr = 0x0080;
  }
}

void dma_module::tick(uint num_clks)
{
uint chan;
struct reg *ptr;
uint value;
uint ssize, dsize;
bool loop;

while ( num_clks-- ) {
  for ( chan = 0; chan < 2; chan++ ) {
    ptr = &dma.regs[chan];
    if ( (ptr->ccr & 1) && ptr->btc ) {
      ssize = inc[(ptr->ccr & 0x0300) >> 8];
      dsize = inc[(ptr->ccr & 0x00c0) >> 6];
      if ( (ptr->ccr & 0x30) == 0 ) // Free Run
        loop = true;
      else if ( ((ptr->ccr & 0x30) == 0x30) && !(parent->serial->op & 0x40) ) // Cycle steal
        loop = false;
      else return;
      
      do {
        switch ( ssize ) {
          case 1:
            value = parent->m68ki_read_8(ptr->sar);
            break;
          case 2:
            value = parent->m68ki_read_16(ptr->sar);
            break;
          case 4:
            value = parent->m68ki_read_32(ptr->sar);
            break;
          default:
            break;
        }
        switch ( dsize ) {
          case 1:
            parent->m68ki_write_8(ptr->dar, value);
            break;
          case 2:
            parent->m68ki_write_16(ptr->dar, value);
            break;
          case 4:
            parent->m68ki_write_32(ptr->dar, value);
            break;
          default:
            break;
        }
        if ( ptr->ccr & 0x0800 ) // SAPI
          ptr->sar += ssize;
        if ( ptr->ccr & 0x0400 ) // DAPI
          ptr->dar += dsize;
        ptr->btc -= ssize;
      } while ( ptr->btc && loop );
      if ( !ptr->btc ) {
        ptr->csr |= 0x40; // DONE
        ptr->ccr &= 0xfffe; // STR
      }
      if ( ptr->csr & 0x7c )
        ptr->csr |= 0x80;
      else
        ptr->csr &= 0x7f;
    }
  }
}
}

dma_module::dma_module(mc68340 *ptr)
{
  parent = ptr;
}
