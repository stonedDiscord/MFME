//---------------------------------------------------------------------------
#include <stdio.h>
#include "diag.h"
#include "m68kcpu.h"
#include "sim.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

extern char buffer[];

void sim_module::write(uint offset, uint8 value)
{
  old_pb = sim.reg.pbdat;
  old_pa = sim.reg.padat;
  sim.memory[offset] = value;
  update(offset);
}

void sim_module::write(uint offset, uint16 value)
{
  old_pb = sim.reg.pbdat;
  old_pa = sim.reg.padat;
  *(uint16 *)&sim.memory[offset-1] = value;
  update(offset);
}

void sim_module::write(uint offset, uint value)
{
  sprintf(buffer, "SIM write to %02X value %08x", 0x4f - offset, value);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
//  old_pb = sim.reg.pbdat;
//  old_pa = sim.reg.padat;
  *(uint *)&sim.memory[offset-3] = value;
  update(offset);
  update(offset-2);
}

uint sim_module::read8(uint offset)
{
uint value;

  value = sim.memory[offset];
//  if ( (0x4f - offset) != PBDAT ) {
//    sprintf(buffer, "SIM read from %04X value %02x", 0x4f - offset, value);
//    DataWindow->AddMessage((AnsiString)buffer, 0xb0);
//  }
  return value;
}

uint sim_module::read16(uint offset)
{
uint value;

  if ( (0x4f - offset) == PBDAT )
    value = (sim.reg.pbdat & sim.reg.pbddr) | (pbin & ~sim.reg.pbddr);
  else {
    value = *(uint16 *)&sim.memory[offset-1];
  }
//  sprintf(buffer, "SIM read from %04X value %04x", 0x4f - offset, value);
//  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  return value;
}

uint sim_module::read32(uint offset)
{
uint value;

  value = *(uint *)&sim.memory[offset-3];
  sprintf(buffer, "SIM read from %04X value %08x", 0x4f - offset, value);
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
  return value;
}

void sim_module::update(uint base)
{
uint base2;

  base = 0x4f - base;
  base2 = base & 0xfe;

  switch ( base ) {
    case PACNT:
      sprintf(buffer, "PACNT programmed with %04X", sim.reg.pacnt);
      break;
    case PADDR:
      sprintf(buffer, "PADDR programmed with %04X", sim.reg.paddr);
      break;
    case PADAT:
      parent->padat_updated( old_pa ^ sim.reg.padat, sim.reg.padat);
      return;
//      sprintf(buffer, "PADAT programmed with %04X", sim.reg.padat);
      break;
    case PBCNT:
      sprintf(buffer, "PBCNT programmed with %04X", sim.reg.pbcnt);
      break;
    case PBDDR:
      sprintf(buffer, "PBDDR programmed with %04X", sim.reg.pbddr);
      break;
    case PBDAT:
      parent->pbdat_updated( old_pb ^ sim.reg.pbdat, sim.reg.pbdat);
//      sprintf(buffer, "PBDAT programmed with %04X @ %08x", sim.reg.pbdat, parent->m68k_cpu.pc);
      return;
      break;
    case LICR1:
      sprintf(buffer, "LICR1 programmed with %04X", sim.reg.licr1);
      break;
    case LICR2:
//      sprintf(buffer, "LICR2 programmed with %04X", sim.reg.licr2);
      return;
      break;
    case PICR:
      sprintf(buffer, "PICR programmed with %04X", sim.reg.picr);
      break;
    case PIVR:
      sprintf(buffer, "PIVR programmed with %04X", sim.reg.pivr);
      break;
    case BR0:
      sprintf(buffer, "BR0 programmed with %04X", sim.reg.br0);
      break;
    case OR0:
      sprintf(buffer, "OR0 programmed with %04X", sim.reg.or0);
      break;
    case BR1:
      sprintf(buffer, "BR1 programmed with %04X", sim.reg.br1);
      break;
    case OR1:
      sprintf(buffer, "OR1 programmed with %04X", sim.reg.or1);
      break;
    case BR2:
      sprintf(buffer, "BR2 programmed with %04X", sim.reg.br2);
      break;
    case OR2:
      sprintf(buffer, "OR2 programmed with %04X", sim.reg.or2);
      break;
    case BR3:
      sprintf(buffer, "BR3 programmed with %04X", sim.reg.br3);
      break;
    case OR3:
      sprintf(buffer, "OR3 programmed with %04X", sim.reg.or3);
      break;
    default:
      sprintf(buffer, "Writing to %d\n",  base);
  }
  DataWindow->AddMessage((AnsiString)buffer, 0xb0);
}

void sim_module::setporta(uint16 value)
{
  pain = value;
}

void sim_module::setportb(uint16 value)
{
  pbin = value;
}

void sim_module::tick(uint num_clks)
{
}

void sim_module::reset(void)
{
   sim.reg.br0 = sim.reg.br1 = sim.reg.br2 = sim.reg.br3 = 0xc001;
   sim.reg.or0 = sim.reg.or1 = sim.reg.or2 = sim.reg.or3 = 0xdffd;
   sim.reg.picr = 0;
   sim.reg.pivr = 0x0f;
   modulus = 0;
   interrupt = false;
}

sim_module::sim_module(mc68307 *ptr)
{
  parent = ptr;
}

