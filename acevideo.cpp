//---------------------------------------------------------------------------
//	acevideo.cpp
//
//	Ace video
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "acevideo.h"
#include "Diag.h"
#include "shared.h"

/*
 0000 ROM                 4400 colours of the characters
 2000 RAM                 6000 banks of the picture generator
 4000 characters          8000 inputs
 a000 lamps               a003 meters, lamps         a005 enable
 a001 lamps               a004 payout triacs, lamps  a006 sound
 a002 meters, lamps
*/

#define CLOCK			2500000
#define LINE_TIME		1500
#define BLANK_TIME		100
#define COLOUR_IRQ		12			// a character with this colour interrupts

#define BLACK			0xff000000

static const unsigned int palette[8] = {				// a47a50
  BLACK,      0xffff0000, 0xff00ff00, 0xffffffff,
  0xff0000ff, 0xffffff00, 0xffff7f00, 0xff7f3f1f
};

static const unsigned int text_palette[4] = {			// a47a70
  0xffffffff, 0xffff0000, 0xff00ff00, 0xff0000ff
};

// Start of the divider for the colours 5 to 15. v20.1 has four entries and
// uses the data that follow them for the rest, 12 needs the 0 it finds there.
static const Byte divider_start[11] = {					// a47a80
  13, 14, 15, 12, 'C', 'r', 'm', 0, 0x10, 0, 'd'
};

static const Byte lamp_base[5] = { 0x00, 0x08, 0x18, 0x20, 0x10 };	// a47a9c
//---------------------------------------------------------------------------

__fastcall TACEVIDEO::TACEVIDEO(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL)
{
  board_type = ACE_VIDEO;
  has_debugger = ACE_VIDEO;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.channel = 0;
  SetCoinTimes(-1, 100, 5, 0);
}
// 40b13c
//---------------------------------------------------------------------------

ACEVIDEO::ACEVIDEO()
{
  screen = new Gr32::TBitmap32;
  screen->DrawMode = Gr32::dmOpaque;
  screen->StretchFilter = Gr32::sfLinear;
  screen->SetSize(ACE_WIDTH, ACE_HEIGHT);
  screen->Clear();
}
// 40b2c4
//---------------------------------------------------------------------------

ACEVIDEO::~ACEVIDEO()
{
  delete screen;
}
// 40b3b4
//---------------------------------------------------------------------------

void ACEVIDEO::hard_reset(Byte)
{
  refresh = 0;
  irq = false;
  nmi = false;
  Z80_Reset();
  meter.reset();
  unk7a3908 = 0;
  line = 0;
  line_timer = 0;
  outputs2 = 0;
  outputs = 0;
  payout = 0;
  enable = 1;
}
// 40b45c
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::hard_reset(void)
{
  board.hard_reset(1);
}
// 40b4c0
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 40b4d8
//---------------------------------------------------------------------------

int __fastcall TACEVIDEO::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, sizeof(board.memory), 0, 0);
  return LoadROMs(ROMList2, board.gfx, false, sizeof(board.gfx), 0, 0);
}
// 40b544
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 40b58c
//---------------------------------------------------------------------------

