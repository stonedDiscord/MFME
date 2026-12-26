//---------------------------------------------------------------------------
//	debugr.cpp
//
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <string.h>
#include "debugr.h"
#include "systembase.h"
#include "debug.h"
#include "sample.h"
#include "diag.h"
//---------------------------------------------------------------------------

debugr::debugr()
{
  int size;

  cycles = 0;
  unk780d28 = 0;
  trace_index = 0;
  state = MS_RUNNING;
  trace_ptr = trace;
  no_breakpoints = false;
  unk780d38 = NULL;
  system = NULL;
  form = NULL;
  memset(trace, 0, sizeof(trace));
  memset(labels, 0, sizeof(labels));
  has_labels = false;
  label_file[0] = 0;
  execute_index = -1;
  read_index = -1;
  write_index = -1;
  execute_bp = NULL;
  read_bp = NULL;
  write_bp = NULL;
  trace_on = false;
  slice_cycles = 0;
  time_to_live = 0;
  coin_timer = 0;
  note_timer = 0;

  size = Effects->GetSampleRate() / 100;		// samples in 10ms
  frame_samples = size * 2;
  frame_bytes = size * 4;
  samples = (short *)new char[frame_bytes * SOUND_BUFFERS];
  memset(samples, 0, frame_bytes * SOUND_BUFFERS);
  blip.set_sample_rate(Effects->GetSampleRate(), 250);
  blip.bass_freq(1);
  synth[0].volume(0.5);
  synth[0].output(&blip);
  synth[1].volume(0.5);
  synth[1].output(&blip);
  synth[2].volume(0.5);
  synth[2].output(&blip);
  sound_cycles = 0;
  sound_frames = 0;
  channel = 0xff;
  sound_read = 0;
  sound_write = 0;
  sleeps = 0;
}
// 455608
//---------------------------------------------------------------------------

debugr::~debugr()
{
  FILE *fp;
  int i;

  delete[] (char *)samples;
  if ( unk780d38 )
    delete[] (char *)unk780d38;
  if ( has_labels ) {
    fp = fopen(label_file, "wb");
    if ( fp ) {
      for ( i = 0; i < 0x10000; i++ )
        if ( labels[i] ) {
          fprintf(fp, "%04X %s\r\n", i, labels[i]);
          delete[] labels[i];
        }
      fclose(fp);
    }
  }
}
// 455960
//---------------------------------------------------------------------------

void debugr::load_labels(String filename)
{
  FILE *fp;
  char name[100];
  int address;

  fp = fopen(AnsiString(filename).c_str(), "rb");
  if ( fp ) {
    while ( !feof(fp) ) {
      fscanf(fp, "%04X %[^\r]\n", &address, name);
      if ( address < 0x10000 ) {
        labels[address] = new char[strlen(name) + 1];
        sprintf(labels[address], "%s", name);
        has_labels = true;
      }
    }
    fclose(fp);
  }
}
// 455a98
//---------------------------------------------------------------------------

int debugr::getpage(void)
{
  return 0;
}
// 455b8c
//---------------------------------------------------------------------------

int debugr::getstack(void)
{
  return 0;
}
// 455b90
//---------------------------------------------------------------------------

int debugr::getstacktop(void)
{
  return 0;
}
// 455b94
//---------------------------------------------------------------------------

int debugr::memory_size(Byte)
{
  return 0;
}
// 455b98
//---------------------------------------------------------------------------

void debugr::trace_text(const trace_t *, char *)
{
}
// 455b9c
//---------------------------------------------------------------------------

// Run one processor until its system is terminated, in slices of 10ms or, for
// the fast ones, of 20ms.

