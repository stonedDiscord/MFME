//---------------------------------------------------------------------------
//	pclmaxi.cpp
//
//	PCL Maxi
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "pclmaxi.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 0000-0fff program          1c00 lamps, triacs, meters
 1000 RAM                   1c08 lamps
 1400 battery backed RAM    1c10 reels
 1940 inputs, first column  1c18 credit display, two digits
 1c40 inputs, strobed       1c30 sound pitch
                            1c38 second sound
*/

#define CLOCK			500000
#define MAINS_TIME		5000
#define IRQ_TIME		10000
#define LEVEL			0x4000

extern char buffer[];

static const float resistors[6] = {						// aa21a4
  33000.0f, 16000.0f, 8200.0f, 3900.0f, 2000.0f, 1000.0f
};

static const reel_profile pclmaxi_profile = {			// aa21bc
  { 130000, 130000, 130000 }, 4, 2,
  { { 3, { 0.2f, -0.35f, 0.0f, 0.0f, 0.0f }, { 12, 8, 0, 0, 0 } },
    { 5, { 0.3f, -0.5f, 0.3f, -0.15f, 0.0f }, { 8, 8, 8, 8, 0 } } }
};
//---------------------------------------------------------------------------

PCLMAXI::PCLMAXI()
{
}
// part of 54390c
//---------------------------------------------------------------------------

__fastcall TPCLMAXI::TPCLMAXI(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                              TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  int i, j, code;
  float resistance, volts, time;
  float series = 160.0f;

  board_type = PCL_MAXI;
  has_debugger = PCL_MAXI;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.reel.set_profile(&pclmaxi_profile);
  board.pak.set_clock(board.clock);

  memset(board.strobes, 0, sizeof(board.strobes));
  memset(board.optos, 0, sizeof(board.optos));
  for ( i = 0; i < 6; i++ )
    board.strobes[1 << i] = i + 1;

  // The 20 symbols have a start mark and their number, 5 bits, bit 4 first
  for ( i = 0xf0; i > 0; i -= 12 ) {
    code = i / 12;
    board.optos[i % 0xf0] = 3;
    for ( j = 2; j < 12; j += 2 ) {
      board.optos[i - j] = 2 - ((code & 0x10) >> 4);
      code <<= 1;
    }
  }

  // Resistors in parallel charge the capacitor of the sound oscillator
  for ( i = 0; i < 0x40; i++ ) {
    resistance = 0.0f;
    for ( j = 0; j < 6; j++ )
      if ( i & (1 << j) ) {
        if ( resistance == 0.0f )
          resistance = resistors[j];
        else
          resistance = resistance * resistors[j] / (resistance + resistors[j]);
      }
    if ( resistance != 0.0f ) {
      volts = 15.0f / (series + resistance) * resistance;
      time = (15.0f - volts) * 2.0f / (series * 15.0f * 0.000001f);
      board.periods[i] = board.clock / time / 2.0f;
    } else
      board.periods[i] = 0.0f;
  }
  SetCoinTimes(-1, 100, 5, 0);
}
// 54390c
//---------------------------------------------------------------------------

int __fastcall TPCLMAXI::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 543c6c
//---------------------------------------------------------------------------

void PCLMAXI::hard_reset(Byte)
{
  reset();
  pak.reset();
  column = 0;
  irq = false;
  irq_timer = 0;
  button = false;
  mains = 0;
  unk7d05c5 = 0;
  sound_timer = 0;
  level = 0;
  triac_lines = 0;
  meter_lines = 0;
  memset(outputs, 0, 8);
}
// 543c7c
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::hard_reset(void)
{
  board.hard_reset(1);
}
// 543cf4
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.nvram, sizeof(board.nvram), NULL, 0, "ram");
}
// 543d0c
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::InitReels(bool state)
{
  SetReels(&board.reel, 4, 2, 0);
  if ( state )
    do_autolamp();
}
// 543d78
//---------------------------------------------------------------------------

int __fastcall TPCLMAXI::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, 0x1000, 0, 0);
  return board.rom_size;
}
// 543da4
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::load_ram(void)
{
  LoadRAM("ram", board.nvram, sizeof(board.nvram), NULL, 0, true);
}
// 543dd0
//---------------------------------------------------------------------------

