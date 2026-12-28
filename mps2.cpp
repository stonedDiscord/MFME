//---------------------------------------------------------------------------
//	mps2.cpp
//
//	JPM MPS2
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mps2.h"
#include "diag.h"
#include "effects.h"
#include "shared.h"

/*
 0000 - bfff program
 c000 PPI 26: outputs, digits, meters
 c004 PPI 21: switches, hopper
 c008 PPI 22: switches, DIP switches, sound
 c00c PPI 25: lamps, column
 e800 - efff RAM
 f000 - f0fb RAM of the processor

 CRU 000 second DUART: datapak
     020 status, cleared by writing
     040 first DUART: reel units
     060 watchdog, enables
*/

#define ROM_SIZE			0xc000
#define RAM_START			0xe800
#define RAM_END				0xf000
#define INTERNAL_START		0xf000
#define INTERNAL_END		0xf0fc
#define TIMER_ADDR			0xfffa
#define VECTOR_ADDR			0xfffc
#define UPDATE_CYCLES		4000
#define HOPPER_CYCLES		1500
#define ALARM_CYCLES		1500
#define WATCHDOG_CYCLES		1000000
#define ALARM_LEVEL			0x3fff
#define SOUND_CLOCK			1500000
#define HOPPER_ABSENT		0x40	// bit of Hoppers
#define REEL_EFFECT			0x15

#define ST_POWER_FAIL		0x01
#define ST_WATCHDOG			0x02
#define ST_ACCESS			0x04
#define ST_CLEAR_DOWN		0x08

// Commands of the reel units

#define REEL_RUN			2
#define REEL_ENABLE			6
#define REEL_STATUS			7
#define REEL_POSITION		8
#define REEL_VERSION		9
#define REEL_SPEED			10
#define FIRST_SPEED			0x86
#define NBR_SPEEDS			6

// Cycles of a step. The last step of a run uses the entry in front of the ramp.

static const int ramps[NBR_SPEEDS + 1][4] = {			// ac5be4
  {     0,     0,     0, 16367 },
  { 40000, 20000, 10000,  5750 },
  { 60416, 25000, 12500,  6150 },
  { 60000, 30000, 15000,  6550 },
  { 72000, 36000, 18000,  9000 },
  { 84000, 42000, 21000, 10500 },
  { 69000, 48000, 27500, 18750 }
};
//---------------------------------------------------------------------------

__fastcall TMPS2::TMPS2(TCanvasPanel *ACanvas, String AGame, String AGamePath,
                        TStringList *AROM_list)
  : TSystem(ACanvas, AGame, AGamePath, AROM_list, NULL, NULL)
{
  board_type = JPM_MPS2;
  has_debugger = JPM_MPS2;
  SetProcess(&board, NULL);
  board.debugr::clock = 1500000;
  board.reel.parent = this;
  board.channel = 0;
  board.duart1.OnTransmit = board.duart1_transmit;
  board.duart2.OnTransmit = board.duart2_transmit;
  board.pak.set_clock(board.debugr::clock);
  SetCoinTimes(2, 80, 20, 80);
}
// 5bee0c
//---------------------------------------------------------------------------

int __fastcall TMPS2::GetReelPosition(int nbr)
{
  return board.reel.reel[nbr].pos;
}
// 5befa0
//---------------------------------------------------------------------------

void __fastcall TMPS2::saveram(int snapshot)
{
  TSystem::saveram(snapshot, board.ram, sizeof(board.ram), NULL, 0, "ram");
}
// 5befb0
//---------------------------------------------------------------------------

void __fastcall TMPS2::InitReels(bool state)
{
  SetReels(&board.reel, 6, 3, 0);
  if ( state )
    do_autolamp();
}
// 5bf01c
//---------------------------------------------------------------------------

int __fastcall TMPS2::load_roms(void)
{
  board.rom_size = LoadROMs(ROMList, board.rom, false, sizeof(board.rom), 0, 0);
  return board.rom_size;
}
// 5bf048
//---------------------------------------------------------------------------

void __fastcall TMPS2::load_ram(void)
{
  LoadRAM("ram", board.ram, sizeof(board.ram), NULL, 0, true);
}
// 5bf074
//---------------------------------------------------------------------------

