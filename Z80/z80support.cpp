//---------------------------------------------------------------------------
//	z80support.cpp
//
//	Z80 family chips: CTC, PIO and SIO
//	CTC and PIO are based on the MAME code of Tatsuyuki Satoh and Aaron Giles.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "z80support.h"
#include "z80.h"
#include "Diag.h"
#include "shared.h"

extern char buffer[];

// Control word of the CTC
#define CTC_INTERRUPT 0x80
#define CTC_PRESCALER 0x20
#define CTC_TRIGGER   0x08
#define CTC_CONSTANT  0x04
#define CTC_RESET     0x02
#define CTC_CONTROL   0x01
//---------------------------------------------------------------------------

// State of the first channel that is not idle if it waits for the processor
int Z80CTC::interrupt_check(void)
{
  int state = 0;

  for ( int i = 0; i < 4; i++ ) {
    if ( ch[i].int_state ) {
      if ( (ch[i].int_state & 3) == Z80_INT_REQ )
        state = ch[i].int_state;
      break;
    }
  }
  return state;
}
// 64afc8
//---------------------------------------------------------------------------

void Z80CTC::reset(void)
{
  for ( int i = 0; i < 4; i++ ) {
    ch[i].mode = CTC_RESET;
    ch[i].tconst = 0;
    ch[i].int_state = 0;
    ch[i].prescaler = 0;
    ch[i].shift = 4;
    ch[i].mask = 0x0f;
    ch[i].down = 0;
  }
}
// 64aff0
//---------------------------------------------------------------------------

void Z80CTC::write(int offset, int data)
{
  int nbr = offset & 3;
  channel *ptr = &ch[nbr];

  if ( ptr->mode & CTC_CONSTANT ) {
    ptr->tconst = data ? data : 0x100;
    ptr->mode &= ~CTC_CONSTANT;
    if ( ptr->mode & CTC_RESET ) {
      ptr->down = ptr->tconst;
      ptr->mode &= ~CTC_RESET;
    }
    return;
  }
  if ( !(data & CTC_CONTROL) ) {
    if ( nbr == 0 )
      vector = data & 0xf8;
    return;
  }
  ptr->mode = data;
  ptr->shift = (data & CTC_PRESCALER) ? 8 : 4;
  ptr->mask = (1 << ptr->shift) - 1;
  if ( data & CTC_RESET ) {
    ptr->int_state = 0;
    ptr->prescaler = 0;
  }
}
// 64b028
//---------------------------------------------------------------------------

int Z80CTC::read(int offset)
{
  return ch[offset & 3].down;
}
// 64b0c0
//---------------------------------------------------------------------------

int Z80CTC::interrupt(int)
{
  int i;

  for ( i = 0; i < 4; i++ ) {
    if ( ch[i].int_state ) {
      if ( ch[i].int_state & Z80_INT_REQ )
        ch[i].int_state = Z80_INT_IEO;
      break;
    }
  }
  if ( i > 3 )
    i = 0;
  return vector + i * 2;
}
// 64b0cc
//---------------------------------------------------------------------------

void Z80CTC::reti(void)
{
  for ( int i = 0; i < 4; i++ ) {
    if ( ch[i].int_state & Z80_INT_IEO ) {
      ch[i].int_state &= ~Z80_INT_IEO;
      break;
    }
  }
}
// 64b100
//---------------------------------------------------------------------------

void Z80CTC::tick(unsigned int cycles)
{
  channel *ptr = ch;
  unsigned int counts;

  for ( int i = 0; i < 4; i++, ptr++ ) {
    if ( ptr->mode & CTC_RESET )
      continue;
    ptr->prescaler += cycles;
    counts = ptr->prescaler >> ptr->shift;
    if ( counts ) {
      ptr->down -= counts;
      ptr->prescaler &= ptr->mask;
      if ( ptr->down <= 0 ) {
        if ( (ptr->mode & CTC_INTERRUPT) && !(ptr->int_state & Z80_INT_IEO) )
          ptr->int_state |= Z80_INT_REQ;
        ptr->down += ptr->tconst;
      }
    }
  }
}
// 64b11c
//---------------------------------------------------------------------------

