//---------------------------------------------------------------------------
//  68340 serial module
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef serialH
#define serialH
//---------------------------------------------------------------------------
#include "typedefs.h"

#define SERIAL_QUEUE 60

// Bits in active

#define SER_TXA_SHIFT   0x01
#define SER_TXB_SHIFT   0x02
#define SER_TXA_LOADED  0x04
#define SER_TXB_LOADED  0x08
#define SER_RXA_MESSAGE 0x10    // SendMessageA, waits for RTS
#define SER_RXB_QUEUE   0x20
#define SER_RXA_QUEUE   0x40

typedef void __fastcall (__closure *TSerialTransmit)(uint8 data);
typedef void __fastcall (__closure *TSerialOutput)(uint8 value, uint8 changed);

class mc68340;

class serial_module {
public:

  uint16 mcr;               // 00
  uint8 ilr;                // 02
  uint8 ivr;                // 03
  uint8 acr;                // 04
  uint8 ipcr;               // 05
  uint8 ier;                // 06
  uint8 isr;                // 07
  uint8 opcr;               // 08
  uint8 mr2a, mr2b;         // 09
  uint8 mr1a, mr1b;         // 0b
  uint8 csra, csrb;         // 0d
  uint8 sra, srb;           // 0f
  uint8 cra, crb;           // 11
  int tba, tbb;             // 14 holding registers, -1 = empty
  uint8 rba, rbb;           // 1c
  uint8 rtsa, rtsb;         // 1e
  uint8 ctsa, ctsb;         // 20
  bool RxA, RxB, TxA, TxB;  // 22 enabled
  int unk28;
  int tx_timerA;            // 2c
  int tx_timerB;            // 30
  uint8 tx_shiftA, tx_shiftB;   // 34
  bool escaped;             // 36 last byte of the message was not a repeated 7f
  bool escape;              // 37 send 7f twice
  bool overrunA, overrunB;  // 38
  uint8 send_countA;        // 3a write position for QueueA
  uint8 send_posA;          // 3b
  int send_delayA;          // 3c
  int send_delayB;          // 40
  int tx_timeA, rx_timeA;   // 44 clocks for each character
  int tx_timeB, rx_timeB;   // 4c
  uint8 send_buffA[SERIAL_QUEUE];   // 54
  uint8 send_buffB[SERIAL_QUEUE];   // 90
  uint8 send_countB;        // cc write position for QueueB
  uint8 send_posB;          // cd
  uint8 fifoA[4];           // ce
  uint8 fifo_countA;        // d2
  uint8 fifoB[4];           // d3
  uint8 fifo_countB;        // d7
  mc68340 *parent;          // d8
  uint8 op;                 // dc
  uint8 new_op;             // dd
  uint8 ip;                 // de
  uint32 active;            // e0
  int tx_baudA, rx_baudA;   // e4
  int tx_baudB, rx_baudB;   // ec
  TSerialTransmit OnTransmitA;  // f4
  TSerialTransmit OnTransmitB;  // fc
  TSerialOutput OnOutput;   // 104 gets the level of the pins, inverted op

  serial_module(mc68340 *ptr);
  void clock_changed(void);
  void reset(bool warm);
  void write(uint32 offset, uint8 value);
  uint8 read8(uint32 offset);
  void tick(int num_clks);
  void SendMessageA(const uint8 *message, int length, bool aescape);
  void QueueA(const uint8 *message, int length);
  void QueueB(const uint8 *message, int length);
  void receiveB(uint8 ch);
private:
  void receiveA(uint8 ch);
  void set_baud(int channels);
  void set_op(uint8 value);
};

#endif
