//---------------------------------------------------------------------------
//  68340 system integration module
//
//  Addresses in comments refer to MFME v20.1
//
#include <stdio.h>
#include "typedefs.h"
#include "Diag.h"
#include "shared.h"
#include "mc68340.h"

//---------------------------------------------------------------------------

#define CRYSTAL 32768

static const int watchdog_timing[8] = {
  0x200, 0x800, 0x2000, 0x8000, 0x40000, 0x100000, 0x400000, 0x1000000
};	// aa4664

// VCO output for a modulus of 1, by the W and X bits
static const int vco[4] = {
  0x20000, 0x40000, 0x80000, 0x100000
};	// aa4684

void sim40_module::write(uint32 offset, uint8 value)
{
  sim40.memory[offset] = value;
  update(offset);
}
// 54dfd0
//---------------------------------------------------------------------------

void sim40_module::write(uint32 offset, uint16 value)
{
  *(uint16 *)&sim40.memory[offset-1] = value;
  update(offset);
}
// 54dfdc
//---------------------------------------------------------------------------

void sim40_module::write(uint32 offset, uint32 value)
{
  *(uint32 *)&sim40.memory[offset-3] = value;
  update(offset);
}
// 54dfe8
//---------------------------------------------------------------------------

uint8 sim40_module::read8(uint32 offset)
{
  switch ( (0x5f - offset) & 0xfe ) {
    case PORTA-1:
      return (parent->porta_read() & ~sim40.reg.ddra) | (porta_out & sim40.reg.ddra);
    case PORTB-1:
      return (parent->portb_read() & ~sim40.reg.ddrb) | (portb_out & sim40.reg.ddrb);
    default:
      return sim40.memory[offset];
  }
}
// 54dff4
//---------------------------------------------------------------------------

uint16 sim40_module::read16(uint32 offset)
{
  switch ( (0x5f - offset) & 0xfe ) {
    case PORTA-1:
      porta_in = parent->porta_read();
      return (porta_out & sim40.reg.ddra) | (porta_in & ~sim40.reg.ddra);
    case PORTB-1:
      portb_in = parent->portb_read();
      return (portb_out & sim40.reg.ddrb) | (portb_in & ~sim40.reg.ddrb);
    default:
      return *(uint16 *)&sim40.memory[offset-1];
  }
}
// 54e06c
//---------------------------------------------------------------------------

uint32 sim40_module::read32(uint32 offset)
{
  return *(uint32 *)&sim40.memory[offset-3];
}
// 54e0f0
//---------------------------------------------------------------------------

// Periodic interrupt timer: clocks for one step
void sim40_module::set_prescale(void)
{
  prescale = (parent->clock / CRYSTAL) * (sim40.reg.pitr & 0x100 ? 2048 : 4);
}

void sim40_module::set_watchdog(void)
{
  watchdog_period = watchdog_timing[((sim40.reg.pitr & 0x200) >> 7) +
                                    ((sim40.reg.sypcr & 0x30) >> 4)] *
                    (parent->clock / CRYSTAL);
}

void sim40_module::set_mask(int num, uint32 am, uint32 ba)
{
  cs_mask[num] = am | 0xff;
  cs[num].mask = am | 0xff;
  if ( num == 2 )
    check_cs2();
  cs_fc[num].mask = (~(am & 0xf0) >> 4) & 0xf;
  cs[num].fc_mask = cs_fc[num].mask;
  cs_fc[num].value = (~(am & 0xf0) & ba & 0xf0) >> 4;
  cs[num].fc = cs_fc[num].value;
  cs[num].dtack = (am >> 2) & 3;
}

void sim40_module::set_base(int num, uint32 am, uint32 ba)
{
  cs_base[num] = ba & 0xffffff00;
  cs[num].base = ba & 0xffffff00;
  if ( num == 2 )
    check_cs2();
  cs_fc[num].value = (~(am & 0xf0) & ba & 0xf0) >> 4;
  cs[num].fc = cs_fc[num].value;
}

// Only chip select 2 is checked for mask bits that are set in the address
void sim40_module::check_cs2(void)
{
  if ( cs_mask[2] & cs_base[2] ) {
    sprintf(buffer, "Sim40 CS2 Dodgy mask %08x %08x !", cs_mask[2], cs_base[2]);
    DataWindow->AddMessage(buffer, 0xb0);
    cs_mask[2] &= ~cs_base[2];
    cs[2].mask = cs_mask[2];
  }
}

