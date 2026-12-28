//---------------------------------------------------------------------------
//  68307 serial port
//
//  Addresses in comments refer to MFME v20.1
//
#ifndef serial307H
#define serial307H
//---------------------------------------------------------------------------
#include "typedefs.h"

typedef void __fastcall (__closure *TTransmit307)(uint8 chr);

class serial307 {
public:
  uint8 umr1, umr2;     // 00
  uint8 usr, ucsr;      // 02
  uint8 ucr;            // 04
  uint8 urb, utb;       // 05
  uint8 uipcr, uacr;    // 07
  uint8 uisr, uimr;     // 09
  uint8 ubg1, ubg2;     // 0b
  uint8 uivr;           // 0d
  uint8 uip;            // 0e
  uint8 op;             // 0f
  bool ptr;             // 10
  uint32 active;        // 14 bit 0: sending, bit 1: byte in the transmit buffer
  uint32 unk18;         // 18
  uint8 bufferA[60];    // 1c last bytes sent
  uint8 send_buffA[60]; // 58
  uint8 lenA;           // 94
  TTransmit307 OnTransmit;    // 98
  bool RxA, RxB, TxA, TxB;    // a0
  bool transmitA, delayA;     // a4
  uint8 txa, txb;             // a6 ticks until the byte is sent
  uint8 buffposA, send_countA, send_posA, send_delayA;    // a8
  uint8 fifoA[40];            // ac
  uint8 fifo_countA;          // d4
  void write(uint32 offset, uint8 value);
  uint8 read8(uint32 offset);
  void reset(void);
  void tick(int num_clks);
  void ReceiveChar(uint8 chr);
  serial307();
};

#endif
