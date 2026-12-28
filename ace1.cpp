//---------------------------------------------------------------------------
//	ace1.cpp
//
//	ACE System 1
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "ace1.h"
#include "Diag.h"
#include "shared.h"

#define IRQ_CYCLES    80000
#define NMI_CYCLES    3072

static const reel_profile ace1_profile = {				// a475dc
  { 350000, 350000, 350000 }, 5, 1,
  { { 3, { 0.2f, -0.35f, 0.0f, 0.0f, 0.0f }, { 50, 30, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

__fastcall TACE_SYS1::TACE_SYS1(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = ACE_SYSTEM1;
  has_debugger = ACE_SYSTEM1;
  SetProcess(&board, NULL);
  board.clock = 4000000;
  board.gi.AY8910_set_clock(board.clock, 1000000);
  board.reel.parent = this;
  board.reel.set_profile(&ace1_profile);
  board.reel.parent = this;
  board.channel = 0;
  SetCoinTimes(0, 100, 5, 0);
  board.serial.set_bit_time(board.clock / 1200);
  board.serial.set_parity(false);
  board.pak.set_clock(board.clock);
}
// 409074
//---------------------------------------------------------------------------

void ACE_SYS1::hard_reset(Byte)
{
  refresh = 0;
  irq = false;
  nmi = false;
  nmicnt = 0;
  irqcnt = 0;
  old_meters = 0;
  old_triacs = 0;
  next_lamps = 0;
  next_digit = 0;
  has_lamps = 0;
  has_digit = 0;
  Z80_Reset();
  gi.AY8910_reset(1);
  display.reset(0);
  bfm_display.reset(10000);
  serial.reset();
  ppi24.reset();
  ppi25.reset();
  ppi37.reset();
  meter.reset();
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  strobe_time = 0;
  serial_time = 0;
  serial_line = 0x80;
}
// 4092d4
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::hard_reset(void)
{
  board.hard_reset(1);
}
// 4093e4
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, 0x800, NULL, 0, "ram");
}
// 4093fc
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::InitReels(bool)
{
  SetReels(&board.reel, 8, 0, 0);
}
// 409468
//---------------------------------------------------------------------------

int __fastcall TACE_SYS1::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, 0x8000, 0, 0);
  return board.rom_size;
}
// 409480
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::load_ram(void)
{
  LoadRAM("ram", board.ram, 0x800, NULL, 0, true);
}
// 4094ac
//---------------------------------------------------------------------------