void debugr::run(void)
{
  LARGE_INTEGER now, end;
  __int64 next;
  __int64 frame = TicksPerFrame;
  __int64 ms = TicksPerMs;
  int todo = 0;
  bool sound;

  blip.clock_rate(clock);
  if ( clock >= 32000000 ) {
    slice_cycles = clock / 50;
    frame = TicksPerFrame * 2;
  } else
    slice_cycles = clock / 100;
  ms_cycles = clock / 1000;
  QueryPerformanceCounter(&now);
  next = now.QuadPart + ms;
  sound = channel < 0xff;

  while ( !system->Terminated ) {
    if ( next - now.QuadPart - ms > 0 ) {
      sleeps++;
      Sleep(1);
      QueryPerformanceCounter(&now);
      continue;
    }
    while ( next > now.QuadPart )
      QueryPerformanceCounter(&now);
    next += frame;
    if ( next < now.QuadPart )
      next = now.QuadPart;			// too slow, don't try to catch up

    if ( state != MS_HALTED ) {
      todo += slice_cycles;
      do {
        todo -= run_one();
      } while ( todo > 0 );
      if ( sound )
        end_frame(slice_cycles);
    }

    QueryPerformanceCounter(&end);
    busy_time = end.LowPart - now.LowPart;
    slack = (int)next - end.LowPart;
    now = end;
    if ( time_to_live )
      if ( --time_to_live == 0 )
        system->Terminate();
  }
}
// 455ba0
//---------------------------------------------------------------------------

void debugr::set_clock(int new_clock)
{
  blip.clock_rate(new_clock);
  slice_cycles = new_clock / 100;
  clock = new_clock;
  ms_cycles = new_clock / 1000;
}
// 455dac
//---------------------------------------------------------------------------

// Run one instruction, or carry out what the debugger has asked for. Returns
// the number of cycles taken.

int debugr::run_one(void)
{
  int time;

  if ( state < MS_READ_BP ) {
    trace_index++;
    trace_ptr++;
    if ( trace_index > TRACE_LENGTH - 1 ) {
      trace_index = 0;
      trace_ptr = trace;
    }
    time = execute();
    trace_ptr->cycles = time;
    last_cycles = time;
    trace_ptr->total = cycles + time;
    cycles += time;
    sound_cycles += time;
    if ( coin_timer > 0 ) {
      coin_timer -= time;
      if ( coin_timer <= 0 && system->coin_time > 0 )
        system->CoinTick();
    }
    if ( note_timer > 0 ) {
      note_timer -= time;
      if ( note_timer <= 0 && system->note_time > 0 )
        system->NoteTick();
    }
    if ( state == MS_STEPPING ) {
      system->do_debug(form);
      state = MS_HALTED;
      form->Halt();
    }
    return time;
  }

  switch ( state ) {
    case MS_READ_BP:
    case MS_WRITE_BP:
    case MS_EXECUTE_BP:
      if ( form ) {
        system->do_debug(form);
        form->Halt();
      }
      state = MS_HALTED;
      break;
    case MS_RESET:
      Effects->StopAll();
      hard_reset(1);
      state = MS_RUNNING;
      break;
    case MS_RESUME:
      if ( form )
        form->RunClick(NULL);
      else
        state = MS_RUNNING;
      break;
    case MS_RESET2:
      hard_reset(2);
      state = MS_RUNNING;
      break;
    case MS_CLEAR_RAM:
      ClearRAM();
      state = MS_RESET;
      break;
    case MS_SNAPSHOT:
      system->saveram(1);
      state = MS_RUNNING;
      break;
    case MS_RELOAD_RAM:
      hard_reset(3);
      system->load_ram();
      state = MS_RUNNING;
      break;
  }
  return 1;
}
// 455dec
//---------------------------------------------------------------------------

// Run two processors together, keeping them as close as possible.