int ACEVIDEO::execute(void)
{
  int time, i;
  int *regs;

  refresh++;
  if ( (refresh % 1000) == 0 )
    if ( meter.update() )
      system->do_meter();
  if ( blank_timer <= 0 && blank )
    blank = false;
  if ( line_timer <= 0 ) {
    if ( draw_line() ) {
      system->do_video2();
      changed = 0;
    }
    line_timer = LINE_TIME;
    for ( i = 0; i < ACE_ROWS; i++ )
      if ( colours[line + i * ACE_LINES] == COLOUR_IRQ ) {
        irq = true;
        break;
      }
    line++;
    if ( line >= ACE_LINES ) {
      line = 0;
      blank = true;
      blank_timer = BLANK_TIME;
    }
  }

  trace_ptr->pc = R.PC.W.l;
  time = Z80_Step();
  if ( sound_timer > 0 ) {
    sound_timer -= time;
    if ( sound_timer <= 0 ) {
      i = sound_timer + time;
      sound_level ^= 0x4000;
      sound_timer += sound_period;
      if ( !sound_period )
        sound_level = 0;
      synth[0].update(sound_cycles + i, sound_level);
    }
  }
  blank_timer -= time;
  line_timer -= time;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    regs[2] = R.AF.B.l;
    regs[3] = R.AF.B.h;
    regs[4] = R.BC.W.l;
    regs[5] = R.DE.W.l;
    regs[6] = R.HL.W.l;
    regs[7] = R.SP.W.l;
  }
  if ( execute_list.count )
    check_execute(R.PC.W.l, 0);
  return time;
}
// 40b5a8
//---------------------------------------------------------------------------

byte __fastcall ACEVIDEO::Z80_In(word)
{
  return 0xff;
}
// 40b754
//---------------------------------------------------------------------------

void __fastcall ACEVIDEO::Z80_Out(word, byte)
{
  irq = false;
}
// 40b758
//---------------------------------------------------------------------------

// v20.1 has a table for this at b181bc

static Byte swap_switches(Byte value)
{
  return (Byte)(((value & 0x01) << 3) | ((value & 0x02) << 1) | ((value & 0x04) << 2) |
                ((value & 0x08) >> 2) | ((value & 0x10) >> 4) | (value & 0xe0));
}
//---------------------------------------------------------------------------

