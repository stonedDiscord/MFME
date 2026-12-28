//---------------------------------------------------------------------------
//  68340 DMA module
//
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "typedefs.h"
#include "Diag.h"
#include "shared.h"
#include "mc68340.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

static const uint32 inc[4] = {
  4, 1, 2, 0
};	// aa44d4

void dma_module::write(uint32 offset, uint8 value)
{
  if ( offset == 0x35 )
    value = ~(value & 0x7c) & dma.regs[1].csr;
  else if ( offset == 0x15 )
    value = ~(value & 0x7c) & dma.regs[0].csr;
  dma.memory[offset] = value;
  update(offset);
}
// 54c850
//---------------------------------------------------------------------------

void dma_module::write(uint32 offset, uint16 value)
{
  if ( offset == 0x37 ) {
    if ( ~value & dma.regs[1].ccr & 1 )
      active &= ~2;
  } else if ( offset == 0x17 ) {
    if ( ~value & dma.regs[0].ccr & 1 )
      active &= ~1;
  }
  *(uint16 *)&dma.memory[offset-1] = value;
  update(offset);
}
// 54c87c
//---------------------------------------------------------------------------

void dma_module::write(uint32 offset, uint32 value)
{
  *(uint32 *)&dma.memory[offset-3] = value;
  update(offset);
}
// 54c8bc
//---------------------------------------------------------------------------

uint8 dma_module::read8(uint32 offset)
{
  return dma.memory[offset];
}
// 54c8c8
//---------------------------------------------------------------------------

uint16 dma_module::read16(uint32 offset)
{
  return *(uint16 *)&dma.memory[offset-1];
}
// 54c8d0
//---------------------------------------------------------------------------

uint32 dma_module::read32(uint32 offset)
{
  return *(uint32 *)&dma.memory[offset-3];
}
// 54c8d8
//---------------------------------------------------------------------------

void dma_module::update(uint32 base)
{
uint32 chan;
struct reg *ptr;

  base = 0x3f - base;
  if ( base >= 0x20 ) {
    chan = 0;
    base -= 0x20;
  } else
    chan = 1;
  ptr = &dma.regs[chan];

  switch ( base ) {
    case DMA_MCR:
      level[chan] = (ptr->mcr >> 8) & 7;
      break;
    case DMA_IR:
      break;
    case DMA_CCR:
    case DMA_CCR+1:
      if ( ptr->ccr != old_ccr[chan] ) {
        if ( ptr->ccr & 1 ) {
          if ( !ptr->btc || (ptr->csr & 0xfc) ) {
            ptr->ccr &= 0xfffe;
            active &= ~(1 << chan);
            if ( !ptr->btc )
              ptr->csr |= 0x88;	// IRQ, configuration error
          } else {
            ssize[chan] = inc[(ptr->ccr & 0x0300) >> 8];
            dsize[chan] = inc[(ptr->ccr & 0x00c0) >> 6];
            parent->dma_start(1 - chan, ptr->sar, ptr->dar, ptr->btc, ssize[chan]);
            active |= 1 << chan;
          }
        } else if ( ptr->btc )
          parent->dma_end(1 - chan, ptr->btc);
      }
      old_ccr[chan] = ptr->ccr;
      break;
    case DMA_CSR:
      if ( ptr->csr & 0x7c )
        ptr->csr |= 0x80;
      else
        ptr->csr &= 0x7f;
      break;
    case DMA_FCR:
    case DMA_SAR:
    case DMA_SAR+2:
    case DMA_DAR:
    case DMA_DAR+2:
      break;
    case DMA_BTC:
    case DMA_BTC+2:
      if ( !ptr->btc && (ptr->ccr & 1) ) {
        ptr->ccr &= 0xfffe;
        old_ccr[chan] = ptr->ccr;
        ptr->csr |= 0x88;
        parent->dma_end(1 - chan, ptr->btc);
      }
      break;
    default:
      sprintf(buffer, "base2 %d chan %d @ %08x", base, 1 - chan, parent->m68k_cpu.pc);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 54c8e0
//---------------------------------------------------------------------------

void dma_module::reset(bool warm)
{
int count;
struct reg *ptr;

  for ( count = 0; count < 2; count++ ) {
    ptr = &dma.regs[count];
    ptr->csr = 0;
    ptr->ccr &= 0xfffe;
    old_ccr[count] = ptr->ccr;
    ptr->intr = 0x000f;
    if ( !warm )
      ptr->mcr = 0x0080;
  }
  active = 0;
}
// 54caf4
//---------------------------------------------------------------------------

void dma_module::tick(void)
{
int chan;
struct reg *ptr;
uint32 value = 0;
bool loop;

  for ( chan = 0; chan < 2; chan++ ) {
    ptr = &dma.regs[chan];
    if ( !(ptr->ccr & 1) || !ptr->btc || (ptr->csr & 0x7c) ||
         parent->m68k_cpu.int_mask > level[chan] )
      continue;

    switch ( ptr->ccr & 0x30 ) {
      case 0x00:	// Free run
      case 0x20:	// External burst
        loop = true;
        break;
      case 0x30:	// Cycle steal
        if ( parent->dma_busy(1 - chan) )
          continue;
        loop = false;
        break;
      default:
        continue;
    }

    do {
      switch ( ssize[chan] ) {
        case 1:
          value = parent->m68ki_read_8(ptr->sar);
          break;
        case 2:
          value = parent->m68ki_read_16(ptr->sar);
          break;
        case 4:
          value = parent->m68ki_read_32(ptr->sar);
          break;
      }
      switch ( dsize[chan] ) {
        case 1:
          parent->m68ki_write_8(ptr->dar, value);
          break;
        case 2:
          parent->m68ki_write_16(ptr->dar, value);
          break;
        case 4:
          parent->m68ki_write_32(ptr->dar, value);
          break;
      }
      if ( ptr->ccr & 0x0800 ) // SAPI
        ptr->sar += ssize[chan];
      if ( ptr->ccr & 0x0400 ) // DAPI
        ptr->dar += dsize[chan];
      ptr->btc -= ssize[chan];
    } while ( ptr->btc && loop );

    if ( !ptr->btc ) {
      ptr->csr |= 0x40; // DONE
      ptr->ccr &= 0xfffe; // STR
      old_ccr[chan] = ptr->ccr;
      active &= ~(1 << chan);
      parent->dma_end(1 - chan, 0);
    }
    if ( ptr->csr & 0x7c )
      ptr->csr |= 0x80;
    else
      ptr->csr &= 0x7f;
  }
}
// 54cb34
//---------------------------------------------------------------------------

dma_module::dma_module(mc68340 *ptr)
{
  parent = ptr;
}
// 54ccf4
//---------------------------------------------------------------------------