MPS2::MPS2()
  : hopper(1, 100, 150)
{
}
// 5bf090
//---------------------------------------------------------------------------

void MPS2::hard_reset(Byte)
{
  int i;

  refresh = 0;
  motor_count = 0;
  reset(NULL, TMS9995_ID);
  meter.reset();
  duart1.reset(1, debugr::clock);
  duart1.set_loop(true);
  duart2.reset(2, debugr::clock);
  seg7.reset(true);
  inhibits = 0x0f;
  outputs = 0;
  hopper.reset();
  sn.reset();
  sn.set_clock(debugr::clock, SOUND_CLOCK);
  nmi_enable = 0;
  ppi21.reset();
  ppi22.reset();
  ppi25.reset();
  ppi26.reset();
  motor_on = false;
  reel.reset();
  for ( i = 0; i < 2; i++ ) {
    unit[i].count = 0;
    unit[i].address = 0x40 << i;
    unit[i].first = i * 4;
    unit[i].steps = 0;
    unit[i].ramp = ramps[1];
  }
  column = 0;
  alarm_timer = 0;
  watchdog = 0;
  status = 0;
  nmi_active = false;
  memset(history, 0, sizeof(history));
  for ( i = 0; i < 4; i++ )
    history_ptr[i] = history[i];
  hopper_timer = 0;
  lamp.write_lines(0, 0x100, 8);
  lamp.write_lines(0, 0x108, 8);
  lamp.write_lines(0, 0x110, 4);
  system->do_lamp();
}
// 5bf1b8
//---------------------------------------------------------------------------

void __fastcall TMPS2::hard_reset(void)
{
  board.hard_reset(1);
}
// 5bf3b8
//---------------------------------------------------------------------------

int MPS2::execute(void)
{
  int time, i;
  int *regs;
  bool moved;

  if ( refresh >= UPDATE_CYCLES ) {
    refresh -= UPDATE_CYCLES;
    if ( meter.update() )
      system->do_meter();
    motor_count++;
    if ( motor_count >= 10 ) {
      motor_count = 0;
      if ( motor_on )
        if ( reel.advance(&reel.reel[4]) )
          system->do_reel();
    }
  }
  if ( hopper_timer >= HOPPER_CYCLES ) {
    hopper_timer -= HOPPER_CYCLES;
    hopper.update();
  }
  trace_ptr->pc = PC;
  time = execute_one();
  if ( !time )
    DataWindow->AddMessage(0xb0, "cycles = 0! @ %04x", PC);
  hopper_timer += time;
  refresh += time;
  if ( trace_on ) {
    regs = (int *)trace_ptr;
    for ( i = 0; i < 16; i++ )
      regs[2 + i] = readword(WP + i * 2);
    regs[0x16] = WP;
    regs[0x17] = STATUS;
  }
  moved = false;
  for ( i = 0; i < 2; i++ )
    if ( unit[i].steps && step_reels(&unit[i], time) )
      moved = true;
  if ( moved )
    system->do_reel();
  duart1.tick(time);
  duart2.tick(time);
  pak.tick(time);
  for ( i = 0; i < time; i++ )
    if ( sn.tick() )
      synth[0].update(sound_cycles + i, sn.value);
  if ( alarm_timer ) {
    alarm_timer -= time;
    if ( alarm_timer <= 0 ) {
      alarm_timer = 0;
      synth[1].update(sound_cycles, 0);
    }
  }
  if ( watchdog > 0 ) {
    watchdog -= time;
    if ( watchdog <= 0 )
      status |= ST_ACCESS | ST_CLEAR_DOWN;
  }
  if ( matrix[10] & 1 )
    status |= ST_CLEAR_DOWN;
  if ( status && nmi_enable ) {
    if ( !nmi_active ) {
      set_irq_line(TMS_LOAD_LINE, 1);
      nmi_active = true;
    }
  } else
    nmi_active = false;
  update_irq();
  if ( execute_list.count )
    check_execute(PC, 0);
  return time;
}
// 5bf3d0
//---------------------------------------------------------------------------

void MPS2::update_irq(void)
{
  set_irq_line(0, duart1.pending || duart2.pending);
}
// 5bf65c
//---------------------------------------------------------------------------