#define PIO_MODE0 0x00			// output
#define PIO_MODE1 0x01			// input
#define PIO_MODE2 0x02			// both
#define PIO_MODE3 0x03			// bits
#define PIO_MODE3_DIR 0x13		// waiting for the direction
// Control words (bits 0-3)
#define PIO_OP_MODE 0x0f
#define PIO_OP_INTC 0x07
#define PIO_OP_INTE 0x03
// Interrupt control word
#define PIO_INT_ENABLE 0x80
#define PIO_INT_AND    0x40
#define PIO_INT_HIGH   0x20
#define PIO_INT_MASK   0x10		// waiting for the mask

int Z80PIO::interrupt_check(void)
{
  int state = int_state[1];

  if ( state & Z80_INT_IEO )
    state = Z80_INT_IEO;
  if ( int_state[0] & Z80_INT_IEO )
    state = Z80_INT_IEO;
  else
    state |= int_state[0];
  return state;
}
// 64b174
//---------------------------------------------------------------------------

void Z80PIO::check_irq(int ch)
{
  bool irq = false;
  int data, old_state;

  if ( enable[ch] & PIO_INT_ENABLE ) {
    if ( mode[ch] == PIO_MODE3 ) {
      data = in[ch] & dir[ch] & ~mask[ch];
      if ( !(enable[ch] & PIO_INT_HIGH) )
        data ^= mask[ch];
      if ( enable[ch] & PIO_INT_AND ) {
        if ( data == mask[ch] )
          irq = true;
      }
      else if ( data == 0 )
        irq = true;
      if ( ch && mode[0] == PIO_MODE2 && rdy[ch] == 0 )
        irq = true;
    }
    else if ( rdy[ch] == 0 )
      irq = true;
  }
  old_state = int_state[ch];
  if ( irq )
    int_state[ch] |= Z80_INT_REQ;
  else
    int_state[ch] &= ~Z80_INT_REQ;
  if ( old_state != int_state[ch] )
    interrupt_check();
}
// 64b198
//---------------------------------------------------------------------------

void Z80PIO::reset(void)
{
  for ( int i = 0; i < 2; i++ ) {
    mask[i] = 0xff;
    enable[i] = 0;
    mode[i] = PIO_MODE1;
    dir[i] = 1;
    changed[i] = 0;
    out[i] = 0;
    int_state[i] = 0;
    strobe[i] = 0;
  }
  interrupt_check();
}
// 64b234
//---------------------------------------------------------------------------

void Z80PIO::write(int offset, int data)
{
  written[0] = written[1] = false;
  changed[0] = changed[1] = 0;
  if ( offset & 2 )
    c_w(offset & 1, data);
  else
    d_w(offset & 1, data);
}
// 64b28c
//---------------------------------------------------------------------------

void Z80PIO::d_w(int ch, int data)
{
  ch = ch ? 1 : 0;
  changed[ch] = out[ch] ^ data;
  written[ch] = true;
  out[ch] = data;
  if ( mode[ch] == PIO_MODE0 || mode[ch] == PIO_MODE2 )
    check_irq(ch);
}
// 64b2bc
//---------------------------------------------------------------------------

void Z80PIO::c_w(int ch, int data)
{
  ch = ch ? 1 : 0;
  if ( mode[ch] == PIO_MODE3_DIR ) {
    dir[ch] = data;
    mode[ch] = PIO_MODE3;
    return;
  }
  if ( enable[ch] & PIO_INT_MASK ) {
    mask[ch] = data;
    enable[ch] &= ~PIO_INT_MASK;
    return;
  }
  switch ( data & 0x0f ) {
    case PIO_OP_MODE :
      mode[ch] = data >> 6;
      if ( mode[ch] == PIO_MODE3 )
        mode[ch] = PIO_MODE3_DIR;
      break;
    case PIO_OP_INTC :
      enable[ch] = data & 0xf0;
      mask[ch] = 0;
      break;
    case PIO_OP_INTE :
      enable[ch] &= ~PIO_INT_ENABLE;
      enable[ch] |= data & PIO_INT_ENABLE;
      sprintf(buffer, "PIO int enable %02x chan %d", data & PIO_INT_ENABLE, ch);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
    default :
      if ( !(data & 1) )
        vector[ch] = data;
  }
  check_irq(ch);
}
// 64b310
//---------------------------------------------------------------------------

