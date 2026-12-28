//---------------------------------------------------------------------------
//	m1video.cpp
//
//	Maygay M1 video board with its reel board
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "m1video.h"
#include "Diag.h"
#include "effects.h"
#include "shared.h"

/*
 000000 program                 860000 latches
 080000 RAM                     880000 video chip
 100000 program                 8a0000 DUART
 800000 YM2413                  8c0000 PIA: inhibits, meters
 820000 8279: inputs, lamps
 840000 character generator?
*/

#define CLOCK           8000000
#define REEL_CLOCK      1000000
#define FM_CYCLES       181			// a sample of the YM2413
#define LINE_CYCLES     487
#define METER_CYCLES    80000
#define REEL_CYCLES     5000
#define WATCHDOG_CYCLES 200000
#define RAM_START       0x80000
#define RAM_END         0xa0000
#define ROM2_START      0x100000
#define ROM2_END        0x180000

static const reel_profile m1video_profile = {			// a9a82c
  { 50000, 50000, 50000 }, 6, 1,
  { { 3, { 0.25f, -0.3f, 0.0f, 0.0f, 0.0f }, { 16, 12, 0, 0, 0 } } }
};
//---------------------------------------------------------------------------

static Word swap16(Word value)
{
  return (Word)((value << 8) | (value >> 8));
}

static uint swap32(uint value)
{
  return (value >> 24) | ((value >> 8) & 0xff00) | ((value << 8) & 0xff0000) | (value << 24);
}
//---------------------------------------------------------------------------

__fastcall TM1VIDEO::TM1VIDEO(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                              TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL)
{
  board_type = MAYGAY_VIDEO;
  has_debugger = MAYGAY_VIDEO;
  has_debugger2 = MAYGAY_VIDEO_REELS;
  SetProcess(&board, &reel_board);
  board.clock = CLOCK;
  board.parent = this;
  board.channel = 1;
  board.io.OnKeys = board.read_keys;
  board.duart.OnTransmit[0] = board.transmitA;
  board.duart.OnTransmit[1] = board.transmitB;
  reel_board.reel.parent = this;
  reel_board.reel.set_profile(&m1video_profile);
  process = &reel_board;
  reel_board.clock = REEL_CLOCK;
  reel_board.parent = this;
  SetCoinTimes(5, 100, 5, 0);
  board.frame_cycles = board.clock / 60;
  Effects->SetDone(reel_board.sample_done);
  board.pak.set_clock(board.clock);
}
// 52d270
//---------------------------------------------------------------------------

int __fastcall TM1VIDEO::GetReelPosition(int nbr)
{
  return reel_board.reel.reel[nbr].pos;
}
// 52d568
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::InitReels(bool)
{
  SetReels(&reel_board.reel, 4, 0, 1);
}
// 52d578
//---------------------------------------------------------------------------

bool __fastcall TM1VIDEO::HasTwoProcessors(void)
{
  return reel_board.rom_size != 0;
}
// 52d590
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 52d5a0
//---------------------------------------------------------------------------

int __fastcall TM1VIDEO::load_roms(void)
{
  board.rom_size = LoadPairs(ROMList, board.memory, 0, false, 0, 0, 4);
  if ( ROMList->Count == 8 )
    LoadPairs(ROMList, board.memory, 0, false, ROM2_START, 4, 4);
  reel_board.rom_size = LoadROMs(ROMList2, reel_board.memory, true, sizeof(reel_board.memory), 0, 0);
  return reel_board.rom_size;
}
// 52d60c
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 52d684
//---------------------------------------------------------------------------

void M1VIDEO::hard_reset(Byte)
{
  mc68000::reset(1);
  duart.reset(1);
  duart.set_clock(debugr::clock);
  fm.reset();
  io.reset();
  video.reset();
  pia.reset();
  frame_count = 0;
  blink_count = 0;
  fm_count = 0;
  blink = false;
  memset(video_ram, 0, sizeof(video_ram));
  memset(latch, 0, sizeof(latch));
  watchdog = 0;
}
// 52d6a0
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::hard_reset(void)
{
  board.hard_reset(1);
  reel_board.hard_reset(1);
}
// 52d74c
//---------------------------------------------------------------------------

