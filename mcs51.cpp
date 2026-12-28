//---------------------------------------------------------------------------
//  MCS-51 processors, see mcs51.h
//
//  Differences from v20.1, whose bugs come from this version of MAME:
//  - ADD, ADDC, SUBB and MUL calculate the overflow flag
//  - XCH and XCHD with @Ri do not reach the special function registers
//  - the interrupt priorities of the 80C52 can be read back
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "mcs51.h"
#include "Diag.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

// Special function registers
enum {
  P0 = 0x80, SP = 0x81, DPL = 0x82, DPH = 0x83, DPL1 = 0x84, DPH1 = 0x85, DPS = 0x86,
  PCON = 0x87, TCON = 0x88, TMOD = 0x89, TL0 = 0x8a, TL1 = 0x8b, TH0 = 0x8c, TH1 = 0x8d,
  CKCON = 0x8e, P1 = 0x90, EXIF = 0x91, SCON = 0x98, SBUF = 0x99, P2 = 0xa0,
  IE = 0xa8, SADDR = 0xa9, P3 = 0xb0, IPH = 0xb7, IP = 0xb8, SADEN = 0xb9,
  SCON1 = 0xc0, SBUF1 = 0xc1, TA = 0xc7, T2CON = 0xc8, T2MOD = 0xc9,
  RCAP2L = 0xca, RCAP2H = 0xcb, TL2 = 0xcc, TH2 = 0xcd, PSW = 0xd0, WDCON = 0xd8,
  ACC = 0xe0, EIE = 0xe8, B = 0xf0, EIP = 0xf8
};

enum {
  PSW_CY = 0x80, PSW_AC = 0x40, PSW_OV = 0x04, PSW_P = 0x01,
  PCON_SMOD = 0x80, PCON_PD = 0x02, PCON_IDL = 0x01,
  TCON_TF1 = 0x80, TCON_TR1 = 0x40, TCON_TF0 = 0x20, TCON_TR0 = 0x10,
  TCON_IE1 = 0x08, TCON_IT1 = 0x04, TCON_IE0 = 0x02, TCON_IT0 = 0x01,
  SCON_SM2 = 0x20, SCON_REN = 0x10, SCON_TB8 = 0x08, SCON_RB8 = 0x04, SCON_TI = 0x02, SCON_RI = 0x01,
  IE_A = 0x80, IE_S = 0x10,
  T2CON_TF2 = 0x80, T2CON_EXF2 = 0x40, T2CON_RCLK = 0x20, T2CON_TCLK = 0x10, T2CON_EXEN2 = 0x08,
  T2CON_TR2 = 0x04, T2CON_CT2 = 0x02, T2CON_CP = 0x01
};

enum { V_IE0 = 0x03, V_TF0 = 0x0b, V_IE1 = 0x13, V_TF1 = 0x1b };

static const Byte cycle_table[256] = {			// ac3ae0
  1, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 2, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 2, 4, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
  2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 1, 2, 4, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
  2, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
  2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 1, 1, 1, 2, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
  2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1
};
//---------------------------------------------------------------------------

mcs51::mcs51()
{
  names_ready = false;
}

i8051::i8051()
{
  features       = 0;
  ram_mask       = 0x7f;
  num_interrupts = 5;
}
// 5ba46c

i8052::i8052()
{
  ram_mask       = 0xff;
  num_interrupts = 6;
  features      |= MCS51_I8052;
}
// 5ba764

i80c52::i80c52()
{
  features |= MCS51_CMOS | MCS51_I80C52;
}
// 5ba820

ds80c320::ds80c320()
{
  features |= MCS51_CMOS | MCS51_I80C52 | MCS51_DS80C320;
}
// 5ba89c
//---------------------------------------------------------------------------
//  Memory
//---------------------------------------------------------------------------

unsigned int mcs51::external_address(unsigned int offset, int mask)
{
  if (mask == 0xff)
    return (offset & 0xff) | (sfr(P2) << 8);
  return offset;
}
// 5b6570

Byte mcs51::iram_read(int address)
{
  if (address >= 0x80)
    return sfr_read(address);
  Byte value = ram[address];
  ram_read(address, value);
  return value;
}
// 5b661c

void mcs51::iram_write(int address, Byte value)
{
  if (address < 0x80) {
    ram[address] = value;
    ram_write(address, value);
  }
  else
    sfr_write(address, value);
}
// 5b6640

Byte mcs51::iram_iread(int address)
{
  Byte value = (address <= ram_mask) ? ram[address] : (Byte)0xff;
  ram_read(address, value);
  return value;
}
// 5b665c

void mcs51::iram_iwrite(int address, Byte value)
{
  if (address <= ram_mask) {
    ram[address] = value;
    ram_write(address, value);
  }
}
// 5b6678

void mcs51::push_pc(void)
{
  Byte sp = (Byte)(sfr(SP) + 1);
  iram_iwrite(sp, (Byte)pc);
  sfr(SP) = ++sp;
  iram_iwrite(sp, (Byte)(pc >> 8));
}
// 5b668c

void mcs51::pop_pc(void)
{
  Byte sp = sfr(SP);
  pc  = (Word)(iram_iread(sp) << 8);
  pc |= iram_iread((Byte)(sp - 1));
  sfr(SP) = (Byte)(sp - 2);
}
// 5b66d0

void mcs51::set_flag(Byte mask, bool state)
{
  if (state)
    sfr(PSW) |= mask;
  else
    sfr(PSW) &= (Byte)~mask;
  recalc_parity |= 1;
}

void mcs51::calc_parity(void)
{
  Byte value = sfr(ACC);
  value ^= (Byte)(value >> 4);
  value ^= (Byte)(value >> 2);
  value ^= (Byte)(value >> 1);
  set_flag(PSW_P, value & 1);
}
// 5b6724

