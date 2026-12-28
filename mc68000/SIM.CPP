//---------------------------------------------------------------------------
//  68307 system integration module: ports, interrupt levels, chip selects
//
//  The registers are stored backwards, the offsets are 4f - register address.
//  Addresses in comments refer to MFME v20.1
//
#include "typedefs.h"
#include "mc68307.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define PADAT 0x15
#define PBDAT 0x1a
#define LICR1 0x20
#define LICR2 0x22
#define PIVR 0x27
#define BR0 0x40
#define OR0 0x42
#define BR1 0x44
#define OR1 0x46
#define BR2 0x48
#define OR2 0x4a
#define BR3 0x4c
#define OR3 0x4e

#define CS_ADDRESS(x) (((x) & 0x1ffc) << 11)

void sim_module::write(uint32 offset, uint8 value)
{
  old_pb = sim.reg.pbdat;
  old_pa = sim.reg.padat;
  sim.memory[offset] = value;
  update(offset);
}
// 5aed64
//---------------------------------------------------------------------------

void sim_module::write(uint32 offset, uint16 value)
{
  old_pb = sim.reg.pbdat;
  old_pa = sim.reg.padat;
  switch ( 0x4f - offset ) {
    case LICR1:
      break;
    case LICR2:
      if ( value & 8 )
        int8_pending &= ~0x80;
      break;
  }
  *(uint16 *)&sim.memory[offset-1] = value;
  update(offset);
}
// 5aed90
//---------------------------------------------------------------------------

void sim_module::write(uint32 offset, uint32 value)
{
  *(uint32 *)&sim.memory[offset-3] = value;
  update(offset);
  update(offset-2);
}
// 5aede0
//---------------------------------------------------------------------------

uint8 sim_module::read8(uint32 offset)
{
  return sim.memory[offset];
}
// 5aee10
//---------------------------------------------------------------------------

uint16 sim_module::read16(uint32 offset)
{
uint16 value;

  if ( (0x4f - offset) == PBDAT )
    // outputs, and the pins of the inputs and of those with a special function
    value = (sim.reg.pbdat & sim.reg.pbddr & ~sim.reg.pbcnt) |
            ((~sim.reg.pbddr | sim.reg.pbcnt) & pbin);
  else
    value = *(uint16 *)&sim.memory[offset-1];
  return value;
}
// 5aee20
//---------------------------------------------------------------------------

uint32 sim_module::read32(uint32 offset)
{
  return *(uint32 *)&sim.memory[offset-3];
}
// 5aee70
//---------------------------------------------------------------------------

void sim_module::update(uint32 base)
{
  switch ( 0x4f - base ) {
    case PADAT:
      parent->padat_updated( old_pa ^ sim.reg.padat, sim.reg.padat);
      break;
    case PBDAT:
      if ( old_pb ^ sim.reg.pbdat )
        parent->pbdat_updated( old_pb ^ sim.reg.pbdat, sim.reg.pbdat);
      break;
    case LICR1:
      licr1 = sim.reg.licr1;
      break;
    case LICR2:
      licr2 = sim.reg.licr2;
      break;
    case PIVR:
      vector = sim.reg.pivr & 0xf0;
      vector_set = true;
      break;
    case BR0:
      cs_base[0] = CS_ADDRESS(sim.reg.br0);
      break;
    case BR1:
      cs_base[1] = CS_ADDRESS(sim.reg.br1);
      break;
    case BR2:
      cs_base[2] = CS_ADDRESS(sim.reg.br2);
      break;
    case BR3:
      cs_base[3] = CS_ADDRESS(sim.reg.br3);
      break;
    case OR0:
      cs_mask[0] = CS_ADDRESS(sim.reg.or0);
      break;
    case OR1:
      cs_mask[1] = CS_ADDRESS(sim.reg.or1);
      break;
    case OR2:
      cs_mask[2] = CS_ADDRESS(sim.reg.or2);
      break;
    case OR3:
      cs_mask[3] = CS_ADDRESS(sim.reg.or3);
      break;
  }
}
// 5aee80
//---------------------------------------------------------------------------

void sim_module::setportb(uint16 value)
{
  pbin = value;
}
// 5af03c
//---------------------------------------------------------------------------

void sim_module::reset(void)
{
  sim.reg.br0 = sim.reg.br1 = sim.reg.br2 = sim.reg.br3 = 0xc001;
  cs_base[0] = cs_base[1] = cs_base[2] = cs_base[3] = 0;
  sim.reg.or0 = sim.reg.or1 = sim.reg.or2 = sim.reg.or3 = 0xdffd;
  cs_mask[0] = cs_mask[1] = cs_mask[2] = cs_mask[3] = 0xffe000;
  sim.reg.picr = 0;
  sim.reg.pivr = 0x0f;
  modulus = 0;
  int8_pending = 0;
  licr1 = 0x88;
  licr2 = 0x88;
  interrupt = false;
  vector_set = false;
}
// 5af04c
//---------------------------------------------------------------------------

sim_module::sim_module(mc68307 *ptr)
{
  parent = ptr;
}
// 5af0d0
//---------------------------------------------------------------------------
