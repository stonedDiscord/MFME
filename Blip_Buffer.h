//---------------------------------------------------------------------------
//	Blip_Buffer.h
//
//	Band-limited sound synthesis buffer. This is Blip_Buffer 0.4.0 by Shay
//	Green (GNU LGPL 2.1), with the 'modified' counter added as in v20.1.
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef Blip_BufferH
#define Blip_BufferH

#include "typedefs.h"

#define BLIP_ACCURACY		16		// bits of fraction in a resampled time
#define BLIP_PHASE_BITS		6
#define BLIP_RES			(1 << BLIP_PHASE_BITS)
#define BLIP_WIDEST			16		// samples in the longest impulse
#define BLIP_EXTRA			(BLIP_WIDEST + 2)
#define BLIP_SAMPLE_BITS	30
//---------------------------------------------------------------------------

class Blip_Buffer				// 2c bytes hex
{
public:
  unsigned int factor;			// 00	samples for each clock, fixed point
  unsigned int offset;			// 04	start of the current frame
  int         *buffer;			// 08
  int          buffer_size;		// 0c
  int          modified;		// 10	impulses added since the last frame
  int          reader_accum;	// 14
  int          bass_shift;		// 18
  int          sample_rate;		// 1c
  int          clocks;			// 20	clock rate
  int          bass;			// 24	high pass cut off
  int          length;			// 28	milliseconds

  Blip_Buffer();
  ~Blip_Buffer();
  const char *set_sample_rate(int rate, int msec);
  void clock_rate(int rate);
  unsigned int clock_rate_factor(int rate) const;
  void bass_freq(int freq);
  void clear(bool entire);
  int  samples_avail(void) const;
  int  end_frame(int time);
  int  read_samples(short *out, int max_samples, bool stereo);
  void remove_silence(int count);
  void remove_samples(int count);
};
//---------------------------------------------------------------------------

struct blip_eq					// 14 bytes hex
{
  double treble;				// 00	dB at 22kHz
  int    rolloff_freq;			// 08
  int    sample_rate;			// 0c
  int    cutoff_freq;			// 10

  blip_eq(double Atreble, int rolloff = 0, int rate = 44100, int cutoff = 0);
  void generate(float *out, int count) const;
};
//---------------------------------------------------------------------------

class Blip_Synth_				// 20 bytes hex
{
public:
  double       unit;			// 00	volume of one unit of amplitude
  short       *impulses;		// 08
  int          width;			// 0c
  int          kernel_unit;		// 10
  Blip_Buffer *buf;				// 14
  int          last_amp;		// 18
  int          delta_factor;	// 1c

  Blip_Synth_(short *Aimpulses, int Awidth);
  void treble_eq(const blip_eq &eq);
  void volume_unit(double new_unit);
protected:
  int  impulses_size(void) const;
  void adjust_impulse(void);
};
//---------------------------------------------------------------------------

class Blip_Synth				// 424 bytes hex, good quality with a range of 65536
{
public:
  short       impulses[BLIP_RES * (BLIP_WIDEST / 2) + 1];	// 000
  Blip_Synth_ impl;				// 404

  Blip_Synth() : impl(impulses, BLIP_WIDEST) {}			// 4558dc
  void volume(double v) { impl.volume_unit(v * (1.0 / 65536)); }	// 455914
  void output(Blip_Buffer *b) { impl.buf = b; impl.last_amp = 0; }	// 455938
  void update(int time, int amplitude);
  void offset_resampled(unsigned int time, int delta, Blip_Buffer *blip_buf) const;
};
//---------------------------------------------------------------------------
#endif