// The bits are in the bytes 20 to 2f and in the registers whose address
// is a multiple of eight

static int bit_address(Byte bit)
{
  return (bit < 0x80) ? 0x20 + (bit >> 3) : (bit & 0xf8);
}

Byte mcs51::bit_read(Byte bit)
{
  return (Byte)((iram_read(bit_address(bit)) >> (bit & 7)) & 1);
}
// 5b6768

void mcs51::bit_write(Byte bit, Byte value)
{
  int  address = bit_address(bit);
  Byte mask    = (Byte)(1 << (bit & 7));
  Byte data    = (Byte)(iram_read(address) & ~mask);
  if (value & 1)
    data |= mask;
  iram_write(address, data);
}
// 5b67f8

void mcs51::do_add_flags(Byte a, Byte data, int c)
{
  int result = a + data + c;
  set_flag(PSW_CY, result & 0x100);
  set_flag(PSW_AC, (a ^ data ^ result) & 0x10);
  set_flag(PSW_OV, ~(a ^ data) & (a ^ result) & 0x80);
}
// 5b68ac, always clears the overflow flag

void mcs51::do_sub_flags(Byte a, Byte data, int c)
{
  int result = a - data - c;
  set_flag(PSW_CY, result & 0x100);
  set_flag(PSW_AC, (a ^ data ^ result) & 0x10);
  set_flag(PSW_OV, (a ^ data) & (a ^ result) & 0x80);
}
// 5b6980, wrong overflow flag for 7f with carry
//---------------------------------------------------------------------------
//  Serial port and timers
//---------------------------------------------------------------------------

// source: 0 = for each cycle, 1 = overflow of timer 1, 2 = overflow of timer 2

void mcs51::transmit_receive(int source)
{
  mcs51_uart &u = uart[0];
  int mode = sfr(SCON) >> 6;
  int smod = sfr(PCON) >> 7;
  int clocks;

  if (source == 1)
    u.smod_div = (u.smod_div + 1) & (2 - smod);

  switch (mode) {
    case 0 :
      clocks = (source == 0) ? 16 : 0;
      u.rx_clk += clocks;
      u.tx_clk += clocks;
      break;
    case 1 :
    case 3 :
      if (source == 1) {
        clocks = (u.smod_div == 0) ? 1 : 0;
        if (!sfr_bit(T2CON, T2CON_TCLK))
          u.tx_clk += clocks;
        if (!sfr_bit(T2CON, T2CON_RCLK))
          u.rx_clk += clocks;
      }
      else if (source == 2) {
        if (sfr_bit(T2CON, T2CON_TCLK))
          u.tx_clk++;
        if (sfr_bit(T2CON, T2CON_RCLK))
          u.rx_clk++;
      }
      break;
    case 2 :
      clocks = (source == 0) ? (smod ? 6 : 3) : 0;
      u.rx_clk += clocks;
      u.tx_clk += clocks;
      break;
  }
  if (u.tx_clk > 15) {
    u.tx_clk &= 15;
    if (u.bits_to_send && --u.bits_to_send == 0) {
      u.tx_done = 1;
      sfr(SCON) |= SCON_TI;
    }
  }
  if (u.rx_clk > 15) {
    u.rx_clk &= 15;
    if (u.rx_ready && sfr_bit(SCON, SCON_REN)) {
      if (mode == 3)
        sfr(SCON) = (Byte)((sfr(SCON) & ~SCON_RB8) | (u.bit9 << 2));
      sfr(SBUF)  = u.rx_data;
      u.rx_ready = 0;
      if (mode != 3 || !sfr_bit(SCON, SCON_SM2) || u.bit9)
        sfr(SCON) |= SCON_RI;
    }
  }
}
// 5b6a54

void mcs51::update_timer_t0(int cycles)
{
  int mode = sfr(TMOD) & 3;
  unsigned int count;

  if (sfr_bit(TCON, TCON_TR0)) {
    int delta = (sfr(TMOD) & 4) ? t0_cnt : cycles;
    t0_cnt = 0;
    if (sfr_bit(TMOD, 8) && !sfr_bit(TCON, TCON_IE0))	// gate
      delta = 0;
    switch (mode) {
      case 0 :							// 13 bit timer
        count = ((sfr(TH0) << 5) | (sfr(TL0) & 0x1f)) + delta;
        if (count & 0xffffe000)
          sfr(TCON) |= TCON_TF0;
        sfr(TH0) = (Byte)(count >> 5);
        sfr(TL0) = (Byte)(count & 0x1f);
        break;
      case 1 :							// 16 bit timer
        count = ((sfr(TH0) << 8) | sfr(TL0)) + delta;
        if (count & 0xffff0000)
          sfr(TCON) |= TCON_TF0;
        sfr(TH0) = (Byte)(count >> 8);
        sfr(TL0) = (Byte)count;
        break;
      case 2 :							// 8 bit timer with reload
        count = sfr(TL0) + delta;
        if (count & 0xffffff00) {
          sfr(TCON) |= TCON_TF0;
          count += sfr(TH0);
        }
        sfr(TL0) = (Byte)count;
        break;
      case 3 :							// two 8 bit timers
        count = sfr(TL0) + delta;
        if (count & 0xffffff00)
          sfr(TCON) |= TCON_TF0;
        sfr(TL0) = (Byte)count;
        break;
    }
  }
  if (sfr_bit(TCON, TCON_TR1) && mode == 3) {
    count = sfr(TH0) + cycles;
    if (count & 0xffffff00)
      sfr(TCON) |= TCON_TF1;
    sfr(TH0) = (Byte)count;
  }
}
// 5b6c7c

