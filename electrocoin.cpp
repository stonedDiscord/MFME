//---------------------------------------------------------------------------
//	electrocoin.cpp
//
//	Electrocoin main board
//	Addresses in comments refer to MFME v20.1.
//
//	Output ports, all of them drive eight lamps each unless noted:
//	 00-03 reel, lamps on the upper four bits
//	 08    digit select, triacs on the upper four bits
//	 0a 0b commands for the sound board
//	 0c    digit select of the second bank on the lower bits
//	 0d 0f segments of the second and first bank
//	 10    meters
//	 18    watchdog
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "electrocoin.h"
#include "Diag.h"
#include "shared.h"

#define CLOCK           4000000
#define UPDATE_CYCLES   5000
#define HOPPER_CYCLES   2500
#define IRQ_CYCLES      0x2000
#define IRQ_VECTOR      0xe0
#define WATCHDOG_CYCLES 250000
#define SECURITY_TIME   2400
#define RAM_START       0x8000
#define SERIAL_START    0xa000

static const Byte digits[16] = { 0, 1, 2, 0, 3, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0 };	// a6a704
//---------------------------------------------------------------------------

__fastcall TElectrocoin::TElectrocoin(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                      TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL)
{
  board_type = ELECTROCOIN;
  has_debugger = ELECTROCOIN;
  has_debugger2 = ELECTROCOIN_SOUND;
  SetProcess(&board, &sound);
  board.clock = CLOCK;
  sound.clock = CLOCK;
  sound.system = this;
  sound.channel = 1;
  board.sound = &sound;
  board.reel.parent = this;
  board.parent = this;
  board.load_labels("main_annotation.txt");
  sound.load_labels("sound_annotation.txt");
  for ( int i = 0; i < 0x100; i++ )		// decimal point, g, f, e, d, c, b, a
    board.segment_map[i] = (Byte)((i & 0x88) | ((i & 0x01) << 6) | ((i & 0x02) << 4) | ((i & 0x04) << 2) |
                                  ((i & 0x10) >> 2) | ((i & 0x20) >> 4) | ((i & 0x40) >> 6));
  board.pak.OnTransmit = board.pak_transmit;
  board.pak.set_clock(board.clock);
  SetCoinTimes(-1, 100, 50, 0);
}
// 45d030
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::InitReels(bool)
{
  SetReels(&board.reel, 4, 0, 0);
}
// 45d30c
//---------------------------------------------------------------------------

bool __fastcall TElectrocoin::HasTwoProcessors(void)
{
  return sound.rom_size != 0;
}
// 45d324
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 45d334
//---------------------------------------------------------------------------

int __fastcall TElectrocoin::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, sizeof(board.memory), 0, 0);
  sound.rom_size = LoadROMs(ROMList2, sound.memory, false, sizeof(sound.memory), 0, 0);
  return sound.rom_size;
}
// 45d3a0
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 45d3f0
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::hard_reset(void)
{
  board.hard_reset(1);
  sound.hard_reset(1);
}
// 45d40c
//---------------------------------------------------------------------------

ECOIN::ECOIN() : hopper1(1, 100, 150), hopper2(2, 100, 150)
{
}
// 45d438
//---------------------------------------------------------------------------

void ECOIN::hard_reset(Byte)
{
  irq = false;
  nmi = false;
  inirq = false;
  innmi = false;
  pak.reset();
  hopper1.reset();
  hopper2.reset();
  meter.reset();
  serial.reset(sound->clock);
  irqcnt = 0;
  irq_phase = 0;
  watchdog = 0;
  old_meters = 0;
  old_triacs = 0;
  unk7c0661 = 0;
  replies = 0;
  memset(latch, 0, sizeof(latch));
  hopper_timer = 0;
  triac_delay = 0;
  meter_count = 0;
  security_state = 0;
  security = (Byte)(Character[0] ? Character[0] - 1 : 0);
  security_time = 0;
  sound->hard_reset(1);
  Z80_Reset();
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
}
// 45d53c
//---------------------------------------------------------------------------

void ECOIN::update_hoppers(void)
{
  hopper1.update();
  hopper2.update();
  if ( security_time ) {
    security_time--;
    if ( security_time == 0 ) {
      if ( security != Character[0] ) {
        Character[0] = security;
        sprintf(buffer, "Security Set");
        DataWindow->AddMessage(buffer, 0xb0);
      }
      security--;
    }
  }
  if ( ++meter_count >= 3 ) {
    meter_count = 0;
    if ( meter.update() )
      parent->do_meter();
  }
}
//---------------------------------------------------------------------------

