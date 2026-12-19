//---------------------------------------------------------------------------
#ifndef serialH
#define serialH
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

// Status Register

#define RxRDY 0x1
#define FFULL 0x2
#define TxRDY 0x4
#define TxEMP 0x8
#define OE    0x10
#define PE    0x20
#define FE    0x40
#define RB    0x80

// IER Register

#define TxRDYA 0x1
#define RxRDYA 0x2
#define DBA    0x4
#define TxRDYB 0x10
#define RxRDYB 0x20
#define DBB    0x40
#define COS    0x80

class serial_module {
public:

  uint16 mcr;
  uint8 ilr;
  uint8 ivr;
  uint8 acr;
  uint8 ipcr;
  uint8 ier;
  uint8 isr;
  uint8 opcr;
  uint8 op;
  uint8 ip;
  uint8 mr2a;
  uint8 mr2b;
  uint8 mr1a, mr1b;
  uint8 csra, csrb;
  uint8 sra, srb;
  uint8 cra, crb;
  uint8 tba, tbb;
  uint8 rba, rbb;
  uint8 rtsa, rtsb;
  bool messageA, messageB;
  void write(uint offset, uint8 value);
  uint read8(uint offset);
  void reset(void);
  void tick(uint num_clks);
  void send_char(uint8 ch);
  uint8 bufferA[60], lenA;
  uint8 send_buffA[60];
  uint8 bufferB[60], lenB;
  uint8 send_buffB[60];
  void SendMessageA(uint8 *message, int length);
  void SendMessageB(uint8 *message, int length);
private:
  bool RxA, RxB, TxA, TxB;
  bool transmitA, delayA;
  bool transmitB, delayB;
  uint8 txa, txb;
  uint8 buffposA, send_countA, send_posA, send_delayA;
  uint8 buffposB, send_countB, send_posB, send_delayB;
  uint8 fifoA[40], fifo_countA;
  uint8 fifoB[40], fifo_countB;
  void cksum(uint8 *buffer, int length);
  void roll(uint8 value);
  uint16 total;
  int opto;
  int roto;
  int roto2;
  int reelpos;
};