void mcs51::update_timer_t1(int cycles)
{
  int mode = (sfr(TMOD) >> 4) & 3;
  int delta = cycles;
  unsigned int count, overflow = 0;
  bool split = (sfr(TMOD) & 3) == 3;	// timer 0 uses TR1 and TF1

  if (!split) {
    if (!sfr_bit(TCON, TCON_TR1))
      return;
    if (sfr_bit(TMOD, 0x40))
      delta = t1_cnt;
    if (sfr_bit(TMOD, 0x80) && !sfr_bit(TCON, TCON_IE1))
      delta = 0;
  }
  t1_cnt = 0;
  switch (mode) {
    case 0 :
      count = ((sfr(TH1) << 5) | (sfr(TL1) & 0x1f)) + delta;
      overflow = count & 0xffffe000;
      sfr(TH1) = (Byte)(count >> 5);
      sfr(TL1) = (Byte)(count & 0x1f);
      break;
    case 1 :
      count = ((sfr(TH1) << 8) | sfr(TL1)) + delta;
      overflow = count & 0xffff0000;
      sfr(TH1) = (Byte)(count >> 8);
      sfr(TL1) = (Byte)count;
      break;
    case 2 :
      count = sfr(TL1) + delta;
      overflow = count & 0xffffff00;
      if (overflow)
        count += sfr(TH1);
      sfr(TL1) = (Byte)count;
      break;
    case 3 :							// stopped
      break;
  }
  if (overflow) {
    if (!split)
      sfr(TCON) |= TCON_TF1;
    transmit_receive(1);
  }
}
// 5b6e50

void mcs51::update_timer_t2(int cycles)
{
  if (!sfr_bit(T2CON, T2CON_TR2))
    return;

  bool baud = sfr_bit(T2CON, T2CON_TCLK | T2CON_RCLK);
  if (sfr_bit(T2CON, T2CON_CT2))
    cycles = t2_cnt;
  else if (baud)
    cycles *= 6;

  unsigned int count  = ((sfr(TH2) << 8) | sfr(TL2)) + cycles;
  unsigned int reload = (sfr(RCAP2H) << 8) | sfr(RCAP2L);
  bool overflow = (count & 0xffff0000) != 0;
  bool external = sfr_bit(T2CON, T2CON_EXEN2) && t2ex_cnt > 0;
  t2_cnt = 0;
  if (baud) {
    if (overflow) {
      count += reload;
      transmit_receive(2);
    }
  }
  else {
    if (overflow)
      sfr(T2CON) |= T2CON_TF2;
    if (!sfr_bit(T2CON, T2CON_CP)) {	// reload
      if (overflow)
        count += reload;
      else if (external) {
        count += reload;
        t2ex_cnt = 0;
      }
    }
    else if (external) {				// capture
      sfr(RCAP2H) = (Byte)(count >> 8);
      sfr(RCAP2L) = (Byte)count;
      t2ex_cnt = 0;
    }
  }
  sfr(TH2) = (Byte)(count >> 8);
  sfr(TL2) = (Byte)count;
}
// 5b70a0

void mcs51::update_timers(int cycles)
{
  update_timer_t0(cycles);
  update_timer_t1(cycles);
  if (features & MCS51_I8052)
    update_timer_t2(cycles);
}
// 5b7260

void mcs51::transmit(Byte data)
{
  static const Byte bits[4] = { 10, 10, 11, 11 };
  int mode = sfr(SCON) >> 6;

  uart[0].data_out = data;
  if (mode == 3)
    uart[0].bit9 = (Byte)((sfr(SCON) >> 3) & 1);
  uart[0].bits_to_send = bits[mode];
}
// 5b7294

void mcs51::serial_receive(void)
{
  if (sfr_bit(IE, IE_S) && sfr_bit(SCON, SCON_REN) && sfr(SCON) < 0x80)
    uart[0].delay_cycles = 10;
}
// 5b72f4

void mcs51::update_serial(int cycles)
{
  while (--cycles >= 0)
    transmit_receive(0);
}
// 5b7354

void mcs51::update_irq_prio(Byte ipl, Byte iph)
{
  for (int i = 0; i < 8; i++)
    irq_prio[i] = (Byte)(((ipl >> i) & 1) | (((iph >> i) & 1) << 1));
}
// 5b7374
//---------------------------------------------------------------------------
//  Instructions
//---------------------------------------------------------------------------

void mcs51::add(Byte data, int c)
{
  Byte a = sfr(ACC);
  do_add_flags(a, data, c);
  set_acc((Byte)(a + data + c));
}

void mcs51::subb(Byte data)
{
  Byte a = sfr(ACC);
  int  c = carry();
  do_sub_flags(a, data, c);
  set_acc((Byte)(a - data - c));
}

void mcs51::branch(bool state)
{
  signed char offset = (signed char)fetch();
  if (state)
    pc = (Word)(pc + offset);
}

void mcs51::compare(Byte a, Byte b)
{
  branch(a != b);
  set_flag(PSW_CY, a < b);
}

void mcs51::da_a(void)
{
  Word value = sfr(ACC);
  if ((sfr(PSW) & PSW_AC) || (value & 0x0f) > 0x09)
    value += 0x06;
  if (carry() || (value & 0xf0) > 0x90 || (value & 0xff00))
    value += 0x60;
  set_acc((Byte)value);
  if (value & 0xff00)
    set_flag(PSW_CY, true);
}
// 5b7b88

void mcs51::div_ab(void)
{
  Byte a = sfr(ACC);
  Byte b = sfr(B);
  if (b) {
    set_acc((Byte)(a / b));
    sfr(B) = (Byte)(a % b);
  }
  set_flag(PSW_OV, b == 0);
  set_flag(PSW_CY, false);
}
// 5b7ce0

void mcs51::mul_ab(void)
{
  Word result = (Word)(sfr(ACC) * sfr(B));
  sfr(B) = (Byte)(result >> 8);
  set_acc((Byte)result);
  set_flag(PSW_OV, result > 0xff);
  set_flag(PSW_CY, false);
}
// 5b8894, takes only bit 8 for the overflow flag

