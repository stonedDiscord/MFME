//---------------------------------------------------------------------------
//	ssp.h
//
//	Note acceptor with the SSP protocol (Innovative Technology NV series)
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef sspH
#define sspH

#include "typedefs.h"

typedef void __fastcall (__closure *TSSPTransmit)(const Byte *data, Byte length);

enum SSP_states {				// of the note, one step for each poll
  SSP_IDLE,
  SSP_ACCEPT,
  SSP_STACKED,
  SSP_REJECT = 4,
  SSP_REJECTED
};
//---------------------------------------------------------------------------

class ssp						// 180 bytes hex
{
public:
  Byte  unk00;
  Byte  msg[0x100];				// 01	being received
  Byte  reply[0x3c];			// 101
  Byte  events[0x15];			// 13d	reply to a poll
  Byte  length;					// 152	bytes to come, or of the reply
  Byte  address;				// 153	ours
  int   last_time;				// 154	of the last byte
  Byte  crc[2];					// 158	low byte first
  Byte  sequence;				// 15a	bit of the message
  Byte  msg_address;			// 15b
  bool  stuffed;				// 15c	the last byte was an STX inside a message
  bool  crc_error;				// 15d
  Byte  last_sequence;			// 15e	the same one again asks for the last reply
  Byte  reply_length;			// 15f
  bool  was_reset;				// 160
  int   serial;					// 164
  Byte  reject_code;			// 168
  bool  inserted;				// 169
  Byte  channel;				// 16a	of the note, 1 = first
  Byte  state;					// 16b	SSP_states
  Byte  count;					// 16c	bytes received
  bool  changed;				// 16d	inhibits or display
  bool  display_on;				// 16e
  Word  inhibits;				// 170	one bit for each channel, 1 = accepted
  bool  enabled;				// 172
  int   unk174;
  TSSPTransmit OnTransmit;		// 178

  ssp();
  void reset(void);
  void receive(Byte ch, int now);
  void insert(Byte value);

protected:
  void process(void);
  void poll(void);
  void send(Byte code, Byte size, const void *data);
  void log(const char *text, const Byte *data, int size);
  void add_crc(Byte ch);
  void clear_crc(void) { crc[0] = 0xff; crc[1] = 0xff; }		// 61b658
};
//---------------------------------------------------------------------------
#endif