void __fastcall MPS2::duart1_transmit(Byte data)
{
  duart1.receive(data);
  if ( reel_enable && reel_byte(data) )
    duart1.TxReply(reply, reply_length);
}
// 5bf688
//---------------------------------------------------------------------------

void __fastcall MPS2::duart2_transmit(Byte data)
{
  if ( DatapakPort == 2 ) {
    DataWindow->AddMessage(0xb0, "<- Duart2 %02x(%c)", data, data);
    duart2.TxReply(&data, 1);
  } else
    pak.receive(data, cycles);
}
// 5bf6cc
//---------------------------------------------------------------------------

void MPS2::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[1000];
  int length = strlen(text);

  if ( length < 56 )
    strncat(text, "                                                  ", 56 - length);
  sprintf(line, "   R0 %04x R1 %04x R2 %04x R3 %04x R4 %04x R5 %04x R6 %04x R7 %04x R8 %04x"
                " R9 %04x R10 %04x R11 %04x R12 %04x R13 %04x R14 %04x R15 %04x WP %04x ST %04x",
          regs[2], regs[3], regs[4], regs[5], regs[6], regs[7], regs[8], regs[9], regs[10],
          regs[11], regs[12], regs[13], regs[14], regs[15], regs[16], regs[17],
          regs[0x16], regs[0x17]);
  strcat(text, line);
}
// 5bf728
//---------------------------------------------------------------------------

// Part of the functions that access the bus

void MPS2::access_error(void)
{
  if ( errors )
    state = MS_EXECUTE_BP;
}
//---------------------------------------------------------------------------

Byte MPS2::readport(Word address)
{
  switch ( address & 0xffe0 ) {
    case 0x00:
      return duart2.read(address & 0x1f);
    case 0x20:
      switch ( address & 0x1f ) {
        case 0:
          return !(status & ST_POWER_FAIL);
        case 1:
          return !(status & ST_WATCHDOG);
        case 2:
          return !(status & ST_ACCESS);
        case 3:
          return !(status & ST_CLEAR_DOWN);
        case 4:
        case 5:
          return 0;
        case 6:
          return !duart1.pending;
        case 7:
          return !duart2.pending;
      }
      break;
    case 0x40:
      return duart1.read(address & 0x1f);
    case 0x60:
      return 1;
  }
  access_error();
  return 0;
}
// 5bf7c0
//---------------------------------------------------------------------------

// Part of 5bf910

void MPS2::write_enable(Byte &flag, Byte value, const char *text)
{
  if ( value != flag ) {
    flag = value;
    DataWindow->AddMessage(0xb0, text, value);
  }
}
//---------------------------------------------------------------------------

void MPS2::writeport(Word address, Byte value)
{
  switch ( address & 0xffe0 ) {
    case 0x00:
      duart2.write(address & 0x1f, value);
      update_irq();
      break;
    case 0x20:
      if ( (address & 7) < 4 )
        status &= ~(1 << (address & 7));
      else
        access_error();
      break;
    case 0x40:
      duart1.write(address & 0x1f, value);
      update_irq();
      break;
    case 0x60:
      switch ( address & 7 ) {
        case 0:
          watchdog_strobe = value;
          if ( !value )
            watchdog = WATCHDOG_CYCLES;
          break;
        case 1:
          write_enable(ram_enable, value, "RAM enable %d");
          break;
        case 2:
          if ( alarm != value && value ) {
            synth[1].update(sound_cycles, ALARM_LEVEL);
            alarm_timer = ALARM_CYCLES;
          }
          alarm = value;
          break;
        case 3:
          write_enable(nmi_enable, value, "NMI enable %d");
          break;
        case 4:
          write_enable(reel_enable, value, "REEL enable %d");
          break;
        case 5:
          write_enable(io_enable, value, "IO enable %d");
          break;
        case 6:
          bb_ptr = value;
          break;
        case 7:
          diag_led = value;
          break;
      }
      break;
    default:
      access_error();
      break;
  }
}
// 5bf910
//---------------------------------------------------------------------------

// v20.1 passes an undefined value to the breakpoints for the internal RAM