void mcs51::execute_op(Byte op)
{
  int  r = op & 7;						// operands of most of the instructions
  int  i = op & 1;
  int  address, address2;
  Byte data;

  if (recalc_parity) {
    calc_parity();
    recalc_parity = 0;
  }

  switch (op) {
    case 0x00 :								// nop
      break;
    case 0x01 : case 0x21 : case 0x41 : case 0x61 :
    case 0x81 : case 0xa1 : case 0xc1 : case 0xe1 :	// ajmp
      data = fetch();
      pc = (Word)((pc & 0xf800) | ((op & 0xe0) << 3) | data);
      break;
    case 0x11 : case 0x31 : case 0x51 : case 0x71 :
    case 0x91 : case 0xb1 : case 0xd1 : case 0xf1 :	// acall
      data = fetch();
      push_pc();
      pc = (Word)((pc & 0xf800) | ((op & 0xe0) << 3) | data);
      break;
    case 0x02 :								// ljmp
      data = fetch();
      pc = (Word)((data << 8) | fetch());
      break;
    case 0x12 :								// lcall
      address  = fetch() << 8;
      address |= fetch();
      push_pc();
      pc = (Word)address;
      break;
    case 0x22 :								// ret
      pop_pc();
      break;
    case 0x32 :								// reti
      pop_pc();
      clear_current_irq();
      break;
    case 0x73 :								// jmp @a+dptr
      pc = (Word)(dptr() + sfr(ACC));
      break;

    case 0x03 :								// rr a
      data = sfr(ACC);
      set_acc((Byte)((data >> 1) | (data << 7)));
      break;
    case 0x13 :								// rrc a
      data = sfr(ACC);
      set_acc((Byte)((data >> 1) | (carry() << 7)));
      set_flag(PSW_CY, data & 1);
      break;
    case 0x23 :								// rl a
      data = sfr(ACC);
      set_acc((Byte)((data << 1) | (data >> 7)));
      break;
    case 0x33 :								// rlc a
      data = sfr(ACC);
      set_acc((Byte)((data << 1) | carry()));
      set_flag(PSW_CY, data & 0x80);
      break;
    case 0xc4 :								// swap a
      data = sfr(ACC);
      set_acc((Byte)((data << 4) | (data >> 4)));
      break;
    case 0xd4 :
      da_a();
      break;
    case 0xe4 :								// clr a
      set_acc(0);
      break;
    case 0xf4 :								// cpl a
      set_acc((Byte)~sfr(ACC));
      break;
    case 0x84 :
      div_ab();
      break;
    case 0xa4 :
      mul_ab();
      break;

    // ---- INC and DEC
    case 0x04 :
      set_acc((Byte)(sfr(ACC) + 1));
      break;
    case 0x05 :
      rwm = 1;
      address = fetch();
      iram_write(address, (Byte)(iram_read(address) + 1));
      rwm = 0;
      break;
    case 0x06 : case 0x07 :
      data = iram_iread(reg(i));
      iram_iwrite(reg(i), (Byte)(data + 1));
      break;
    case 0x08 : case 0x09 : case 0x0a : case 0x0b : case 0x0c : case 0x0d : case 0x0e : case 0x0f :
      reg(r)++;
      break;
    case 0x14 :
      set_acc((Byte)(sfr(ACC) - 1));
      break;
    case 0x15 :
      rwm = 1;
      address = fetch();
      iram_write(address, (Byte)(iram_read(address) - 1));
      rwm = 0;
      break;
    case 0x16 : case 0x17 :
      data = iram_iread(reg(i));
      iram_iwrite(reg(i), (Byte)(data - 1));
      break;
    case 0x18 : case 0x19 : case 0x1a : case 0x1b : case 0x1c : case 0x1d : case 0x1e : case 0x1f :
      reg(r)--;
      break;
    case 0xa3 :								// inc dptr
      if (++dpl() == 0)
        dph()++;
      break;

    // ---- Branches
    case 0x10 :								// jbc
      rwm = 1;
      data    = fetch();
      address = (signed char)fetch();
      if (bit_read(data)) {
        pc = (Word)(pc + address);
        bit_write(data, 0);
      }
      rwm = 0;
      break;
    case 0x20 :								// jb
      data    = fetch();
      address = (signed char)fetch();
      if (bit_read(data))
        pc = (Word)(pc + address);
      break;
    case 0x30 :								// jnb
      data    = fetch();
      address = (signed char)fetch();
      if (!bit_read(data))
        pc = (Word)(pc + address);
      break;
    case 0x40 :
      branch(carry() != 0);
      break;
    case 0x50 :
      branch(carry() == 0);
      break;
    case 0x60 :
      branch(sfr(ACC) == 0);
      break;
    case 0x70 :
      branch(sfr(ACC) != 0);
      break;
    case 0x80 :								// sjmp
      branch(true);
      break;
    case 0xb4 :								// cjne a,#
      compare(sfr(ACC), fetch());
      break;
    case 0xb5 :								// cjne a,data
      address  = fetch();
      address2 = (signed char)fetch();
      data     = iram_read(address);
      if (sfr(ACC) != data)
        pc = (Word)(pc + address2);
      set_flag(PSW_CY, sfr(ACC) < data);
      break;
    case 0xb6 : case 0xb7 :					// cjne @ri,#
      data     = fetch();
      address2 = (signed char)fetch();
      address  = iram_iread(reg(i));
      if (address != data)
        pc = (Word)(pc + address2);
      set_flag(PSW_CY, address < data);
      break;
    case 0xb8 : case 0xb9 : case 0xba : case 0xbb : case 0xbc : case 0xbd : case 0xbe : case 0xbf :
      data = fetch();
      compare(reg(r), data);
      break;
    case 0xd5 :								// djnz data
      rwm = 1;
      address  = fetch();
      address2 = (signed char)fetch();
      iram_write(address, (Byte)(iram_read(address) - 1));
      if (iram_read(address))
        pc = (Word)(pc + address2);
      rwm = 0;
      break;
    case 0xd8 : case 0xd9 : case 0xda : case 0xdb : case 0xdc : case 0xdd : case 0xde : case 0xdf :
      branch(--reg(r) != 0);
      break;

    // ---- ADD and ADDC
    case 0x24 :
      add(fetch(), 0);
      break;
    case 0x25 :
      add(iram_read(fetch()), 0);
      break;
    case 0x26 : case 0x27 :
      add(iram_iread(reg(i)), 0);
      break;
    case 0x28 : case 0x29 : case 0x2a : case 0x2b : case 0x2c : case 0x2d : case 0x2e : case 0x2f :
      add(reg(r), 0);
      break;
    case 0x34 :
      add(fetch(), carry());
      break;
    case 0x35 :
      data = iram_read(fetch());
      add(data, carry());
      break;
    case 0x36 : case 0x37 :
      add(iram_iread(reg(i)), carry());
      break;
    case 0x38 : case 0x39 : case 0x3a : case 0x3b : case 0x3c : case 0x3d : case 0x3e : case 0x3f :
      add(reg(r), carry());
      break;
    case 0x94 :
      subb(fetch());
      break;
    case 0x95 :
      subb(iram_read(fetch()));
      break;
    case 0x96 : case 0x97 :
      subb(iram_iread(reg(i)));
      break;
    case 0x98 : case 0x99 : case 0x9a : case 0x9b : case 0x9c : case 0x9d : case 0x9e : case 0x9f :
      subb(reg(r));
      break;

    // ---- ORL
    case 0x42 :								// data,a
      rwm = 1;
      address = fetch();
      iram_write(address, (Byte)(sfr(ACC) | iram_read(address)));
      rwm = 0;
      break;
    case 0x43 :								// data,#
      rwm = 1;
      address = fetch();
      data    = fetch();
      iram_write(address, (Byte)(data | iram_read(address)));
      rwm = 0;
      break;
    case 0x44 :
      data = fetch();
      set_acc((Byte)(sfr(ACC) | data));
      break;
    case 0x45 :
      data = iram_read(fetch());
      set_acc((Byte)(sfr(ACC) | data));
      break;
    case 0x46 : case 0x47 :
      data = iram_iread(reg(i));
      set_acc((Byte)(sfr(ACC) | data));
      break;
    case 0x48 : case 0x49 : case 0x4a : case 0x4b : case 0x4c : case 0x4d : case 0x4e : case 0x4f :
      set_acc((Byte)(sfr(ACC) | reg(r)));
      break;

    // ---- ANL
    case 0x52 :								// data,a
      rwm = 1;
      address = fetch();
      iram_write(address, (Byte)(sfr(ACC) & iram_read(address)));
      rwm = 0;
      break;
    case 0x53 :								// data,#
      rwm = 1;
      address = fetch();
      data    = fetch();
      iram_write(address, (Byte)(data & iram_read(address)));
      rwm = 0;
      break;
    case 0x54 :
      data = fetch();
      set_acc((Byte)(sfr(ACC) & data));
      break;
    case 0x55 :
      data = iram_read(fetch());
      set_acc((Byte)(sfr(ACC) & data));
      break;
    case 0x56 : case 0x57 :
      data = iram_iread(reg(i));
      set_acc((Byte)(sfr(ACC) & data));
      break;
    case 0x58 : case 0x59 : case 0x5a : case 0x5b : case 0x5c : case 0x5d : case 0x5e : case 0x5f :
      set_acc((Byte)(sfr(ACC) & reg(r)));
      break;

    // ---- XRL
    case 0x62 :								// data,a
      rwm = 1;
      address = fetch();
      iram_write(address, (Byte)(sfr(ACC) ^ iram_read(address)));
      rwm = 0;
      break;
    case 0x63 :								// data,#
      rwm = 1;
      address = fetch();
      data    = fetch();
      iram_write(address, (Byte)(data ^ iram_read(address)));
      rwm = 0;
      break;
    case 0x64 :
      data = fetch();
      set_acc((Byte)(sfr(ACC) ^ data));
      break;
    case 0x65 :
      data = iram_read(fetch());
      set_acc((Byte)(sfr(ACC) ^ data));
      break;
    case 0x66 : case 0x67 :
      data = iram_iread(reg(i));
      set_acc((Byte)(sfr(ACC) ^ data));
      break;
    case 0x68 : case 0x69 : case 0x6a : case 0x6b : case 0x6c : case 0x6d : case 0x6e : case 0x6f :
      set_acc((Byte)(sfr(ACC) ^ reg(r)));
      break;

    // ---- Bits
    case 0x72 :								// orl c,bit
      data = bit_read(fetch());
      set_flag(PSW_CY, carry() | data);
      break;
    case 0x82 :								// anl c,bit
      data = bit_read(fetch());
      set_flag(PSW_CY, carry() & data);
      break;
    case 0xa0 :								// orl c,/bit
      data = bit_read(fetch());
      set_flag(PSW_CY, carry() || !data);
      break;
    case 0xb0 :								// anl c,/bit
      data = bit_read(fetch());
      set_flag(PSW_CY, carry() && !data);
      break;
    case 0x92 :								// mov bit,c
      rwm = 1;
      bit_write(fetch(), (Byte)carry());
      rwm = 0;
      break;
    case 0xa2 :								// mov c,bit
      data = bit_read(fetch());
      set_flag(PSW_CY, data);
      break;
    case 0xb2 :								// cpl bit
      rwm = 1;
      data = fetch();
      bit_write(data, (Byte)~bit_read(data));
      rwm = 0;
      break;
    case 0xb3 :
      set_flag(PSW_CY, !carry());
      break;
    case 0xc2 :								// clr bit
      rwm = 1;
      bit_write(fetch(), 0);
      rwm = 0;
      break;
    case 0xc3 :
      set_flag(PSW_CY, false);
      break;
    case 0xd2 :								// setb bit
      rwm = 1;
      bit_write(fetch(), 1);
      rwm = 0;
      break;
    case 0xd3 :
      set_flag(PSW_CY, true);
      break;

    // ---- MOV
    case 0x74 :
      set_acc(fetch());
      break;
    case 0x75 :								// mov data,#
      address = fetch();
      iram_write(address, fetch());
      break;
    case 0x76 : case 0x77 :
      data = fetch();
      iram_iwrite(reg(i), data);
      break;
    case 0x78 : case 0x79 : case 0x7a : case 0x7b : case 0x7c : case 0x7d : case 0x7e : case 0x7f :
      data = fetch();
      reg(r) = data;
      break;
    case 0x85 :								// mov data,data: the source comes first
      address  = fetch();
      address2 = fetch();
      iram_write(address2, iram_read(address));
      break;
    case 0x86 : case 0x87 :
      address = fetch();
      iram_write(address, iram_iread(reg(i)));
      break;
    case 0x88 : case 0x89 : case 0x8a : case 0x8b : case 0x8c : case 0x8d : case 0x8e : case 0x8f :
      address = fetch();
      iram_write(address, reg(r));
      break;
    case 0x90 :								// mov dptr,#
      data    = fetch();
      address = fetch();
      dph() = data;
      dpl() = (Byte)address;
      break;
    case 0xa6 : case 0xa7 :
      data = iram_read(fetch());
      iram_iwrite(reg(i), data);
      break;
    case 0xa8 : case 0xa9 : case 0xaa : case 0xab : case 0xac : case 0xad : case 0xae : case 0xaf :
      data = iram_read(fetch());
      reg(r) = data;
      break;
    case 0xe5 :
      set_acc(iram_read(fetch()));
      break;
    case 0xe6 : case 0xe7 :
      set_acc(iram_iread(reg(i)));
      break;
    case 0xe8 : case 0xe9 : case 0xea : case 0xeb : case 0xec : case 0xed : case 0xee : case 0xef :
      set_acc(reg(r));
      break;
    case 0xf5 :
      iram_write(fetch(), sfr(ACC));
      break;
    case 0xf6 : case 0xf7 :
      iram_iwrite(reg(i), sfr(ACC));
      break;
    case 0xf8 : case 0xf9 : case 0xfa : case 0xfb : case 0xfc : case 0xfd : case 0xfe : case 0xff :
      reg(r) = sfr(ACC);
      break;

    case 0x83 :								// movc a,@a+pc
      set_acc(read_code(sfr(ACC) + pc));
      break;
    case 0x93 :								// movc a,@a+dptr
      set_acc(read_code(dptr() + sfr(ACC)));
      break;
    case 0xe0 :
      set_acc(read_data(external_address(dptr(), 0xffff)));
      break;
    case 0xe2 : case 0xe3 :
      set_acc(read_data(external_address(reg(i), 0xff)));
      break;
    case 0xf0 :
      write_data(external_address(dptr(), 0xffff), sfr(ACC));
      break;
    case 0xf2 : case 0xf3 :
      write_data(external_address(reg(i), 0xff), sfr(ACC));
      break;

    // ---- Stack and exchange
    case 0xc0 :								// push
      address  = fetch();
      address2 = ++sfr(SP);
      iram_iwrite(address2, iram_read(address));
      break;
    case 0xd0 :								// pop
      address = fetch();
      iram_write(address, iram_iread(sfr(SP)));
      sfr(SP)--;
      break;
    case 0xc5 :								// xch a,data
      address = fetch();
      data    = iram_read(address);
      address2 = sfr(ACC);
      set_acc(data);
      iram_write(address, (Byte)address2);
      break;
    case 0xc6 : case 0xc7 :
      data     = iram_iread(reg(i));
      address2 = sfr(ACC);
      set_acc(data);
      iram_iwrite(reg(i), (Byte)address2);	// 5b8f50, iram_write
      break;
    case 0xc8 : case 0xc9 : case 0xca : case 0xcb : case 0xcc : case 0xcd : case 0xce : case 0xcf :
      data = sfr(ACC);
      set_acc(reg(r));
      reg(r) = data;
      break;
    case 0xd6 : case 0xd7 :					// xchd
      data     = iram_iread(reg(i));
      address2 = sfr(ACC);
      set_acc((Byte)((address2 & 0xf0) | (data & 0x0f)));
      iram_iwrite(reg(i), (Byte)((data & 0xf0) | (address2 & 0x0f)));	// 5b8ffc, iram_write
      break;

    case 0xa5 :								// not used
      break;
  }
}
// 5b91c4
//---------------------------------------------------------------------------
//  Interrupts
//---------------------------------------------------------------------------