int PCLMAXI::execute(void)
{
  int time, left;
  int *regs;

  trace_ptr->pc = PC.w.l;
  time = step();
  irq_timer += time;
  mains_timer += time;
  if ( irq_timer >= IRQ_TIME ) {
    irq = true;
    irq_timer -= IRQ_TIME;
    if ( meter.update() )
      system->do_meter();
  }
  if ( mains_timer >= MAINS_TIME ) {
    mains ^= 0x40;
    mains_timer -= MAINS_TIME;
  }
  if ( sound_timer > 0 ) {
    sound_timer -= time;
    left = sound_timer;
    if ( left <= 0 ) {
      level ^= 1;
      sound_timer += sound_period;
      if ( !sound_period )
        sound_timer = 0;
      synth[0].update(sound_cycles + left + time - 1, level ? LEVEL : 0);
    }
  }
  button = (matrix[0] & 0x3f) != 0;
  if ( pak.timer )
    pak.tick(time);
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = AC;
    regs[3] = P1.w.l;
    regs[4] = P2.w.l;
    regs[5] = P3.w.l;
    regs[6] = ER;
    regs[7] = SR;
  }
  if ( execute_list.count )
    check_execute(PC.w.l, 0);
  return time;
}
// 543dec
//---------------------------------------------------------------------------

