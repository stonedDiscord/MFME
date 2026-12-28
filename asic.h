//---------------------------------------------------------------------------
//	asic.h
//
//	MPU5 lamp / led driver, inputs, meters and DSP mailbox
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef asicH
#define asicH
//---------------------------------------------------------------------------

#include "typedefs.h"

class asic_module {
public:
  bool status_led_changed;		// 00
  bool lowside_written;			// 01
  bool highside_written;		// 02
  Byte status_led;				// 03
  Byte lowside;					// 04
  Byte lowselect;				// 05	number of the active strobe, 0 = none
  Byte highside;				// 06
  Byte highselect;				// 07
  Byte leds;					// 08
  Byte ledselect;				// 09
  Byte coin;					// 0a
  Byte meters;					// 0b
  Byte pin;						// 0c
  Byte control;					// 0d
  Byte meters_changed;			// 0e	one bit for each changed line
  bool coin_changed;			// 0f
  bool highside_changed;		// 10
  bool lowside_changed;			// 11
  bool leds_changed;			// 12
  Byte led_data[8];				// 13	last leds of each strobe
  Byte bit_number[256];			// 1b	1 to 8 for a single bit, otherwise 0
  bool dsp_command;				// 11b
  bool init;					// 11c
  int  dsp_state;				// 120	start up sequence of the DSP
  Byte dsp_last;				// 124	last command
  Byte dsp_reply;				// 125	result of the last command
  Byte dsp_result;				// 126
  Byte dsp_status;				// 127
  Word unk128;

  asic_module();
  void write(Byte offset, Byte value);
  void write16(Byte offset, Word value);
  void write32(Byte offset, unsigned int value);
  Byte read(Byte offset);
  Word read16(Byte offset);
  unsigned int read32(Byte offset);
  bool update_leds(void);
  void reset(void);

private:
  Word total;					// 12a	CRC of the bytes written to 0d
};
//---------------------------------------------------------------------------
#endif