void mcs51::clear_current_irq(void)
{
  if (cur_irq_prio >= 0)
    irq_active &= (Byte)~(1 << cur_irq_prio);
  if (irq_active & 4)
    cur_irq_prio = 2;
  else if (irq_active & 2)
    cur_irq_prio = 1;
  else if (irq_active & 1)
    cur_irq_prio = 0;
  else
    cur_irq_prio = -1;
}
// 5b652c, level 3 cannot be interrupted

void mcs51::check_irqs(void)
{
  Byte ints, mask;
  int  vector   = 0;
  int  priority = -1;

  ints = 0;
  if (sfr_bit(TCON, TCON_IE0))
    ints |= 0x01;
  if (sfr_bit(TCON, TCON_TF0))
    ints |= 0x02;
  if (sfr_bit(TCON, TCON_IE1))
    ints |= 0x04;
  if (sfr_bit(TCON, TCON_TF1))
    ints |= 0x08;
  if (sfr_bit(SCON, SCON_RI | SCON_TI))
    ints |= 0x10;
  if ((features & MCS51_I8052) && sfr_bit(T2CON, T2CON_TF2 | T2CON_EXF2))
    ints |= 0x20;
  if ((features & (MCS51_CMOS | MCS51_I80C52 | MCS51_DS80C320)) && sfr_bit(SCON1, SCON_RI | SCON_TI))
    ints |= 0x40;

  mask  = sfr_bit(IE, IE_A) ? sfr(IE) : (Byte)0;
  ints &= mask;
  if (ints == 0)
    return;

  if (features & MCS51_CMOS) {				// wake up
    sfr(PCON) &= (Byte)~PCON_IDL;
    if ((ints & 1) && sfr_bit(TCON, TCON_IE0 | TCON_IE1))
      sfr(PCON) &= (Byte)~PCON_PD;
  }

  for (int i = 0; i < num_interrupts; i++) {
    if ((ints & (1 << i)) && irq_prio[i] > priority) {
      vector   = (i << 3) | 3;
      priority = irq_prio[i];
    }
  }
  if (irq_active && priority <= cur_irq_prio)
    return;

  // Leave a "jb int0,$" that waits for the interrupt
  if (read_code(pc) == 0x20 && read_code(pc + 1) == 0xb2 && read_code(pc + 2) == 0xfd)
    pc += 3;

  push_pc();
  pc = (Word)vector;
  inst_cycles += 2;
  cur_irq_prio = priority;
  irq_active  |= (Byte)(1 << priority);

  switch (vector) {
    case V_IE0 :
      if (sfr_bit(TCON, TCON_IT0))
        sfr(TCON) &= (Byte)~TCON_IE0;
      break;
    case V_TF0 :
      sfr(TCON) &= (Byte)~TCON_TF0;
      break;
    case V_IE1 :
      if (sfr_bit(TCON, TCON_IT1))
        sfr(TCON) &= (Byte)~TCON_IE1;
      break;
    case V_TF1 :
      sfr(TCON) &= (Byte)~TCON_TF1;
      break;
  }											// the others are cleared by the program
}
// 5b9c40