Byte __fastcall PCLMAXI::read(int addr)
{
  Word offset = addr;
  Byte value = 0;

  switch ( offset >> 10 ) {
    case 0:
    case 1:
    case 2:
    case 3:
      value = memory[offset];
      break;
    case 4:
      value = ram[offset & 0xff];
      break;
    case 5:
      value = nvram[offset & 0x3f];
      break;
    case 6:
      if ( (offset & 0x140) == 0x140 )
        value = (matrix[0] & 0x3f) | mains | unk7d05c5;
      else {
        sprintf(buffer, "Read from ? %04x @ %04x", offset, PC.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    case 7:
      if ( (offset & 0x140) == 0x40 ) {
        column = strobes[offset & 0x3f];
        if ( column ) {
          if ( column == 1 && PCLReelType == 0 )
            value = ((optos[reel.reel[2].pos >> 1] << 4) | (optos[reel.reel[1].pos >> 1] << 2) |
                     optos[reel.reel[0].pos >> 1]) & 0x3f;
          else if ( column == 1 && PCLReelType == 1 )
            value = ((optos[reel.reel[1].pos >> 1] << 2) | optos[reel.reel[0].pos >> 1]) & 0x0f;
          else if ( column == 2 && PCLReelType == 1 )
            value = ((optos[reel.reel[3].pos >> 1] << 2) | optos[reel.reel[2].pos >> 1]) & 0x0f;
          else if ( column != 1 )
            value = matrix[column] & 0x3f;
          value |= mains | unk7d05c5;
        }
      } else {
        sprintf(buffer, "Read from ?? %04x @ %04x", offset, PC.w.l);
        DataWindow->AddMessage(buffer, 0xb0);
      }
      break;
    default:
      sprintf(buffer, "Read from %04x @ %04x", offset, PC.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  if ( read_list.count )
    check_read(offset, value, PC.w.l);
  return value;
}
// 543f6c
//---------------------------------------------------------------------------

void __fastcall PCLMAXI::write(int addr, Byte value)
{
  Word offset = addr;
  Byte nbr = offset & 7;

  switch ( offset >> 10 ) {
    case 4:
      ram[offset & 0xff] = value;
      break;
    case 5:
      nvram[offset & 0x3f] = value;
      break;
    case 6:
      break;
    case 7:
      column = (offset >> 3) & 7;
      switch ( column ) {
        case 0:
          value &= 0x3f;
          if ( value != outputs[nbr] ) {
            outputs[nbr] = value;
            if ( lamp.write_lines(value, nbr * 8, 6) )
              system->do_lamp();
            switch ( nbr ) {
              case 1:
                triac_lines = (triac_lines & 0x0fc0) | value;
                if ( triac.write(triac_lines, true) )
                  system->do_triac();
                break;
              case 3:
                meter_lines = (meter_lines & 0x3f) | (value << 6);
                triac_lines = (triac_lines & 0x3f) | (value << 6);
                meter.write(meter_lines);
                if ( triac.write(triac_lines, true) )
                  system->do_triac();
                break;
              case 4:
                meter_lines = (meter_lines & 0x0fc0) | value;
                meter.write(meter_lines);
                break;
            }
          }
          break;
        case 1:
          value &= 0x3f;
          // v20.1 also stores the last three, over the sound period of pattern 0
          if ( nbr >= 5 || value != outputs[6 + nbr] ) {
            if ( nbr < 5 )
              outputs[6 + nbr] = value;
            if ( lamp.write_lines(value, 48 + nbr * 8, 8) )
              system->do_lamp();
          }
          break;
        case 2:
          if ( PCLReelType < 2 && nbr < 4 )
            if ( reel.write_swapped(~value, nbr) )
              system->do_reel();
          break;
        case 3:
        case 4:
          if ( seg7.write_bcd(value & 0x0f, column - 3, true, false) )
            system->do_led_display();
          break;
        case 5:
          sprintf(buffer, "Strobe ? %d %02X @ %04x", nbr, value, PC.w.l);
          DataWindow->AddMessage(buffer, 0xb0);
          break;
        case 6:
          if ( (sound_latch ^ value) & 0x3f ) {
            sound_latch = value & 0x3f;
            sound_period = (int)periods[sound_latch];
            if ( sound_timer <= 0 && sound_period )
              sound_timer = sound_period;
          }
          break;
        case 7:
          if ( (sound_latch2 ^ value) & 0x3f ) {
            sound_latch2 = value & 0x3f;
            sprintf(buffer, "Sound 2 %02X @ %04x", sound_latch2, PC.w.l);
            DataWindow->AddMessage(buffer, 0xb0);
          }
          break;
      }
      break;
    default:
      sprintf(buffer, "Write %02x to %04x @ %04x", value, offset, PC.w.l);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  // v20.1 passes only the lowest 3 bits of the address for lamps and reels
  if ( write_list.count )
    check_write(offset, value, PC.w.l);
}
// 5441e0
//---------------------------------------------------------------------------

void __fastcall PCLMAXI::serial_out(Byte level)
{
  sprintf(buffer, "SOUT %02x @ %04x", level, PC.w.l);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 544638
//---------------------------------------------------------------------------

bool __fastcall PCLMAXI::serial_in(void)
{
  sprintf(buffer, "SIN @ %04x", PC.w.l);
  DataWindow->AddMessage(buffer, 0xb0);
  return false;
}
// 544670
//---------------------------------------------------------------------------

void __fastcall PCLMAXI::halt(Byte level)
{
  sprintf(buffer, "Halt %d @ %04x", level, PC.w.l);
  DataWindow->AddMessage(buffer, 0xb0);
}
// 5446a4
//---------------------------------------------------------------------------

bool __fastcall PCLMAXI::sense_a(void)
{
  return irq || button;
}
// 5446dc
//---------------------------------------------------------------------------

bool __fastcall PCLMAXI::sense_b(void)
{
  return false;
}
// 5446f4
//---------------------------------------------------------------------------

void __fastcall PCLMAXI::flags_out(Byte flags)
{
  if ( flags & 2 )
    irq = false;
}
// 5446f8
//---------------------------------------------------------------------------

int PCLMAXI::disasm(int pc, char *buff, char **labels, int)
{
  return disassemble(buff, pc, memory, memory, NULL);
}
// 544708
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 544724
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 544730
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 54473c
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 544748
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 544754
//---------------------------------------------------------------------------

bool __fastcall TPCLMAXI::AutoLamp(int nbr, int &reel, int &symbol)
{
  if ( (unsigned int)nbr >= 9 )
    return false;
  reel = nbr / 3;
  symbol = nbr % 3;
  return true;
}
// 544760
//---------------------------------------------------------------------------

int PCLMAXI::getpc(void)
{
  return PC.w.l;
}
// 544798
//---------------------------------------------------------------------------

int PCLMAXI::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
    case 1:
      return 0x10000;
    case 2:
      return 0x100;
  }
  return 0;
}
// 5447a0
//---------------------------------------------------------------------------

int PCLMAXI::getmemory(unsigned int address, int, int)
{
  if ( address < 0x1000 )
    return memory[address];
  if ( address < 0x1400 )
    return ram[address & 0xff];
  if ( address < 0x1800 )
    return nvram[address & 0x3f];
  return -1;
}
// 5447b8
//---------------------------------------------------------------------------

// Not the RAM, although getmemory reads it
void PCLMAXI::setmemory(int address, Byte value, int)
{
  if ( (unsigned int)address < 0x2000 )
    memory[address] = value;
}
// 544808
//---------------------------------------------------------------------------

void PCLMAXI::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
  memset(nvram, 0, sizeof(nvram));
}
// 544820
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::ClearRAM(void)
{
  board.ClearRAM();
}
// 544850
//---------------------------------------------------------------------------

void PCLMAXI::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[52];

  if ( strlen(text) < 46 )
    strncat(text, "                                             ", 46 - strlen(text));
  sprintf(line, "   %02x %04x %04x %04x %02X %02X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]);
  strcat(text, line);
}
// 544868
//---------------------------------------------------------------------------

void __fastcall TPCLMAXI::SetState(char state)
{
  board.state = state;
}
// 5448d0
//---------------------------------------------------------------------------

char __fastcall TPCLMAXI::GetState(void)
{
  return board.state;
}
// 5448d8
//---------------------------------------------------------------------------