Byte MPS2::read(Word address)
{
  Byte value = 0xff;

  if ( address < ROM_SIZE )
    value = rom[address];
  else if ( address >= RAM_START && address < RAM_END )
    value = ram[address - RAM_START];
  else if ( (address & 0xfff0) == 0xc000 )
    switch ( (address & 0x0c) >> 2 ) {
      case 0:
        value = ppi26.read(address & 3);
        break;
      case 1:
        if ( !(Hoppers & HOPPER_ABSENT) )
          matrix[3] = (matrix[3] & 0x7f) | (hopper.opto(0, false) << 7);
        if ( MotorReel == 1 )
          ppi21.porta_in = ~(matrix[3] | ((reel.optos & 0x10) ? 0x40 : 0));
        else
          ppi21.porta_in = ~matrix[3];
        ppi21.portb_in = ~((matrix[2] >> 3) | (matrix[0] << 5));
        ppi21.portc_in = ~((matrix[0] >> 3) | (matrix[1] << 5));
        value = ppi21.read(address & 3);
        break;
      case 2:
        ppi22.porta_in = ~((matrix[1] >> 3) | (matrix[2] << 5));
        ppi22.portb_in = 0xff;
        if ( nmi_enable )
          if ( !(ppi22.portc & 2) )
            ppi22.portb_in = ~DIP1;
          else if ( !(ppi22.portc & 1) )
            ppi22.portb_in = ~DIP2;
        ppi22.portc_in = (RotaryMPS2 << 4) ^ 0xf0;
        value = ppi22.read(address & 3);
        break;
      case 3:
        value = ppi25.read(address & 3);
        break;
    }
  else if ( address < INTERNAL_START || address > INTERNAL_END )
    access_error();
  if ( read_list.count )
    check_read(address, value, PC);
  return value;
}
// 5bfb50
//---------------------------------------------------------------------------

Byte MPS2::read_immediate(Word address, Byte)
{
  if ( address < ROM_SIZE )
    return rom[address];
  if ( address >= RAM_START && address < RAM_END )
    return ram[address - RAM_START];
  return 0xff;
}
// 5bfd88
//---------------------------------------------------------------------------

Word MPS2::read16(Word)
{
  return 0xff;
}
// 5bfdbc
//---------------------------------------------------------------------------

// The functions that follow are parts of 5bfdc8

void MPS2::write_meters(void)
{
  meter.write((ppi26.portc << 1) | ((ppi22.portc & 8) >> 3));
}
//---------------------------------------------------------------------------

void MPS2::write_outputs(void)
{
  int lines, low;

  if ( (ppi26.portb_changed & 0x81) || (ppi26.porta_changed & 0x0f) ) {
    if ( !(ppi26.porta & 8) && nmi_enable )
      outputs = (ppi26.portb & 1) | ((ppi26.porta & 7) << 1) | ((ppi26.portb & 0x80) >> 3);
    else
      outputs = 0;
    if ( lamp.write_lines(outputs, 0x108, 8) )
      system->do_lamp();
    if ( triac.write(outputs, true) )
      system->do_triac();
  }
  if ( ppi26.porta_changed & 0xf0 ) {
    inhibits = ppi26.porta >> 4;
    if ( lamp.write_lines(~(ppi26.porta >> 4), 0x110, 4) )
      system->do_lamp();
    DataWindow->AddMessage(0xb0, "Inhibits %02x @ %04x", ~inhibits & 0x0f, PC);
  }
  if ( (ppi26.portb_changed & 0x81) || ppi26.porta_changed ) {
    lines = ppi26.porta & 0xf0;
    if ( !(ppi26.porta & 8) ) {
      low = ((ppi26.porta & 1) << 3) + ((ppi26.porta & 2) << 1) + ((ppi26.porta & 4) >> 1);
      lines |= (((ppi26.portb & 0x80) >> 7) + ((ppi26.portb & 1) << 4)) | low;
      if ( MotorReel == 1 )
        motor_on = (low & 2) != 0;
    }
    if ( lamp.write_lines(lines, 0x100, 8) )
      system->do_lamp();
    if ( !(Hoppers & HOPPER_ABSENT) )
      hopper.enable(lines & 4, 0);
  }
  if ( ppi26.portb_updated && digit_pending ) {
    if ( seg7.write_bcd(((ppi26.portb & 0x3c) >> 2) ^ 0x0f, column, true, false) )
      system->do_led_display();
    digit_pending = false;
  }
  if ( ppi26.portc_changed )
    write_meters();
}
//---------------------------------------------------------------------------