void mcs51::burn_cycles(int cycles)
{
  update_timers(cycles);
  update_serial(cycles);
  check_irqs();
}
// 5b9ea4

void mcs51::set_irq_line(int line, int state)
{
  unsigned int new_state = (last_line_state & ~(1 << line)) | ((state != 0) << line);
  unsigned int rising    = ~last_line_state & new_state;

  switch (line) {
    case MCS51_INT0_LINE :
      if (state) {
        if (!sfr_bit(TCON, TCON_IT0) || (rising & (1 << line)))
          sfr(TCON) |= TCON_IE0;
      }
      else if (!sfr_bit(TCON, TCON_IT0))
        sfr(TCON) &= (Byte)~TCON_IE0;
      break;
    case MCS51_INT1_LINE :
      if (state) {
        if (!sfr_bit(TCON, TCON_IT1) || (rising & (1 << line)))
          sfr(TCON) |= TCON_IE1;
      }
      else if (!sfr_bit(TCON, TCON_IT1))
        sfr(TCON) &= (Byte)~TCON_IE1;
      break;
    case MCS51_RX_LINE :
      if (state)
        serial_receive();
      break;
    case MCS51_T0_LINE :
      if ((rising & (1 << line)) && sfr_bit(TCON, TCON_TR0))
        t0_cnt++;
      break;
    case MCS51_T1_LINE :
      if ((rising & (1 << line)) && sfr_bit(TCON, TCON_TR1))
        t1_cnt++;
      break;
    case MCS51_T2_LINE :					// v20.1 checks the enable bit of timer 1
      if ((features & MCS51_I8052) && (rising & (1 << line)) && sfr_bit(TCON, TCON_TR1))
        t2_cnt++;
      break;
    case MCS51_T2EX_LINE :
      if ((features & MCS51_I8052) && (rising & (1 << line))) {
        sfr(T2CON) |= T2CON_EXF2;
        t2ex_cnt++;
      }
      break;
  }
  last_line_state = new_state;
}
// 5b9ec8

