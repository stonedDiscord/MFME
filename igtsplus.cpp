//---------------------------------------------------------------------------
//	igtsplus.cpp
//
//	IGT S Plus
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "igtsplus.h"
#include "diag.h"
#include "sample.h"
#include "shared.h"

/*
 External data space
 0000 input shift register, latch for the output shift register
 1000 RAM, first half       5000 EEPROM, reel optos
 2000 digit and its value   6000 write: takes the outputs over
 3000 68681                 7000 RAM, second half
 4000 AY-3-8910             8000 second ROM
 Port 1 drives the reels and the digit strobes, port 3 bits 2 and 3 are inputs.
*/

#define CLOCK			833000		// 10 MHz / 12
#define SOUND_CLOCK		1250000
#define DUART_CLOCK		10000000
#define METER_TIME		5000
#define HOPPER_TIME		833
#define SCAN_TIME		128
#define COIN_READS		10

#define OUT_COIN		0x00001000	// coin lockout and lamp 16
#define OUT_LAMPS		0x000fc3fe
#define OUT_DOOR		0x00100000
#define OUT_METERS		0x07e00000
#define OUT_HOPPER		0x10002000

extern char buffer[];

static const unsigned int lamp_bits[15] = {				// a85ab4
  0x00004, 0x00002, 0x00008, 0x00010, 0x00040, 0x00080, 0x00100, 0x00020,
  0x00200, 0x08000, 0x10000, 0x20000, 0x40000, 0x80000, 0x04000
};

static const unsigned int meter_bits[6] = {				// a85afc
  0x0200000, 0x0400000, 0x0800000, 0x1000000, 0x2000000, 0x4000000
};

static const int coin_optos[7] = { 0, 1, 3, 7, 6, 4, 0 };	// a85b14
//---------------------------------------------------------------------------

IGTSPLUS::IGTSPLUS()
  : coins(0)
{
}
// 4df124
//---------------------------------------------------------------------------

__fastcall TIGTSPlus::TIGTSPlus(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                                TStringList *AROM_list, TStringList *AROM_list2)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, AROM_list2, NULL)
{
  board_type = IGT_SPLUS;
  has_debugger = IGT_SPLUS;
  SetProcess(&board, NULL);
  board.clock = CLOCK;
  board.reel.parent = this;
  board.channel = 0;
  board.gi.AY8910_set_clock(board.clock, SOUND_CLOCK);
  board.reset();
  board.coins.SetTimes(80, 20, 120, 1);
  SetCoinTimes(-1, 100, 5, 0);
}
// 4dee34
//---------------------------------------------------------------------------

int __fastcall TIGTSPlus::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 4defb0
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
  TSystem::saveram(snapshot, board.eeprom.memory(), E24C04_SIZE, NULL, 0, "eep");
}
// 4defc0
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::InitReels(bool)
{
  SetReels(&board.reel, 5, 0x1c, 0);
}
// 4df07c
//---------------------------------------------------------------------------

int __fastcall TIGTSPlus::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.memory, false, sizeof(board.memory), 0, 0);
  return LoadROMs(ROMList2, board.memory2, false, sizeof(board.memory2), 0, 0);
}
// 4df094
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
  LoadRAM("eep", board.eeprom.memory(), E24C04_SIZE, NULL, 0, true);
}
// 4df0dc
//---------------------------------------------------------------------------

void IGTSPLUS::hard_reset(Byte)
{
  meter_timer = 0;
  reset();
  meter.reset();
  coins.reset();
  gi.AY8910_reset(1);
  fm.reset();
  eeprom.reset();
  duart.reset(1);
  duart.set_clock(DUART_CLOCK);
  old_outputs = 0;
  old_toggled = 0;
  reel.step_mask(0, 1);
  scan_prescaler = 0;
  scan_timer = 0;
  scan_ready = true;
  unk7dbd40 = true;
  column = 0;
  unk7dbd30 = 0;
  irq = false;
  hopper_timer = 0;
}
// 4df214
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::hard_reset(void)
{
  board.hard_reset(1);
}
// 4df2e0
//---------------------------------------------------------------------------