// The program writes each lamp twice for each strobe of its column. A lamp that is
// on in every other write is dimmed.

void MPS2::write_lamps(void)
{
  int i;

  if ( ppi25.portc_changed & 0x0f ) {
    column = ppi25.portc & 0x0f;
    lamps_pending = true;
    digit_pending = true;
    porta_seen = false;
    portb_seen = false;
    for ( i = 0; i < 4; i++ )
      history_ptr[i] = &history[i][column];
  }
  if ( ppi25.porta_updated && !porta_seen ) {
    dim[0] = (*history_ptr[0] ^ *history_ptr[1]) & (*history_ptr[1] ^ ppi25.porta);
    *history_ptr[0] = *history_ptr[1];
    *history_ptr[1] = ppi25.porta;
    porta_seen = true;
  }
  if ( ppi25.portb_updated ) {
    if ( !portb_seen ) {
      dim[1] = (*history_ptr[2] ^ *history_ptr[3]) & (*history_ptr[3] ^ ppi25.portb);
      *history_ptr[2] = *history_ptr[3];
      *history_ptr[3] = ppi25.portb;
      portb_seen = true;
    }
    if ( lamps_pending ) {
      if ( lamp.write16_dim(ppi25.porta | (ppi25.portb << 8), column, dim[0] | (dim[1] << 8)) )
        system->do_lamp();
      lamps_pending = false;
    }
  }
}
//---------------------------------------------------------------------------

// v20.1 also wrote address f000 behind the RAM, into inhibits

void MPS2::write(Word address, Byte value)
{
  if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_START] = value;
  else if ( (address & 0xfff0) == 0xc000 )
    switch ( (address & 0x0c) >> 2 ) {
      case 0:
        ppi26.write(address & 3, value);
        write_outputs();
        break;
      case 1:
        ppi21.write(address & 3, value);
        break;
      case 2:
        ppi22.write(address & 3, value);
        if ( ~ppi22.portc & ppi22.portc_changed & 4 )
          sn.write(ppi22.portb, cycles);
        if ( ppi22.portc_changed & 8 )
          write_meters();
        break;
      case 3:
        ppi25.write(address & 3, value);
        write_lamps();
        break;
    }
  else if ( address < INTERNAL_START || address > INTERNAL_END )
    access_error();
  if ( write_list.count )
    check_write(address, value, PC);
}
// 5bfdc8
//---------------------------------------------------------------------------

void MPS2::write16(Word address, Word value)
{
  if ( write_list.count )
    check_write16(address, value, PC);
}
// 5c034c
//---------------------------------------------------------------------------

void __fastcall TMPS2::UpdateLedDisplay(void)
{
  UpdateLedDisplays(&board.seg7);
}
// 5c036c
//---------------------------------------------------------------------------

void __fastcall TMPS2::UpdateReel(void)
{
  UpdateReels(&board.reel);
}
// 5c0378
//---------------------------------------------------------------------------

void __fastcall TMPS2::UpdateLamp(void)
{
  UpdateLamps(&board.lamp);
}
// 5c0384
//---------------------------------------------------------------------------

void __fastcall TMPS2::UpdateMeter(void)
{
  UpdateMeters(&board.meter);
}
// 5c0390
//---------------------------------------------------------------------------

void __fastcall TMPS2::UpdateTriac(void)
{
  UpdateTriacs(&board.triac);
}
// 5c039c
//---------------------------------------------------------------------------

int MPS2::getpc(void)
{
  return PC;
}
// 5c03a8
//---------------------------------------------------------------------------

int MPS2::memory_size(Byte space)
{
  if ( space < 2 )
    return 0x10000;
  if ( space == 2 )
    return sizeof(ram);
  return 0;
}
// 5c03b0
//---------------------------------------------------------------------------

int MPS2::getmemory(unsigned int address, int, int)
{
  if ( address < ROM_SIZE )
    return rom[address];
  if ( address >= RAM_START && address < RAM_END )
    return ram[address - RAM_START];
  if ( address >= INTERNAL_START && address < INTERNAL_END )
    return internal_ram[address - INTERNAL_START];
  if ( address == TIMER_ADDR )
    return (decrementer / 4) >> 8;
  if ( address == TIMER_ADDR + 1 )
    return (decrementer / 4) & 0xff;
  if ( address >= VECTOR_ADDR && address < 0x10000 )
    return internal_ram[address & 0xff];
  return -1;
}
// 5c03c8
//---------------------------------------------------------------------------