void debugr::run_both(debugr *first, debugr *second)
{
  LARGE_INTEGER now, end;
  __int64 next;
  __int64 frame = TicksPerFrame;
  __int64 ms = TicksPerMs;
  int todo1 = 0, todo2 = 0;
  int time1, time2;
  int scale1, scale2, common;
  int time;
  bool sound1, sound2;

  first->blip.clock_rate(first->clock);
  second->blip.clock_rate(second->clock);
  first->ms_cycles = first->clock / 1000;
  second->ms_cycles = second->clock / 1000;
  sound1 = first->channel < 0xff;
  sound2 = second->channel < 0xff;
  first->frame_cycles = first->clock / 100;
  second->frame_cycles = second->clock / 100;
  QueryPerformanceCounter(&now);
  next = now.QuadPart + ms;
  common = lcm(first->frame_cycles, second->frame_cycles);
  scale1 = common / first->frame_cycles;
  scale2 = common / second->frame_cycles;

  while ( !first->system->Terminated ) {
    if ( next - now.QuadPart - ms > 0 ) {
      first->sleeps++;
      second->sleeps++;
      Sleep(1);
      QueryPerformanceCounter(&now);
      continue;
    }
    while ( next > now.QuadPart )
      QueryPerformanceCounter(&now);
    next += frame;
    if ( next < now.QuadPart )
      next = now.QuadPart;

    todo1 += first->frame_cycles;
    todo2 += second->frame_cycles;
    time1 = 0;
    time2 = 0;
    while ( todo1 > 0 || todo2 > 0 ) {
      if ( todo1 > 0 && ( time1 <= time2 || todo2 <= 0 ) ) {
        time = first->run_one();
        todo1 -= time;
        time1 += scale1 * time;
      }
      if ( todo2 > 0 && ( time2 <= time1 || todo1 <= 0 ) ) {
        time = second->run_one();
        todo2 -= time;
        time2 += scale2 * time;
      }
    }
    if ( sound1 )
      first->end_frame(first->frame_cycles);
    if ( sound2 )
      second->end_frame(second->frame_cycles);

    QueryPerformanceCounter(&end);
    first->busy_time = end.LowPart - now.LowPart;
    second->busy_time = end.LowPart - now.LowPart;
    first->slack = (int)next - end.LowPart;
    second->slack = (int)next - end.LowPart;
    now = end;
  }
}
// 455ff4
//---------------------------------------------------------------------------

// End a slice of sound. Every second one the samples go to the sound card.

void debugr::end_frame(int time)
{
  int modified, left;
  short *ptr;
  unsigned int count;

  if ( ++sound_frames != 2 )
    return;
  system->sound_updates++;
  modified = blip.end_frame(time * 2);
  ptr = samples + sound_write * frame_samples;
  sound_queued = sound_write - sound_read;
  if ( sound_queued < 0 )
    sound_queued += SOUND_BUFFERS;
  count = blip.read_samples(ptr, frame_samples, false);
  if ( sound_queued <= 2 || modified ) {
    sound_write = (sound_write + 1) & (SOUND_BUFFERS - 1);
    for ( ; count < frame_samples; count++ )
      ptr[count] = ptr[(int)count - 1];
    Effects->PlayStream(channel, ptr, (int *)&sound_read, count);
  }
  left = blip.samples_avail();
  if ( left )
    blip.remove_samples(left);
  sound_frames = 0;
  sound_cycles = 0;
}
// 4562c8
//---------------------------------------------------------------------------

// Look for breakpoints matching an access. Returns true if one stops the
// processor. The v20.1 binary has a copy of this in each of the functions
// below.

bool debugr::check(BreakpointList *list, unsigned int address, unsigned int value,
                   unsigned int pc, int size, bool port, const char *text,
                   int *index, Breakpoint **ptr)
{
  Breakpoint *bp;
  bool stop = false;
  bool hit;
  int count = list->count;
  int i;

  if ( count == 0 || no_breakpoints || list->busy )
    return false;
  bp = list->next;
  list->busy = true;
  for ( i = 0; i < count; i++, bp = bp->next ) {
    if ( bp->port != port )
      continue;
    if ( port )
      hit = (address & bp->mask) == bp->address;
    else
      hit = bp->address - (address & bp->mask) < (unsigned int)size;
    if ( !hit )
      continue;
    if ( bp->on_change )
      hit = bp->last_value != value;
    else
      hit = ((value & bp->value_mask) == bp->value) != bp->invert;
    if ( !hit )
      continue;
    bp->last_value = value;
    bp->last_address = address;
    bp->size = size;
    bp->hits++;
    if ( bp->log )
      DataWindow->AddMessage(0xb0, text, i + 1, bp->hits, value, address, pc,
                             cycles, cycles - bp->time);
    if ( bp->stop ) {
      *index = i;
      *ptr = bp;
      stop = true;
      break;
    }
    bp->time = cycles;
  }
  list->busy = false;
  return stop;
}
//---------------------------------------------------------------------------

