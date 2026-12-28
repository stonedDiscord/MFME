//---------------------------------------------------------------------------
//	scmp.cpp
//
//	National Semiconductor SC/MP
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "scmp.h"
//---------------------------------------------------------------------------

__fastcall scmp::scmp(void)
{
  ptr[0] = &PC;
  ptr[1] = &P1;
  ptr[2] = &P2;
  ptr[3] = &P3;
}
// 5ff984
//---------------------------------------------------------------------------

void __fastcall scmp::write2(int, Byte)
{
}
// 42dcd8
//---------------------------------------------------------------------------

Byte __fastcall scmp::read2(int)
{
  return 0;
}
// 42dcdc
//---------------------------------------------------------------------------

int __fastcall scmp::dasm(int, char *, int)
{
  return 0;
}
// 42dce0
//---------------------------------------------------------------------------

// Addresses are only counted within a page of 4K
Word __fastcall scmp::add12(Word base, signed char disp)
{
  return ((base + disp) & 0x0fff) | (base & 0xf000);
}
// 5ffa18
//---------------------------------------------------------------------------

Byte __fastcall scmp::fetch(void)
{
  Word addr = PC.w.l;

  PC.w.l = add12(addr, 1);
  return read(addr);
}
// 5ff9e8, 5ffa2c
//---------------------------------------------------------------------------

void __fastcall scmp::add(Byte value)
{
  int sum = AC + value + (SR >> 7);
  Byte overflow = 0;

  if ( !((AC ^ value) & 0x80) && ((AC ^ sum) & 0x80) )
    overflow = SCMP_OV;
  AC = sum;
  SR &= ~(SCMP_CY | SCMP_OV);
  if ( sum & 0x100 )
    SR |= SCMP_CY;
  SR |= overflow;
}
// 5ffa60
//---------------------------------------------------------------------------

void __fastcall scmp::add_decimal(Byte value)
{
  int sum = (value & 0x0f) + (value >> 4) * 10 + (AC >> 4) * 10 + (AC & 0x0f) + (SR >> 7);

  AC = ((sum / 10) % 10 << 4) + sum % 10;
  SR &= ~SCMP_CY;
  if ( sum > 99 )
    SR |= SCMP_CY;
}
// 5ffae0
//---------------------------------------------------------------------------

Word __fastcall scmp::effective_address(Byte code)
{
  PAIR *reg = ptr[code & 3];
  Word base = reg->w.l;			// for PC this is the address of the displacement
  Word addr;
  Byte disp = fetch();

  if ( disp == 0x80 )
    disp = ER;
  addr = add12(base, disp);
  if ( !(code & 4) )
    return addr;
  if ( !(code & 3) )
    return 0;
  reg->w.l = addr;				// a negative displacement is added first
  return (disp & 0x80) ? addr : base;
}
// 5ffb8c
//---------------------------------------------------------------------------

void __fastcall scmp::branch(Byte code, bool taken)
{
  Byte disp = fetch();

  icount += 9;
  if ( taken ) {
    PC.w.l = add12(ptr[code & 3]->w.l, disp);
    icount += 2;
  }
}
// part of 5ffc24
//---------------------------------------------------------------------------