void MPS2::setmemory(int address, Byte value, int)
{
  if ( address < 0 )
    return;
  if ( address < ROM_SIZE )
    rom[address] = value;
  else if ( address >= RAM_START && address < RAM_END )
    ram[address - RAM_START] = value;
  else if ( address >= INTERNAL_START && address < INTERNAL_END )
    internal_ram[address - INTERNAL_START] = value;
  else if ( address >= VECTOR_ADDR && address < 0x10000 )
    internal_ram[address & 0xff] = value;
}
// 5c047c
//---------------------------------------------------------------------------

int MPS2::disasm(int pc, char *buff, char **, int page)
{
  return dasm(pc, buff, page);
}
// 5c04e0
//---------------------------------------------------------------------------

void MPS2::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 5c04f4
//---------------------------------------------------------------------------

void __fastcall TMPS2::ClearRAM(void)
{
  board.ClearRAM();
}
// 5c050c
//---------------------------------------------------------------------------

void __fastcall TMPS2::SetState(char state)
{
  board.state = state;
}
// 5c0524
//---------------------------------------------------------------------------

char __fastcall TMPS2::GetState(void)
{
  return board.state;
}
// 5c052c
//---------------------------------------------------------------------------

// A command starts with 40 or 80 for the unit and either 20, no data, or half the
// number of data bytes that follow. The number of the command comes last. Each byte
// carries four bits. Returns true when the command is complete.

// v20.1 puts a zero behind the data, which overwrites ptr after 1f bytes

bool MPS2::reel_byte(Byte data)
{
  reel_unit *ptr;

  if ( data & 0x40 )
    ptr = &unit[0];
  else if ( data & 0x80 )
    ptr = &unit[1];
  else {
    DataWindow->AddMessage(0xb0, "->Reel %02x ?\?", data);
    return false;
  }
  if ( !ptr->count ) {
    ptr->cmd = data & 0x0f;
    ptr->length = 0;
    if ( !(data & 0x20) ) {
      ptr->count = (data & 0x0f) * 2 + 1;
      ptr->ptr = ptr->data;
      return false;
    }
    ptr->data[0] = 0;
  } else {
    *ptr->ptr++ = data & 0x0f;
    ptr->count--;
    ptr->length++;
    if ( ptr->count )
      return false;
    if ( ptr->length < (int)sizeof(ptr->data) )
      *ptr->ptr = 0;
  }
  reel_command(ptr);
  return true;
}
// 5c0534
//---------------------------------------------------------------------------

void MPS2::reel_command(reel_unit *ptr)
{
  reel_t *reel_ptr = &reel.reel[ptr->first];
  const Byte *data = ptr->data;
  Byte *out = reply;
  Byte command = ptr->length ? ptr->data[ptr->length - 1] : ptr->cmd;
  Byte moving;
  int i, value;

  switch ( command ) {
    case REEL_RUN:
      if ( ptr->cmd != 8 )
        DataWindow->AddMessage(0xb0, "   (%d) Reel Length count != 16", ptr->first);
      *out++ = ptr->address | 0x36;
      for ( i = 0; i < 4; i++, data += 4 )
        if ( reel_ptr[i].enabled ) {
          reel_ptr[i].direction = (data[1] & 8) ? -1 : 1;
          reel_ptr[i].steps_left = data[2] + (data[3] << 4) + (data[0] << 8);
          if ( reel_ptr[i].steps_left ) {
            ptr->steps += reel_ptr[i].steps_left;
            reel_ptr[i].accelerate = true;
            reel_ptr[i].speed = 0;
          }
        }
      break;
    case REEL_ENABLE:
      *out++ = ptr->address | 0x36;
      if ( ptr->cmd == 4 )
        for ( i = 0; i < 4; i++, data += 2 ) {
          value = data[0] + (data[1] << 4);
          reel_ptr[i].enabled = value == 1 || value == 6;
        }
      else
        for ( i = 0; i < 4; i++ )
          reel_ptr[i].enabled = i < 3;
      break;
    case REEL_STATUS:
      moving = 0;
      for ( i = 0; i < 4; i++ )
        if ( reel_ptr[i].steps_left )
          moving |= 1 << i;
      *out++ = ptr->address | 1;
      *out++ = ptr->address | 0x10 | moving;
      *out++ = ptr->address | 0x10;
      break;
    case REEL_POSITION:
      *out++ = ptr->address | 4;
      for ( i = 0; i < 4; i++ ) {
        *out++ = ptr->address | 0x10 | (reel_ptr[i].pos & 0x0f);
        *out++ = ptr->address | 0x10 | (reel_ptr[i].pos >> 4);
        reel_ptr[i].parity = reel_ptr[i].pos & 1;
      }
      break;
    case REEL_VERSION:
      *out++ = ptr->address | 1;
      *out++ = ptr->address | 0x1f;
      *out++ = ptr->address | 0x10;
      break;
    case REEL_SPEED:
      if ( ptr->cmd != 1 )
        DataWindow->AddMessage(0xb0, "   (%d) Reel Speed count != 2", ptr->first);
      *out++ = ptr->address | 0x36;
      value = data[0] + (data[1] << 4);
      if ( value >= FIRST_SPEED && value < FIRST_SPEED + NBR_SPEEDS )
        ptr->ramp = ramps[value - FIRST_SPEED + 1];
      break;
    default:
      DataWindow->AddMessage(0xb0, "   (%d) unknown reel cmd %02x", ptr->first, command);
      break;
  }
  reply_length = out - reply;
}
// 5c05e8
//---------------------------------------------------------------------------

