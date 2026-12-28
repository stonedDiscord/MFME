//---------------------------------------------------------------------------
//	i8251.h
//
//	Intel 8251 USART, as used by the Electrocoin boards
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef I8251_H
#define I8251_H

#include "typedefs.h"

#define USART_TXRDY		0x01		// status
#define USART_RXRDY		0x02
#define USART_TXEMPTY	0x04
#define USART_OVERRUN	0x10
#define USART_DSR		0x80

class i8251 {				// 44 bytes hex
public:
  bool  async;				// 00
  Byte  mode;				// 01
  Byte  sync1;				// 02
  Byte  sync2;				// 03
  Byte  expects;			// 04	what the next control byte is
  Byte  rx_data;			// 05
  int   tx_timer;			// 08	until the byte has been sent
  int   rx_timer;			// 0c	until the next one of the queue arrives
  int   unk10;
  Byte  queue[16];			// 14	received bytes
  Byte  queue_in;			// 24
  Byte  queue_out;			// 25
  Byte  unk26;
  Byte  factor;				// 27	clocks for a bit
  Byte  bits;				// 28	of a character
  int   char_time;			// 2c	cycles of the processor for one character
  int   baud;				// 30
  bool  tx_enable;			// 34
  Byte  tx_data;			// 35
  int   clock;				// 38	of the processor
  bool  sent;				// 3c	sent_data has left the chip, cleared by the owner
  Byte  sent_data;			// 3d
  Byte  changed;			// 3e	bits of command
  Byte  command;			// 3f
  bool  rx_enable;			// 40
  Byte  status;				// 41

  i8251();
  void reset(int Aclock);
  void write(Byte address, Byte value);
  Byte read(Byte address);
  void set_dsr(void);
  Byte get_status(void);
  void receive(Byte value);
  void tick(int cycles);
};
//---------------------------------------------------------------------------
#endif
