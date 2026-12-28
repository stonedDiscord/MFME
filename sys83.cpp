//---------------------------------------------------------------------------
//	sys83.cpp
//
//	Bellfruit System 83
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "sys83.h"
#include "shared.h"

#define CC_IRQ_MASK		0x10
#define CLOCK			1000000
#define PTM_CLOCK		1720000
#define NMI_TIME		10000
#define REEL_TIME		5000
#define RUN_TIME		20000
#define DISPLAY_TIME	150
#define TONE_LEVEL		0x4000

static const Word address_lines[16] = {					// ae66ee
  0x200, 0x400, 0x20, 0x1, 0x2, 0x80, 0x10, 0x100, 0x800, 0x8, 0x40, 0x1000, 0x4, 0x2000, 0x4000, 0x8000
};

static const Byte data_lines[8] = { 0x80, 0x04, 0x40, 0x10, 0x08, 0x01, 0x20, 0x02 };	// ae67b4

static const reel_profile sys83_profile = {				// ae6710
  { 70000, 70000, 70000 }, 4, 2,
  { { 3, { 0.25f, -0.4f, 0.0f, 0.0f, 0.0f }, { 12, 8, 0, 0, 0 } },
    { 5, { 0.3f, -0.5f, 0.3f, -0.15f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};
//---------------------------------------------------------------------------

__fastcall TSYS83::TSYS83(TCanvasPanel *ACanvas, String AGame, String AGamePath, TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = BFM_SYS83;
  has_debugger = BFM_SYS83;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&sys83_profile);
  board.acia.OnTransmit = board.transmit;
  board.gi.AY8910_set_clock(board.clock, 0);
  memset(board.memory, 0, sizeof(board.memory));
  board.pak.set_clock(board.clock);
  SetCoinTimes(3, 100, 50, 0);
}
// 61fa64
//---------------------------------------------------------------------------

void __fastcall TSYS83::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 61fca4
//---------------------------------------------------------------------------

void __fastcall TSYS83::InitReels(bool)
{
  SetReels(&board.reel, 4, 7, 0);
}
// 61fd10
//---------------------------------------------------------------------------

int __fastcall TSYS83::load_roms(void)
{
  int size;

  size = LoadROMs(ROMList, board.memory, true, sizeof(board.memory), 0, 0);
  board.rom_size = size;
  Decode(board.memory, address_lines, 0x10000 - size, data_lines);
  return size;
}
// 61fd28
//---------------------------------------------------------------------------

void __fastcall TSYS83::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 61fd74
//---------------------------------------------------------------------------

void SYS83::hard_reset(Byte)
{
  refresh = 0;
  reset();
  meter.reset();
  display.reset(0);
  display.enabled = true;
  gi.AY8910_reset(1);
  acia.reset(0);
  acia.set_cts(0);
  ptm.reset(PTM_CLOCK);
  pak.reset();
  run_timer = 0;
  lamps2 = 0;
  meter_lines = 0;
  lamps_meters = 0;
  outputs = 0;
  unk7d1e62[0] = 0;
  nmi_timer = 0;
  triacs1 = 0;
  triacs2 = 0;
  triac_lines = 0;
  display_busy = 0;
  if ( lamp.reset(true) )
    system->do_lamp();
  if ( seg7.reset(true) )
    system->do_led_display();
  system->do_display();
}
// 61fd90
//---------------------------------------------------------------------------

void __fastcall TSYS83::hard_reset(void)
{
  board.hard_reset(1);
}
// 61fea0
//---------------------------------------------------------------------------

int SYS83::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 100) == 0 )
    if ( meter.update() )
      system->do_meter();

  trace_ptr->pc = pc.w.l;
  time = step();
  nmi_timer += time;
  reel_timer -= time;
  ptm.tick(time);
  if ( display_busy > 0 )
    display_busy -= time;
  if ( ptm.timer[1].cycled ) {
    ptm.timer[1].cycled = 0;
    acia.tick(1);
  }
  pak.tick(time);
  if ( reel_timer <= 0 ) {
    reel_timer += REEL_TIME;
    if ( reel.active )
      if ( reel.update() )
        system->do_reel();
  }

  if ( (ptm.timer[0].output | ptm.timer[2].output) != tone ) {
    tone = (Word)(ptm.timer[0].output | ptm.timer[2].output);
    synth[0].update(sound_cycles, -tone & TONE_LEVEL);
  }
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[1].update(sound_cycles + i, gi.output);

  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = d.b.h;
    regs[3] = d.b.l;
    regs[4] = x.w.l;
    regs[5] = s.w.l;
  }
  if ( run_timer ) {
    run_timer -= time;
    if ( run_timer <= 0 )
      state = 5;
  }
  if ( nmi_timer >= NMI_TIME ) {
    nmi_timer -= NMI_TIME;
    ENTER_INTERRUPT(0xfffc);
  }
  else if ( (ptm.sr & 0x80) && !(cc & CC_IRQ_MASK) )
    ENTER_INTERRUPT(0xfff8);
  check_execute(pc.w.l, 0);
  return time;
}
// 61feb8
//---------------------------------------------------------------------------

