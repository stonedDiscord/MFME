//---------------------------------------------------------------------------
//	tms9902.h
//
//	Texas Instruments TMS9902 serial port
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef TMS9902H
#define TMS9902H

#include "typedefs.h"

typedef void __fastcall (__closure *TSerialTransmit)(Byte data);
typedef void __fastcall (__closure *TSerialSent)(void);

class TMS9902 {				// 98 bytes hex
public:
  TSerialTransmit OnTransmit;	// 00
  TSerialSent     OnReplySent;	// 08	the last byte of TxReply has arrived
  Byte    pending;			// 10	interrupts
  Byte    rts_on;			// 11	request written by the program
  Byte    rts;				// 12	stays on until the transmitter is empty
  Byte    cts;				// 13
  Byte    dsr;				// 14
  int     prescaler;		// 18
  Byte    timer;			// 1c
  Byte    timer_interval;	// 1d
  Byte    mask;				// 1e	of the interrupts
  Byte    tx_register;		// 1f
  int     nbr;				// 20
  Byte    control;			// 24
  Word    rx_control;		// 26
  Word    tx_control;		// 28
  Word    tx_rate;			// 2a
  Word    rx_rate;			// 2c
  Word    value;			// 2e	bits 0 - 10 register, 11 - 14 which one
  Byte    divider;			// 30
  int     tx_speed;			// 34	cycles for a character
  int     rx_speed;			// 38
  Byte    tx_char;			// 3c
  Byte    test_mode;		// 3d
  Byte    tx_break;			// 3e
  int     event;			// 40
  Byte    rxd;				// 44
  int     timer_period;		// 48	cycles
  Byte    receive_buffer;	// 4c
  int     tx_delay;			// 50
  int     rx_delay;			// 54
  Byte    rx_buffer[0x28];	// 58	reply being sent to the program
  Byte   *rx_ptr;			// 80
  Byte    rx_count;			// 84
  int     clock;			// 88
  int     tx_baud;			// 8c
  int     rx_baud;			// 90
  bool    loop_rts;			// 94	RTS is connected to CTS

  TMS9902();
  void write(int offset, int x);
  bool read(int offset);
  void receive(Byte data);
  void reset(int Anbr, int Aclock);
  void tick(int cycles);
  void TxReply(const void *data, Byte length);
  void set_loop(bool state) { loop_rts = state; }		// 628dc0
protected:
  int  baud(Word rate, bool slow);
  int  char_time(int rate);
};
//---------------------------------------------------------------------------
#endif
