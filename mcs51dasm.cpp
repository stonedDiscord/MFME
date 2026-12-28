//---------------------------------------------------------------------------
//  Disassembler of the MCS-51 processors
//
//  The names and mnemonics are from MAME, copyright Steve Ellenoff,
//  see mcs51.h
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "mcs51.h"

//---------------------------------------------------------------------------
#pragma package(smart_init)

#define LATER (MCS51_CMOS | MCS51_I80C52 | MCS51_DS80C320)

struct mem_name
{
  Word        features;			// 0 = all processors
  Word        address;			// 100 + number for bits
  const char *name;
};

static const mem_name mem_names[] = {			// ac3de4, without those of the DS5002FP
  { 0, 0x80, "p0" }, { 0, 0x81, "sp" }, { 0, 0x82, "dpl" }, { 0, 0x83, "dph" },
  { 0, 0x87, "pcon" }, { 0, 0x88, "tcon" }, { 0, 0x89, "tmod" }, { 0, 0x8a, "tl0" },
  { 0, 0x8b, "tl1" }, { 0, 0x8c, "th0" }, { 0, 0x8d, "th1" }, { 0, 0x90, "p1" },
  { 0, 0x98, "scon" }, { 0, 0x99, "sbuf" }, { 0, 0xa0, "p2" }, { 0, 0xa8, "ie" },
  { 0, 0xb0, "p3" }, { 0, 0xb8, "ip" }, { 0, 0xd0, "psw" }, { 0, 0xe0, "acc" },
  { 0, 0xf0, "b" }, { MCS51_I8052, 0xc8, "t2con" }, { MCS51_I8052, 0xca, "rcap2l" },
  { MCS51_I8052, 0xcb, "rcap2h" }, { MCS51_I8052, 0xcc, "tl2" }, { MCS51_I8052, 0xcd, "th2" },
  { MCS51_I80C52, 0xb7, "iph" }, { MCS51_I80C52, 0xa9, "saddr" },
  { MCS51_I80C52, 0xb9, "saden" }, { LATER, 0xd8, "wdcon" }, { LATER, 0x8e, "ckcon" },
  { LATER, 0xc0, "scon1" }, { LATER, 0xc1, "sbuf1" }, { LATER, 0xe8, "eie" },
  { LATER, 0x91, "exif" }, { LATER, 0x86, "dps" }, { LATER, 0xf8, "eip" },
  { LATER, 0xc7, "ta" }, { LATER, 0x84, "dpl1" }, { LATER, 0x85, "dph1" }, { 0, 0x188, "it0" },
  { 0, 0x189, "ie0" }, { 0, 0x18a, "it1" }, { 0, 0x18b, "ie1" }, { 0, 0x18c, "tr0" },
  { 0, 0x18d, "tf0" }, { 0, 0x18e, "tr1" }, { 0, 0x18f, "tf1" }, { 0, 0x198, "ri" },
  { 0, 0x199, "ti" }, { 0, 0x19a, "rb8" }, { 0, 0x19b, "tb8" }, { 0, 0x19c, "ren" },
  { 0, 0x19d, "sm2" }, { 0, 0x19e, "sm1" }, { 0, 0x19f, "sm0" }, { 0, 0x1a8, "ex0" },
  { 0, 0x1a9, "et0" }, { 0, 0x1aa, "ex1" }, { 0, 0x1ab, "et1" }, { 0, 0x1ac, "es" },
  { 0, 0x1ad, "ie.5" }, { 0, 0x1ae, "ie.6" }, { 0, 0x1af, "ea" }, { LATER, 0x1ac, "es0" },
  { LATER, 0x1ad, "et2" }, { LATER, 0x1ae, "es1" }, { MCS51_I8052, 0x1ad, "et2" },
  { 0, 0x1b0, "rxd" }, { 0, 0x1b1, "txd" }, { 0, 0x1b2, "int0" }, { 0, 0x1b3, "int1" },
  { 0, 0x1b4, "t0" }, { 0, 0x1b5, "t1" }, { 0, 0x1b6, "wr" }, { 0, 0x1b7, "rd" },
  { 0, 0x1b8, "px0" }, { 0, 0x1b9, "pt0" }, { 0, 0x1ba, "px1" }, { 0, 0x1bb, "pt1" },
  { 0, 0x1bc, "ps" }, { 0, 0x1bd, "ip.5" }, { 0, 0x1be, "ip.6" }, { 0, 0x1bf, "ip.7" },
  { MCS51_I8052, 0x1bd, "pt2" }, { MCS51_I8052, 0x1c8, "cprl2" }, { MCS51_I8052, 0x1c9, "ct2" },
  { MCS51_I8052, 0x1ca, "tr2" }, { MCS51_I8052, 0x1cb, "exen2" },
  { MCS51_I8052, 0x1cc, "tclk" }, { MCS51_I8052, 0x1cd, "rclk" },
  { MCS51_I8052, 0x1ce, "exf2" }, { MCS51_I8052, 0x1cf, "tf2" }, { 0, 0x1d0, "p" },
  { 0, 0x1d1, "psw.1" }, { 0, 0x1d2, "ov" }, { 0, 0x1d3, "rs0" }, { 0, 0x1d4, "rs1" },
  { 0, 0x1d5, "f0" }, { 0, 0x1d6, "ac" }, { 0, 0x1d7, "cy" },
};