int IGTSPLUS::execute(void)
{
  int time, i;

  if ( meter_timer >= METER_TIME ) {
    if ( meter.update() )
      system->do_meter();
    meter_timer -= METER_TIME;
  }
  if ( hopper_timer >= HOPPER_TIME ) {
    hopper_timer -= HOPPER_TIME;
    coins.update();
  }

  trace_ptr->pc = pc;
  ((int *)trace_ptr)[0x16] = 0;
  time = step();
  hopper_timer += time;
  for ( i = 0; i < time; i++ )
    if ( gi.tick() )
      synth[0].update(sound_cycles + i, gi.output);
  meter_timer += time;
  if ( duart.active )
    duart.tick(time * 12);
  if ( eeprom.write_time )
    eeprom.tick(time);

  scan_prescaler += time * 12;
  if ( scan_prescaler >= 16 ) {
    if ( scan_ready ) {
      scan_timer += scan_prescaler >> 4;
      if ( scan_timer >= SCAN_TIME ) {
        scan_timer -= SCAN_TIME;
        scan_ready = false;
        outputs = (outputs << 8) | latch;
      }
    }
    scan_prescaler &= 15;
  }
  if ( duart.isr & duart.imr ) {
    if ( !irq ) {
      irq = true;
      set_irq_line(MCS51_INT0_LINE, 1);
    }
  } else if ( irq ) {
    irq = false;
    set_irq_line(MCS51_INT0_LINE, 0);
  }
  if ( duart.tx_ready[0] ) {
    sprintf(buffer, "recva %02x %c", duart.tx_data[0], duart.tx_data[0]);
    DataWindow->AddMessage(buffer, 0xb0);
    duart.tx_ready[0] = false;
  }
  if ( duart.tx_ready[1] ) {
    sprintf(buffer, "recvb %02x %c", duart.tx_data[1], duart.tx_data[1]);
    DataWindow->AddMessage(buffer, 0xb0);
    duart.tx_ready[1] = false;
  }
  if ( execute_list.count )
    check_execute(pc, 0);
  return time;
}
// 4df2f8
//---------------------------------------------------------------------------

void IGTSPLUS::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[80];

  if ( regs[0x16] ) {
    sprintf(line, "     %08x %08x", regs[0x16], regs[0x17]);
    strcat(text, line);
  }
}
// 4df524
//---------------------------------------------------------------------------

void IGTSPLUS::ram_write(int address, Byte value)
{
  if ( write_list.count )
    check_write(address, value, 0);
}
// 4df558
//---------------------------------------------------------------------------

// Takes over what has been shifted in
void IGTSPLUS::write_outputs(void)
{
  unsigned int changed, stopped;
  int i;

  // A lamp that is dimmed changes with every scan, only a steady one is set
  toggled = (outputs ^ old_outputs) & OUT_LAMPS;
  stopped = old_toggled & ~toggled;
  if ( stopped ) {
    for ( i = 0; i < 15; i++ )
      if ( lamp_bits[i] & stopped )
        lamp.write_pwm(i, outputs & lamp_bits[i], 0, 0);
    system->do_lamp();
  }
  old_toggled = toggled;

  changed = outputs ^ old_outputs;
  if ( changed ) {
    if ( changed & OUT_HOPPER ) {				// both lines run the motor
      if ( (outputs & OUT_HOPPER) == OUT_HOPPER )
        coins.motordrive(1);
      else if ( (old_outputs & OUT_HOPPER) == OUT_HOPPER )
        coins.motordrive(0);
    }
    if ( changed & OUT_METERS ) {
      for ( i = 0; i < 6; i++ )
        if ( changed & meter_bits[i] )
          if ( outputs & meter_bits[i] )
            meter_lines |= 1 << i;
          else
            meter_lines &= ~(1 << i);
      meter.write(meter_lines);
    }
    if ( (outputs ^ alarm) & OUT_COIN ) {
      alarm = outputs;
      if ( lamp.write_pwm(16, outputs & OUT_COIN, 0, 0) )
        system->do_lamp();
    }
    old_outputs = outputs;
  }
}
// part of 4df570
//---------------------------------------------------------------------------

void IGTSPLUS::write_data(unsigned int address, Byte value)
{
  switch ( address >> 12 ) {
    case 0:
      latch = value;
      break;
    case 1:
      ram[address & 0x0fff] = value;
      break;
    case 2:
      digit_value = ~value & 0x0f;
      digit = value >> 4;
      break;
    case 3:
      duart.write(address & 0x0f, value);
      break;
    case 4:
      if ( address & 1 )
        gi.write_bus(value, 1, 1, 0);
      else
        gi.write_bus(value, 1, 1, 1);
      break;
    case 5:
      eeprom.write(value & 4, value & 1);
      break;
    case 6:
      column = 0;
      write_outputs();
      break;
    case 7:
      ram[0x1000 + (address & 0x0fff)] = value;
      break;
  }
  if ( write_list.count )
    check_write(address, value, 0);
}
// 4df570
//---------------------------------------------------------------------------

