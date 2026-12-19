//---------------------------------------------------------------------------
#ifndef asicH
#define asicH
//---------------------------------------------------------------------------
#endif

#undef int8
#undef int16
#undef int32
#undef uint
#undef uint8
#undef uint16
#undef uint

#define int8   signed char			/* ASG: changed from char to signed char */
#define uint8  unsigned char
#define int16  short
#define uint16 unsigned short
#define int32  long
#define uint   unsigned int

class asic_module {
public:
  bool status_led_changed;
  uint8 status_led;
  uint8 lowside;
  uint8 lowselect;
  uint8 highside;
  uint8 highselect;
  uint8 leds;
  uint8 ledselect;
  uint8 coin;
  uint8 meters;
  uint8 pin;
  bool meters_changed, coin_changed, highside_changed, lowside_changed, leds_changed;
  void write(uint8 offset, uint8 value);
  void write16(uint8 offset, uint16 value);
  void write32(uint8 offset, uint value);
  uint8 read(uint8 offset);
  uint16 read16(uint8 offset);
  uint read32(uint8 offset);
  bool dsp_command;
  bool init;
  uint8 dsp_result;
  uint8 dsp_status;
  void reset(void);
private:
  uint16 total;
};

