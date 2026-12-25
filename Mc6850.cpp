//
//
//	mc6850.cpp
//
//	(C) C.J.Wren 2004
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "mc6850.h"
#include "diag.h"

static const Byte frame_length[8] = { 10, 10, 9, 9, 10, 9, 10, 10 };   // ac3a5c
static const Byte divider[4] = { 1, 16, 64, 1 };                      // ac3a64

//---------------------------------------------------------------------------
mc6850::mc6850()                                                    // 5b6220
{
  control = 0;
  reset(0);
  dcd = ACIA_DCD;
  cts = ACIA_CTS;
  OnTransmit = NULL;
  clock_divide = 1;
}
//---------------------------------------------------------------------------
void mc6850::set_clock(int cpu_clock, int baud_clock)               // 5b626c
{
  clock_divide = cpu_clock / baud_clock;
}
//---------------------------------------------------------------------------
void mc6850::reset(int Aid)                                         // 5b6280
{
  if ( was_reset )
    rts = 1;
  rdr = 0;
  tdr = 0;
  status = (status & 0x73) | ACIA_TDRE;
  status2 = 0;
  status_read = false;
  tx_empty = true;
  was_reset = true;
  rx_full = false;
  id = Aid;
  reserved18 = 0;
  tx_bits = 0;
  tx_timer = 0;
}
//---------------------------------------------------------------------------
Byte mc6850::read(int rs)                                           // 5b62c4
{
Byte ret;

  if ( rs ) {
    status &= ~(ACIA_RDRF | ACIA_OVRN);
    if ( status_read )
      status2 = 0;
    check_irq();
    ret = rdr;
    rx_full = false;
  } else {
    status_read = true;
    ret = status | dcd | cts | status2;
    if ( ret != last_status )
      last_status = ret;
  }
  return ret;
}
//---------------------------------------------------------------------------
bool mc6850::write(int rs, Byte data)                               // 5b6304
{
Byte old_rts = rts;
bool accepted = true;

  if ( rs ) {
    if ( tx_empty ) {
      tdr = data;
      tx_empty = false;
    } else {
      DataWindow->AddMessage(0xb0, "char lost %02x", data);
      accepted = false;
    }
    status &= ~ACIA_TDRE;
  } else {
    control = data;
    bit_time = divider[data & 3] * clock_divide;
    frame_bits = frame_length[(control & 0x1c) >> 2];
    rx_int = control >> 7;
    tx_control = (control & 0x60) >> 5;
    switch ( tx_control ) {
      case 0x0:
        rts = 0;
        break;
      case 0x1:
        rts = 0;
        break;
      case 0x2:
        rts = 1;
        break;
      case 0x3:
        rts = 0;
        break;
    }
  }
  rts_changed = rts ^ old_rts;
  check_irq();
  if ( (control & 3) == 3 ) {
    reset(id);
    was_reset = false;
  }
  return accepted;
}
//---------------------------------------------------------------------------
void mc6850::receive_char(Byte value)                               // 5b63ec
{
  rx_last = value;
  if ( !(status & ACIA_RDRF) ) {
    status |= ACIA_RDRF;
    check_irq();
    rdr = value;
    rx_full = true;
  } else
    status |= ACIA_OVRN;
}
//---------------------------------------------------------------------------
void mc6850::tick(int cycles)                                       // 5b6418
{
  if ( !tx_empty && !tx_bits ) {
    tx_bits = frame_bits;
    tx_shift = tdr;
    tx_empty = true;
    tx_timer = 0;
    if ( !cts )
      status |= ACIA_TDRE;
    check_irq();
  }
  if ( tx_bits ) {
    tx_timer += cycles;
    if ( tx_timer >= bit_time ) {
      tx_timer -= bit_time;
      tx_bits--;
      if ( !tx_bits && OnTransmit )
        OnTransmit(tx_shift);
    }
  }
}
//---------------------------------------------------------------------------
void mc6850::set_cts(Byte value)                                    // 5b6480
{
  cts = value ? ACIA_CTS : 0;
  if ( cts )
    status &= ~ACIA_TDRE;
  else if ( tx_empty )
    status |= ACIA_TDRE;
  check_irq();
}
//---------------------------------------------------------------------------
void mc6850::set_dcd(Byte value)                                    // 5b64a8
{
Byte old_dcd = dcd;

  dcd = value ? ACIA_DCD : 0;
  if ( !old_dcd && dcd ) {
    DataWindow->AddMessage(0xb0, "Set DCD%d %d", id, value);
    status2 = ACIA_DCD;
    status_read = false;
  }
  check_irq();
}
//---------------------------------------------------------------------------
void mc6850::check_irq()                                            // 5b64fc
{
  if ( ( (control & 0x80) && ( (status & (ACIA_RDRF | ACIA_OVRN)) || status2 ) ) ||
       ( (control & 0x60) == 0x20 && (status & ACIA_TDRE) ) )
    status |= ACIA_IRQ;
  else
    status &= ~ACIA_IRQ;
}
//---------------------------------------------------------------------------