void debugr::check_read32(unsigned int address, unsigned int value, unsigned int pc)
{
  if ( check(&read_list, address, value, pc, 4, false,
             "**** Read BP %d(%d) %08x %08x @ %08x cycles %u last %u ****",
             &read_index, &read_bp) )
    state = MS_READ_BP;
}
// 4563cc
//---------------------------------------------------------------------------

void debugr::check_read16(unsigned int address, Word value, unsigned int pc)
{
  if ( check(&read_list, address, value, pc, 2, false,
             "**** Read BP %d(%d) %04x %08x @ %08x cycles %u last %u ****",
             &read_index, &read_bp) )
    state = MS_READ_BP;
}
// 4564fc
//---------------------------------------------------------------------------

void debugr::check_read(unsigned int address, Byte value, unsigned int pc)
{
  if ( check(&read_list, address, value, pc, 1, false,
             "**** Read BP %d(%d) %02x %08x @ %08x cycles %u last %u ****",
             &read_index, &read_bp) )
    state = MS_READ_BP;
}
// 45662c
//---------------------------------------------------------------------------

void debugr::check_readport(unsigned int address, Byte value, unsigned int pc)
{
  if ( check(&read_list, address, value, pc, 2, true,
             "**** Read BP Port %d(%d) %02x %04x @ %08x cycles %u last %u ****",
             &read_index, &read_bp) )
    state = MS_READ_BP;
}
// 45675c
//---------------------------------------------------------------------------

void debugr::check_write32(unsigned int address, unsigned int value, unsigned int pc)
{
  if ( check(&write_list, address, value, pc, 4, false,
             "**** Write BP %d(%d) %08x %08x @ %08x cycles %u last %u ****",
             &write_index, &write_bp) )
    state = MS_WRITE_BP;
}
// 45688c
//---------------------------------------------------------------------------

void debugr::check_write16(unsigned int address, Word value, unsigned int pc)
{
  if ( check(&write_list, address, value, pc, 2, false,
             "**** Write BP %d(%d) %04x %08x @ %08x cycles %u last %u ****",
             &write_index, &write_bp) )
    state = MS_WRITE_BP;
}
// 4569bc
//---------------------------------------------------------------------------

void debugr::check_write(unsigned int address, Byte value, unsigned int pc)
{
  if ( check(&write_list, address, value, pc, 1, false,
             "**** Write BP %d(%d) %02x %08x @ %08x cycles %u last %u ****",
             &write_index, &write_bp) )
    state = MS_WRITE_BP;
}
// 456aec
//---------------------------------------------------------------------------

void debugr::check_writeport(unsigned int address, Byte value, unsigned int pc)
{
  if ( check(&write_list, address, value, pc, 2, true,
             "**** Write BP Port %d(%d) %02x %04x @ %08x cycles %u last %u ****",
             &write_index, &write_bp) )
    state = MS_WRITE_BP;
}
// 456c1c
//---------------------------------------------------------------------------

