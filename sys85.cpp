//---------------------------------------------------------------------------
//	sys85.cpp
//
//	Bellfruit System 85
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "sys85.h"
#include "Diag.h"
#include "shared.h"

#define CLOCK			1000000
#define BAUD_CLOCK		307000
#define IRQ_TIME		1024
#define REEL_TIME		5000
#define RUN_TIME		10000		// watchdog
#define DISPLAY_PERIOD	10000

static const Word address_lines[16] = {					// ae6a6a
  0x800, 0x1000, 0x1, 0x4, 0x8, 0x20, 0x80, 0x200, 0x100, 0x40, 0x2, 0x10, 0x400, 0x2000, 0x4000, 0x8000
};

static const Byte data_lines[8] = { 0x02, 0x08, 0x20, 0x40, 0x10, 0x04, 0x01, 0x80 };	// ae6b30

static const reel_profile sys85_profile = {				// ae6a8c
  { 70000, 70000, 70000 }, 4, 2,
  { { 3, { 0.25f, -0.4f, 0.0f, 0.0f, 0.0f }, { 12, 8, 0, 0, 0 } },
    { 5, { 0.3f, -0.5f, 0.3f, -0.15f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};
//---------------------------------------------------------------------------

__fastcall TSYS85::TSYS85(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = BFM_SYS85;
  has_debugger = BFM_SYS85;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.acia.OnTransmit = board.transmit;
  board.acia.set_clock(board.clock, BAUD_CLOCK);
  board.keys.OnKeys = board.read_keys;
  board.gi.AY8910_set_clock(board.clock, 0);
  board.pak.set_clock(board.clock);
  board.reel.parent = this;
  board.reel.set_profile(&sys85_profile);
  SetCoinTimes(0, 100, 50, 0);
}
// 620eec
//---------------------------------------------------------------------------

int __fastcall TSYS85::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 62114c
//---------------------------------------------------------------------------

void __fastcall TSYS85::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 62115c
//---------------------------------------------------------------------------

void __fastcall TSYS85::InitReels(bool state)
{
  SetReels(&board.reel, 10, 6, 0);
  if ( state )
    do_autolamp();
}
// 6211c8
//---------------------------------------------------------------------------

int __fastcall TSYS85::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  Decode(board.memory, address_lines, 0, data_lines);
  return board.rom_size;
}
// 6211f4
//---------------------------------------------------------------------------

void __fastcall TSYS85::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 621238
//---------------------------------------------------------------------------

void SYS85::hard_reset(Byte)
{
  refresh = 0;
  reset();
  meter.reset();
  bfm_display.reset(DISPLAY_PERIOD);
  display.reset(0);
  keys.reset();
  gi.AY8910_reset(1);
  acia.reset(0);
  irq = false;
  output = 0;
  triacs_on = 0;
  run_timer = 0;
  inhibits = 0;
  irq_seen = 0;
  acia.set_cts(0);
  if ( lamp.reset(true) )
    system->do_lamp();
}
// 621254
//---------------------------------------------------------------------------

void __fastcall TSYS85::hard_reset(void)
{
  board.hard_reset(1);
}
// 62130c
//---------------------------------------------------------------------------

int SYS85::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 1000) == 0 )
    if ( meter.update() )
      system->do_meter();

  trace_ptr->pc = pc.w.l;
  time = step();
  if ( display.countdown > 0 ) {
    display.countdown -= time;
    if ( display.countdown <= 0 )
      if ( display.update(true) )
        system->do_display();
  }
  if ( bfm_display.update(time) )
    system->do_display();
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);
  irq_timer += time;
  reel_timer -= time;
  if ( acia.tx_bits || !acia.tx_empty )
    acia.tick(time);
  if ( pak.timer )
    pak.tick(time);

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = m09.d.b.h;
    regs[3] = m09.d.b.l;
    regs[4] = m09.x.w.l;
    regs[5] = m09.y.w.l;
    regs[6] = m09.u.w.l;
    regs[7] = m09.s.w.l;
    regs[8] = m09.cc;
  }
  if ( reel_timer <= 0 ) {
    reel_timer += REEL_TIME;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }
  if ( irq_timer >= IRQ_TIME ) {
    irq_timer -= IRQ_TIME;
    irq = true;
    irq_seen |= 1;
  }
  if ( run_timer > 0 ) {
    run_timer -= time;
    if ( run_timer <= 0 )
      state = 5;
  }
  if ( irq || (acia.status & ACIA_IRQ) )
    ENTER_INTERRUPT(M6809_IRQ);
  if ( firq ) {
    ENTER_INTERRUPT(M6809_FIRQ);
    firq = false;
  }
  check_execute(pc.w.l, 0);
  return time;
}
// 621324
//---------------------------------------------------------------------------