int ACE_SYS1::execute(void)
{
  int time, ch, i;
  int *regs;

  if ( ++refresh >= 1000 ) {
    refresh = 0;
    update_count++;
    if ( meter.update() )
      system->do_meter();
    if ( update_count >= 2 )
      update_count = 0;
  }
  if ( irqcnt >= IRQ_CYCLES ) {
    irq = true;
    irqcnt -= IRQ_CYCLES;
  }
  if ( nmicnt >= NMI_CYCLES ) {
    nmi = true;
    nmicnt -= NMI_CYCLES;
  }

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();

  nmicnt += time;
  irqcnt += time;
  reel_timer -= time;
  if ( bfm_display.update(time) )
    system->do_display();
  if ( serial.tx_timer > 0 || serial.rx_timer > 0 ) {
    ch = serial.update(time);
    if ( ch != -1 )
      pak.receive(ch, debugr::cycles);
  }
  if ( reel_timer <= 0 ) {
    reel_timer += 5000;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.B.l;
    regs[3] = R.AF.B.h;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.IX.W.l;
    regs[8] = R.IY.W.l;
    regs[9] = R.SP.W.l;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 4094c8
//---------------------------------------------------------------------------

byte __fastcall ACE_SYS1::Z80_In(word)
{
  irq = false;
  return 0xff;
}
// 40987c
//---------------------------------------------------------------------------

void __fastcall ACE_SYS1::Z80_Out(word Port, byte Value)
{
  irq = false;
  sprintf(buffer, "IO write %x port %d @ %04x", Value, Port, R.PC.W.l);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 409888
//---------------------------------------------------------------------------

// Tabs of the reels in the lower half, optos in the upper one
Byte ACE_SYS1::read_reels(void)
{
  Byte tabs = 0;
  bool second;
  reel_t *ptr;

  if ( Sys1ReelType != 0 && Sys1ReelType != 2 )
    return (Byte)((ppi25.portb & 0x40) ? (int)reel.optos >> 3 : reel.optos);

  second = Sys1ReelType == 2 && (ppi25.porta & 0x20);
  ptr = &reel.reel[second ? 4 : 0];
  for ( int i = 0; i < 4; i++, ptr++ ) {
    if ( ptr->pos % 10 == 0 )
      tabs |= 0x10;
    tabs >>= 1;
  }
  if ( second )
    return (Byte)(tabs | (reel.optos & 0xf0));
  return (Byte)(tabs | (reel.optos << 4));
}
//---------------------------------------------------------------------------

byte __fastcall ACE_SYS1::Z80_RDMEM(word A)
{
  Byte value = 0xff;

  if ( A < 0x8000 )
    value = memory[A];
  else if ( A < 0xa000 )
    value = ram[A & 0x7ff];
  else if ( A < 0xc000 ) {
    if ( !(A & 0x40) ) {
      ppi24.portc_in = 0xb0;
      if ( strobe == 10 )
        ppi24.portc_in |= 0x40;
      value = ppi24.read(A);
    }
    else if ( !(A & 0x20) )
      value = ppi25.read(A);
    else if ( !(A & 0x10) ) {
      switch ( A & 3 ) {
        case 0 :
          ppi37.porta_in = (Byte)~(matrix[0] ^ 0x80);
          break;
        case 1 :
          if ( strobe > 0 && strobe < 7 )
            ppi37.portb_in = (Byte)~matrix[strobe];
          else
            ppi37.portb_in = 0xff;
          if ( reel.reel[3].type == 3 )
            ppi37.portb_in = (Byte)((ppi37.portb_in & 0x7f) | ((~reel.optos & 8) << 4));
          break;
        case 2 :
          ppi37.portc_in = read_reels();
          break;
        case 3 :
          if ( errors )
            state = 4;
          break;
      }
      value = ppi37.read(A);
    }
    else if ( !(A & 0x200) ) {
      gi.porta_in = ~DIP1;
      gi.portb_in = ~DIP2;
      value = gi.AY8910Read();
    }
  }
  else if ( A >= 0xe000 ) {
    nmicnt = 0;
    nmi = false;
  }
  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  Z80_Cycles++;
  return value;
}
// 4098c8
//---------------------------------------------------------------------------

// Lamps and reels of the boards with an extender
void ACE_SYS1::write_extender(void)
{
  Byte portb = ppi25.portb;
  Byte portc = ppi25.portc;
  Byte clocks = (Byte)(ppi25.portc_changed & portc & 0x0f);
  Byte line, base;

  switch ( Sys1ReelType ) {
    case 0 :
      if ( (ppi25.portb_changed & 0x0a) && (~portb & 0x0a) ) {
        line = (Byte)((portc & 0x70) >> 4);
        if ( !(portb & 2) )
          if ( lamp.write_pwm((Word)(0x57 - line), portc & 0x80, 0, 0) )
            system->do_lamp();
        if ( !(portb & 8) )
          if ( lamp.write_pwm((Word)(0x5f - line), portc & 0x80, 0, 0) )
            system->do_lamp();
      }
      if ( clocks )
        if ( reel.step((Byte)((portc & 0xf0) | clocks), 0) )
          system->do_reel();
      break;
    case 1 :
      if ( !(clocks & 8) )
        break;
      if ( (portc & 1) && (portc & 7) != 1 ) {
        if ( reel.write_swapped((Byte)(~portc >> 4), (Byte)(((portb & 0x40) ? 6 : 3) - ((portc & 7) >> 1))) )
          system->do_reel();
        break;
      }
      line = (Byte)((~portc & 0x70) >> 4);
      base = (Byte)((portb & 0x40) ? 0x0c : 0);
      switch ( portc & 0x0f ) {
        case 0x09 :
          break;
        case 0x0a :
          if ( lamp.write_lines(line, base + 0x58, 4) )
            system->do_lamp();
          break;
        case 0x0c :
          if ( lamp.write_lines(line, base + 0x54, 4) )
            system->do_lamp();
          break;
        case 0x0e :
          if ( lamp.write_lines(line, base + 0x50, 4) )
            system->do_lamp();
          break;
        default :
          sprintf(buffer, "Lamp Ex %x ext %02x off %d @ %04x", portc & 0x0f, line, base, R.PC.W.l);
          DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    case 2 :
      if ( clocks )
        if ( reel.step((Byte)((portc & 0xf0) | clocks), (Byte)((ppi25.porta & 0x20) ? 4 : 0)) )
          system->do_reel();
      break;
  }
}
//---------------------------------------------------------------------------

void ACE_SYS1::write_outputs(Word address, Byte value)
{
  Byte portb;

  ppi25.write(address, value);
  if ( ppi25.porta != old_triacs ) {
    old_triacs = ppi25.porta;
    triac.write((Word)(old_triacs & 0x7f), true);
    if ( lamp.write_lines(old_triacs, 0x60, 8) )
      system->do_lamp();
  }
  portb = ppi25.portb;
  if ( ppi25.portb_changed & 0x22 ) {
    if ( display.write_all((Byte)(~portb & 0x20), (Byte)(~portb & 2), (Byte)(~portb & 8), debugr::cycles) )
      system->do_display();
    if ( bfm_display.write_all(~portb & 0x20, ~portb & 2, portb & 8) )
      system->do_display();
  }
  if ( ppi25.portb_changed & 0xf5 ) {
    old_meters = (Byte)((portb & 5) | ((portb & 0x10) >> 3) | ((portb & 0xe0) >> 2));
    meter.write(old_meters);
  }
  write_extender();
}
//---------------------------------------------------------------------------

void ACE_SYS1::write_display(Word address, Byte value)
{
  ppi24.write(address, value);
  if ( ppi24.portc_changed & 0x0f ) {
    strobe = ppi24.portc & 0x0f;
    if ( ppi24.portc & 1 )
      strobe_time = debugr::cycles;
    new_strobe = 1;
    if ( strobe != 0 && strobe < 11 ) {
      if ( has_digit )
        if ( seg7.write_digit((Byte)(next_digit & 0x7f), (Byte)(strobe - 1)) )
          system->do_led_display();
      if ( has_lamps )
        if ( lamp.strobe8[0].write(strobe - 1, next_lamps, debugr::cycles, true) )
          system->do_lamp();
      has_lamps = 0;
      has_digit = 0;
    }
    lamp.strobe8[0].select(strobe, debugr::cycles);
  }
  if ( ppi24.porta_updated ) {
    if ( strobe == 0 ) {
      next_digit = ppi24.porta;
      has_digit = 1;
    }
    else if ( new_strobe && strobe < 11 )
      if ( seg7.write_digit((Byte)(ppi24.porta & 0x7f), (Byte)(strobe - 1)) )
        system->do_led_display();
    new_strobe = 0;
  }
  if ( (ppi24.porta ^ serial_line) & 0x80 ) {
    serial_line = (Byte)(ppi24.porta & 0x80);
    serial_time = debugr::cycles;
    serial.write((Byte)(~serial_line & 0x80));
  }
  if ( ppi24.portb_updated ) {
    if ( strobe == 0 ) {
      next_lamps = ppi24.portb;
      has_lamps = 1;
    }
    else if ( strobe < 11 )
      if ( lamp.strobe8[0].write(strobe - 1, ppi24.portb, debugr::cycles, true) )
        system->do_lamp();
  }
}
//---------------------------------------------------------------------------

void __fastcall ACE_SYS1::Z80_WRMEM(word A, byte V)
{
  if ( A < 0x8000 ) {
    if ( errors )
      state = 4;
  }
  else if ( A < 0xa000 )
    ram[A & 0x7ff] = V;
  else if ( A < 0xc000 ) {
    if ( !(A & 0x20) )
      write_outputs(A, V);
    else if ( !(A & 0x40) )
      write_display(A, V);
    else if ( !(A & 0x200) )
      gi.AY8910Write(A & 1, V);
    else if ( !(A & 0x10) )
      ppi37.write(A, V);
  }
  else if ( A < 0xe000 ) {
    if ( errors )
      state = 4;
  }
  else
    nmicnt = 0;
  if ( write_list.count )
    check_write(A, V, 0);
  Z80_Cycles++;
}
// 409b34
//---------------------------------------------------------------------------

int __fastcall ACE_SYS1::Z80_Interrupt(void)
{
  if ( nmi ) {
    nmi = false;
    return Z80_NMI_INT;
  }
  if ( irq ) {
    if ( R.IFF1 )
      irq = false;
    return 0xff;
  }
  return Z80_IGNORE_INT;
}
// 40a280
//---------------------------------------------------------------------------

int __fastcall TACE_SYS1::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 40a2b8
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 40a2c8
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 40a2d4
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
  UpdateLedDisplays(&board.seg7);
}
// 40a2e0
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 40a300
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 40a30c
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
  UpdateDisplays(&board.bfm_display, 1);
}
// 40a318
//---------------------------------------------------------------------------

int ACE_SYS1::getpc(void)
{
  return R.PC.W.l;
}
// 40a348
//---------------------------------------------------------------------------

int ACE_SYS1::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
      return 0x8800;
    case 1 :
      return 0x8000;
    case 2 :
      return 0x800;
  }
  return 0;
}
// 40a350
//---------------------------------------------------------------------------