void __fastcall scmp::execute_op(Byte code)
{
  Byte temp;
  Word addr;

  if ( code & 0x80 ) {
    if ( code >= 0xc0 && (code & 7) != 4 ) {		// memory reference
      addr = effective_address(code);
      if ( (code & 0xf8) == 0xc8 ) {
        icount += 18;
        write(addr, AC);
        return;
      }
      temp = read(addr);
      switch ( code & 0xf8 ) {
        case 0xc0:
          icount += 18;
          AC = temp;
          break;
        case 0xd0:
          icount += 18;
          AC &= temp;
          break;
        case 0xd8:
          icount += 18;
          AC |= temp;
          break;
        case 0xe0:
          icount += 18;
          AC ^= temp;
          break;
        case 0xe8:
          icount += 23;
          add_decimal(temp);
          break;
        case 0xf0:
          icount += 19;
          add(temp);
          break;
        case 0xf8:
          icount += 20;
          add(~temp);
          break;
      }
      return;
    }
    switch ( code ) {
      case 0x8f:					// dly
        temp = fetch();
        icount = 13 + 2 * AC + 2 * temp + (temp << 9);
        AC = 0xff;
        break;
      case 0x90: case 0x91: case 0x92: case 0x93:	// jmp
        branch(code, true);
        break;
      case 0x94: case 0x95: case 0x96: case 0x97:	// jp
        branch(code, !(AC & 0x80));
        break;
      case 0x98: case 0x99: case 0x9a: case 0x9b:	// jz
        branch(code, AC == 0);
        break;
      case 0x9c: case 0x9d: case 0x9e: case 0x9f:	// jnz
        branch(code, AC != 0);
        break;
      case 0xa8: case 0xa9: case 0xaa: case 0xab:	// ild
        addr = effective_address(code & 3);
        icount += 22;
        AC = read(addr) + 1;
        write(addr, AC);
        break;
      case 0xb8: case 0xb9: case 0xba: case 0xbb:	// dld
        addr = effective_address(code & 3);
        icount += 22;
        AC = read(addr) - 1;
        write(addr, AC);
        break;
      case 0xc4:					// ldi
        icount += 10;
        AC = fetch();
        break;
      case 0xd4:					// ani
        icount += 10;
        AC &= fetch();
        break;
      case 0xdc:					// ori
        icount += 10;
        AC |= fetch();
        break;
      case 0xe4:					// xri
        icount += 10;
        AC ^= fetch();
        break;
      case 0xec:					// dai
        icount += 15;
        add_decimal(fetch());
        break;
      case 0xf4:					// adi
        icount += 11;
        add(fetch());
        break;
      case 0xfc:					// cai
        icount += 12;
        add(~fetch());
        break;
      default:
        icount++;
        break;
    }
    return;
  }
  switch ( code ) {
    case 0x00:						// halt
      icount += 8;
      halt(1);
      halt(0);
      break;
    case 0x01:						// xae
      icount += 7;
      temp = AC;
      AC = ER;
      ER = temp;
      break;
    case 0x02:						// ccl
      icount += 5;
      SR &= ~SCMP_CY;
      break;
    case 0x03:						// scl
      icount += 5;
      SR |= SCMP_CY;
      break;
    case 0x04:						// dint
      icount += 6;
      SR &= ~SCMP_IE;
      break;
    case 0x05:						// ien
      icount += 6;
      if ( !(SR & SCMP_IE) ) {
        skip_int = true;
        SR |= SCMP_IE;
      }
      break;
    case 0x06:						// csa
      icount += 5;
      SR &= ~(SCMP_SA | SCMP_SB);
      if ( sense_a() )
        SR |= SCMP_SA;
      if ( sense_b() )
        SR |= SCMP_SB;
      AC = SR;
      break;
    case 0x07:						// cas
      icount += 6;
      if ( !(SR & SCMP_IE) && (AC & SCMP_IE) )
        skip_int = true;
      SR = AC;
      flags_out(AC & 7);
      break;
    case 0x08:						// nop
      icount += 5;
      break;
    case 0x19:						// sio
      icount += 5;
      serial_out(ER & 1);
      ER >>= 1;
      if ( serial_in() )
        ER |= 0x80;
      break;
    case 0x1c:						// sr
      icount += 5;
      AC >>= 1;
      break;
    case 0x1d:						// srl
      icount += 5;
      AC = (AC >> 1) | (SR & SCMP_CY);
      break;
    case 0x1e:						// rr
      icount += 5;
      AC = (AC >> 1) | (AC << 7);
      break;
    case 0x1f:						// rrl
      icount += 5;
      temp = AC;
      AC = (temp >> 1) | (SR & SCMP_CY);
      SR = (SR & ~SCMP_CY) | (temp << 7);
      break;
    case 0x30: case 0x31: case 0x32: case 0x33:	// xpal
      icount += 8;
      temp = AC;
      AC = ptr[code & 3]->b.l;
      ptr[code & 3]->b.l = temp;
      break;
    case 0x34: case 0x35: case 0x36: case 0x37:	// xpah
      icount += 8;
      temp = AC;
      AC = ptr[code & 3]->b.h;
      ptr[code & 3]->b.h = temp;
      break;
    case 0x3c: case 0x3d: case 0x3e: case 0x3f:	// xppc
      icount += 7;
      addr = add12(PC.w.l, -1);
      PC.w.l = ptr[code & 3]->w.l;
      ptr[code & 3]->w.l = addr;
      PC.w.l = add12(PC.w.l, 1);
      break;
    case 0x40:						// lde
      icount += 6;
      AC = ER;
      break;
    case 0x50:						// ane
      icount += 6;
      AC &= ER;
      break;
    case 0x58:						// ore
      icount += 6;
      AC |= ER;
      break;
    case 0x60:						// xre
      icount += 6;
      AC ^= ER;
      break;
    case 0x68:						// dae
      icount += 11;
      add_decimal(ER);
      break;
    case 0x70:						// ade
      icount += 7;
      add(ER);
      break;
    case 0x78:						// cae
      icount += 8;
      add(~ER);
      break;
    default:
      icount++;
      break;
  }
}
// 5ffc24
//---------------------------------------------------------------------------

void __fastcall scmp::take_interrupt(void)
{
  Word addr = add12(PC.w.l, -1);

  SR &= ~SCMP_IE;
  icount += 8;
  PC.w.l = P3.w.l;
  P3.w.l = addr;
  PC.w.l = add12(PC.w.l, 1);
}
// 600578
//---------------------------------------------------------------------------

// Runs for one cycle. An instruction does its work in the first one.
int __fastcall scmp::step(void)
{
  if ( icount )
    icount--;
  else {
    if ( skip_int )
      skip_int = false;
    else if ( SR & SCMP_IE )
      if ( sense_a() )
        take_interrupt();
    execute_op(fetch());
  }
  return 1;
}
// 6005cc
//---------------------------------------------------------------------------

