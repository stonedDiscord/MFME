//---------------------------------------------------------------------------
//	Blip_Buffer.cpp
//
//	Blip_Buffer 0.4.0, Copyright (C) 2003-2006 Shay Green. This library is free
//	software; you can redistribute it and/or modify it under the terms of the
//	GNU Lesser General Public License, version 2.1 or later.
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "Blip_Buffer.h"

#define BLIP_PI		3.1415926535897932384626433832795029
//---------------------------------------------------------------------------

static void gen_sinc(float *out, int count, double oversample, double treble, double cutoff)
{
  const double maxh = 4096.0;
  double rolloff, pow_a_n, to_angle;
  double angle, c, cos_nc_angle, cos_nc1_angle, cos_angle, d, b, a;
  int i;

  if ( cutoff >= 0.999 )
    cutoff = 0.999;
  if ( treble < -300.0 )
    treble = -300.0;
  if ( treble > 5.0 )
    treble = 5.0;

  rolloff = pow(10.0, 1.0 / (maxh * 20.0) * treble / (1.0 - cutoff));
  pow_a_n = pow(rolloff, maxh - maxh * cutoff);
  to_angle = BLIP_PI / 2 / maxh / oversample;
  for ( i = 0; i < count; i++ ) {
    angle = ((i - count) * 2 + 1) * to_angle;
    c = rolloff * cos((maxh - 1.0) * angle) - cos(maxh * angle);
    cos_nc_angle = cos(maxh * cutoff * angle);
    cos_nc1_angle = cos((maxh * cutoff - 1.0) * angle);
    cos_angle = cos(angle);

    c = c * pow_a_n - rolloff * cos_nc1_angle + cos_nc_angle;
    d = 1.0 + rolloff * (rolloff - cos_angle - cos_angle);
    b = 2.0 - cos_angle - cos_angle;
    a = 1.0 - cos_angle - cos_nc_angle + cos_nc1_angle;

    out[i] = (float)((a * d + c * b) / (b * d));
  }
}
// 416c1a
//---------------------------------------------------------------------------

Blip_Buffer::Blip_Buffer()
{
  factor = 0x7fffffff;
  offset = 0;
  buffer = NULL;
  buffer_size = 0;
  sample_rate = 0;
  reader_accum = 0;
  bass_shift = 0;
  clocks = 0;
  bass = 16;
  length = 0;
  modified = 0;
}
// 416e34
//---------------------------------------------------------------------------

Blip_Buffer::~Blip_Buffer()
{
  free(buffer);
}
// 416ed0
//---------------------------------------------------------------------------

void Blip_Buffer::clear(bool entire)
{
  int count;

  offset = 0;
  reader_accum = 0;
  if ( buffer ) {
    count = entire ? buffer_size : samples_avail();
    memset(buffer, 0, (count + BLIP_EXTRA) * sizeof(int));
  }
}
// 416ef8
//---------------------------------------------------------------------------

int Blip_Buffer::samples_avail(void) const
{
  return offset >> BLIP_ACCURACY;
}
// 416f38
//---------------------------------------------------------------------------

const char *Blip_Buffer::set_sample_rate(int rate, int msec)
{
  int new_size = 0xffffffffU / (1 << BLIP_ACCURACY) - BLIP_EXTRA - 64;
  int *p;
  int s;

  if ( msec ) {
    s = (rate * (msec + 1) + 999) / 1000;
    if ( s < new_size )
      new_size = s;
  }
  if ( buffer_size != new_size ) {
    p = (int *)realloc(buffer, (new_size + BLIP_EXTRA) * sizeof(int));
    if ( !p )
      return "Out of memory";
    buffer = p;
  }
  buffer_size = new_size;
  sample_rate = rate;
  length = new_size * 1000 / rate - 1;
  if ( clocks )
    clock_rate(clocks);
  bass_freq(bass);
  clear(true);
  return NULL;
}
// 416f40
//---------------------------------------------------------------------------

void Blip_Buffer::clock_rate(int rate)
{
  clocks = rate;
  factor = clock_rate_factor(rate);
}
// 416fdc
//---------------------------------------------------------------------------