void IGTSPLUS::write_port(int port, Byte value)
{
  if ( port != MCS51_PORT_P1 )
    return;
  if ( (port1 ^ value) & 0x1f )
    if ( reel.step_mask(~(value & 0x1f), (old_outputs & 0x20000000) ? 1 : -1) )
      system->do_reel();
  port1 = value;
  if ( (digit_strobes ^ value) & ~value & 0xe0 ) {
    if ( !(value & 0x20) )
      if ( seg7.write_bcd(digit_value, 15 - digit, false, false) )
        system->do_led_display();
    if ( !(value & 0x40) )
      if ( seg7.write_bcd(digit_value, 31 - digit, false, false) )
        system->do_led_display();
    if ( !(value & 0x80) )
      if ( seg7.write_bcd(digit_value, 47 - digit, false, false) )
        system->do_led_display();
  }
  digit_strobes = value;
}
// 4df81c
//---------------------------------------------------------------------------

Byte IGTSPLUS::read_code(unsigned int address)
{
  Byte value = memory[address];

  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 4df944
//---------------------------------------------------------------------------

void IGTSPLUS::ram_read(int address, Byte value)
{
  if ( read_list.count )
    check_read(address, value, 0);
}
// 4df968
//---------------------------------------------------------------------------

Byte IGTSPLUS::read_data(unsigned int address)
{
  Byte value = 0xff;

  switch ( address >> 12 ) {
    case 0:
      scan_ready = true;
      value = matrix[column];
      if ( column == 1 ) {
        // A coin passes the optos when the lockout is open
        if ( matrix[0] & 1 ) {
          if ( !coin_step && (old_outputs & OUT_COIN) ) {
            coin_step = 1;
            coin_timer = COIN_READS;
          }
        } else if ( coin_step >= 6 )
          coin_step = 0;
        if ( coin_timer ) {
          coin_timer--;
          if ( !coin_timer ) {
            coin_step++;
            if ( coin_step < 6 )
              coin_timer = COIN_READS;
          }
        }
        value = coins.optoread(0x10) | (matrix[1] & 0xe0) | coin_optos[coin_step];
        if ( (matrix[1] & 8) || BackDoorOpen || (old_outputs & OUT_DOOR) )
          value |= 8;
      }
      scan_timer = 0;
      column++;
      break;
    case 1:
      value = ram[address & 0x0fff];
      break;
    case 2:
      break;
    case 3:
      value = duart.read(address & 0x0f);
      break;
    case 4:
      gi.porta_in = DIP1;
      value = gi.AY8910Read();
      break;
    case 5:
      value = eeprom.read(7) | (reel.optos & 0x1f) | 0x40;
      break;
    case 6:
      sprintf(buffer, "Ram ext %02x", address - 0x6000);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
    case 7:
      value = ram[0x1000 + (address & 0x0fff)];
      break;
    default:
      value = memory2[address - 0x8000];
      break;
  }
  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 4df980
//---------------------------------------------------------------------------

Byte IGTSPLUS::read_port(int port)
{
  Byte value = 0xff;

  if ( port == MCS51_PORT_P3 ) {
    value = 0xf3;
    if ( unk7dbd40 )
      value |= 4;
    if ( scan_ready )
      value |= 8;
  }
  return value;
}
// 4dfb74
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 4dfbb4
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 4dfbc0
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 4dfbcc
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 4dfbd8
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 4dfbe4
//---------------------------------------------------------------------------

int IGTSPLUS::getpc(void)
{
  return pc;
}
// 4dfbf0
//---------------------------------------------------------------------------

int IGTSPLUS::memory_size(Byte)
{
  return 0x10000;
}
// 4dfbf8
//---------------------------------------------------------------------------

int IGTSPLUS::getmemory(unsigned int address, int, int)
{
  if ( address < sizeof(memory) )
    return memory[address];
  return -1;
}
// 4dfc00
//---------------------------------------------------------------------------

void IGTSPLUS::setmemory(int, Byte, int)
{
}
// 4dfc1c
//---------------------------------------------------------------------------

int IGTSPLUS::disasm(int address, char *buff, char **, int)
{
  return disassemble(buff, address, memory);
}
// 4dfc24
//---------------------------------------------------------------------------

void IGTSPLUS::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 4dfc50
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::ClearRAM(void)
{
  board.ClearRAM();
}
// 4dfc68
//---------------------------------------------------------------------------

void __fastcall TIGTSPlus::SetState(char state)
{
  board.state = state;
}
// 4dfc80
//---------------------------------------------------------------------------

char __fastcall TIGTSPlus::GetState(void)
{
  return board.state;
}
// 4dfc88
//---------------------------------------------------------------------------
