//
//
//	rs232.cpp
//
//	Serial receiver and transmitter
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "rs232.h"

//---------------------------------------------------------------------------

static bool odd_parity(Byte data)       // table of the number of bits at ad9efc
{
  data ^= data >> 4;
  data ^= data >> 2;
  data ^= data >> 1;
  return data & 1;
}
//---------------------------------------------------------------------------

rs232::rs232()
{
  has_parity = true;
  bit_time = 1420;
  reset();
}
// 5f69b8
//---------------------------------------------------------------------------

void rs232::reset(void)
{
  in = true;
  state = 0;
  bits = 0;
  out = true;
  tx_state = 10;
  rx_timer = 0;
  tx_timer = 0;
}
// 5f69f0
//---------------------------------------------------------------------------

void rs232::set_bit_time(int cycles)
{
  bit_time = cycles;
}
// 5f6a14
//---------------------------------------------------------------------------

void rs232::set_parity(bool on)
{
  has_parity = on;
}
// 5f6a18
//---------------------------------------------------------------------------

int rs232::update(int cycles)
{
  if ( tx_timer ) {
    tx_timer -= cycles;
    if ( tx_timer <= 0 )
      switch ( tx_state ) {
        case 8:
          out = !odd_parity(out_data);
          tx_state++;
          tx_timer += bit_time;
          break;
        case 9:
          out = true;
          tx_state++;
          tx_timer += bit_time;
          break;
        case 10:
          out = true;
          tx_timer = 0;
          break;
        case 11:
          out = false;
          tx_state = 0;
          tx_timer += bit_time;
          break;
        default:
          out = (out_data >> tx_state) & 1;
          tx_state++;
          tx_timer += bit_time;
          break;
      }
  }

  if ( rx_timer ) {
    rx_timer -= cycles;
    if ( rx_timer <= 0 )
      switch ( state ) {
        case 0:                         // middle of the start bit
          if ( !in ) {
            bits = 0;
            in_data = 0;
            stop_bits = 0;
            state = 1;
            rx_timer = bit_time;
          } else
            rx_timer = 0;
          break;
        case 1:
          in_data = (in_data >> 1) | (in << 7);
          if ( ++bits == 8 )
            state = has_parity ? 2 : 3;
          rx_timer += bit_time;
          break;
        case 2:
          parity = in;
          state = 3;
          rx_timer += bit_time;
          break;
        case 3:
          if ( ++stop_bits == 1 ) {
            // the parity is not checked
            state = 0;
            rx_timer = 0;
            return in_data;
          }
          rx_timer += bit_time;
          break;
      }
  }
  return -1;
}
// 5f6a1c
//---------------------------------------------------------------------------

// Returns true on a start bit
bool rs232::write(Byte bit)
{
  bool start = false;

  if ( !state && !bit && in ) {
    rx_timer = bit_time / 2;
    bits = 0;
    start = true;
  }
  in = bit != 0;
  return start;
}
// 5f6b8c
//---------------------------------------------------------------------------

void rs232::transmit(Byte data)
{
  out_data = data;
  tx_state = 11;
  tx_timer = bit_time * 2;
}
// 5f6bcc
//---------------------------------------------------------------------------