void __fastcall SYS85::transmit(Byte data)
{
  pak.receive(data, debugr::cycles);
}
// 62153c
//---------------------------------------------------------------------------

void SYS85::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[100];

  if ( strlen(text) < 50 )
    strncat(text, "                                           ", 50 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X %02x",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8]);
  strcat(text, line);
}
// 621550
//---------------------------------------------------------------------------

Byte SYS85::read_io(Word address)
{
  switch ( address ) {
    case 0x2600 :
      return (Byte)meter.state;
    case 0x2a00 :
    case 0x2a01 :
      return keys.read(address & 1, true);
    case 0x2e00 :
      if ( irq )
        return 1;
      return (Byte)((acia.status & ACIA_IRQ) ? 2 : 0);
    case 0x3402 :
      return acia.read(0);
    case 0x3403 :
      return acia.read(1);
  }
  sprintf(buffer, "Read @ %04x", address);
  DataWindow->AddMessage(buffer, 0xb0);
  if ( errors )
    state = 4;
  return 0;
}
//---------------------------------------------------------------------------

Byte __fastcall SYS85::read(int addr)
{
  Word address = (Word)addr;
  Byte value;

  if ( address < 0x2000 )
    value = ram[address];
  else if ( address < 0x4000 )
    value = read_io(address);
  else if ( address == 0x6000 && Sys85Irq )
    value = 0x5a;
  else
    value = memory[address];
  check_read(address, value, 0);
  return value;
}
// 6215b4
//---------------------------------------------------------------------------

void SYS85::write_reels(Byte value, Byte nbr)
{
  if ( reel.write_swapped2_high(value, nbr) )
    system->do_reel();
}
//---------------------------------------------------------------------------

void SYS85::write_triacs(void)
{
  triac.write((Word)(~gi.porta & 0x0f), true);
}
//---------------------------------------------------------------------------

// Two types of display are connected to the same lines
void SYS85::write_output(Byte value)
{
  if ( (output ^ value) & 0xa0 ) {
    if ( bfm_display.write_all(~value & 0x20, ~value & 0x80, value & 0x40) )
      system->do_display();
    if ( display.write_all((Byte)(value & 0x20), (Byte)(~value & 0x80), (Byte)(~value & 0x40), debugr::cycles) )
      system->do_display();
  }
  if ( (output ^ value) & 0x1f ) {
    inhibits = (Byte)(value & 0x1f);
    sprintf(buffer, "Inhibits %02x", inhibits);
    DataWindow->AddMessage(buffer, 0xb0);
    if ( lamp.write_lines(inhibits, 0x100, 5) )
      system->do_lamp();
  }
  output = value;
}
//---------------------------------------------------------------------------