// Executes one instruction or interrupt and returns its machine cycles

int mcs51::step(void)
{
  icount      = 0;
  inst_cycles = 0;
  check_irqs();

  if (features & MCS51_CMOS) {
    if (sfr_bit(PCON, PCON_PD)) {
      icount = 0;
      return 0;
    }
    if (sfr_bit(PCON, PCON_IDL)) {
      do {
        icount--;
        burn_cycles(1);
      } while (icount > 0);
      return -icount;
    }
  }

  ppc = pc;
  Byte op = fetch();
  inst_cycles = cycle_table[op];			// the time for an interrupt is lost
  execute_op(op);
  icount -= inst_cycles;
  if ((features & MCS51_CMOS) && sfr_bit(PCON, PCON_PD))
    return -icount;
  burn_cycles(inst_cycles);
  if ((features & MCS51_CMOS) && (sfr(PCON) & (PCON_PD | PCON_IDL)) == PCON_IDL)
    return -icount;
  return inst_cycles;
}
// 5ba0b8

void mcs51::reset(void)
{
  last_line_state = 0;
  t0_cnt = t1_cnt = t2_cnt = t2ex_cnt = 0;
  irq_active   = 0;
  cur_irq_prio = -1;

  pc = 0;
  sfr(SP)  = 7;
  sfr(PSW) = 0;
  set_acc(0);
  dph()    = 0;
  dpl()    = 0;
  sfr(B)   = 0;
  sfr(IP)  = 0;
  update_irq_prio(0, 0);
  sfr(IE)   = 0;
  sfr(SCON) = 0;
  sfr(TCON) = 0;
  sfr(TMOD) = 0;
  sfr(PCON) = 0;
  sfr(TH1)  = 0;
  sfr(TH0)  = 0;
  sfr(TL1)  = 0;
  sfr(TL0)  = 0;
  iram_write(P3, 0xff);
  iram_write(P2, 0xff);
  iram_write(P1, 0xff);
  iram_write(P0, 0xff);

  if (features & MCS51_I8052) {
    sfr(T2CON)  = 0;
    sfr(RCAP2L) = 0;
    sfr(RCAP2H) = 0;
    sfr(TL2)    = 0;
    sfr(TH2)    = 0;
    dps         = 0xa2;						// always 0
  }
  if (features & MCS51_I80C52) {
    sfr(IPH) = 0;
    update_irq_prio(0, 0);
    sfr(SADDR) = 0;
    sfr(SADEN) = 0;
  }
  if (features & (MCS51_CMOS | MCS51_I80C52 | MCS51_DS80C320)) {
    sfr(SCON1) = 0;
    sfr(T2CON) = 0;
    sfr(T2MOD) = 0;
    sfr(EIE)   = 0;
    sfr(EIP)   = 0;
    sfr(EXIF)  = 0;
    sfr(DPS)   = 0;
    dps          = DPS;
    timed_access = 0;
  }
}
// 5ba4b4
//---------------------------------------------------------------------------
//  Special function registers
//---------------------------------------------------------------------------