void debugr::check_execute(unsigned int address, int page)
{
  Breakpoint *bp;
  int count = execute_list.count;
  int i;

  if ( count == 0 || no_breakpoints || execute_list.busy )
    return;
  bp = execute_list.next;
  execute_list.busy = true;
  for ( i = 0; i < count; i++, bp = bp->next )
    if ( address == bp->address && ( bp->page < 0 || bp->page == page ) ) {
      bp->hits++;
      if ( bp->stop ) {
        state = MS_EXECUTE_BP;
        execute_index = i;
        execute_bp = bp;
      }
      if ( bp->log ) {
        DataWindow->AddMessage(0xb0,
                    "**** Execute BP %d(%d) @ %02x:%x cycles %u(%u) last %u ****",
                    i + 1, bp->hits, page, address, cycles,
                    cycles - execute_time, cycles - bp->time);
        execute_time = cycles;
      }
      bp->time = cycles;
      break;
    }
  execute_list.busy = false;
}
// 456d4c
//---------------------------------------------------------------------------

Breakpoint::Breakpoint(Byte Atype)
{
  next = this;
  prev = this;
  type = Atype;
  address = 0;
  value = 0;
  page = -1;
  last_value = 0;
  last_address = 0;
  value_mask = 0;
  mask = 0xffffffff;
  hits = 0;
  log = false;
  stop = false;
  time = 0;
  invert = false;
  on_change = false;
  size = 0;
  port = false;
}
// 456e68
//---------------------------------------------------------------------------

BreakpointList::BreakpointList()
{
  count = 0;
  busy = false;
  next = end();
  prev = end();
}
// 456f14
//---------------------------------------------------------------------------

BreakpointList::~BreakpointList()
{
  clear();
}
// 456f8c
//---------------------------------------------------------------------------

void BreakpointList::unlink(Breakpoint *bp)
{
  bp->prev->next = bp->next;
  bp->next->prev = bp->prev;
}
// 45703c
//---------------------------------------------------------------------------

void BreakpointList::add(const Breakpoint *bp)
{
  Breakpoint *ptr = new Breakpoint(bp->type);

  busy = true;
  *ptr = *bp;
  ptr->prev = prev;
  ptr->next = end();
  prev->next = ptr;
  prev = ptr;
  count++;
  busy = false;
}
// 45705c
//---------------------------------------------------------------------------

void BreakpointList::remove(int index)
{
  Breakpoint *bp = next;
  int i;

  busy = true;
  for ( i = 0; i < count; i++, bp = bp->next )
    if ( i == index ) {
      unlink(bp);
      delete bp;
      count--;
      break;
    }
  busy = false;
}
// 4570d8
//---------------------------------------------------------------------------

void BreakpointList::set(int index, const Breakpoint *bp)
{
  Breakpoint *ptr = next;
  int i;

  for ( i = 0; i < count; i++, ptr = ptr->next )
    if ( i == index ) {
      ptr->page = bp->page;
      ptr->address = bp->address;
      ptr->mask = bp->mask;
      ptr->value = bp->value;
      ptr->value_mask = bp->value_mask;
      ptr->stop = bp->stop;
      ptr->log = bp->log;
      ptr->invert = bp->invert;
      ptr->on_change = bp->on_change;
      ptr->port = bp->port;
      break;
    }
}
// 45714c
//---------------------------------------------------------------------------

void BreakpointList::enable(bool state)
{
  Breakpoint *bp = next;
  int i;

  for ( i = 0; i < count; i++, bp = bp->next ) {
    bp->stop = state;
    bp->log = state;
  }
}
// 4571c0
//---------------------------------------------------------------------------

void BreakpointList::clear(void)
{
  Breakpoint *bp;

  busy = true;
  while ( count ) {
    bp = next;
    unlink(bp);
    delete bp;
    count--;
  }
  busy = false;
}
// 4571d8
//---------------------------------------------------------------------------

int gcd(int a, int b)
{
  int c;

  while ( a ) {
    c = b % a;
    b = a;
    a = c;
  }
  return b;
}
// 45723c
//---------------------------------------------------------------------------

int lcm(int a, int b)
{
  return a / gcd(a, b) * b;
}
// 45725c
//---------------------------------------------------------------------------
