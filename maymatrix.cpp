//---------------------------------------------------------------------------
//	maymatrix.cpp
//
//	Maygay dot matrix board
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "maymatrix.h"
#include "m1a.h"
#include "Diag.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)

MAYMATRIX::MAYMATRIX(Byte machine_type)
{
  clock = 1000000;
  machine = machine_type;
}
// 544b08
//---------------------------------------------------------------------------

void MAYMATRIX::hard_reset(Byte)
{
  reset();
  unk793910 = 0;
  unk79390c = 0;
  port1 = 0;
  port3 = 0;
  memset(map, 0, sizeof(map));
  memset(ram, 0, 0x100);
  changed = false;
  map_ptr = map;
  count = 0;
}
// 544b94
//---------------------------------------------------------------------------

int MAYMATRIX::execute(void)
{
  int time;

  trace_ptr->pc = pc;
  ((int *)trace_ptr)[0x16] = 0;
  time = step();
  if ( uart[0].tx_done ) {
    parent->board.duart.QueueB(uart[0].data_out);
    uart[0].tx_done = 0;
  }
  if ( execute_list.count )
    check_execute(pc, 0);
  return time;
}
// 544c00
//---------------------------------------------------------------------------

void MAYMATRIX::trace_text(const trace_t *ptr, char *text)
{
  const int *regs = (const int *)ptr;
  char line[80];

  if ( regs[0x16] ) {
    sprintf(line, "     %08x %08x", regs[0x16], regs[0x17]);
    strcat(text, line);
  }
}
// 544c5c
//---------------------------------------------------------------------------

void MAYMATRIX::ram_write(int address, Byte value)
{
  if ( write_list.count )
    check_write(address, value, 0);
}
// 544c90
//---------------------------------------------------------------------------

void MAYMATRIX::write_data(unsigned int address, Byte value)
{
  if ( address < 0x2000 )
    ram[address] = value;
  else
    DataWindow->AddMessage(0xb0, "Data write %02x to %04x @ %04x", value, address, pc);
  if ( write_list.count )
    check_write(address, value, 0);
}
// 544ca8
//---------------------------------------------------------------------------

void MAYMATRIX::write_port(int port, Byte value)
{
  Byte rising;

  switch ( port ) {
    case MCS51_PORT_P0 :
    case MCS51_PORT_P2 :
      break;
    case MCS51_PORT_P1 :
      port1 = value;
      break;
    case MCS51_PORT_P3 :
      rising = (port3 ^ value) & value;
      if ( rising & 0x04 ) {
        block = port1 >> 5;
        if ( value & 0x10 ) {
          count = 0;
          if ( block == 6 ) {
            if ( changed ) {
              memcpy(frames[frame_in++], map, MAYMATRIX_BYTES);
              if ( frame_in >= MAYMATRIX_FRAMES )
                frame_in = 0;
              parent->do_matrix();
              changed = false;
            }
            map_ptr = map;
          }
        }
      }
      if ( rising & 0x20 ) {
        if ( count ) {
          if ( map_ptr < map + MAYMATRIX_BYTES ) {	// v20.1 wrote behind the map
            if ( *map_ptr != port1 ) {
              *map_ptr = port1;
              changed = true;
            }
            map_ptr++;
          }
        }
        else if ( port1 != 0xff )
          DataWindow->AddMessage(0xb0, "block %d Start %02x", block, port1);
        count++;
      }
      port3 = value;
      break;
    default :
      DataWindow->AddMessage(0xb0, "IO write %02x to %04x @ %04x", value, port, pc);
  }
}
// 544d08
//---------------------------------------------------------------------------

Byte MAYMATRIX::read_code(unsigned int address)
{
  Byte value = memory[address & 0xffff];			// v20.1 reads the RAM after ffff

  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 544e94
//---------------------------------------------------------------------------

void MAYMATRIX::ram_read(int address, Byte value)
{
  if ( read_list.count )
    check_read(address, value, 0);
}
// 544eb8
//---------------------------------------------------------------------------

Byte MAYMATRIX::read_data(unsigned int address)
{
  Byte value = 0xff;

  if ( address < 0x2000 )
    value = ram[address];
  else
    DataWindow->AddMessage(0xb0, "Data Read from %04x @ %04x", address, pc);
  if ( read_list.count )
    check_read(address, value, 0);
  return value;
}
// 544ed0
//---------------------------------------------------------------------------

Byte MAYMATRIX::read_port(int port)
{
  if ( port >= MCS51_PORT_P0 && port <= MCS51_PORT_P3 )
    DataWindow->AddMessage(0xb0, "IO P%d read %02x @ %04x", port - MCS51_PORT_P0, 0xff, pc);
  else
    DataWindow->AddMessage(0xb0, "IO read %02x from %04x @ %04x", 0xff, port, pc);
  return 0xff;
}
// 544f30
//---------------------------------------------------------------------------

// From the serial port of the machine

void MAYMATRIX::receive(Byte data, bool bit9)
{
  uart[0].rx_data = data;
  uart[0].bit9 = bit9 ? 1 : 0;
  uart[0].rx_ready = 1;
}
// 545014
//---------------------------------------------------------------------------

int MAYMATRIX::getpc(void)
{
  return pc;
}
// 54502c
//---------------------------------------------------------------------------

int MAYMATRIX::memory_size(Byte)
{
  return 0x10000;
}
// 545034
//---------------------------------------------------------------------------

int MAYMATRIX::getmemory(unsigned int address, int space, int)
{
  switch ( space ) {
    case 0 :
      if ( address < sizeof(memory) )
        return memory[address];
      break;
    case 2 :
      if ( address < sizeof(ram) )
        return ram[address];
      break;
    case 3 :
      if ( address < 0x100 )
        return mcs51::ram[address];
      break;
  }
  return -1;
}
// 54503c
//---------------------------------------------------------------------------

void MAYMATRIX::setmemory(int address, Byte value, int)
{
  memory[address] = value;
}
// 545090
//---------------------------------------------------------------------------

int MAYMATRIX::disasm(int address, char *buff, char **, int)
{
  return disassemble(buff, address, memory);
}
// 5450a0
//---------------------------------------------------------------------------

void MAYMATRIX::ClearRAM(void)
{
  memset(ram, 0, sizeof(ram));
}
// 5450cc
//---------------------------------------------------------------------------