int Z80PIO::read(int offset)
{
  if ( offset & 2 )
    return 0;
  return d_r(offset & 1);
}
// 64b3dc
//---------------------------------------------------------------------------

int Z80PIO::d_r(int ch)
{
  ch = ch ? 1 : 0;
  switch ( mode[ch] ) {
    case PIO_MODE0 :
      return out[ch];
    case PIO_MODE1 :
    case PIO_MODE2 :
      check_irq(ch);
      return in[ch];
    case PIO_MODE3 :
      return (in[ch] & dir[ch]) | (out[ch] & ~dir[ch]);
  }
  return 0;
}
// 64b3f8
//---------------------------------------------------------------------------

#define SIO_RX_READY  0x01		// bits of the status
#define SIO_TX_EMPTY  0x04
#define SIO_LINES     0x28

void Z80SIO::reset(void)
{
  reset(0);
  reset(1);
}
// 64b47c
//---------------------------------------------------------------------------

void Z80SIO::reset(int nbr)
{
  channel *ptr = &ch[nbr];

  memset(ptr->regs, 0, sizeof(ptr->regs));
  memset(ptr->rx_data, 0, sizeof(ptr->rx_data));
  ptr->tx_count = 0;
  ptr->rx_count = 0;
  ptr->tx_timer = 0;
  ptr->rx_timer = 0;
  ptr->tx_time = 0;
  ptr->rx_time = 0;
  ptr->status = SIO_TX_EMPTY;
  ptr->unk09 = 0;
  ptr->lines = 0;
}
// 64b498
//---------------------------------------------------------------------------

void Z80SIO::write(int offset, Byte data)
{
  if ( offset & 2 )
    write_reg(offset & 1, data);
  else
    write_data(offset & 1, data);
}
// 64b4f0
//---------------------------------------------------------------------------

void Z80SIO::write_reg(int nbr, Byte data)
{
  channel *ptr = &ch[nbr & 1];
  int reg = ptr->regs[0] & 7;

  if ( reg == 0 ) {
    ptr->regs[0] = (Byte)(data & 7);
    switch ( (data & 0x38) >> 3 ) {
      case 2 :					// reset external interrupts
        ptr->status = (Byte)((ptr->status & ~SIO_LINES) | ptr->lines);
        break;
      case 3 :
        reset(nbr & 1);
        break;
    }
    return;
  }
  ptr->regs[reg] = data;
  if ( reg >= 3 && reg <= 5 )
    set_times(ptr);
  ptr->regs[0] = 0;
}
// 64b504
//---------------------------------------------------------------------------

void Z80SIO::write_data(int nbr, Byte data)
{
  channel *ptr = &ch[nbr & 1];

  if ( ptr->tx_count < 2 ) {
    ptr->tx_next = data;
    if ( ptr->tx_timer == 0 ) {
      ptr->tx_timer = ptr->tx_time;
      ptr->tx_shift = data;
    }
    else
      ptr->status &= ~SIO_TX_EMPTY;
    ptr->tx_count++;
  }
  else {
    sprintf(buffer, "SIO chan %d char lost %02x", nbr & 1, data);
    DataWindow->AddMessage(buffer, 0xb0);
  }
}
// 64b628
//---------------------------------------------------------------------------

Byte Z80SIO::read(int offset)
{
  if ( offset & 2 )
    return read_reg(offset & 1);
  return read_data(offset & 1);
}
// 64b690
//---------------------------------------------------------------------------