// The chip loads its registers from the memory once per frame
void M1VIDEO::new_frame(void)
{
  int rate, duty;

  if ( video_ram[0] & 1 )
    memcpy(video.reg, video_ram, sizeof(video.reg));
  else {
    video.reg[VSDD_CONTROL] = video_ram[VSDD_CONTROL];
    video.reg[VSDD_ACCESS] = video_ram[VSDD_ACCESS];
  }
  signal_interrupt(3, 0x1b);
  parent->do_video2();
  video.reg[VSDD_LINE] = video.reg[VSDD_ACCESS];

  rate = (((video.reg[VSDD_CONTROL] & 0x1f00) >> 8) + 1) * 8;
  duty = video.reg[VSDD_CONTROL] >> 13;
  if ( duty == 7 )
    blink = true;
  if ( blink_count )
    blink_count--;
  if ( blink_count == 0 && duty != 7 ) {
    if ( blink ) {
      blink_count = (7 - duty) * rate / 8;
      blink = false;
    }
    else {
      blink_count = (duty + 1) * rate / 8;
      blink = true;
    }
  }
}
//---------------------------------------------------------------------------

int M1VIDEO::execute(void)
{
  int time, offset;
  int *regs;

  trace_ptr->pc = m68k_cpu.pc;
  time = mc68000::execute();
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    memcpy(&regs[2], m68k_cpu.dr, sizeof(m68k_cpu.dr));
    memcpy(&regs[10], m68k_cpu.ar, sizeof(m68k_cpu.ar));
  }
  duart.tick(time);
  pak.tick(time);
  frame_count += time;
  line_count += time;
  meter_count += time;
  fm_count += time;
  for ( offset = 0; fm_count >= FM_CYCLES; offset += FM_CYCLES ) {
    fm_count -= FM_CYCLES;
    if ( fm.Update() )
      synth[0].update(sound_cycles + offset, fm.sample);
  }
  if ( meter_count >= METER_CYCLES ) {
    if ( meter.update() )
      parent->do_meter();
    meter_count -= METER_CYCLES;
    signal_interrupt(1, 0x19);
  }
  if ( line_count >= LINE_CYCLES ) {
    line_count -= LINE_CYCLES;
    video.reg[VSDD_LINE]++;
  }
  if ( frame_count >= frame_cycles ) {
    frame_count -= frame_cycles;
    new_frame();
  }
  if ( watchdog > 0 ) {
    watchdog -= time;
    if ( watchdog <= 0 ) {
      sprintf(buffer, "Watchdog Reset %d", watchdog);	// v20.1 does not pass the number
      DataWindow->AddMessage(buffer, 0xb0);
      state = 5;
    }
  }
  if ( duart.isr & duart.imr )
    signal_interrupt(5, 0x1d);
  if ( execute_list.count )
    check_execute(m68k_cpu.pc, 0);
  return time;
}
// 52d778
//---------------------------------------------------------------------------

void M1VIDEO::reset_peripherals(void)
{
  sprintf(buffer, "CPU Reset @ %08x", m68k_cpu.pc);
  DataWindow->AddMessage(buffer, 0xb0);
  pia.reset();
  duart.reset(1);
  duart.set_clock(debugr::clock);
  video.reset();
  memset(video_ram, 0, sizeof(video_ram));
  parent->reel_board.hard_reset(1);
}
// 52da44
//---------------------------------------------------------------------------

void M1VIDEO::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[200], *pos;

  if ( strlen(text) < 66 )
    strncat(text, "                                                 ", 66 - strlen(text));
  pos = line + sprintf(line, "  ");
  for ( int i = 0; i < 16; i++ )
    pos += sprintf(pos, " %08x", regs[2 + i]);
  strcat(text, line);
}
// 52dad8
//---------------------------------------------------------------------------