void __fastcall SYS83::transmit(Byte data)
{
  pak.receive(data, debugr::cycles);
}
// 6200ac
//---------------------------------------------------------------------------

void SYS83::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 35 )
    strncat(text, "                                   ", 35 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]);
  strcat(text, line);
}
// 6200c0
//---------------------------------------------------------------------------

void SYS83::bad_address(void)
{
  if ( errors )
    state = 4;
}
//---------------------------------------------------------------------------

Byte SYS83::read_io(Word address)
{
  Byte value;

  switch ( (address >> 6) & 0x0f ) {
    case 0x0b :
      return ptm.read(address);
    case 0x0c :
      gi.porta_in = ~BitReverse[DIP1];
      gi.portb_in = ~BitReverse[DIP2];
      return gi.AY8910Read();
    case 0x0d :
      return acia.read(address & 1);
    case 0x0e :
      return 0;
    case 0x0f :
      value = (Byte)(matrix[0] & 0xf7);
      if ( !(outputs & 8) )
        value |= 0x40;
      if ( reel.optos & 8 )
        value |= 0x01;
      if ( display_busy <= 0 )
        value |= 0x08;
      return (Byte)((value << (~address & 7)) & 0x80);
  }
  bad_address();
  return 0;
}
//---------------------------------------------------------------------------

Byte __fastcall SYS83::read(int addr)
{
  Word address = (Word)addr;
  Byte value = 0;
  Byte bit = (Byte)(~address & 7);		// the inputs are read one by one in bit 7

  if ( address >= 0x4000 )
    value = memory[address];
  else if ( address < 0x800 )
    value = ram[address];
  else
    switch ( address >> 10 ) {
      case 2 :
        value = read_io(address);
        break;
      case 3 :
      case 4 :
      case 5 :
        value = (Byte)((matrix[(address >> 10) - 2] << bit) & 0x80);
        break;
      case 6 :
        value = (Byte)(((matrix[4] | ((reel.optos & 7) << 4)) << bit) & 0x80);
        break;
      default :
        bad_address();
        break;
    }
  check_read(address, value, 0);
  return value;
}
// 620120
//---------------------------------------------------------------------------

void SYS83::write_digits(Byte position)
{
  if ( seg7.write_bcd2(data, position) )
    system->do_led_display();
}
//---------------------------------------------------------------------------

void SYS83::write_reels(Byte nbr)
{
  if ( reel.write_swapped2(data, nbr) )
    system->do_reel();
}
//---------------------------------------------------------------------------

void SYS83::write_lamps(Word lines, int base, Byte nbr)
{
  if ( lamp.write_lines(lines, base, nbr) )
    system->do_lamp();
}
//---------------------------------------------------------------------------

void SYS83::write_row(Byte row)
{
  Byte lines = latched(lamp_rows[row]);

  write_lamps(lines, row * 8, 8);
  lamp_rows[row] = lines;
}
//---------------------------------------------------------------------------

// Both nibbles of the data select an output here
void SYS83::write_pair(Byte row, int base)
{
  Byte *ptr = &lamp_rows[row];

  ptr[0] = latched(ptr[0]);
  ptr[1] = (Byte)((ptr[1] & line2_mask) | line2_set);
  write_lamps((Word)(ptr[0] | (ptr[1] << 8)), base, 16);
}
//---------------------------------------------------------------------------

void SYS83::write_triacs(void)
{
  triac_lines = (Word)((triacs1 >> 6) | (triacs2 << 2));
  if ( triac.write(triac_lines, true) )
    system->do_triac();
  write_lamps(triac_lines, 0x80, 10);
}
//---------------------------------------------------------------------------

void SYS83::write_meters(Byte lines)
{
  if ( lines != meter_lines ) {
    meter_lines = lines;
    meter.write((Word)meter_lines);
  }
}
//---------------------------------------------------------------------------