// The written registers follow the status, so a pointer above 5 returns
// one of the queued characters
Byte Z80SIO::read_reg(int nbr)
{
  channel *ptr = &ch[nbr & 1];
  const Byte *status = &ptr->status;
  Byte value = status[ptr->regs[0] & 7];

  ptr->regs[0] = 0;
  return value;
}
// 64b6a4
//---------------------------------------------------------------------------

Byte Z80SIO::read_data(int nbr)
{
  channel *ptr = &ch[nbr & 1];
  Byte value = ptr->rx_data[0];

  ptr->rx_data[0] = ptr->rx_data[1];
  ptr->rx_data[1] = ptr->rx_data[2];
  if ( ptr->rx_count ) {
    ptr->rx_count--;
    if ( ptr->rx_count == 0 )
      ptr->status &= ~SIO_RX_READY;
  }
  return value;
}
// 64b6c8
//---------------------------------------------------------------------------

// Channel A
void Z80SIO::receive(Byte data)
{
  if ( ch[0].rx_count < 3 ) {
    ch[0].rx_data[ch[0].rx_count++] = data;
    ch[0].status |= SIO_RX_READY;
  }
}
// 64b700
//---------------------------------------------------------------------------

void Z80SIO::tick(int cycles)
{
  channel *ptr = ch;

  for ( int i = 0; i < 2; i++, ptr++ ) {
    if ( ptr->tx_timer ) {
      ptr->tx_timer -= cycles;
      if ( ptr->tx_timer <= 0 ) {
        ptr->sent = true;
        ptr->tx_data = ptr->tx_shift;
        ptr->tx_count--;
        if ( ptr->tx_count == 0 ) {
          ptr->tx_timer = 0;
          ptr->status |= SIO_TX_EMPTY;
        }
        else {
          ptr->tx_shift = ptr->tx_next;
          ptr->tx_timer += ptr->tx_time;
        }
      }
    }
    if ( ptr->rx_timer ) {
      ptr->rx_timer -= cycles;
      if ( ptr->rx_timer <= 0 )
        ptr->rx_timer = 0;
    }
  }
}
// 64b718
//---------------------------------------------------------------------------

void Z80SIO::set_clocks(int nbr, int new_clock, int tx_clock, int rx_clock)
{
  ch[nbr & 1].tx_clock = tx_clock;
  ch[nbr & 1].rx_clock = rx_clock;
  clock = new_clock;
}
// 64b778
//---------------------------------------------------------------------------

void Z80SIO::set_clock(int nbr, int new_clock, int baud_clock)
{
  set_clocks(nbr, new_clock, baud_clock, baud_clock);
}
// 64b7a4
//---------------------------------------------------------------------------

// Cycles for one character from the clock mode, parity and stop bits
void Z80SIO::set_times(channel *ptr)
{
  int mode = ptr->regs[4];
  int stop = (mode & 0x0c) >> 2;
  int divider = (mode >> 6) ? 8 << (mode >> 6) : 1;
  int rx_bits = (ptr->regs[3] >> 6) + (mode & 1) + stop + 6;
  int tx_bits = ((ptr->regs[5] & 0x60) >> 5) + (mode & 1) + stop + 6;

  ptr->rx_time = clock * rx_bits / (ptr->rx_clock / divider);
  ptr->tx_time = clock * tx_bits / (ptr->tx_clock / divider);
}
// 64b7b8
//---------------------------------------------------------------------------

// Bits 0 and 1 are DCD and CTS of channel A, 2 and 3 the ones of channel B
void Z80SIO::set_lines(Byte lines)
{
  ch[0].lines = (Byte)((ch[0].lines & ~SIO_LINES) | ((lines & 1) << 3) | ((lines & 2) << 4));
  ch[1].lines = (Byte)((ch[1].lines & ~SIO_LINES) | ((lines & 4) << 1) | ((lines & 8) << 2));
}
// 64b840
//---------------------------------------------------------------------------