void __fastcall M1VIDEO::transmitA(Byte data)
{
  parent->reel_board.receive(data, false);
}
// 52db54
//---------------------------------------------------------------------------

void __fastcall M1VIDEO::transmitB(Byte data)
{
  pak.receive(data, debugr::cycles);
  if ( DatapakPort )
    duart.QueueB(data);
}
// 52db68
//---------------------------------------------------------------------------

void M1VIDEO::reel_receive(Byte data, bool)
{
  duart.QueueA(data);
}
// 52db9c
//---------------------------------------------------------------------------

void M1VIDEO::show(const char *text, uint value, uint address)
{
  sprintf(buffer, text, value, address, m68k_cpu.pc);
  DataWindow->AddMessage(buffer, 0xb0);
}
//---------------------------------------------------------------------------

// Program and RAM, NULL for everything else
Byte *M1VIDEO::find(uint address)
{
  if ( address < RAM_START || (address >= ROM2_START && address < ROM2_END) )
    return &memory[address];
  if ( address < RAM_END )
    return &ram[address - RAM_START];
  return NULL;
}
//---------------------------------------------------------------------------

uint8 M1VIDEO::m68k_read_immediate_8(uint address)
{
  Byte *ptr = find(address);

  if ( !ptr ) {
    show("Read (BYTE) %02x to %08x @ %08x", 0, address);
    return 0;
  }
  if ( address < RAM_START || address >= RAM_END )
    num_clks++;
  return *ptr;
}
// 52dba8
//---------------------------------------------------------------------------

uint16 M1VIDEO::m68k_read_immediate_16(uint address)
{
  Byte *ptr = find(address);

  if ( !ptr ) {
    show("Read (WORD) %04x to %08x @ %08x", 0, address);
    return 0;
  }
  if ( address < RAM_START || address >= RAM_END )
    num_clks++;
  return swap16(*(Word *)ptr);
}
// 52dc1c
//---------------------------------------------------------------------------

uint M1VIDEO::m68k_read_immediate_32(uint address)
{
  Byte *ptr = find(address);

  if ( !ptr ) {
    show("Read (DWORD) %08x to %08x @ %08x", 0, address);
    return 0;
  }
  if ( address < RAM_START || address >= RAM_END )
    num_clks += 2;
  return swap32(*(uint *)ptr);
}
// 52dcb8
//---------------------------------------------------------------------------

uint16 M1VIDEO::m68k_read_instruction(uint address)
{
  Byte *ptr = find(address);

  if ( !ptr ) {
    show("Read (WORD) %04x to %08x @ %08x", 0, address);
    return 0;
  }
  if ( address < RAM_START || address >= RAM_END )
    num_clks++;
  return swap16(*(Word *)ptr);
}
// 52dd48
//---------------------------------------------------------------------------

void M1VIDEO::write_lamps(uint address, Byte value)
{
  Byte data;

  io.write((Byte)(address & 2), value);
  if ( !(address & 1) ) {
    data = io.display_ram[io.column];
    if ( lamp.write_history((Byte)((data << 4) | (data >> 4)), io.column, 0) )
      parent->do_lamp();
  }
  else if ( io.column == 0x10 ) {
    for ( int i = 0; i < 16; i++ )
      lamp.write_history(0, (Byte)i, 0);
    parent->do_lamp();
  }
}
//---------------------------------------------------------------------------