void mcs51::sfr_write(int address, Byte value)
{
  switch (address) {
    case P0 :
      write_port(MCS51_PORT_P0, value);
      break;
    case P1 :
      write_port(MCS51_PORT_P1, value);
      break;
    case P2 :
      write_port(MCS51_PORT_P2, value);
      break;
    case P3 :
      write_port(MCS51_PORT_P3, value);
      break;
    case SBUF :
      transmit(value);
      break;
    case PSW :
    case ACC :
      recalc_parity |= 1;
      break;
    case IP :
      update_irq_prio(value, 0);
      break;
    case SP :   case DPL :  case DPH :  case PCON : case TCON :
    case TMOD : case TL0 :  case TL1 :  case TH0 :  case TH1 :
    case SCON : case IE :   case B :
      break;
    default :
      DataWindow->AddMessage(0xb0, "attemping to write to an invalid/non-implemented SFR address: %x at 0x%04x, data=%x\n",
                      address, pc, value);
      return;
  }
  sfr(address) = value;
}
// 5ba1e0

Byte mcs51::sfr_read(int address)
{
  switch (address) {
    case P0 :
    case P1 :
    case P2 :
    case P3 :
      if (rwm)
        return sfr(address);
      return (Byte)(read_port(MCS51_PORT_P0 + ((address - P0) >> 4)) & sfr(address));
    case SP :   case DPL :  case DPH :  case PCON : case TCON :
    case TMOD : case TL0 :  case TL1 :  case TH0 :  case TH1 :
    case SCON : case SBUF : case IE :   case IP :
    case PSW :  case ACC :  case B :
      return sfr(address);
  }
  DataWindow->AddMessage(0xb0, "attemping to read an invalid/non-implemented SFR address: %x at 0x%04x\n",
                  address, pc);
  return 0xff;
}
// 5ba304

void i8052::sfr_write(int address, Byte value)
{
  switch (address) {
    case DPL1 :   case DPH1 :
    case T2CON :
    case RCAP2L : case RCAP2H : case TL2 : case TH2 :
      sfr(address) = value;
      break;
    default :
      i8051::sfr_write(address, value);
  }
}
// 5ba708

Byte i8052::sfr_read(int address)
{
  switch (address) {
    case DPL1 :   case DPH1 :
    case T2CON :
    case RCAP2L : case RCAP2H : case TL2 : case TH2 :
      return sfr(address);
  }
  return i8051::sfr_read(address);
}
// 5ba738

void i80c52::sfr_write(int address, Byte value)
{
  switch (address) {
    case IP :
      update_irq_prio(value, sfr(IPH));
      break;								// v20.1 does not store these two
    case IPH :
      update_irq_prio(sfr(IP), value);
      break;
    case SADDR :
    case SADEN :
      break;
    default :
      i8052::sfr_write(address, value);
      return;
  }
  sfr(address) = value;
}
// 5ba7ac

Byte i80c52::sfr_read(int address)
{
  switch (address) {
    case IPH :
    case SADDR :
    case SADEN :
      return sfr(address);
  }
  return i8052::sfr_read(address);
}
// 5ba7fc

void ds80c320::sfr_write(int address, Byte value)
{
  switch (address) {
    case DPS :
      sfr(DPS) = (Byte)(value & 1);
      break;
    case SBUF1 :							// uses the first port
      transmit(value);
      break;
    case CKCON :
    case T2MOD :
    case WDCON :
      sfr(address) = value;
      break;
    case IPH :
      break;
    case TA :
      if (value == 0xaa && timed_access == 0)
        timed_access = 1;
      else if (value == 0x55 && timed_access == 1)
        timed_access = 2;
      else
        timed_access = 0;
      break;
    default :
      i80c52::sfr_write(address, value);
  }
}
// 5ba8d4

Byte ds80c320::sfr_read(int address)
{
  switch (address) {
    case DPS :
      return (Byte)(sfr(DPS) & 1);
    case CKCON :
    case T2MOD :
    case WDCON :
      return sfr(address);
    case IPH :
      return 0xff;
  }
  return i80c52::sfr_read(address);
}
// 5ba968