// %r  number of the register            %i  register for an indirect access
// %d  address in the second byte        %e  address in the third byte
// %n  value of the second byte          %m  value of the third byte
// %b  bit address in the second byte    %w  word in the second and third byte
// %o  relative address, second byte     %p  relative address, third byte
// %a  address in the same 2 KB

static const char *const mnemonics[256] = {
  "nop", "ajmp  %a", "ljmp  %w", "rr    a", "inc   a", "inc   %d", "inc   @r%i", "inc   @r%i",
  "inc   r%r", "inc   r%r", "inc   r%r", "inc   r%r", "inc   r%r", "inc   r%r", "inc   r%r",
  "inc   r%r", "jbc   %b,%p", "acall %a", "lcall %w", "rrc   a", "dec   a", "dec   %d",
  "dec   @r%i", "dec   @r%i", "dec   r%r", "dec   r%r", "dec   r%r", "dec   r%r", "dec   r%r",
  "dec   r%r", "dec   r%r", "dec   r%r", "jb    %b,%p", "ajmp  %a", "ret", "rl    a",
  "add   a,#%n", "add   a,%d", "add   a,@r%i", "add   a,@r%i", "add   a,r%r", "add   a,r%r",
  "add   a,r%r", "add   a,r%r", "add   a,r%r", "add   a,r%r", "add   a,r%r", "add   a,r%r",
  "jnb   %b,%p", "acall %a", "reti", "rlc   a", "addc  a,#%n", "addc  a,%d", "addc  a,@r%i",
  "addc  a,@r%i", "addc  a,r%r", "addc  a,r%r", "addc  a,r%r", "addc  a,r%r", "addc  a,r%r",
  "addc  a,r%r", "addc  a,r%r", "addc  a,r%r", "jc    %o", "ajmp  %a", "orl   %d,a",
  "orl   %d,#%m", "orl   a,#%n", "orl   a,%d", "orl   a,@r%i", "orl   a,@r%i", "orl   a,r%r",
  "orl   a,r%r", "orl   a,r%r", "orl   a,r%r", "orl   a,r%r", "orl   a,r%r", "orl   a,r%r",
  "orl   a,r%r", "jnc   %o", "acall %a", "anl   %d,a", "anl   %d,#%m", "anl   a,#%n",
  "anl   a,%d", "anl   a,@r%i", "anl   a,@r%i", "anl   a,r%r", "anl   a,r%r", "anl   a,r%r",
  "anl   a,r%r", "anl   a,r%r", "anl   a,r%r", "anl   a,r%r", "anl   a,r%r", "jz    %o",
  "ajmp  %a", "xrl   %d,a", "xrl   %d,#%m", "xrl   a,#%n", "xrl   a,%d", "xrl   a,@r%i",
  "xrl   a,@r%i", "xrl   a,r%r", "xrl   a,r%r", "xrl   a,r%r", "xrl   a,r%r", "xrl   a,r%r",
  "xrl   a,r%r", "xrl   a,r%r", "xrl   a,r%r", "jnz   %o", "acall %a", "orl   c,%b",
  "jmp   @a+dptr", "mov   a,#%n", "mov   %d,#%m", "mov   @r%i,#%n", "mov   @r%i,#%n",
  "mov   r%r,#%n", "mov   r%r,#%n", "mov   r%r,#%n", "mov   r%r,#%n", "mov   r%r,#%n",
  "mov   r%r,#%n", "mov   r%r,#%n", "mov   r%r,#%n", "sjmp  %o", "ajmp  %a", "anl   c,%b",
  "movc  a,@a+pc", "div   ab", "mov   %e,%d", "mov   %d,@r%i", "mov   %d,@r%i", "mov   %d,r%r",
  "mov   %d,r%r", "mov   %d,r%r", "mov   %d,r%r", "mov   %d,r%r", "mov   %d,r%r",
  "mov   %d,r%r", "mov   %d,r%r", "mov   dptr,#%w", "acall %a", "mov   %b,c", "movc  a,@a+dptr",
  "subb  a,#%n", "subb  a,%d", "subb  a,@r%i", "subb  a,@r%i", "subb  a,r%r", "subb  a,r%r",
  "subb  a,r%r", "subb  a,r%r", "subb  a,r%r", "subb  a,r%r", "subb  a,r%r", "subb  a,r%r",
  "orl   c,/%b", "ajmp  %a", "mov   c,%b", "inc   dptr", "mul   ab", "ill/rsv", "mov   @r%i,%d",
  "mov   @r%i,%d", "mov   r%r,%d", "mov   r%r,%d", "mov   r%r,%d", "mov   r%r,%d",
  "mov   r%r,%d", "mov   r%r,%d", "mov   r%r,%d", "mov   r%r,%d", "anl   c,/%b", "acall %a",
  "cpl   %b", "cpl   c", "cjne  a,#%n,%p", "cjne  a,%d,%p", "cjne  @r%i,#%n,%p",
  "cjne  @r%i,#%n,%p", "cjne  r%r,#%n,%p", "cjne  r%r,#%n,%p", "cjne  r%r,#%n,%p",
  "cjne  r%r,#%n,%p", "cjne  r%r,#%n,%p", "cjne  r%r,#%n,%p", "cjne  r%r,#%n,%p",
  "cjne  r%r,#%n,%p", "push  %d", "ajmp  %a", "clr   %b", "clr   c", "swap  a", "xch   a,%d",
  "xch   a,@r%i", "xch   a,@r%i", "xch   a,r%r", "xch   a,r%r", "xch   a,r%r", "xch   a,r%r",
  "xch   a,r%r", "xch   a,r%r", "xch   a,r%r", "xch   a,r%r", "pop   %d", "acall %a",
  "setb  %b", "setb  c", "da   a", "djnz  %d,%p", "xchd  a,@r%i", "xchd  a,@r%i",
  "djnz  r%r,%o", "djnz  r%r,%o", "djnz  r%r,%o", "djnz  r%r,%o", "djnz  r%r,%o",
  "djnz  r%r,%o", "djnz  r%r,%o", "djnz  r%r,%o", "movx  a,@dptr", "ajmp  %a", "movx  a,@r%i",
  "movx  a,@r%i", "clr   a", "mov   a,%d", "mov   a,@r%i", "mov   a,@r%i", "mov   a,r%r",
  "mov   a,r%r", "mov   a,r%r", "mov   a,r%r", "mov   a,r%r", "mov   a,r%r", "mov   a,r%r",
  "mov   a,r%r", "movx  @dptr,a", "acall %a", "movx  @r%i,a", "movx  @r%i,a", "cpl   a",
  "mov   %d,a", "mov   @r%i,a", "mov   @r%i,a", "mov   r%r,a", "mov   r%r,a", "mov   r%r,a",
  "mov   r%r,a", "mov   r%r,a", "mov   r%r,a", "mov   r%r,a", "mov   r%r,a",
};
//---------------------------------------------------------------------------