void M1VIDEO::write_pia(uint address, Byte value)
{
  pia.write((Word)((address & 0xff) >> 1), value);
  if ( pia.ora_changed ) {
    lockouts = value;
    if ( lamp.write_lines(value, 0x100, 8) )
      parent->do_lamp();
    sprintf(buffer, "Lockouts %02x", lockouts);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( pia.orb_changed )
    meter.write(pia.orb);
}
//---------------------------------------------------------------------------

void M1VIDEO::m68k_write_memory_8(uint address, uint8 value)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_START] = value;
  else
    switch ( address & 0xff0000 ) {
      case 0x800000 :
        if ( address & 2 )
          fm.write_data(value);
        else
          fm.write_reg(value);
        break;
      case 0x820000 :
        write_lamps(address, value);
        break;
      case 0x860000 :
        address = (address >> 1) & 0x0f;	// v20.1 checks the breakpoints with this too
        if ( address == 4 && value == 0 )
          watchdog = WATCHDOG_CYCLES;
        if ( address < sizeof(latch) )		// not checked in v20.1
          latch[address] = value;
        break;
      case 0x8a0000 :
        duart.write((Byte)((address & 0xff) >> 1), value, 0);
        if ( duart.op_changed && latch[2] )
          if ( triac.write(duart.op, true) )
            parent->do_triac();
        break;
      case 0x8c0000 :
        write_pia(address, value);
        break;
      default :
        show("Write (BYTE) %02x to %08x @ %08x", value, address);
        if ( errors )
          state = 3;
    }
  check_write(address, value, m68k_cpu.pc);
}
// 52dde4
//---------------------------------------------------------------------------

void M1VIDEO::m68k_write_memory_16(uint address, uint16 value)
{
  uint offset;

  if ( address >= RAM_START && address < RAM_END )
    *(Word *)&ram[address - RAM_START] = swap16(value);
  else
    switch ( address & 0xff0000 ) {
      case 0x840000 :
        show("Write (WORD) %04x to CHR? %08x @ %08x", value, address);
        break;
      case 0x880000 :
      case 0x890000 :
        offset = (address & 0x1ffff) >> 1;
        if ( video.in_registers(offset) )
          video_ram[offset & 0x0f] = value;
        if ( video.in_window(offset) )
          video_ram[video.map(offset)] = value;
        break;
      default :
        show("Write (WORD) %04x to %08x @ %08x", value, address);
        if ( errors )
          state = 3;
    }
  check_write16(address, value, m68k_cpu.pc);
}
// 52e0a8
//---------------------------------------------------------------------------

void M1VIDEO::m68k_write_memory_32(uint address, uint value)
{
  if ( address >= RAM_START && address < RAM_END )
    *(uint *)&ram[address - RAM_START] = swap32(value);
  else {
    show("Write (DWORD) %08x to %08x @ %08x", value, address);
    if ( errors )
      state = 3;
  }
  check_write32(address, value, m68k_cpu.pc);
}
// 52e21c
//---------------------------------------------------------------------------

uint8 M1VIDEO::m68k_read_memory_8(uint address)
{
  Byte *ptr = find(address);
  Byte value = 0;

  if ( ptr )
    value = *ptr;
  else
    switch ( address & 0xff0000 ) {
      case 0x820000 :
        value = io.read((Byte)(address & 2), true);
        break;
      case 0x860000 :
        break;
      case 0x8a0000 :
        duart.write_ip(matrix[8]);
        value = (Byte)duart.read((Byte)((address & 0xff) >> 1));
        break;
      case 0x8c0000 :
        pia.orb_in = 0xf0;
        value = pia.read((Word)((address & 0xff) >> 1));
        break;
      default :
        show("Read (BYTE) %02x to %08x @ %08x", value, address);
        if ( errors )
          state = 3;
    }
  check_read(address, value, m68k_cpu.pc);
  return value;
}
// 52e2ac
//---------------------------------------------------------------------------

uint16 M1VIDEO::m68k_read_memory_16(uint address)
{
  Byte *ptr = find(address);
  Word value = 0;
  uint offset;

  if ( ptr )
    value = swap16(*(Word *)ptr);
  else
    switch ( address & 0xff0000 ) {
      case 0x840000 :
        value = 0x5a;
        show("Read (WORD) %04x from CHR? %08x @ %08x", value, address);
        break;
      case 0x880000 :
      case 0x890000 :
        offset = (address & 0x1ffff) >> 1;
        if ( video.in_registers(offset) )
          value = video.reg[offset & 0x0f];
        if ( video.in_window(offset) )
          value = video_ram[video.map(offset)];
        break;
      default :
        show("Read (WORD) %04x from ??? %08x @ %08x", value, address);
    }
  check_read16(address, value, m68k_cpu.pc);
  return value;
}
// 52e3dc
//---------------------------------------------------------------------------

