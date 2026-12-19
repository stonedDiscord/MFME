//---------------------------------------------------------------------------
#ifndef serialH
#define serialH
//---------------------------------------------------------------------------
#endif


// Status Register

#define RxRDY 0x1
#define FFULL 0x2
#define TxRDY 0x4
#define TxEMP 0x8
#define OE    0x10
#define PE    0x20
#define FE    0x40
#define RB    0x80

// UISR Register

#define TxRDYA 0x1
#define RxRDYA 0x2
#define COS    0x80

class serial307 {
public:
  uint8 umr1, umr2;
  uint8 usr, ucsr;
  uint8 ucr;
  uint8 urb, utb;
  uint8 uipcr, uacr;
  uint8 uisr, uimr;
  uint8 ubg1, ubg2;
  uint8 uivr;
  uint8 uip;
  uint8 op;
  bool ptr;
  void write(uint32 offset, uint8 value);
  uint32 read8(uint32 offset);
  void reset(void);
  void tick(uint32 num_clks);
  uint8 bufferA[60], lenA;
  uint8 send_buffA[60];
private:
  bool RxA, RxB, TxA, TxB;
  bool transmitA, delayA;
  bool transmitB, delayB;
  uint8 txa, txb;
  uint8 buffposA, send_countA, send_posA, send_delayA;
  uint8 buffposB, send_countB, send_posB, send_delayB;
  uint8 fifoA[40], fifo_countA;
  uint8 fifoB[40], fifo_countB;
};