void sim40_module::update_porta(void)
{
uint8 value = (sim40.reg.porta & sim40.reg.ddra) | (~sim40.reg.ddra & porta_in);

  porta_changed = value ^ porta_out;
  porta_out = value;
  if ( porta_changed & sim40.reg.ppra1 )
    parent->porta_write(value & sim40.reg.ppra1);
}

// Pins that are used as chip selects or interrupts do not reach the port
void sim40_module::update_portb(uint8 latch)
{
  if ( (uint8)~sim40.reg.pparb )
    parent->portb_write(((latch & sim40.reg.ddrb & (sim40.reg.mcr & 0x1000 ? 0xfd : 0xf1)) |
                         (~sim40.reg.ddrb & portb_in)) & ~sim40.reg.pparb);
}

void sim40_module::update(uint32 base)
{
int clock;

  base = (0x5f - base) & 0xfe;

  switch ( base ) {
    case MCR:
    case AVR:
    case PPRA1-1:
    case PPRA2-1:
    case PICR:
      break;
    case SYNCR:
      sim40.reg.syncr |= 8;   // Set SLOCK Bit
      clock = vco[sim40.reg.syncr >> 14] * (((sim40.reg.syncr >> 8) & 0x3f) + 1);
      if ( clock != parent->clock ) {
        parent->clock_changed = true;
        parent->clock = clock;
      }
      set_prescale();
      set_watchdog();
      break;
    case PORTA-1:
      update_porta();
      break;
    case DDRA-1:
      ddra_changed = old_ddra ^ sim40.reg.ddra;
      old_ddra = sim40.reg.ddra;
      update_porta();
      break;
    case PORTB-1:
    case PORTB1-1:
      portb_out = sim40.reg.portb;
      update_portb(portb_out);
      break;
    case DDRB-1:
      ddrb_changed = old_ddrb ^ sim40.reg.ddrb;
      old_ddrb = sim40.reg.ddrb;
      update_portb(portb_out);
      break;
    case PPARB-1:
      update_portb(portb_out);
      break;
    case SWIV:
      set_watchdog();
      break;
    case PITR:
      set_watchdog();
      set_prescale();
      break;
    case SWSR-1:
      if ( old_swsr == 0x55 && sim40.reg.swsr == 0xaa )
        watchdog = 0;
      old_swsr = sim40.reg.swsr;
      sim40.reg.swsr = 0;
      break;
    case CS0AM:
    case CS0AM+2:
      set_mask(0, sim40.reg.cs0am, sim40.reg.cs0ba);
      break;
    case CS0BA:
    case CS0BA+2:
      set_base(0, sim40.reg.cs0am, sim40.reg.cs0ba);
      break;
    case CS1AM:
    case CS1AM+2:
      set_mask(1, sim40.reg.cs1am, sim40.reg.cs1ba);
      break;
    case CS1BA:
    case CS1BA+2:
      set_base(1, sim40.reg.cs1am, sim40.reg.cs1ba);
      break;
    case CS2AM:
    case CS2AM+2:
      set_mask(2, sim40.reg.cs2am, sim40.reg.cs2ba);
      break;
    case CS2BA:
    case CS2BA+2:
      set_base(2, sim40.reg.cs2am, sim40.reg.cs2ba);
      break;
    case CS3AM:
    case CS3AM+2:
      set_mask(3, sim40.reg.cs3am, sim40.reg.cs3ba);
      break;
    case CS3BA:
    case CS3BA+2:
      set_base(3, sim40.reg.cs3am, sim40.reg.cs3ba);
      break;
    default:
      sprintf(buffer, "Sim40 write %02x", base);
      DataWindow->AddMessage(buffer, 0xb0);
      break;
  }
}
// 54e0f8
//---------------------------------------------------------------------------

void sim40_module::tick(int num_clks)
{
  if ( sim40.reg.pitr & 0xff ) {
    if ( !modulus )
      modulus = sim40.reg.pitr & 0xff;
    ticks += num_clks;
    while ( ticks >= prescale ) {
      modulus--;
      ticks -= prescale;
      if ( !modulus ) {
        if ( sim40.reg.picr & 0x700 )
          interrupt = true;
        modulus = sim40.reg.pitr & 0xff;
      }
    }
  } else
    modulus = 0;

  if ( sim40.reg.sypcr & 0x80 ) {
    watchdog += num_clks;
    if ( watchdog >= watchdog_period )
      watchdog_expired = true;
  }
}
// 54e9ac
//---------------------------------------------------------------------------