byte __fastcall ACEVIDEO::Z80_RDMEM(word A)
{
  Byte value = 0;
  Byte mask;

  switch ( A >> 13 ) {
    case 0:
      value = memory[A];
      break;
    case 1:
      value = ram[A & 0xff];
      break;
    case 2:
      if ( A < 0x4400 )
        value = chars[A - 0x4000];
      else if ( A < 0x4800 )
        value = colours[A - 0x4400];
      break;
    case 4:
      mask = (Byte)(1 << (A & 7));
      if ( matrix[0] & mask )
        value |= 0x01;
      if ( matrix[1] & mask )
        value |= 0x02;
      if ( matrix[2] & mask )
        value |= 0x04;
      if ( swap_switches(DIP1) & mask )
        value |= 0x08;
      if ( swap_switches(DIP2) & mask )
        value |= 0x10;
      if ( !blank )
        value |= 0x20;
      value = (Byte)~value;
      break;
    default:
      sprintf(buffer, "Read BYTE from %04x @ %04x", A, R.PC.W.l);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  if ( read_list.count )
    check_read(A, value, R.PC.W.l);
  return value;
}
// 40b760
//---------------------------------------------------------------------------

void __fastcall ACEVIDEO::Z80_WRMEM(word A, byte V)
{
  switch ( A >> 13 ) {
    case 1:
      ram[A & 0xff] = V;
      break;
    case 2:
      if ( A < 0x4400 )
        chars[A - 0x4000] = V;
      else if ( A < 0x4800 )
        colours[A - 0x4400] = V;
      break;
    case 3:
      bank[A & 7] = (Byte)(V & 0x0f);
      break;
    case 5:
      if ( (A & 7) < 5 )
        if ( lamp.write_lines(V, lamp_base[A & 7], 8) )
          system->do_lamp();
      switch ( A & 7 ) {
        case 0:
        case 1:
          break;
        case 2:
          if ( V != outputs ) {
            if ( (outputs ^ V) & 0x2e )
              meter.write((Word)(((outputs2 & 1) << 8) | (V & 0x2e)));
            outputs = V;
          }
          break;
        case 3:
          if ( V != outputs2 ) {
            if ( (outputs2 ^ V) & 1 )
              meter.write((Word)(((V & 1) << 8) | (outputs & 0x2e)));
            outputs2 = V;
          }
          break;
        case 4:
          if ( V != payout ) {
            payout = V;
            triac.write(V, true);
          }
          break;
        case 5:
          if ( enable != (V & 1) )
            enable = (Byte)(V & 1);
          break;
        case 6:
          sound_period = (0xff - ((V & 0x3f) * 4 + 3)) << 6;
          if ( sound_timer <= 0 )
            sound_timer = sound_period;
          break;
        default:
          sprintf(buffer, "Write BYTE %02x to %04x @ %04x", V, A, R.PC.W.l);
          DataWindow->AddMessage(buffer, 0xb0);
          break;
      }
      break;
    case 6:
      break;
    default:
      sprintf(buffer, "Write BYTE %02x to %04x @ %04x", V, A, R.PC.W.l);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
  if ( write_list.count )
    check_write(A, V, 0);
}
// 40b88c
//---------------------------------------------------------------------------

int __fastcall ACEVIDEO::Z80_Interrupt(void)
{
  int result = Z80_IGNORE_INT;

  if ( nmi )
    result = Z80_NMI_INT;
  else if ( irq ) {
    result = 0xff;
    if ( R.IFF1 )
      irq = false;
  }
  nmi = false;
  return result;
}
// 40bb28
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 40bb64
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 40bb70
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 40bb7c
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::UpdateVideo2(void)
{
  UpdateScreens(board.screen);
}
// 40bb88
//---------------------------------------------------------------------------

int ACEVIDEO::getpc(void)
{
  return R.PC.W.l;
}
// 40bb94
//---------------------------------------------------------------------------

int ACEVIDEO::memory_size(Byte space)
{
  switch ( space ) {
    case 0:
    case 1:
      return 0x10000;
    case 2:
      return 0x100;
    case 9:
      return 0x2000;
  }
  return 0;
}
// 40bb9c
//---------------------------------------------------------------------------

int ACEVIDEO::getmemory(unsigned int address, int space, int)
{
  switch ( (Byte)space ) {
    case 0:
    case 1:
      if ( address < 0x2000 )
        return memory[address];
      if ( address < 0x2100 )
        return ram[address - 0x2000];
      if ( address >= 0x4000 && address < 0x4400 )
        return chars[address - 0x4000];
      if ( address >= 0x4400 && address < 0x4800 )
        return colours[address - 0x4400];
      if ( address >= 0x6000 && address < 0x6006 )
        return bank[address - 0x6000];
      break;
    case 9:
      if ( address < 0x2000 )
        return gfx[address];
      break;
  }
  return -1;
}
// 40bbc0
//---------------------------------------------------------------------------

void ACEVIDEO::setmemory(int address, Byte value, int space)
{
  unsigned int offset = address;

  switch ( (Byte)space ) {
    case 0:
    case 1:
      if ( offset < 0x2100 )
        ram[offset & 0xff] = value;
      else if ( offset >= 0x4000 && offset < 0x4400 )
        chars[offset - 0x4000] = value;
      else if ( offset >= 0x4400 && offset < 0x4800 )
        colours[offset - 0x4400] = value;
      else if ( offset >= 0x6000 && offset < 0x6006 )
        bank[offset - 0x6000] = (Byte)(value & 0x0f);
      break;
    case 9:
      if ( offset < 0x2000 )
        gfx[offset] = value;
      break;
  }
}
// 40bc78
//---------------------------------------------------------------------------

int ACEVIDEO::disasm(int pc, char *buff, char **labels, int)
{
  return Z80_Dasm(&memory[pc], buff, pc, labels);
}
// 40bd18
//---------------------------------------------------------------------------

int ACEVIDEO::getstack(void)
{
  return R.SP.W.l;
}
// 40bd38
//---------------------------------------------------------------------------

int ACEVIDEO::getstacktop(void)
{
  return 0x2020;
}
// 40bd40
//---------------------------------------------------------------------------

void ACEVIDEO::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 40bd48
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::ClearRAM(void)
{
  board.ClearRAM();
}
// 40bd60
//---------------------------------------------------------------------------

void ACEVIDEO::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[60];

  if ( strlen(text) < 46 )
    strncat(text, "                                        ", 46 - strlen(text));
  sprintf(line, "   %02x %02x %04x %04x %04X %04X",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7]);
  strcat(text, line);
}
// 40bd78
//---------------------------------------------------------------------------