static const char *const bank_names[32] = {
  "rb0r0", "rb0r1", "rb0r2", "rb0r3", "rb0r4", "rb0r5", "rb0r6", "rb0r7", "rb1r0", "rb1r1",
  "rb1r2", "rb1r3", "rb1r4", "rb1r5", "rb1r6", "rb1r7", "rb2r0", "rb2r1", "rb2r2", "rb2r3",
  "rb2r4", "rb2r5", "rb2r6", "rb2r7", "rb3r0", "rb3r1", "rb3r2", "rb3r3", "rb3r4", "rb3r5",
  "rb3r6", "rb3r7",
};

void mcs51::init_names(void)
{
  const int count = sizeof(mem_names) / sizeof(mem_names[0]);
  int i;

  memset(names, 0, sizeof(names));
  for (i = 0; i < 32; i++)
    names[i] = bank_names[i];
  for (i = 0; i < count; i++)
    if (mem_names[i].features == 0)
      names[mem_names[i].address] = mem_names[i].name;
  for (i = 0; i < count; i++)			// these replace the general ones
    if (mem_names[i].features & features)
      names[mem_names[i].address] = mem_names[i].name;
  names_ready = true;
}
// 5ba9b4

static int put_name(char *buffer, const char *const *names, Byte address)
{
  if (names[address])
    return sprintf(buffer, "%s", names[address]);
  return sprintf(buffer, "$%02X", address);
}
// 5baa18