unsigned int Blip_Buffer::clock_rate_factor(int rate) const
{
  double ratio = (double)sample_rate / rate;

  return (unsigned int)floor(ratio * (1 << BLIP_ACCURACY) + 0.5);
}
// 416ff4
//---------------------------------------------------------------------------

void Blip_Buffer::bass_freq(int freq)
{
  int shift = 31;
  int f;

  bass = freq;
  if ( freq > 0 ) {
    shift = 13;
    f = (freq << 16) / sample_rate;
    while ( (f >>= 1) != 0 && --shift )
      ;
  }
  bass_shift = shift;
}
// 417038
//---------------------------------------------------------------------------

// End a frame of sound. Returns the number of impulses added to it.

int Blip_Buffer::end_frame(int time)
{
  int count = modified;

  modified = 0;
  offset += time * factor;
  return count;
}
// 417068
//---------------------------------------------------------------------------

void Blip_Buffer::remove_silence(int count)
{
  offset -= count << BLIP_ACCURACY;
}
// 41707c
//---------------------------------------------------------------------------

void Blip_Buffer::remove_samples(int count)
{
  int remain;

  if ( count ) {
    remove_silence(count);
    remain = samples_avail() + BLIP_EXTRA;
    memmove(buffer, buffer + count, remain * sizeof(int));
    memset(buffer + remain, 0, count * sizeof(int));
  }
}
// 417084
//---------------------------------------------------------------------------

Blip_Synth_::Blip_Synth_(short *Aimpulses, int Awidth)
{
  impulses = Aimpulses;
  width = Awidth;
  unit = 0.0;
  kernel_unit = 0;
  buf = NULL;
  last_amp = 0;
  delta_factor = 0;
}
// 4170d8
//---------------------------------------------------------------------------

void blip_eq::generate(float *out, int count) const
{
  // lower the cut off for narrow kernels, with their wider transition band
  double oversample = BLIP_RES * 2.25 / count + 0.85;
  double half_rate = sample_rate * 0.5;
  double cutoff, to_fraction;
  int i;

  if ( cutoff_freq )
    oversample = half_rate / cutoff_freq;
  cutoff = rolloff_freq * oversample / half_rate;
  gen_sinc(out, count, BLIP_RES * oversample, treble, cutoff);

  // half of a hamming window
  to_fraction = BLIP_PI / (count - 1);
  for ( i = count; i--; )
    out[i] *= 0.54 - 0.46 * cos(i * to_fraction);
}
// 417128
//---------------------------------------------------------------------------

// Correct each phase so that its samples add up to exactly one step.

void Blip_Synth_::adjust_impulse(void)
{
  int size = impulses_size();
  int p, p2, i, error;

  for ( p = BLIP_RES; p-- >= BLIP_RES / 2; ) {
    p2 = BLIP_RES - 2 - p;
    error = kernel_unit;
    for ( i = 1; i < size; i += BLIP_RES ) {
      error -= impulses[i + p];
      error -= impulses[i + p2];
    }
    if ( p == p2 )
      error /= 2;			// the phase in the middle uses the same half twice
    impulses[size - BLIP_RES + p] += error;
  }
}
// 41721c
//---------------------------------------------------------------------------

int Blip_Synth_::impulses_size(void) const
{
  return BLIP_RES / 2 * width + 1;
}
// 417298
//---------------------------------------------------------------------------

