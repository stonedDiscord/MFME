//---------------------------------------------------------------------------
//  68340 system integration module
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef sim40H
#define sim40H
//---------------------------------------------------------------------------
#include "typedefs.h"

#define MCR 0
#define SYNCR 0x4
#define AVR 0x6
#define RSR 0x7
#define PORTA 0x11
#define DDRA 0x13
#define PPRA1 0x15
#define PPRA2 0x17
#define PORTB 0x19
#define PORTB1 0x1b
#define DDRB 0x1d
#define PPARB 0x1f
#define SWIV 0x20
#define SYPCR 0x21
#define PICR 0x22
#define PITR 0x24
#define SWSR 0x27
#define CS0AM 0x40
#define CS0BA 0x44
#define CS1AM 0x48
#define CS1BA 0x4c
#define CS2AM 0x50
#define CS2BA 0x54
#define CS3AM 0x58
#define CS3BA 0x5c

class mc68340;

class sim40_module {
public:

struct regs {
  uint32 cs3ba;         // 00
  uint32 cs3am;         // 04
  uint32 cs2ba;         // 08
  uint32 cs2am;         // 0c
  uint32 cs1ba;         // 10
  uint32 cs1am;         // 14
  uint32 cs0ba;         // 18
  uint32 cs0am;         // 1c
  uint16 dummy3[12];
  uint16 swsr;          // 38
  uint16 pitr;          // 3a
  uint16 picr;          // 3c
  uint8 sypcr;          // 3e
  uint8 swiv;           // 3f
  uint16 pparb;         // 40
  uint16 ddrb;          // 42
  uint16 portb1;        // 44
  uint16 portb;         // 46
  uint16 ppra2;         // 48
  uint16 ppra1;         // 4a
  uint16 ddra;          // 4c
  uint16 porta;         // 4e
  uint16 dummy2[4];
  uint8 rsr;            // 58
  uint8 avr;            // 59
  uint16 syncr;         // 5a
  uint16 dummy1;
  uint16 mcr;           // 5e
  };
  union {
    uint8 memory[0x60];
    struct regs reg;
  } sim40;
  uint32 ticks;         // 60
  uint32 prescale;      // 64
  uint8 modulus;        // 68
  mc68340 *parent;      // 6c
  bool interrupt;       // 70
  uint32 unk74[4];      // 74 cleared by reset and not used
  uint32 unk84;
  struct {
    uint32 mask;        // 00 address bits that are not compared
    uint32 fc_mask;     // 04 function code bits that are compared
    uint32 base;        // 08
    uint32 fc;          // 0c
    int dtack;          // 10 wait states
  } cs[4];              // 88 decoded chip selects
  uint32 unkd8;
  uint32 cs_mask[4];    // dc the same again, this is what getcs uses
  uint32 unkec;
  uint32 cs_base[4];    // f0
  struct {
    uint32 mask;
    uint32 value;
  } cs_fc[4];           // 100
  uint8 porta_out;      // 120
  uint8 porta_in;       // 121
  uint8 porta_changed;  // 122
  uint8 portb_out;      // 123
  uint8 portb_in;       // 124
  uint8 unk125;
  uint8 old_ddra;       // 126
  uint8 ddra_changed;   // 127
  uint8 old_ddrb;       // 128
  uint8 ddrb_changed;   // 129
  uint8 old_swsr;       // 12a
  int watchdog;         // 12c
  int watchdog_period;  // 130
  bool watchdog_expired;    // 134
  void write(uint32 offset, uint8 value);
  void write(uint32 offset, uint16 value);
  void write(uint32 offset, uint32 value);
  uint8 read8(uint32 offset);
  uint16 read16(uint32 offset);
  uint32 read32(uint32 offset);
  void ext_signal_interrupt(uint32 mask, uint32 vector);
  void tick(int num_clks);
  void reset(void);
  sim40_module(mc68340 *ptr);
  int getcs(uint32 address, uint32 fc);
  int getcs_write(uint32 address, uint32 fc);
private:
  void update(uint32 base);
  void set_prescale(void);
  void set_watchdog(void);
  void set_mask(int num, uint32 am, uint32 ba);
  void set_base(int num, uint32 am, uint32 ba);
  void check_cs2(void);
  void update_porta(void);
  void update_portb(uint8 latch);
};

#endif