uint M1VIDEO::m68k_read_memory_32(uint address)
{
  Byte *ptr = find(address);
  uint value = 0;

  if ( ptr )
    value = swap32(*(uint *)ptr);
  else
    show("Read (DWORD) %08x from ??? %08x @ %08x", value, address);
  check_read32(address, value, m68k_cpu.pc);
  return value;
}
// 52e574
//---------------------------------------------------------------------------

Byte __fastcall M1VIDEO::read_keys(Byte column)
{
  return (Byte)~(column ? matrix[column] : DIP1);
}
// 52e624
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 52e640
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 52e64c
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 52e658
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::UpdateReel(void)
{
  UpdateReels(&reel_board.reel);
}
// 52e664
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::UpdateVideo2(void)
{
  UpdateVideos(board.video.reg, board.video_ram, board.blink);
}
// 52e670
//---------------------------------------------------------------------------

int M1VIDEO::getpc(void)
{
  return m68k_cpu.pc;
}
// 52e68c
//---------------------------------------------------------------------------

int M1VIDEO::getstack(void)
{
  return m68k_cpu.ar[7];
}
// 52e694
//---------------------------------------------------------------------------

int M1VIDEO::getstacktop(void)
{
  return 0x82000;
}
// 52e69c
//---------------------------------------------------------------------------

int M1VIDEO::memory_size(Byte space)
{
  if ( space < 2 )
    return 0xffffff0;
  if ( space == 2 )
    return sizeof(ram);
  return 0;
}
// 52e6a4
//---------------------------------------------------------------------------

int M1VIDEO::getmemory(unsigned int address, int, int)
{
  return m68k_read_memory_8(address);
}
// 52e6bc
//---------------------------------------------------------------------------

void M1VIDEO::setmemory(int address, Byte value, int)
{
  m68k_write_memory_8(address, value);
}
// 52e6dc
//---------------------------------------------------------------------------

int M1VIDEO::disasm(int pc, char *buff, char **, int)
{
  return dasm(pc, buff);
}
// 52e6ec
//---------------------------------------------------------------------------

void M1VIDEO::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 52e6f8
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::ClearRAM(void)
{
  board.ClearRAM();
}
// 52e710
//---------------------------------------------------------------------------

void __fastcall TM1VIDEO::SetState(char state)
{
  board.state = state;
  reel_board.state = state;
}
// 52e72c
//---------------------------------------------------------------------------

char __fastcall TM1VIDEO::GetState(void)
{
  return board.state;
}
// 52e73c
//---------------------------------------------------------------------------

void M1REELS::hard_reset(Byte)
{
  mcs51::reset();
  port3 = 0;
  unk795b98 = 0;
  port1 = 0;
  unk795b96 = 0;
  old_reels2 = 0;
  old_reels1 = 0;
  reel_timer = 0;
}
// 52e790
//---------------------------------------------------------------------------

int M1REELS::execute(void)
{
  int time;

  trace_ptr->pc = pc;
  time = step();
  reel_timer -= time;
  if ( reel_timer <= 0 ) {
    reel_timer += REEL_CYCLES;
    if ( reel.active )
      if ( reel.update() )
        parent->do_reel();
  }
  if ( uart[0].tx_done ) {
    parent->board.reel_receive(uart[0].data_out, uart[0].bit9 != 0);
    uart[0].tx_done = 0;
  }
  check_execute(pc, 0);
  return time;
}
// 52e7cc
//---------------------------------------------------------------------------

void M1REELS::ram_write(int address, Byte value)
{
  check_write(address, value, 0);
}
// 52e858
//---------------------------------------------------------------------------

void M1REELS::write_data(unsigned int address, Byte value)
{
  check_write(address, value, 0);
}
// 52e868
//---------------------------------------------------------------------------