void Blip_Synth_::treble_eq(const blip_eq &eq)
{
  const double base_unit = 32768.0;
  float fimpulse[BLIP_RES / 2 * (BLIP_WIDEST - 1) + BLIP_RES * 2];
  int half_size = BLIP_RES / 2 * (width - 1);
  double total, rescale, sum, next, vol;
  int size, i;

  eq.generate(&fimpulse[BLIP_RES], half_size);

  // mirror slightly past the centre
  for ( i = BLIP_RES; i--; )
    fimpulse[BLIP_RES + half_size + i] = fimpulse[BLIP_RES + half_size - 1 - i];
  for ( i = 0; i < BLIP_RES; i++ )
    fimpulse[i] = 0.0f;

  total = 0.0;
  for ( i = 0; i < half_size; i++ )
    total += fimpulse[BLIP_RES + i];
  rescale = base_unit / 2 / total;
  kernel_unit = (int)base_unit;

  // integrate, first difference, rescale, convert to integer
  sum = 0.0;
  next = 0.0;
  size = impulses_size();
  for ( i = 0; i < size; i++ ) {
    impulses[i] = (short)(int)floor((next - sum) * rescale + 0.5);
    sum += fimpulse[i];
    next += fimpulse[i + BLIP_RES];
  }
  adjust_impulse();

  vol = unit;
  if ( vol != 0.0 ) {
    unit = 0.0;
    volume_unit(vol);
  }
}
// 4172a0
//---------------------------------------------------------------------------

void Blip_Synth_::volume_unit(double new_unit)
{
  double factor;
  int shift, i, offset, offset2;

  if ( new_unit == unit )
    return;
  if ( !kernel_unit )
    treble_eq(blip_eq(-8.0));
  unit = new_unit;
  factor = new_unit * (1 << BLIP_SAMPLE_BITS) / kernel_unit;
  if ( factor > 0.0 ) {
    // a very small volume needs the kernel to be attenuated
    shift = 0;
    while ( factor < 2.0 ) {
      shift++;
      factor *= 2.0;
    }
    if ( shift ) {
      kernel_unit >>= shift;
      // keep the values positive to round towards zero
      offset = 0x8000 + (1 << (shift - 1));
      offset2 = 0x8000 >> shift;
      for ( i = impulses_size(); i--; )
        impulses[i] = (short)(((impulses[i] + offset) >> shift) - offset2);
      adjust_impulse();
    }
  }
  delta_factor = (int)floor(factor + 0.5);
}
// 417418
//---------------------------------------------------------------------------

blip_eq::blip_eq(double Atreble, int rolloff, int rate, int cutoff)
{
  treble = Atreble;
  rolloff_freq = rolloff;
  sample_rate = rate;
  cutoff_freq = cutoff;
}
// 417540
//---------------------------------------------------------------------------

int Blip_Buffer::read_samples(short *out, int max_samples, bool stereo)
{
  int count = samples_avail();
  int *in = buffer;
  int accum, s, n;

  if ( count > max_samples )
    count = max_samples;
  if ( count ) {
    accum = reader_accum;
    for ( n = count; n--; ) {
      s = accum >> (BLIP_SAMPLE_BITS - 16);
      accum -= accum >> bass_shift;
      accum += *in++;
      *out = (short)s;
      if ( (short)s != s )
        *out = (short)(0x7fff - (s >> 31));
      out += stereo ? 2 : 1;
    }
    reader_accum = accum;
    remove_samples(count);
  }
  return count;
}
// 417580
//---------------------------------------------------------------------------

void Blip_Synth::update(int time, int amplitude)
{
  int delta = amplitude - impl.last_amp;

  impl.last_amp = amplitude;
  offset_resampled(time * impl.buf->factor + impl.buf->offset, delta, impl.buf);
  impl.buf->modified++;
}
// 4096a0
//---------------------------------------------------------------------------

void Blip_Synth::offset_resampled(unsigned int time, int delta, Blip_Buffer *blip_buf) const
{
  int phase = time >> (BLIP_ACCURACY - BLIP_PHASE_BITS) & (BLIP_RES - 1);
  int *out = blip_buf->buffer + (time >> BLIP_ACCURACY);
  const short *imp = impulses + BLIP_RES - phase;
  int i;

  delta *= impl.delta_factor;
  for ( i = 0; i < BLIP_WIDEST / 2; i++ )
    out[i] += imp[BLIP_RES * i] * delta;
  imp = impulses + phase;
  for ( ; i < BLIP_WIDEST; i++ )
    out[i] += imp[BLIP_RES * (BLIP_WIDEST - 1 - i)] * delta;
}
// 4096d8
//---------------------------------------------------------------------------