static int put_bit(char *buffer, const char *const *names, Byte address)
{
  if (address < 0x80)
    return sprintf(buffer, "$%02X.%d", 0x20 | (address >> 3), address & 7);
  if (names[0x100 + address])
    return sprintf(buffer, "%s", names[0x100 + address]);
  int length = put_name(buffer, names, (Byte)(address & 0xf8));
  return length + sprintf(buffer + length, ".%d", address & 7);
}
// 5baa84, shows bit 7 of 2f as "$7F"

// Returns the length of the instruction

int mcs51::disassemble(char *buffer, int address, const Byte *code)
{
  char  text[64];
  char *out    = text;
  Byte  op     = code[address];
  Byte  data1  = code[address + 1];
  Byte  data2  = code[address + 2];
  int   length = 1;
  int   i;

  if (!names_ready)
    init_names();

  for (const char *format = mnemonics[op]; *format; format++) {
    if (*format != '%') {
      *out++ = *format;
      continue;
    }
    switch (*++format) {
      case 'r' :
        out += sprintf(out, "%d", op & 7);
        break;
      case 'i' :
        out += sprintf(out, "%d", op & 1);
        break;
      case 'd' :
        out += put_name(out, names, data1);
        if (length < 2)
          length = 2;
        break;
      case 'e' :
        out += put_name(out, names, data2);
        length = 3;
        break;
      case 'n' :
        out += sprintf(out, "$%02X", data1);
        length = 2;
        break;
      case 'm' :
        out += sprintf(out, "$%02X", data2);
        length = 3;
        break;
      case 'b' :
        out += put_bit(out, names, data1);
        length = 2;
        break;
      case 'w' :
        out += sprintf(out, "$%04X", (data1 << 8) | data2);
        length = 3;
        break;
      case 'o' :
        out += sprintf(out, "$%04X", (address + 2 + (signed char)data1) & 0xffff);
        length = 2;
        break;
      case 'p' :
        out += sprintf(out, "$%04X", (address + 3 + (signed char)data2) & 0xffff);
        length = 3;
        break;
      case 'a' :
        out += sprintf(out, "$%04X", ((address + 2) & 0xf800) | ((op & 0xe0) << 3) | data1);
        length = 2;
        break;
    }
  }
  *out = 0;

  buffer += sprintf(buffer, "%08X  ", address);
  for (i = 0; i < 5; i++) {
    if (i < length)
      buffer += sprintf(buffer, "%02x ", code[address + i]);
    else
      buffer += sprintf(buffer, "   ");
  }
  strcpy(buffer, text);
  return length;
}
// 5bab6c