void sim40_module::reset(void)
{
  sim40.reg.mcr = 0x608f;
  sim40.reg.swiv = 0xf;
  sim40.reg.sypcr = 0;
  sim40.reg.picr = 0xf;
  sim40.reg.pitr = 0;
  sim40.reg.swsr = 0;
  sim40.reg.syncr = (sim40.reg.syncr & 0xffe7) | 0x3f00;
  sim40.reg.ppra1 = 0xff;
  sim40.reg.ppra2 = 0;
  sim40.reg.ddra = 0;
  porta_out = 0;
  sim40.reg.pparb = 0xff;
  sim40.reg.ddrb = 0;
  sim40.reg.cs3ba &= ~3;
  sim40.reg.cs2ba &= ~3;
  sim40.reg.cs1ba &= ~3;
  sim40.reg.cs0ba &= ~3;
  old_swsr = 0;
  modulus = 0;
  interrupt = false;
  watchdog = 0;
  watchdog_period = 0;
  watchdog_expired = false;
  unk74[0] = 0;
  unk74[1] = 0;
  unk74[2] = 0;
  unk74[3] = 0;
}
// 54ea1c
//---------------------------------------------------------------------------

void sim40_module::ext_signal_interrupt(uint32 mask, uint32 vector)
{
  if ( sim40.reg.avr & (1 << mask) )
    vector = 24 + mask;
  parent->signal_interrupt(mask, vector);
}
// 54eac0
//---------------------------------------------------------------------------

sim40_module::sim40_module(mc68340 *ptr)
{
  parent = ptr;
  porta_out = 0;
  sim40.reg.rsr = 0x40;
}
// 54eaec
//---------------------------------------------------------------------------

// Chip select for a read: 1 to 4, or 0 when the address is not decoded
int sim40_module::getcs(uint32 address, uint32 fc)
{
  if ( !(sim40.reg.cs0ba & 1) )  // Global CS0
    return 1;
  if ( (address & cs_base[0]) == cs_base[0] &&
       (cs_mask[0] & address) == (~cs_base[0] & address) &&
       (cs_fc[0].mask & fc) == cs_fc[0].value )
    return 1;
  if ( (sim40.reg.cs1ba & 1) && (address & cs_base[1]) == cs_base[1] &&
       (cs_mask[1] & address) == (~cs_base[1] & address) &&
       (cs_fc[1].mask & fc) == cs_fc[1].value )
    return 2;
  if ( (sim40.reg.cs2ba & 1) && (address & cs_base[2]) == cs_base[2] &&
       (cs_mask[2] & address) == (~cs_base[2] & address) &&
       (cs_fc[2].mask & fc) == cs_fc[2].value )
    return 3;
  if ( (sim40.reg.cs3ba & 1) && (address & cs_base[3]) == cs_base[3] &&
       (cs_mask[3] & address) == (~cs_base[3] & address) &&
       (cs_fc[3].mask & fc) == cs_fc[3].value )
    return 4;
  return 0;
}
// 54eb24
//---------------------------------------------------------------------------

// The same for a write, write protected areas (bit 3) are not selected
int sim40_module::getcs_write(uint32 address, uint32 fc)
{
  if ( !(sim40.reg.cs0ba & 1) )  // Global CS0
    return 1;
  if ( (address & cs_base[0]) == cs_base[0] &&
       (cs_mask[0] & address) == (~cs_base[0] & address) &&
       (cs_fc[0].mask & fc) == cs_fc[0].value && !(sim40.reg.cs0ba & 8) )
    return 1;
  if ( (sim40.reg.cs1ba & 1) && (address & cs_base[1]) == cs_base[1] &&
       (cs_mask[1] & address) == (~cs_base[1] & address) &&
       (cs_fc[1].mask & fc) == cs_fc[1].value && !(sim40.reg.cs1ba & 8) )
    return 2;
  if ( (sim40.reg.cs2ba & 1) && (address & cs_base[2]) == cs_base[2] &&
       (cs_mask[2] & address) == (~cs_base[2] & address) &&
       (cs_fc[2].mask & fc) == cs_fc[2].value && !(sim40.reg.cs2ba & 8) )
    return 3;
  if ( (sim40.reg.cs3ba & 1) && (address & cs_base[3]) == cs_base[3] &&
       (cs_mask[3] & address) == (~cs_base[3] & address) &&
       (cs_fc[3].mask & fc) == cs_fc[3].value && !(sim40.reg.cs3ba & 8) )
    return 4;
  return 0;
}
// 54ec38
//---------------------------------------------------------------------------