// Returns true when a reel has moved

bool MPS2::step_reels(reel_unit *ptr, int time)
{
  reel_t *reel_ptr = &reel.reel[ptr->first];
  bool moved = false;
  int i;

  for ( i = 0; i < 4; i++, reel_ptr++ ) {
    if ( !reel_ptr->steps_left )
      continue;
    if ( !reel_ptr->step_timer ) {
      reel_ptr->step_timer = ptr->ramp[reel_ptr->speed];
      continue;
    }
    reel_ptr->step_timer -= time;
    if ( reel_ptr->step_timer > 0 )
      continue;
    if ( !reel_ptr->moving && reel_ptr->steps_left > 1 ) {
      reel_ptr->moving = true;
      if ( EffectEnabled(ReelSounds, 1) )
        Effects->StartEffect(REEL_EFFECT, ptr->first + i);
    }
    reel_ptr->steps_left--;
    ptr->steps--;
    if ( reel_ptr->speed < 3 && reel_ptr->accelerate )
      reel_ptr->speed++;
    else if ( reel_ptr->steps_left && reel_ptr->steps_left < 5 ) {
      reel_ptr->accelerate = false;
      reel_ptr->speed--;
    }
    if ( !reel_ptr->steps_left )
      reel_ptr->step_timer = 0;
    else
      reel_ptr->step_timer += ptr->ramp[reel_ptr->speed];
    reel_ptr->pos = (reel_ptr->pos + reel_ptr->direction + reel_ptr->steps) % reel_ptr->steps;
    reel_ptr->reelpos = (reel_ptr->steps * 2 + reel_ptr->offset - reel_ptr->pos) % reel_ptr->steps;
    moved = true;
    if ( !reel_ptr->steps_left && reel_ptr->moving ) {
      reel_ptr->moving = false;
      Effects->StopEffect(ptr->first + i);
    }
    if ( (int)(reel_ptr->pos & 1) == reel_ptr->parity || reel_ptr->parity == -1 ||
         !reel_ptr->steps_left )
      reel.post(reel_ptr);
  }
  return moved;
}
// 5c08c4
//---------------------------------------------------------------------------

// Lamps of the first four reels, three for each one: columns 8 - 11 of three groups

bool __fastcall TMPS2::AutoLamp(int nbr, int &reel, int &symbol)
{
  int group = nbr >> 4;
  int pos = nbr & 0x0f;

  if ( nbr < 0 || group >= 3 || pos < 8 || pos >= 12 )
    return false;
  reel = pos - 8;
  symbol = group;
  return true;
}
// 5c0a30
//---------------------------------------------------------------------------

bool __fastcall TMPS2::Getbc(int value)
{
  return board.lamp.lamp[value].on;
}
// 5c0a6c
//---------------------------------------------------------------------------