// The security chip is addressed while DSR is set
void ECOIN::security_command(Byte data)
{
  sprintf(buffer, "<- Security Tx %x", data);
  DataWindow->AddMessage(buffer, 0xb0);
  switch ( data ) {
    case 0x3a :
    case 0x81 :
      serial.receive((Byte)rand());
      break;
    case 0xbe :
      serial.receive((Byte)(replies < 2 ? 0x3f : 0));
      if ( ++replies > 0x20 )
        replies = 0;
      break;
    case 0xe7 :
      serial.receive(1);
      replies = 0;
      break;
    default :
      if ( (data & 0xf0) == 0x10 ) {
        serial.receive(3);
        serial.receive(3);
      }
      else {
        sprintf(buffer, "<- Uart Tx %x ?? ", data);
        DataWindow->AddMessage(buffer, 0xb0);
      }
  }
}
//---------------------------------------------------------------------------

// The sequence 7e 01 7f asks for the next code. The program tries one after
// the other until the right one is found.
void ECOIN::security_sequence(Byte data)
{
  switch ( security_state ) {
    case 0 :
      if ( data == 0x7e )
        security_state = 1;
      break;
    case 1 :
      if ( data == 0x01 )
        security_state = 2;
      break;
    case 2 :
      if ( data == 0x7f ) {
        security_state = 0;
        security++;
        if ( security == 0 )
          security = 1;
        security_time = SECURITY_TIME;
        if ( security == 6 || security == 0x0f )
          security++;
        if ( security != Character[0] ) {
          sprintf(buffer, "<- Security %02x", security);
          DataWindow->AddMessage(buffer, 0xb0);
        }
        serial.receive(security);
      }
      break;
    default :
      security_state = 0;
  }
}
//---------------------------------------------------------------------------