void __fastcall TACEVIDEO::SetState(char state)
{
  board.state = state;
}
// 40bdd8
//---------------------------------------------------------------------------

char __fastcall TACEVIDEO::GetState(void)
{
  return board.state;
}
// 40bde0
//---------------------------------------------------------------------------

inline void ACEVIDEO::plot(unsigned int *pixel, unsigned int value)
{
  if ( *pixel != value ) {
    *pixel = value;
    changed++;
  }
}
//---------------------------------------------------------------------------

// Draws a line of characters. The picture is on its side, so the characters
// follow each other from the bottom to the top and each pixel is two high.
// Colours below 4 show a character, 5 to 7 the picture generator. A colour with
// bit 3 set loads the generator: first the position, then bank offset.
// Returns the number of changed pixels after the last line.

int ACEVIDEO::draw_line(void)
{
  unsigned int *pixel, value, foreground;
  bool second = false;
  int column, row, i;
  Byte chr, data;

  bank_ptr = bank;
  gfx_ptr = gfx;
  offset = 0;
  position = 0;
  for ( column = 0; column < 8; column++ ) {
    plane2 = 0;
    plane1 = 0;
    plane0 = 0;
    pixel = (unsigned int *)screen->Bits + (ACE_HEIGHT - 1) * ACE_WIDTH + line * 8 + column;
    for ( row = 0; row < ACE_ROWS; row++ ) {
      chr = chars[line + row * ACE_LINES];
      colour = colours[line + row * ACE_LINES];
      if ( colour < 4 ) {
        data = gfx[0x1800 + chr * 8 + column];
        foreground = text_palette[colour & 3];
        for ( i = 0; i < 16; i++, pixel -= ACE_WIDTH ) {
          plot(pixel, data & 0x80 ? foreground : BLACK);
          if ( i & 1 )
            data <<= 1;
        }
      } else if ( colour >= 5 && colour <= 7 ) {
        for ( i = 0; i < 16; i++, pixel -= ACE_WIDTH ) {
          value = palette[(plane0 >> 7) | ((plane1 >> 6) & 2) | ((plane2 >> 5) & 4)];
          plot(pixel, value);
          shift(2, (Byte)column);
        }
      } else {
        for ( i = 0; i < 16; i++, pixel -= ACE_WIDTH )
          plot(pixel, BLACK);
        if ( colour & 8 ) {
          if ( second ) {
            offset = (Byte)((chr & 3) << 5);
            position += (Byte)((chr & 4) << 2);
            divider = 15;
            shift(12, (Byte)column);
          } else
            position = (Byte)(chr & 0x0f);
          second = !second;
        }
      }
    }
  }
  return line == ACE_LINES - 1 ? changed : 0;
}
// 40bde8
//---------------------------------------------------------------------------

// Clocks the picture generator

void ACEVIDEO::shift(int count, Byte column)
{
  const Byte *ptr;
  int i;

  for ( i = 0; i < count; i++ )
    if ( divider == 15 ) {
      divider = colour < 16 ? divider_start[colour - 5] : (Byte)0;
      if ( (position & 7) == 7 ) {
        ptr = gfx_ptr + (Byte)(bank_ptr[position >> 5] ^ 0x0f) * 0x80;
        ptr += (Byte)(((position >> 3) & 3) + offset + column * 4);
        plane0 = ptr[0];
        plane1 = ptr[0x800];
        plane2 = ptr[0x1000];
      } else {
        plane0 <<= 1;
        plane1 <<= 1;
        plane2 <<= 1;
      }
      position++;
    } else
      divider++;
}
// 40c050
//---------------------------------------------------------------------------