void SYS83::write_io(Word address, Byte value)
{
  switch ( (address >> 6) & 0x0f ) {
    case 0x00 :
      write_digits(8);
      display_busy = DISPLAY_TIME;
      if ( display.writebuf(&data, 1) )
        system->do_display();
      break;
    case 0x01 :
      write_digits(6);
      break;
    case 0x02 :
      write_reels(2);
      break;
    case 0x03 :
      write_reels(0);
      break;
    case 0x04 :
      write_digits(4);
      break;
    case 0x05 :
      write_digits(2);
      break;
    case 0x06 :
      write_digits(0);
      break;
    case 0x07 :
      write_digits(12);
      write_pair(5, 0x28);
      break;
    case 0x08 :
      write_digits(10);
      write_pair(7, 0x38);
      break;
    case 0x09 :
      write_pair(9, 0x48);
      break;
    case 0x0a :
      write_pair(11, 0x58);
      break;
    case 0x0b :
      ptm.write(address, value);
      break;
    case 0x0c :
      gi.AY8910Write((address & 2) ? 0 : 1, value);
      break;
    case 0x0d :
      acia.write(address & 1, value);
      break;
    case 0x0e :
      data = value;
      line = (Byte)((value >> 1) & 7);
      line_mask = (Byte)~(1 << line);
      line_set = (Byte)((data & 1) << line);
      line2 = (Byte)(data >> 5);
      line2_mask = (Byte)~(1 << line2);
      line2_set = (Byte)(((data >> 4) & 1) << line2);
      break;
  }
}
//---------------------------------------------------------------------------

void SYS83::write_latch(Byte number, Word address, Byte value)
{
  Byte lines, changed;

  switch ( number ) {
    case 2 :
      write_io(address, value);
      break;
    case 7 :
      lines = latched(triacs2);
      if ( triacs2 != lines ) {
        triacs2 = lines;
        write_triacs();
      }
      break;
    case 8 :
      lines = latched(outputs);
      changed = (Byte)(outputs ^ lines);
      if ( changed == 0 )
        break;
      outputs = lines;
      if ( lines & 1 )
        run_timer = RUN_TIME;
      if ( changed & 0x06 )
        write_lamps((Word)((outputs >> 1) & 3), 0x68, 2);
      if ( changed & 0xc0 ) {
        triacs1 = (Byte)(lines & 0xc0);
        write_triacs();
      }
      break;
    case 9 :
      lines = latched(lamps2);
      write_lamps(lines, 0x78, 8);
      if ( lines != lamps2 )
        lamps2 = lines;
      break;
    case 10 :
      lines = (Byte)((data & 0x0e) >> 1);
      write_meters((Byte)((~(4 << lines) & meter_lines) | ((data & 1) << (lines + 2)) | (lamps_meters >> 6)));
      break;
    case 11 :
      lamps_meters = latched(lamps_meters);
      write_meters((Byte)((meter_lines & 0xfc) | (lamps_meters >> 6)));
      lines = (Byte)(lamps_meters & 0x3f);
      write_lamps(lines, 0x20, 8);
      lamp_rows[4] = lines;
      break;
    case 12 :
    case 13 :
    case 14 :
    case 15 :
      write_row((Byte)(15 - number));
      break;
    default :
      bad_address();
      break;
  }
}
//---------------------------------------------------------------------------

void __fastcall SYS83::write(int addr, Byte value)
{
  Word address = (Word)addr;

  if ( address < 0x800 )
    ram[address] = value;
  else if ( address >= 0x8000 )
    bad_address();
  else
    write_latch((Byte)((address & 0x3c00) >> 10), address, value);
  check_write(address, value, 0);
}
// 620310
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 620bf0
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateDisplay(void)
{
  UpdateDisplays(&board.display, 1, 0xff);
}
// 620bfc
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 620c14
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 620c20
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 620c2c
//---------------------------------------------------------------------------

void __fastcall TSYS83::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 620c38
//---------------------------------------------------------------------------

int __fastcall TSYS83::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 620c44
//---------------------------------------------------------------------------

int SYS83::getpc(void)
{
  return pc.w.l;
}
// 620c54
//---------------------------------------------------------------------------

int SYS83::memory_size(Byte space)
{
  switch ( space ) {
    case 0 :
    case 1 :
      return 0x10000;
    case 2 :
      return sizeof(ram);
  }
  return 0;
}
// 620c5c
//---------------------------------------------------------------------------

int SYS83::getmemory(unsigned int address, int, int)
{
  return read(address);
}
// 620c74
//---------------------------------------------------------------------------

void SYS83::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < sizeof(ram) )
    ram[address] = value;
  else
    memory[address] = value;
}
// 620c94
//---------------------------------------------------------------------------

int SYS83::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff, 0);
}
// 620cb4
//---------------------------------------------------------------------------

void SYS83::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 620cc4
//---------------------------------------------------------------------------

void __fastcall TSYS83::ClearRAM(void)
{
  board.ClearRAM();
}
// 620cdc
//---------------------------------------------------------------------------

void __fastcall TSYS83::SetState(char state)
{
  board.state = state;
}
// 620cf4
//---------------------------------------------------------------------------

char __fastcall TSYS83::GetState(void)
{
  return board.state;
}
// 620cfc
//---------------------------------------------------------------------------