void __fastcall scmp::reset(void)
{
  PC.d = 1;
  P1.d = 0;
  P2.d = 0;
  P3.d = 0;
  AC = 0;
  ER = 0;
  SR = 0;
  skip_int = false;
  icount = 0;
}
// 600628
//---------------------------------------------------------------------------

void __fastcall scmp::serial_out(Byte)
{
}
// 600670
//---------------------------------------------------------------------------

bool __fastcall scmp::serial_in(void)
{
  return false;
}
// 600674
//---------------------------------------------------------------------------

void __fastcall scmp::halt(Byte)
{
}
// 600678
//---------------------------------------------------------------------------

bool __fastcall scmp::sense_a(void)
{
  return false;
}
// 60067c
//---------------------------------------------------------------------------

bool __fastcall scmp::sense_b(void)
{
  return false;
}
// 600680
//---------------------------------------------------------------------------

void __fastcall scmp::flags_out(Byte)
{
}
// 600684
//---------------------------------------------------------------------------

// v20.1 has a case for each instruction, the text is the same
int __fastcall scmp::disassemble(char *buff, int pc, const Byte *oprom, const Byte *opram, char **)
{
  static const char * const memory_ops[8] = { "ld", "st", "and", "or", "xor", "dad", "add", "cad" };
  static const char * const immediate_ops[8] = { "ldi", "", "ani", "ori", "xri", "dai", "adi", "cai" };
  static const char * const jumps[4] = { "jmp", "jp", "jz", "jnz" };
  Byte code = oprom[pc];
  Byte arg;
  int reg = code & 3;
  int length = 1;				// bytes shown
  int size = 1;
  int target;
  int i;
  char disp[12], operand[20], text[40];
  const char *name = NULL;

  buff += sprintf(buff, "%04X   ", pc);
  strcpy(text, "illegal");
  if ( code & 0x80 ) {
    arg = opram[pc + 1];
    size = 2;
    length = 2;
    target = pc + 2;			// v20.1 leaves this undefined for a displacement from E
    if ( arg == 0x80 )
      strcpy(disp, "E");
    else if ( arg & 0x80 ) {
      sprintf(disp, "-$%02x", 0x100 - arg);
      target -= 0x100 - arg;
    } else {
      sprintf(disp, "+$%02x", arg);
      target += arg;
    }
    sprintf(operand, "%s(%d)", disp, reg);
    if ( code == 0x8f )
      sprintf(text, "dly $%02x", arg);
    else if ( code >= 0x90 && code <= 0x9f ) {
      if ( reg )
        sprintf(text, "%s %s $%04X", jumps[(code >> 2) & 3], operand, target);
      else
        sprintf(text, "%s $%04X", jumps[(code >> 2) & 3], target);
    } else if ( (code & 0xfc) == 0xa8 )
      sprintf(text, "ild %s", operand);
    else if ( (code & 0xfc) == 0xb8 )
      sprintf(text, "dld %s", operand);
    else if ( code >= 0xc0 && code != 0xcc ) {
      i = (code >> 3) & 7;
      if ( !(code & 4) )
        sprintf(text, "%s %s", memory_ops[i], reg ? operand : disp);
      else if ( reg )
        sprintf(text, "%s @%s", memory_ops[i], operand);
      else
        sprintf(text, "%s #$%02x", immediate_ops[i], arg);
    } else {
      size = 1;
      length = 1;
    }
  } else {
    switch ( code ) {
      case 0x00: name = "halt"; break;
      case 0x01: name = "xae"; break;
      case 0x02: name = "ccl"; break;
      case 0x03: name = "scl"; break;
      case 0x04: name = "dint"; break;
      case 0x05: name = "ien"; break;
      case 0x06: name = "csa"; break;
      case 0x07: name = "cas"; break;
      case 0x08: name = "nop"; break;
      case 0x19: name = "sio"; break;
      case 0x1c: name = "sr"; break;
      case 0x1d: name = "srl"; break;
      case 0x1e: name = "rr"; break;
      case 0x1f: name = "rrl"; break;
      case 0x40: name = "lde"; break;
      case 0x50: name = "ane"; break;
      case 0x58: name = "ore"; break;
      case 0x60: name = "xre"; break;
      case 0x68: name = "dae"; break;
      case 0x70: name = "ade"; break;
      case 0x78: name = "cae"; break;
    }
    if ( name )
      strcpy(text, name);
    else if ( (code & 0xfc) == 0x30 )
      sprintf(text, "xpal %d", reg);
    else if ( (code & 0xfc) == 0x34 )
      sprintf(text, "xpah %d", reg);
    else if ( (code & 0xfc) == 0x3c )
      sprintf(text, "xppc %d", reg);
  }
  for ( i = 0; i < length; i++ )
    buff += sprintf(buff, "%02X ", oprom[pc + i]);
  for ( ; i < 4; i++ )
    buff += sprintf(buff, "   ");
  strcpy(buff, text);
  return size;
}
// 600688
//---------------------------------------------------------------------------