int ACE_SYS1::getmemory(unsigned int address, int, int)
{
  if ( address < 0x8000 )
    return memory[address];
  if ( address < 0x8800 )
    return ram[address - 0x8000];
  return -1;
}
// 40a374
//---------------------------------------------------------------------------

void ACE_SYS1::setmemory(int address, Byte value, int)
{
  if ( address >= 0x8000 && address < 0x8800 )
    ram[address - 0x8000] = value;
}
// 40a3a4
//---------------------------------------------------------------------------

int ACE_SYS1::disasm(int pc, char *buff, char **labels, int)
{
  if ( (unsigned int)pc >= 0x8000 )
    return 0;
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 40a3c4
//---------------------------------------------------------------------------

int ACE_SYS1::getstack(void)
{
  return R.SP.W.l;
}
// 40a3f0
//---------------------------------------------------------------------------

int ACE_SYS1::getstacktop(void)
{
  return 0x8800;
}
// 40a3f8
//---------------------------------------------------------------------------

void ACE_SYS1::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 40a400
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::ClearRAM(void)
{
  board.ClearRAM();
}
// 40a418
//---------------------------------------------------------------------------

void ACE_SYS1::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[64];

  if ( strlen(text) < 46 )
    strncat(text, "                                        ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %04X %04X",
          regs[3], regs[2], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9]);
  strcat(text, line);
}
// 40a430
//---------------------------------------------------------------------------

void __fastcall TACE_SYS1::SetState(char state)
{
  board.state = state;
}
// 40a49c
//---------------------------------------------------------------------------

char __fastcall TACE_SYS1::GetState(void)
{
  return board.state;
}
// 40a4a4
//---------------------------------------------------------------------------