// Port 3: bit 7 reels 1 and 2, bit 6 play sample, bit 5 reels 3 and 4, bit 2 stop sample
void M1REELS::write_port(int port, Byte value)
{
  Byte on, off;

  if ( port == MCS51_PORT_P1 )
    port1 = value;
  else if ( port == MCS51_PORT_P3 && value != port3 ) {
    on = (Byte)(~port3 & value);
    off = (Byte)(port3 & ~value);
    if ( (on & 0x80) && port1 != old_reels1 ) {
      if ( reel.write_swapped2_high(port1, 0) )
        parent->do_reel();
      old_reels1 = port1;
    }
    if ( (on & 0x20) && port1 != old_reels2 ) {
      if ( reel.write_swapped2_high(port1, 2) )
        parent->do_reel();
      old_reels2 = port1;
    }
    if ( !playing && (off & 0x40) ) {
      Effects->PlaySample(port1 + 1, 0, false, 0, 0);
      playing = true;
    }
    if ( off & 0x04 )
      Effects->StopSample(0);
    port3 = value;
  }
}
// 52e878
//---------------------------------------------------------------------------

Byte M1REELS::read_code(unsigned int address)
{
  return memory[address];
}
// 52e9a0
//---------------------------------------------------------------------------

void M1REELS::ram_read(int address, Byte value)
{
  check_read(address, value, 0);
}
// 52e9a8
//---------------------------------------------------------------------------

Byte M1REELS::read_data(unsigned int address)
{
  check_read(address, 0xff, 0);
  return 0xff;
}
// 52e9b8
//---------------------------------------------------------------------------

Byte M1REELS::read_port(int port)
{
  if ( port != MCS51_PORT_P1 ) {
    sprintf(buffer, "Read From Port %d @ %04x", port - MCS51_PORT_P1, pc);
    DataWindow->AddMessage(buffer, 0xb0);
    return 0xff;
  }
  if ( port3 & 0x10 ) {
    sprintf(buffer, "Optos @ %04x", pc);
    DataWindow->AddMessage(buffer, 0xb0);
    return 0xff;
  }
  return (Byte)((reel.not_optos & 0x0f) | (~DIP2 << 4));
}
// 52e9cc
//---------------------------------------------------------------------------

void M1REELS::receive(Byte data, bool bit9)
{
  uart[0].rx_data = data;
  uart[0].bit9 = bit9 ? 1 : 0;
  if ( uart[0].rx_ready == 1 ) {
    sprintf(buffer, "Video -> Reel %02x Lost", data);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  uart[0].rx_ready = 1;
}
// 52ea5c
//---------------------------------------------------------------------------

int M1REELS::getpc(void)
{
  return pc;
}
// 52eaa8
//---------------------------------------------------------------------------

int M1REELS::memory_size(Byte)
{
  return 0x10000;
}
// 52eab0
//---------------------------------------------------------------------------

int M1REELS::getmemory(unsigned int address, int space, int)
{
  switch ( (Byte)space ) {
    case 0 :
    case 1 :
      if ( address < 0x8000 )
        return memory[address];
      break;
    case 3 :
      if ( address < 0x100 )
        return mcs51::ram[address];
      break;
    case 4 :
      if ( address >= 0x80 && address < 0x100 )
        return mcs51::ram[0x100 + address];
      break;
  }
  return -1;
}
// 52eab8
//---------------------------------------------------------------------------

void M1REELS::setmemory(int, Byte, int)
{
}
// 52eb14
//---------------------------------------------------------------------------

int M1REELS::disasm(int address, char *buff, char **, int)
{
  return disassemble(buff, address, memory);
}
// 52eb1c
//---------------------------------------------------------------------------

void __fastcall M1REELS::sample_done(int)
{
  set_irq_line(MCS51_INT1_LINE, 1);
  set_irq_line(MCS51_INT1_LINE, 0);
  playing = false;
}
// 52eb48
//---------------------------------------------------------------------------

void M1REELS::ClearRAM(void)
{
}
// 52eb74
//---------------------------------------------------------------------------