void SYS85::write_io(Word address, Byte value)
{
  int i;

  switch ( address ) {
    case 0x2000 :
      write_reels(value, 2);
      return;
    case 0x2200 :
      write_reels(value, 0);
      return;
    case 0x2400 :
      write_output(value);
      return;
    case 0x2600 :
      if ( value )
        firq = true;
      meter.write(value);
      return;
    case 0x2800 :
      triacs_on = (Byte)(value & 1);
      if ( triacs_on )
        write_triacs();
      else
        triac.write(0, true);
      return;
    case 0x2a00 :
      keys.write(0, value);
      if ( lamp.write_history(keys.display_ram[keys.column], keys.column, 0) )
        system->do_lamp();
      return;
    case 0x2a01 :
      keys.write(1, value);
      if ( keys.column == 0x10 ) {
        for ( i = 0; i < 0x10; i++ )
          lamp.write_history(0, (Byte)i, 0);
        system->do_lamp();
      }
      return;
    case 0x3000 :
      gi.write_bus(value, 1, 1, 0);
      if ( gi.porta_changed && triacs_on )
        write_triacs();
      return;
    case 0x3200 :
      gi.write_bus(value, 1, 1, 1);
      return;
    case 0x3402 :
    case 0x3403 :
      acia.write(address & 1, value);
      return;
    case 0x3404 :
      write_reels(value, 4);
      return;
  }
  sprintf(buffer, "Write %02x @ %04x", value, address);
  DataWindow->AddMessage(buffer, 0xb0);
  if ( errors )
    state = 4;
}
//---------------------------------------------------------------------------

void __fastcall SYS85::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address < 0x2000 )
    ram[address] = value;
  else if ( address < 0x8000 )
    write_io(address, value);
  else {
    irq = false;
    run_timer = RUN_TIME;
  }
  check_write(address, value, 0);
}
// 6216e8
//---------------------------------------------------------------------------

Byte __fastcall SYS85::read_keys(Byte column)
{
  switch ( column ) {
    case 5 :
      return (Byte)reel.optos;
    case 6 :
      DataWindow->AddMessage(0xb0, "DIP2 %02x @ %04x", DIP2, pc.w.l);
      return (Byte)~DIP2;
    case 7 :
      DataWindow->AddMessage(0xb0, "DIP1 %02x @ %04x", DIP1, pc.w.l);
      return (Byte)~DIP1;
  }
  return (Byte)~matrix[column];
}
// 621ad8
//---------------------------------------------------------------------------

void __fastcall TSYS85::UpdateDisplay(void)
{
  UpdateDisplays(&board.bfm_display, 0);
  UpdateDisplays(&board.display, 1, 1);
}
// 621b68
//---------------------------------------------------------------------------

void __fastcall TSYS85::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 621b90
//---------------------------------------------------------------------------

void __fastcall TSYS85::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 621b9c
//---------------------------------------------------------------------------

void __fastcall TSYS85::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 621ba8
//---------------------------------------------------------------------------

void __fastcall TSYS85::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 621bb4
//---------------------------------------------------------------------------

int SYS85::getpc(void)
{
  return pc.w.l;
}
// 621bc0
//---------------------------------------------------------------------------

int SYS85::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return 0x800;
  }
  return 0;
}
// 621bc8
//---------------------------------------------------------------------------

int SYS85::getmemory(unsigned int address, int, int)
{
  if ( address < sizeof(ram) )
    return ram[address];
  return memory[address];
}
// 621be0
//---------------------------------------------------------------------------

void SYS85::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < sizeof(ram) )
    ram[address] = value;
}
// 621c04
//---------------------------------------------------------------------------

int SYS85::disasm(int pc, char *buff, char **, int)
{
  return mc6809::dasm(pc, buff, 0);
}
// 621c1c
//---------------------------------------------------------------------------

void SYS85::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 621c2c
//---------------------------------------------------------------------------

void __fastcall TSYS85::ClearRAM(void)
{
  board.ClearRAM();
}
// 621c44
//---------------------------------------------------------------------------

void __fastcall TSYS85::SetState(char state)
{
  board.state = state;
}
// 621c5c
//---------------------------------------------------------------------------

char __fastcall TSYS85::GetState(void)
{
  return board.state;
}
// 621c64
//---------------------------------------------------------------------------

bool __fastcall TSYS85::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 621c6c
//---------------------------------------------------------------------------