int ECOIN::execute(void)
{
  int time;
  int *regs;

  if ( hopper_timer >= HOPPER_CYCLES ) {
    hopper_timer -= HOPPER_CYCLES;
    update_hoppers();
  }
  if ( reel_timer <= 0 ) {
    reel_timer += UPDATE_CYCLES;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( irqcnt >= IRQ_CYCLES ) {
    irq_phase = 1 - irq_phase;
    irq = true;
    irqcnt -= IRQ_CYCLES;
  }

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  hopper_timer += time;
  reel_timer -= time;
  if ( triac_delay > 0 ) {
    triac_delay -= time;
    if ( triac_delay <= 0 )
      if ( triac.write(old_triacs, true) ) {
        parent->do_triac();
        sprintf(buffer, "Triac %02x", old_triacs);
        DataWindow->AddMessage(buffer, 0xb0);
        lamp.write_lines((Word)(old_triacs << 4), 0x40, 8);
        parent->do_lamp();
      }
  }

  serial.tick(time);
  pak.tick(time);
  if ( serial.sent ) {
    serial.sent = false;
    if ( serial.get_status() & USART_DSR )
      security_command(serial.sent_data);
    else {
      security_sequence(serial.sent_data);
      pak.receive(serial.sent_data, debugr::cycles);
    }
  }

  if ( watchdog ) {
    watchdog -= time;
    if ( watchdog <= 0 )
      state = 5;
  }
  irqcnt += time;

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.W.l;
    regs[3] = R.IX.W.l;
    regs[8] = R.IY.W.l;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.SP.W.l;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 45d674
//---------------------------------------------------------------------------

void __fastcall ECOIN::pak_transmit(Byte data)
{
  if ( DatapakPort == 1 )
    serial.receive(data);
}
// 45db90
//---------------------------------------------------------------------------

void ECOIN::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[160];

  if ( strlen(text) < 45 )
    strncat(text, "                                             ", 45 - strlen(text));
  sprintf(line, "   %04x %04x %04x %04x %04X %04X %04X",
          regs[2], regs[4], regs[5], regs[6], regs[3], regs[8], regs[7]);
  strcat(text, line);
}
// 45dba4
//---------------------------------------------------------------------------

byte __fastcall ECOIN::Z80_In(word Port)
{
  int port = Port & 0xff;
  Byte value;

  switch ( port ) {
    case 0 :
    case 2 :
    case 3 :
      value = matrix[port];
      break;
    case 1 :
      value = (Byte)((matrix[1] & 0xf0) | ((reel.optos & 8) >> 2) | (reel.optos & 5) |
                     ((reel.optos & 2) << 2));
      break;
    case 4 :
      value = (Byte)((matrix[4] & 0xfc) | ((DIP1 & 0x80) >> 7) | ((DIP1 & 0x20) >> 4));
      break;
    case 5 :
      value = (Byte)((matrix[5] & 0xfc) | ((DIP1 & 0x08) >> 2) | ((DIP1 & 0x40) >> 6));
      break;
    case 6 :
      value = (Byte)((matrix[6] & 0xfc) | ((DIP1 & 0x04) >> 1) | ((DIP1 & 0x10) >> 4));
      break;
    case 7 :
      value = (Byte)((matrix[7] & 0xfc) | ((DIP1 & 0x01) << 1) | ((DIP1 & 0x02) >> 1));
      break;
    default :
      sprintf(buffer, "Read %02x from Port %02x @ %04x", 0xff, port, R.PC.W.l);
      DataWindow->AddMessage(buffer, 0xb0);
      value = 0xff;
  }
  if ( ECoinOpto1 != 0xff && ((ECoinOpto1 / 8) & 0xff) == (Port & 7) )
    value |= hopper1.opto((Byte)(ECoinOpto1 & 7), false);
  if ( ECoinOpto2 != 0xff && ((ECoinOpto2 / 8) & 0xff) == (Port & 7) )
    value |= hopper2.opto((Byte)(ECoinOpto2 & 7), false);
  return (byte)~value;
}
// 45dc08
//---------------------------------------------------------------------------

void __fastcall ECOIN::Z80_Out(word Port, byte Value)
{
  int port = Port & 0x1f;
  Byte changed = (Byte)(latch[port] ^ Value);
  Byte mask;
  bool show;

  switch ( port ) {
    case 0x00 :
    case 0x01 :
    case 0x02 :
    case 0x03 :
      if ( reel.write_nibble(Value, (Byte)port) )
        parent->do_reel();
      if ( changed & 0xf0 )
        if ( lamp.write_lines((Word)(Value & 0xf0), port * 8, 8) )
          parent->do_lamp();
      break;
    case 0x08 :
      digit = digits[Value & 0x0f];
      if ( digit ) {
        show = seg7.write16(segments1, (Byte)(digit - 1));
        if ( ECoinLED )
          show |= seg7.write16(segments2, (Byte)(digit + 3));
        if ( show )
          parent->do_led_display();
      }
      Value >>= 4;						// this is also what gets latched
      if ( Value != old_triacs ) {
        triac_delay = Value ? 1 : 1000;
        old_triacs = Value;
      }
      break;
    case 0x0a :
      sound->command[0] = Value;
      break;
    case 0x0b :
      sound->command[1] = Value;
      break;
    case 0x0c :
      if ( ECoinLED )
        mask = 0xcc;
      else {
        mask = 0xfc;
        digit = digits[Value & 3];
        if ( digit )
          if ( seg7.write16(segments2, (Byte)(digit + 3)) )
            parent->do_led_display();
      }
      if ( changed & mask )
        if ( lamp.write_lines((Word)(Value & mask), port * 8, 8) )
          parent->do_lamp();
      break;
    case 0x0d :
      segments2 = segment_map[Value];
      break;
    case 0x0f :
      segments1 = segment_map[Value];
      break;
    case 0x10 :
      if ( Value != old_meters ) {
        meter.write(Value);
        if ( lamp.write_lines(Value, port * 8, 8) )
          parent->do_lamp();
        old_meters = Value;
      }
      break;
    case 0x18 :
      watchdog = WATCHDOG_CYCLES;
      break;
    default :
      if ( port < 0x18 ) {
        if ( lamp.write_lines(Value, port * 8, 8) )
          parent->do_lamp();
        break;
      }
      sprintf(buffer, "Wrote %02x to Port %04x @ %04x", Value, Port, R.PC.W.l);
      DataWindow->AddMessage(buffer, 0xb0);
  }

  if ( (Port & 0xff) >= 0x20 ) {
    sprintf(buffer, "Write8 %02x to Port %04x @ %04x", Value, Port, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
    return;
  }
  latch[port] = Value;
  if ( ECoinMotor1 != 0xff && port == ((ECoinMotor1 / 8) & 0xff) )
    hopper1.enable((Byte)((1 << (ECoinMotor1 & 7)) & Value), 0);
  if ( ECoinMotor2 != 0xff && port == ((ECoinMotor2 / 8) & 0xff) )
    hopper2.enable((Byte)((1 << (ECoinMotor2 & 7)) & Value), 0);
}
// 45dde8
//---------------------------------------------------------------------------

byte __fastcall ECOIN::Z80_RDMEM(word A)
{
  byte value = 0;

  if ( A < RAM_START )
    value = memory[A];
  else if ( A < SERIAL_START )
    value = ram[A - RAM_START];
  else if ( A < SERIAL_START + 2 )
    value = serial.read((Byte)(A & 1));
  else {
    sprintf(buffer, "Read from ? %04x @ %04x", A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  return value;
}
// 45e1f8
//---------------------------------------------------------------------------

void __fastcall ECOIN::Z80_WRMEM(word A, byte V)
{
  if ( A < RAM_START ) {
    sprintf(buffer, "Write8 %02x to ? %04x @ %04x", V, A, R.PC.W.l);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  else if ( A < SERIAL_START )
    ram[A - RAM_START] = V;
  else if ( A < SERIAL_START + 2 ) {
    serial.write((Byte)(A & 1), V);
    if ( (serial.changed & 2) && !(serial.command & 2) )	// DTR
      serial.set_dsr();
  }
  if ( write_list.count )
    check_write(A, V, R.PC.W.l);
}
// 45e290
//---------------------------------------------------------------------------

void __fastcall ECOIN::Z80_Reti(void)
{
  inirq = false;
}
// 45e350
//---------------------------------------------------------------------------

void __fastcall ECOIN::Z80_Retn(void)
{
  innmi = false;
}
// 45e358
//---------------------------------------------------------------------------

int __fastcall ECOIN::Z80_Interrupt(void)
{
  int vector = Z80_IGNORE_INT;

  if ( nmi && !innmi )
    vector = Z80_NMI_INT;
  else if ( irq && R.IFF1 ) {
    vector = irq_phase ? IRQ_VECTOR + 4 : IRQ_VECTOR;
    irq = false;
    inirq = true;
  }
  nmi = false;
  return vector;
}
// 45e360
//---------------------------------------------------------------------------

int ECOIN::disasm(int pc, char *buff, char **labels, int)
{
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 45e3c8
//---------------------------------------------------------------------------

int __fastcall TElectrocoin::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 45e3e8
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 45e3f8
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 45e404
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 45e410
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 45e41c
//---------------------------------------------------------------------------

int ECOIN::getpc(void)
{
  return R.PC.W.l;
}
// 45e428
//---------------------------------------------------------------------------

int ECOIN::getstack(void)
{
  return R.SP.W.l;
}
// 45e430
//---------------------------------------------------------------------------

int ECOIN::getstacktop(void)
{
  return SERIAL_START;
}
// 45e438
//---------------------------------------------------------------------------

int ECOIN::memory_size(Byte space)
{
  if ( space < 2 )
    return 0x10000;
  if ( space == 2 )
    return sizeof(ram);
  return 0;
}
// 45e440
//---------------------------------------------------------------------------

int ECOIN::getmemory(unsigned int address, int space, int)
{
  bool in_ram = address >= RAM_START && address < SERIAL_START;

  switch ( (Byte)space ) {
    case 0 :
      if ( in_ram )
        return ram[address - RAM_START];
      // fall through
    case 1 :
      if ( address < sizeof(memory) )		// not checked in v20.1 for space 0
        return memory[address];
      break;
    case 2 :
      if ( in_ram )
        return ram[address - RAM_START];
      break;
  }
  return -1;
}
// 45e458
//---------------------------------------------------------------------------

void ECOIN::setmemory(int address, Byte value, int space)
{
  if ( (Byte)space == 0 ) {
    if ( (unsigned int)address < sizeof(ram) )	// v20.1 expects an offset here
      ram[address] = value;
  }
  else if ( (Byte)space == 1 ) {
    if ( (unsigned int)address < sizeof(memory) )	// not checked in v20.1
      memory[address] = value;
  }
}
// 45e4d0
//---------------------------------------------------------------------------

void ECOIN::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
  Character[0] = 0;
}
// 45e500
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::ClearRAM(void)
{
  board.ClearRAM();
}
// 45e520
//---------------------------------------------------------------------------

void __fastcall TElectrocoin::SetState(char state)
{
  board.state = state;
  sound.state = state;
}
// 45e538
//---------------------------------------------------------------------------

char __fastcall TElectrocoin::GetState(void)
{
  return board.state;
}
// 45e548
//---------------------------------------------------------------------------
