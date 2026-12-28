//---------------------------------------------------------------------------
//	effects.cpp
//
//	Sound engine: phrases from the sound ROMs, sound effects and the streams
//	of the emulated sound chips, played with XAudio2
//	Addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <mmsystem.h>
#include <setupapi.h>
#include "effects.h"
#include "diag.h"
#include "samples.h"
#include "shared.h"
#include "systembase.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#ifdef __BORLANDC__
#pragma link "setupapi.lib"
#endif

#define SAMPLE_BASE	16000		// rate that stands for the pitch of the ROM
#define TONE_SILENCE	20		// samples before and after a tone
#define M6295_RATE	7575
#define NO_CHANNEL	0xff
#define METER_SLOT	8
#define TRIAC_SLOT	24
#define YMZ_LONGEST	0xfffff
#define HEADER_UPD	0x5569a55a
#define HEADER_SAMP	0x504d4153		// SAMP

TEffects *Effects;

const SoundFile SoundFiles[NBR_SOUNDS] = {			// ada2ec
  { "MotorOn.wav", "Motor On", 1, 0 },
  { "SolenoidOn.wav", "Solenoid On", 0, 0 },
  { "SolenoidOff.wav", "Solenoid Off", 0, 0 },
  { "Wiper.wav", "Wiper", 1, 0 },
  { "10pSlide.wav", "10p Slide", 0, 1 },
  { "TokenSlide.wav", "Token Slide", 0, 1 },
  { "Buzzer.wav", "Buzzer", 1, 0 },
  { "BellOn.wav", "Bell On", 1, 0 },
  { "BellOff.wav", "Bell Off", 0, 1 },
  { "ButtonDown.wav", "Button Down", 0, 0 },
  { "ButtonUp.wav", "Button Up", 0, 0 },
  { "Sounder.wav", "Sounder", 0, 0 },
  { "Meter.wav", "Meter", 0, 1 },
  { "RelayOn.wav", "Relay On", 0, 0 },
  { "RelayOff.wav", "Relay Off", 0, 0 },
  { "LockoutOn.wav", "Lockout On", 0, 0 },
  { "LockoutOff.wav", "Lockout Off", 0, 0 },
  { "20pSlide.wav", "20p Slide", 0, 1 },
  { "50pSlide.wav", "50p Slide", 0, 1 },
  { "Stepper.wav", "Stepper", 1, 0 },
  { "HopperMotor1.wav", "Hopper Motor1", 1, 0 },
  { "HopperCoin1.wav", "Hopper Coin1", 0, 0 },
  { "CoinIn.wav", "Coin In", 0, 0 },
  { "CoinInSwitch.wav", "Coin In Switch", 0, 0 },
  { "CoinInRejected.wav", "Coin In Rejected", 0, 0 },
  { "NoteIn.wav", "Note In", 0, 0 },
  { "NoteInStack.wav", "Note In Stack", 0, 0 },
  { "S1Locked.wav", "S1 Locked", 0, 0 },
  { "CoinInDrop.wav", "Coin In Drop", 0, 0 },
  { "CoinDropReject.wav", "Coin Drop Reject", 0, 0 },
  { "NoteInReject.wav", "Note In Reject", 0, 0 },
  { "PoundSlide.wav", "£1 Slide", 0, 1 },
  { "MiscSlide.wav", "Misc Slide", 0, 1 },
  { "HopperMotor2.wav", "Hopper Motor2", 1, 0 },
  { "HopperCoin2.wav", "Hopper Coin2", 0, 0 },
  { "CoinInS10.wav", "Coin In S10", 0, 0 },
  { "CoinInS10Token.wav", "Coin In S10 Tok", 0, 0 },
  { "PrizeMotor.wav", "Prize Motor", 1, 0 },
  { "PrizeVend.wav", "Prize Vend", 0, 0 },
  { "2pSlide.wav", "2p Slide", 0, 1 },
  { "CoinInS10Switch.wav", "S10 Switch", 0, 1 },
  { "CoinInS10TokenSwitch.wav", "S10 Token Switch", 0, 1 },
  { "CoinInS10Rejected.wav", "S10 Rejected", 0, 0 },
  { "CoinInS10TokenRejected.wav", "S10 Token Rejected", 0, 0 },
  { "TokenIn.wav", "Token In", 0, 0 },
  { "TokenInSwitch.wav", "Token In Switch", 0, 0 },
  { "TokenInRejected.wav", "Token In Rejected", 0, 0 },
  { "CoinInS1.wav", "Coin In S1", 0, 0 },
  { "CoinInS1Token.wav", "Coin In S1 Tok", 0, 0 },
  { "CoinInS1Switch.wav", "S1 Switch", 0, 1 },
  { "CoinInS1TokenSwitch.wav", "S1 Token Switch", 0, 1 },
  { "PullHandleSlow.wav", "Handle Pull Slow", 0, 1 },
  { "PullHandleNormal.wav", "Handle Pull Normal", 0, 1 },
  { "PullHandleFast.wav", "Handle Pull Fast", 0, 1 },
  { "PullHandleRelease.wav", "HandleRelease", 0, 1 }
};

const EffectEntry EffectList[NBR_EFFECTS] = {			// ada580
  { "Motor On", 1, { 0, 0 } },
  { "Solenoid On", 1, { 1, 0 } },
  { "Solenoid Off", 1, { 2, 0 } },
  { "Wiper/Reel", 1, { 3, 0 } },
  { "10p Slide", 1, { 4, 0 } },
  { "Token Slide", 1, { 5, 0 } },
  { "Buzzer", 1, { 6, 0 } },
  { "Bell On", 1, { 7, 0 } },
  { "Bell Off", 1, { 8, 0 } },
  { "Button Down", 1, { 9, 0 } },
  { "Button Up", 1, { 10, 0 } },
  { "Sounder", 1, { 11, 0 } },
  { "Meter", 1, { 12, 0 } },
  { "Relay On", 1, { 13, 0 } },
  { "Relay Off", 1, { 14, 0 } },
  { "Lockout On", 1, { 15, 0 } },
  { "Lockout Off", 1, { 16, 0 } },
  { "20p Slide", 1, { 17, 0 } },
  { "50p Slide", 1, { 18, 0 } },
  { "Sol/Wiper On", 2, { 1, 3 } },
  { "Sol/Wiper Off", 1, { 2, 0 } },
  { "Stepper", 1, { 19, 0 } },
  { "Hopper Motor1", 1, { 20, 0 } },
  { "Hopper Coin1", 1, { 21, 0 } },
  { "Coin In", 1, { 22, 0 } },
  { "Coin In Switch", 1, { 23, 0 } },
  { "Coin In Rejected", 1, { 24, 0 } },
  { "Note In", 1, { 25, 0 } },
  { "Note In Stack", 1, { 26, 0 } },
  { "S1 Locked", 1, { 27, 0 } },
  { "Coin In Drop", 1, { 28, 0 } },
  { "Coin Drop Reject", 1, { 29, 0 } },
  { "Note In Reject", 1, { 30, 0 } },
  { "\xa3""1 Slide", 1, { 31, 0 } },
  { "Misc Slide", 1, { 32, 0 } },
  { "Hopper Motor2", 1, { 33, 0 } },
  { "Hopper Coin2", 1, { 34, 0 } },
  { "Coin In S10", 1, { 35, 0 } },
  { "Coin In S10 Token", 1, { 36, 0 } },
  { "Prize Motor", 1, { 37, 0 } },
  { "Prize Vend", 1, { 38, 0 } },
  { "2p Slide", 1, { 39, 0 } },
  { "Coin In S10 Switch", 1, { 40, 0 } },
  { "Coin In S10 Token Switch", 1, { 41, 0 } },
  { "Coin In S10 Rejected", 1, { 42, 0 } },
  { "Coin In S10 Token Rejected", 1, { 43, 0 } },
  { "Token In", 1, { 44, 0 } },
  { "Token In Switch", 1, { 45, 0 } },
  { "Token In Rejected", 1, { 46, 0 } },
  { "Coin In S1", 1, { 47, 0 } },
  { "Coin In S1 Token", 1, { 48, 0 } },
  { "Coin In S1 Switch", 1, { 49, 0 } },
  { "Coin In S1 Token Switch", 1, { 50, 0 } },
  { "Handle Slow", 1, { 51, 0 } },
  { "Handle Normal", 1, { 52, 0 } },
  { "Handle Fast", 1, { 53, 0 } },
  { "Handle Release", 1, { 54, 0 } }
};

static const int index_table[8] = { -1, -1, -1, -1, 2, 4, 6, 8 };	// adae44
static const int ymz_scale[8] = { 230, 230, 230, 230, 307, 409, 512, 614 };	// adc4a4
static const int upd_index[16] = {				// adad10
  -1, -1, 0, 0, 1, 2, 2, 3, -1, -1, 0, 0, 1, 2, 2, 3
};
static const int upd_table[16][16] = {				// ada910
  { 0, 0, 1, 2, 3, 5, 7, 10,
    0, 0, -1, -2, -3, -5, -7, -10 },
  { 0, 1, 2, 3, 4, 6, 8, 13,
    0, -1, -2, -3, -4, -6, -8, -13 },
  { 0, 1, 2, 4, 5, 7, 10, 15,
    0, -1, -2, -4, -5, -7, -10, -15 },
  { 0, 1, 3, 4, 6, 9, 13, 19,
    0, -1, -3, -4, -6, -9, -13, -19 },
  { 0, 2, 3, 5, 8, 11, 15, 23,
    0, -2, -3, -5, -8, -11, -15, -23 },
  { 0, 2, 4, 7, 10, 14, 19, 29,
    0, -2, -4, -7, -10, -14, -19, -29 },
  { 0, 3, 5, 8, 12, 16, 22, 33,
    0, -3, -5, -8, -12, -16, -22, -33 },
  { 1, 4, 7, 10, 15, 20, 29, 43,
    -1, -4, -7, -10, -15, -20, -29, -43 },
  { 1, 4, 8, 13, 18, 25, 35, 53,
    -1, -4, -8, -13, -18, -25, -35, -53 },
  { 1, 6, 10, 16, 22, 31, 43, 64,
    -1, -6, -10, -16, -22, -31, -43, -64 },
  { 2, 7, 12, 19, 27, 37, 51, 76,
    -2, -7, -12, -19, -27, -37, -51, -76 },
  { 2, 9, 16, 24, 34, 46, 64, 96,
    -2, -9, -16, -24, -34, -46, -64, -96 },
  { 3, 11, 19, 29, 41, 57, 79, 117,
    -3, -11, -19, -29, -41, -57, -79, -117 },
  { 4, 13, 24, 36, 50, 69, 96, 143,
    -4, -13, -24, -36, -50, -69, -96, -143 },
  { 4, 16, 29, 44, 62, 85, 118, 175,
    -4, -16, -29, -44, -62, -85, -118, -175 },
  { 6, 20, 36, 54, 76, 104, 144, 214,
    -6, -20, -36, -54, -76, -104, -144, -214 }
};
static const short ima_steps[89] = {				// adad90
  7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21,
  23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66,
  73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209,
  230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
  724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066,
  2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484,
  7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350,
  22385, 24623, 27086, 29794, 32767
};
static const float both_channels[2] = { 1.0f, 1.0f };		// adad50

static short oki_table[49][16];		// b71430
static int ymz_table[16];		// b71b50
static unsigned int SampleRange[NBR_SAMPLES][2];		// b72394	addresses of the samples
static int effect_id;		// adc4c4
static IXAudio2 *engine;		// adc4c8
static IXAudio2Voice *master_voice;		// adc4cc
static HINSTANCE xaudio_dll;

typedef long __stdcall (*XAudioCreate)(IXAudio2 **engine, unsigned int flags,
                                       unsigned int processor);
//---------------------------------------------------------------------------

// Also called from the thread of XAudio2, so without the shared buffer

static void print(const char *format, ...)
{
  char text[200];
  va_list args;

  va_start(args, format);
  vsprintf(text, format, args);
  va_end(args);
  DataWindow->AddMessage(text, 0xb0);
}
//---------------------------------------------------------------------------

static void UpdateSampleWindow(void)
{
  if ( Fruit && SampleWindow && SampleWindow->Visible )
    Fruit->do_samples();
}
//---------------------------------------------------------------------------

static int limit(int value, int low, int high)
{
  if ( value > high )
    return high;
  return value < low ? low : value;
}
//---------------------------------------------------------------------------

static int volume_level(int volume)
{
  return volume * MasterVolume / 100;
}
//---------------------------------------------------------------------------

static void write_sample(TStream *stream, int value)
{
  short data = (short)value;

  stream->Write(&data, 2);
}
//---------------------------------------------------------------------------

static void write_silence(TStream *stream, int count)
{
  while ( count-- > 0 )
    write_sample(stream, 0);
}
//---------------------------------------------------------------------------

static bool is_active(TVoice *voice, int channel)
{
  return voice && voice->channel == channel && voice->state == VS_PLAYING;
}
//---------------------------------------------------------------------------

TSample::TSample(void)
{
  unk00 = 0;
  size = 0;
  data = NULL;
  memset(unk0c, 0, sizeof(unk0c));
  frequency = 0;
  stream = NULL;
  nbr = 0;
  encoding = 1;
  clock = 0;
  divider = 0;
}
// 5fbfd4
//---------------------------------------------------------------------------

TSample::~TSample(void)
{
  delete stream;
}
// 5fc028
//---------------------------------------------------------------------------

void TPlayParams::Clear(void)
{
  channel = 0;
  frequency = 0;
  left = 0xff;
  right = 0xff;
  volume = 0xff;
  loop = false;
  start = 0;
  cut_end = 0;
  loop_start = 0;
  loop_cut = 0;
  number = 0;
  sample = NULL;
  loop_sample = NULL;
}
// 5fcda0
//---------------------------------------------------------------------------

void TPlayParams::Play(void)
{
  Effects->Play(this);
}
// 5fcde8
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnPassStart(unsigned int)
{
}
// 5fd474
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnPassEnd(void)
{
}
// 5fd47c
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnStreamEnd(void)
{
  voice->source->Stop(0, 0);
  voice->source->FlushSourceBuffers();
  voice->ended = true;
}
// 5fbc00
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnBufferStart(void *)
{
}
// 5fd484
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnLoopEnd(void *)
{
}
// 5fd48c
//---------------------------------------------------------------------------

void __stdcall TVoiceCallback::OnError(void *, long error)
{
  print("Voice %p Error %08x %d", voice, error, error);
}
// 5fbbc8
//---------------------------------------------------------------------------

// A sound is played in short pieces, so that it can be stopped or repeated at
// any time. It ends with a tail that fades to 0, to avoid a click.

void __stdcall TVoiceCallback::OnBufferEnd(void *context)
{
  switch ( voice->state ) {
    case VS_STREAM:
      if ( Fruit && context )
        *(int *)context = (*(int *)context + 1) & 0x1f;
      else
        voice->state = VS_STOPPING;
      break;
    case VS_PLAYING:
      voice->position += voice->chunk;
      buffer->play_begin = (unsigned int)voice->position >> 1;
      voice->chunk = CHUNK_BYTES;
      if ( voice->size < (unsigned int)voice->position + CHUNK_BYTES )
        voice->chunk = voice->size - voice->position;
      if ( voice->chunk ) {
        buffer->play_length = voice->chunk >> 1;
        if ( voice->log )
          print("Next Chunk %d %d (%d)", buffer->play_begin, buffer->play_length,
                voice->size >> 1);
        voice->last = *(const short *)(buffer->data + voice->position + voice->chunk - 2);
        voice->Submit(buffer);
      } else if ( voice->loop ) {
        if ( !voice->looped ) {
          voice->looped = true;
          voice->size = voice->loop_sample->size;
          buffer->data = (const Byte *)voice->loop_sample->stream->Memory;
          buffer->bytes = voice->size;
          if ( voice->size > (unsigned int)voice->loop_cut * 2 )
            voice->size -= voice->loop_cut * 2;
          // the loop of 16 bit data is counted in bytes, which can be too far
          if ( (unsigned int)voice->loop_start * 2 >= voice->size )
            voice->loop_start = 0;
        }
        voice->position = voice->loop_start * 2;
        buffer->play_begin = voice->loop_start;
        voice->chunk = CHUNK_BYTES;
        if ( voice->size < (unsigned int)voice->position + CHUNK_BYTES )
          voice->chunk = voice->size - voice->position;
        buffer->play_length = voice->chunk >> 1;
        voice->Submit(buffer);
      } else {
        if ( voice->log )
          print("Finished %p", voice->source);
        if ( voice->notify )
          effects->Finished(voice);
        voice->state = VS_TAIL;
        voice->MakeTail();
        if ( voice->Submit(&voice->tail_buffer) )
          print("Submit Tail failed");
        voice->finished = true;
        effects->Finished(voice);
      }
      break;
    case VS_STOPPING:
      if ( voice->log )
        print("Stopping %p", voice->source);
      voice->MakeTail();
      voice->state = VS_TAIL;
      if ( voice->Submit(&voice->tail_buffer) )
        print("Submit Tail failed");
      voice->finished = true;
      break;
    case VS_TAIL:
      if ( voice->log )
        print("Stopped %p", voice->source);
      voice->state = VS_IDLE;
      break;
  }
}
// 5fbc38
//---------------------------------------------------------------------------

TVoice::TVoice(TEffects *effects, int Anbr, int Arate, IXAudio2 *engine)
{
  XAudioFormat format;

  memset(&format, 0, sizeof(format));
  format.tag = 1;
  format.channels = 1;
  format.rate = Arate;
  format.bits = 16;
  format.block_align = 2;
  format.byte_rate = Arate * 2;
  rate = Arate;
  source = NULL;
  callback = new TVoiceCallback;
  engine->CreateSourceVoice(&source, &format, 0, XAUDIO2_MAX_RATIO, callback, NULL, NULL);
  callback->voice = this;
  callback->buffer = NULL;
  callback->effects = effects;
  memset(&buffer, 0, sizeof(buffer));
  memset(&tail_buffer, 0, sizeof(tail_buffer));
  memset(&stream_buffer, 0, sizeof(stream_buffer));
  memset(tail, 0, sizeof(tail));
  tail_buffer.data = (const Byte *)tail;
  tail_buffer.flags = XAUDIO2_END_OF_STREAM;
  frequency = 0;
  left = 0xff;
  right = 0xff;
  finished = false;
  loop = false;
  looped = false;
  playing = false;
  state = VS_IDLE;
  nbr = Anbr;
  channel = NO_CHANNEL;
  position = 0;
  log = false;
  notify = false;
  tag = 0;
  done = NULL;
  size = 0;
  chunk = 0;
  id = 0;
  loop_start = 0;
  loop_cut = 0;
  loop_sample = NULL;
  last = 0;
  ended = true;
}
// 5fb5e0
//---------------------------------------------------------------------------

TVoice::~TVoice(void)
{
  source->DestroyVoice();
  delete callback;
}
// 5fb7f8
//---------------------------------------------------------------------------

void TVoice::CloseStream(XAudioBuffer *silence)
{
  if ( state == VS_STREAM ) {
    state = VS_TAIL;
    Submit(silence);
    while ( state != VS_IDLE || !ended )
      Sleep(0);
  }
}
// 5fb840
//---------------------------------------------------------------------------

long TVoice::Submit(XAudioBuffer *buffer)
{
  return source->SubmitSourceBuffer(buffer, NULL);
}
// 5fb914
//---------------------------------------------------------------------------

void TVoice::Play(TPlayParams *params)
{
  TSample *sample = params->sample;

  if ( !sample )
    return;
  size = sample->size;
  buffer.data = (const Byte *)sample->stream->Memory;
  buffer.bytes = size - params->cut_end;
  buffer.context = NULL;
  buffer.play_begin = params->start;
  chunk = CHUNK_BYTES;
  if ( size < CHUNK_BYTES )
    chunk = size;
  buffer.play_length = chunk >> 1;
  loop = params->loop;
  if ( !params->loop_sample )
    params->loop_sample = params->sample;
  loop_start = params->loop_start;
  loop_cut = params->loop_cut;
  loop_sample = params->loop_sample;
  callback->buffer = &buffer;
  SetFrequency(params->frequency);
  position = 0;
  last = chunk >= 2 ? *(const short *)(buffer.data + chunk - 2) : 0;
  SetVolume(Effects->muted ? 0 : params->volume);
  SetBalance(params->left, params->right);
  if ( Submit(&buffer) ) {
    print("Voice::Start() AddBuffer failed!");
    return;
  }
  ended = false;
  state = VS_PLAYING;
  source->Start(0, 0);
  finished = false;
  playing = true;
  looped = false;
}
// 5fb924
//---------------------------------------------------------------------------

void TVoice::Stop(void)
{
  if ( state == VS_PLAYING )
    state = VS_STOPPING;
  loop = false;
  playing = false;
}
// 5fba74
//---------------------------------------------------------------------------

void TVoice::StopAndWait(void)
{
  state = VS_STOPPING;
  while ( state != VS_IDLE || !ended )
    Sleep(0);
  playing = false;
}
// 5fba88
//---------------------------------------------------------------------------

void TVoice::SetBalance(int Aleft, int Aright)
{
  float matrix[2];
  long error;

  if ( Aleft == left && Aright == right )
    return;
  left = Aleft;
  right = Aright;
  matrix[0] = left / 255.0f;
  matrix[1] = right / 255.0f;
  error = source->SetOutputMatrix(NULL, 1, 2, matrix, 0);
  if ( error )
    print("Chan %d SetVolume failed with %x", channel, error);
}
// 5fbaa0
//---------------------------------------------------------------------------

void TVoice::SetVolume(int volume)
{
  source->SetVolume(volume / 255.0f, 0);
}
// 5fbb48
//---------------------------------------------------------------------------

void TVoice::SetFrequency(int Afrequency)
{
  if ( Afrequency == frequency )
    return;
  frequency = Afrequency;
  source->SetFrequencyRatio((float)((double)(unsigned int)frequency / (unsigned int)rate), 0);
}
// 5fbb7c
//---------------------------------------------------------------------------

void TVoice::MakeTail(void)
{
  float step = last / 100.0f;

  for ( int i = 0; i < TAIL_SAMPLES; i++ )
    tail[i] = (short)(last - step * (i + 1));
  tail_buffer.bytes = sizeof(tail);
}
// 5fbf6c
//---------------------------------------------------------------------------

TEffects::TEffects(void)
{
  static TIMECAPS caps;		// b73014
  int sign, value;

  memset(samples, 0, sizeof(samples));
  memset(SampleRange, 0, sizeof(SampleRange));
  memset(sounds, 0, sizeof(sounds));
  memset(current, 0, sizeof(current));
  memset(voices, 0, sizeof(voices));
  memset(effect_voices, 0, sizeof(effect_voices));
  memset(streams, 0, sizeof(streams));
  memset(previews, 0, sizeof(previews));
  memset(ranges, 0, sizeof(ranges));
  memset(ymz, 0, sizeof(ymz));
  memset(channel_ended, 0, sizeof(channel_ended));
  memset(&details, 0, sizeof(details));
  memset(&silence, 0, sizeof(silence));
  for ( int i = 0; i < NBR_EFFECT_SLOTS; i++ )
    for ( int j = 0; j < 2; j++ ) {
      slots[i][j].voice = NULL;
      slots[i][j].id = -1;
    }
  muted = false;
  nbr_samples = 0;
  unk04 = 0;
  bank_mask = 0;
  irq_mask = 0;
  irq_enable = 0;
  irq_status = 0;
  channel_busy = 0;
  rom_address = 0;
  ymz_reg = 0;
  key_enable = 0;
  sample_volume = 0xff;
  rom = NULL;
  rom_size = 0;
  unk148c = 0;
  unk1498 = 0;
  ResetADPCM();
  ResetADPCM2();
  timeGetDevCaps(&caps, sizeof(caps));
  InitYMZ();
  for ( int i = 0; i < 49; i++ ) {
    value = (int)floor(16.0 * pow(1.1, i));
    for ( int j = 0; j < 16; j++ ) {
      sign = j < 8 ? 1 : -1;
      oki_table[i][j] = (short)(sign * (value * ((j >> 2) & 1) + value / 2 * ((j >> 1) & 1)
                                        + value / 4 * (j & 1) + value / 8));
    }
  }
  OnDone = NULL;
  devices = new TStringList;
  devices->Add("Use Default Device");
}
// 5f7710
//---------------------------------------------------------------------------

TEffects::~TEffects(void)
{
  DeleteAll();
  DeleteSamples();
  Close();
  while ( devices->Count ) {
    delete (WideString *)devices->Objects[0];
    devices->Delete(0);
  }
  delete devices;
}
// 5f7aa8
//---------------------------------------------------------------------------

// Make a list of the devices for the preferences. Returns 0 when it worked.

int TEffects::FindDevices(void)
{
  static const GUID render = { 0xe6327cad, 0xdcec, 0x4949,		// a47718
                               { 0xae, 0x8a, 0x99, 0x1e, 0x97, 0x6a, 0x79, 0xd2 } };
  HDEVINFO set;
  SP_DEVINFO_DATA info;
  SP_DEVICE_INTERFACE_DATA data;
  SP_DEVICE_INTERFACE_DETAIL_DATA_W *detail;
  wchar_t name[0x800];
  DWORD size = 0, type;
  int result = 0;

  set = SetupDiGetClassDevsW((GUID *)&render, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
  if ( set == INVALID_HANDLE_VALUE )
    return 1;
  data.cbSize = sizeof(data);
  for ( int i = 0; SetupDiEnumDeviceInterfaces(set, NULL, (GUID *)&render, i, &data); i++ ) {
    SetupDiGetDeviceInterfaceDetailW(set, &data, NULL, 0, &size, NULL);
    detail = (SP_DEVICE_INTERFACE_DETAIL_DATA_W *)new char[size + 1];
    memset(detail, 0, size);
    detail->cbSize = 6;		// the size without padding
    info.cbSize = sizeof(info);
    if ( SetupDiGetDeviceInterfaceDetailW(set, &data, detail, size, NULL, &info) ) {
      memset(name, 0, sizeof(name));
      if ( !SetupDiGetDeviceRegistryPropertyW(set, &info, SPDRP_FRIENDLYNAME, &type,
                                              (BYTE *)name, sizeof(name) - 2, NULL) )
        result = 3;
      else
        devices->AddObject(AnsiString(name), (TObject *)new WideString(detail->DevicePath));
    }
    delete[] (char *)detail;
    if ( result )
      break;
  }
  if ( !result && GetLastError() != ERROR_NO_MORE_ITEMS )
    result = 2;
  SetupDiDestroyDeviceInfoList(set);
  return result;
}
// 5fce18
//---------------------------------------------------------------------------

// Returns 0, 1 = no XAudio2, 2 = the default device failed, 3 = the chosen device failed

int TEffects::Open(int *device)
{
  XAudioCreate create = NULL;
  const wchar_t *path = NULL;

  if ( !xaudio_dll )
    xaudio_dll = LoadLibrary("XAudio2_9.dll");
  if ( xaudio_dll )
    create = (XAudioCreate)GetProcAddress(xaudio_dll, "XAudio2Create");
  if ( !create || create(&engine, 0, XAUDIO2_ALL_PROCESSORS) < 0 )
    return 1;
  if ( *device > devices->Count - 1 )
    *device = 0;
  if ( *device )
    path = ((WideString *)devices->Objects[*device])->c_bstr();
  if ( engine->CreateMasteringVoice(&master_voice, 0, 0, 0, path, NULL,
                                    XAUDIO2_GAME_EFFECTS) < 0 ) {
    engine->Release();
    engine = NULL;
    return path ? 3 : 2;
  }
  memset(&details, 0, sizeof(details));
  master_voice->GetVoiceDetails(&details);

  static Byte no_sound[CHUNK_BYTES * 2];		// addbd9
  memset(&silence, 0, sizeof(silence));
  silence.flags = XAUDIO2_END_OF_STREAM;
  silence.data = no_sound;
  silence.bytes = sizeof(no_sound);
  for ( int i = 0; i < NBR_VOICES; i++ )
    voices[i] = new TVoice(this, i, details.rate, engine);
  for ( int i = 0; i < NBR_VOICES; i++ )
    effect_voices[i] = new TVoice(this, i, details.rate, engine);
  for ( int i = 0; i < NBR_STREAMS; i++ )
    streams[i] = new TVoice(this, i, details.rate, engine);
  for ( int i = 0; i < NBR_PREVIEWS; i++ )
    previews[i] = new TVoice(this, i, details.rate, engine);
  return 0;
}
// 5f7bb4
//---------------------------------------------------------------------------

void TEffects::Close(void)
{
  for ( int i = 0; i < NBR_VOICES; i++ ) {
    delete voices[i];
    voices[i] = NULL;
  }
  for ( int i = 0; i < NBR_VOICES; i++ ) {
    delete effect_voices[i];
    effect_voices[i] = NULL;
  }
  for ( int i = 0; i < NBR_STREAMS; i++ ) {
    delete streams[i];
    streams[i] = NULL;
  }
  for ( int i = 0; i < NBR_PREVIEWS; i++ ) {
    delete previews[i];
    previews[i] = NULL;
  }
  if ( master_voice )
    master_voice->DestroyVoice();
  master_voice = NULL;
  if ( engine )
    engine->Release();
  engine = NULL;
}
//---------------------------------------------------------------------------

// Change to another device

void TEffects::Reopen(int *device)
{
  Close();
  Open(device);
}
// 5f79dc
//---------------------------------------------------------------------------

int TEffects::GetSampleRate(void)
{
  return details.rate;
}
// 5f7e58
//---------------------------------------------------------------------------

void TEffects::CloseStreams(void)
{
  for ( int i = 0; i < NBR_STREAMS; i++ )
    streams[i]->CloseStream(&silence);
  OnDone = NULL;
}
// 5f7e60
//---------------------------------------------------------------------------

void TEffects::ResetADPCM(void)
{
  signal = -2;
  step = 0;
}
// 5f883c
//---------------------------------------------------------------------------

void TEffects::ResetADPCM2(void)
{
  signal2 = -2;
  step2 = 0;
}
// 5f8848
//---------------------------------------------------------------------------

void TEffects::ResetOKI(int decoder)
{
  if ( decoder )
    ResetADPCM2();
  else
    ResetADPCM();
}
// 5fc2f8
//---------------------------------------------------------------------------

short TEffects::DecodeOKI(int code)
{
  signal = (short)limit((short)(signal + oki_table[step][code]), -0x800, 0x800);
  step = limit(step + index_table[code & 7], 0, 48);
  return signal;
}
// 5f8854
//---------------------------------------------------------------------------

short TEffects::DecodeOKI2(int code)
{
  signal2 = (short)limit((short)(signal2 + oki_table[step2][code]), -0x800, 0x800);
  step2 = limit(step2 + index_table[code & 7], 0, 48);
  return signal2;
}
// 5f88b0
//---------------------------------------------------------------------------

int TEffects::DecodeOKI(char decoder, Byte code, Byte volume)
{
  int value = decoder ? DecodeOKI2(code) : DecodeOKI(code);

  return value * volume * 15 / 0xff;
}
// 5fc308
//---------------------------------------------------------------------------

Byte TEffects::EncodeIMA(short value)
{
  int size = ima_steps[step];
  short diff = (short)(value - signal);
  Byte code = 0;

  if ( diff < 0 ) {
    code = 8;
    diff = (short)-diff;
  }
  if ( diff >= size ) {
    code |= 4;
    diff = (short)(diff - size);
  }
  if ( diff >= size / 2 ) {
    code |= 2;
    diff = (short)(diff - size / 2);
  }
  if ( diff >= size / 4 )
    code |= 1;
  signal = DecodeIMA(code);
  return code;
}
// 5f890c
//---------------------------------------------------------------------------

short TEffects::DecodeIMA(int code)
{
  int size = ima_steps[step], diff;

  diff = size;
  if ( code & 1 )
    diff += size * 2;
  if ( code & 2 )
    diff += size * 4;
  if ( code & 4 )
    diff += size * 8;
  diff = limit(diff / 8, 0, 0x7fff);
  if ( code & 8 )
    diff = -diff;
  signal = (short)limit(signal + diff, -0x8000, 0x7fff);
  step = limit(step + index_table[code & 7], 0, 88);
  return signal;
}
// 5f8998
//---------------------------------------------------------------------------

short TEffects::DecodeUPD(Byte code, TUPDState *state)
{
  state->signal = (short)(state->signal + upd_table[state->step][code]);
  state->step = (signed char)limit(state->step + upd_index[code], 0, 15);
  return (short)limit(state->signal * 0x80, -0x7fff, 0x7fff);
}
// 5f94fc
//---------------------------------------------------------------------------

void TEffects::InitYMZ(void)
{
  int value;

  for ( int i = 0; i < 16; i++ ) {
    value = (i & 7) * 2 + 1;
    ymz_table[i] = (i & 8) ? -value : value;
  }
}
// 5f9740
//---------------------------------------------------------------------------

short TEffects::DecodeYMZ(TYMZState *state, int code)
{
  state->signal = limit(state->signal + ymz_table[code & 15] * state->step / 8, -0x8000, 0x7fff);
  state->step = limit((ymz_scale[code & 7] * state->step) >> 8, 0x7f, 0x6000);
  return (short)state->signal;
}
// 5f976c
//---------------------------------------------------------------------------

// Read a number of up to 4 bytes with the highest byte first

unsigned int TEffects::ReadBE(TStream *stream, unsigned int size)
{
  Byte data[4];
  unsigned int value = 0;

  memset(data, 0, sizeof(data));
  stream->Read(data, size);
  for ( unsigned int i = 0; i < size; i++ )
    value = value << 8 | data[i];
  return value;
}
// 5f9704
//---------------------------------------------------------------------------

TSample *TEffects::AddSample(TSample **list, int nbr, TMemoryStream *stream, Byte divider,
                             int clock, Byte encoding, int frequency)
{
  TSample *sample;

  if ( nbr >= (list == samples ? NBR_SAMPLES : NBR_SOUNDS) ) {
    delete stream;
    return NULL;
  }
  delete list[nbr];
  sample = new TSample;
  list[nbr] = sample;
  sample->stream = stream;
  sample->size = stream->Size;
  sample->data = (Byte *)stream->Memory;
  sample->frequency = frequency;
  sample->encoding = encoding;
  sample->clock = clock;
  sample->divider = divider;
  sample->nbr = nbr;
  return sample;
}
// 5f8a00
//---------------------------------------------------------------------------

// The files of the sound ROMs one after the other

void TEffects::LoadROM(TStringList *files)
{
  TMemoryStream *stream;

  if ( !files->Count )
    return;
  stream = new TMemoryStream;
  delete rom;
  rom = new TMemoryStream;
  for ( int i = 0; i < files->Count; i++ ) {
    LoadFile(files->Strings[i], stream);
    rom->CopyFrom(stream, 0);
  }
  rom_size = rom->Size;
  delete stream;
}
// 5f9df0
//---------------------------------------------------------------------------

// OKI MSM6376. A bank starts with the addresses of its phrases, the upper bits
// select the rate. The last ones are tones that the chip makes itself.

void TEffects::LoadM6376(TStringList *files, int frequency)
{
  static const int tone_sizes[4] = { 2048, 4000, 8000, 16000 };
  TMemoryStream *stream;
  Byte divider = 8, count, data;
  unsigned int address, address2;
  int banks[4], total = 0, nbr = 0, nbr_files, rate = frequency;
  float tone;

  SampleBanks = 0;
  nbr_samples = 0;
  if ( !files->Count )
    return;
  files->Sort();
  nbr_files = files->Count < 4 ? files->Count : 4;
  delete rom;
  rom = new TMemoryStream;
  rom->Size = 0x200000;
  stream = new TMemoryStream;
  stream->Size = 0x80000;
  for ( int i = 0; i < nbr_files; i++ ) {
    LoadFile(files->Strings[i], stream);
    rom->CopyFrom(stream, 0);
    stream->Position = 0;
    if ( ReadBE(stream, 4) == 0 ) {
      address = ReadBE(stream, 4);
      address2 = ReadBE(stream, 4);
      if ( (address & 0x1fffff) == 0x22000 || (address2 & 0x1fffff) == 0x22000 )
        banks[SampleBanks++] = total;
    }
    total += stream->Size;
  }
  delete stream;
  print("Samples found %d bank(s), Total Size %d(%08x)", SampleBanks, total, total);
  if ( SampleBanks > 2 )
    SampleBanks = 2;
  rom_size = rom->Size;
  for ( int bank = 0; bank < SampleBanks; bank++ ) {
    print("Sample Bank %d Offset %06x", bank + 1, banks[bank]);
    for ( int i = 0; i < 0x70; i++ ) {
      rom->Position = banks[bank] + i * 4;
      address = ReadBE(rom, 3);
      switch ( (address >> 22) & 3 ) {
        case 0:
          rate = frequency;
          divider = 8;
          break;
        case 1:
          rate = frequency * 4 / 5;
          divider = 10;
          break;
        case 2:
          rate = frequency / 2;
          divider = 16;
          break;
      }
      address &= 0x1fffff;
      stream = new TMemoryStream;
      if ( address && address < rom_size ) {
        ResetADPCM();
        if ( banks[bank] + address > rom_size )
          print("Sample %d sound->Position %x > size %x !!", nbr, banks[bank] + address, rom_size);
        rom->Position = banks[bank] + address;
        count = 0;
        rom->Read(&count, 1);
        while ( count & 0x80 ) {
          for ( count &= 0x7f; count; count-- ) {
            data = 0;
            rom->Read(&data, 1);
            write_sample(stream, DecodeOKI(data >> 4) * 15);
            write_sample(stream, DecodeOKI(data & 15) * 15);
          }
          if ( rom->Read(&count, 1) != 1 )
            break;
        }
      } else if ( i == 0 )
        write_silence(stream, 4);
      stream->Position = 0;
      AddSample(samples, nbr, stream, divider, OKIClock, 0, rate);
      SampleMap[bank][i] = (Byte)nbr++;
    }
    for ( int i = 0x70; i < 0x78; i++ ) {
      stream = new TMemoryStream;
      stream->Size = tone_sizes[i & 3];
      tone = i < 0x74 ? 2000.0f : 1000.0f;
      write_silence(stream, TONE_SILENCE);
      for ( int j = 0; j < (tone_sizes[i & 3] - TONE_SILENCE * 4) / 2; j++ ) {
        float time = j / 16000.0f;
        float level = (float)(sin(2 * M_PI * time * tone) * 0.25f);

        write_sample(stream, (int)(level * 32767.0f));
      }
      write_silence(stream, TONE_SILENCE);
      AddSample(samples, nbr, stream, 8, OKIClock, 0, 16000);
      SampleMap[bank][i] = (Byte)nbr++;
    }
  }
  nbr_samples = nbr;
  delete rom;
  rom = NULL;
}
// 5f7e94
//---------------------------------------------------------------------------

// OKI MSM6295 with one file and two banks. Phrases are counted from 1.

void TEffects::LoadM6295(TStringList *files, int frequency)
{
  TMemoryStream *stream;
  unsigned int start, stop;
  int nbr = 1, index;
  Byte data = 0;

  nbr_samples = 0;
  if ( !files->Count )
    return;
  delete rom;
  rom = new TMemoryStream;
  stream = new TMemoryStream;
  LoadFile(files->Strings[0], stream);
  rom->CopyFrom(stream, 0);
  delete stream;
  rom_size = rom->Size;
  for ( int bank = 0; bank < 2; bank++ ) {
    index = bank * 0x40 + 1;
    for ( int i = 1; i < 0x80; i++ ) {
      rom->Position = bank * 0x40000 + i * 8;
      start = ReadBE(rom, 3);
      stop = ReadBE(rom, 3);
      if ( !start )
        break;
      if ( start >= stop || stop >= rom_size )
        continue;
      stream = new TMemoryStream;
      ResetADPCM();
      rom->Position = bank * 0x40000 + start;
      SampleMap[0][index++] = (Byte)nbr;
      while ( start++ < stop ) {
        rom->Read(&data, 1);
        write_sample(stream, DecodeOKI(data >> 4) * 15);
        write_sample(stream, DecodeOKI(data & 15) * 15);
      }
      stream->Position = 0;
      AddSample(samples, nbr++, stream, 0, 0, 0, frequency);
    }
  }
  nbr_samples = nbr;
  delete rom;
  rom = NULL;
}
// 5f859c
//---------------------------------------------------------------------------

// OKI MSM6295 with up to 4 banks of 40000 bytes

void TEffects::LoadM6295Banks(TStringList *files)
{
  TMemoryStream *stream;
  unsigned int start, stop, length, base = 0;
  const Byte *ptr;
  int nbr = 0;

  nbr_samples = 0;
  if ( !files->Count )
    return;
  files->Sort();
  LoadROM(files);
  for ( int bank = 0; bank < 4; bank++ ) {
    for ( int i = 0; i < 0x40; i++ ) {
      rom->Position = base + 8 + i * 8;
      start = ReadBE(rom, 3);
      stop = ReadBE(rom, 3);
      if ( !start && !stop )
        break;
      stream = new TMemoryStream;
      length = stop - start;
      if ( length < YMZ_LONGEST && base + stop <= rom_size ) {
        ptr = (const Byte *)rom->Memory + base + start;
        ResetADPCM();
        stream->Size = length * 2;
        while ( length-- ) {
          write_sample(stream, DecodeOKI(*ptr >> 4) * 15);
          write_sample(stream, DecodeOKI(*ptr & 15) * 15);
          ptr++;
        }
      }
      stream->Position = 0;
      AddSample(samples, nbr, stream, 0, 0, 1, M6295_RATE);
      SampleMap[bank][i] = (Byte)nbr++;
    }
    base += 0x40000;
    if ( base >= rom_size )
      break;
  }
  nbr_samples = nbr;
}
// 5f9b44
//---------------------------------------------------------------------------

// NEC uPD7759, banks of 20000 bytes. Silence and data with 4 bits for each
// sample follow each other, a part can be repeated.

void TEffects::LoadUPD(TStringList *files, int frequency)
{
  TUPDState state;
  TMemoryStream *stream;
  Byte last, code, count, offset[2];
  unsigned int base = 0, header;
  int nbr = 1, slot = 0, skip = 0, nbr_banks, bank, repeat, repeat_pos, nibbles, rate = 0;
  bool end;

  memset(SampleMap, 0, sizeof(SampleMap));
  nbr_samples = 0;
  bank_mask = 0;
  if ( !files->Count )
    return;
  files->Sort();
  LoadROM(files);
  nbr_banks = (rom_size + 0x1ffff) >> 17;
  if ( UPDType != 2 && nbr_banks == 2 && files->Count == 2 )
    skip = 3;
  for ( bank = 0; bank < nbr_banks && base < rom_size; bank++ ) {
    rom->Position = base;
    last = 0;
    header = 0;
    rom->Read(&last, 1);
    rom->Read(&header, 4);
    if ( header != HEADER_UPD ) {
      print("Sound ROM %d Address %x Bad Header", bank + 1, base);
      delete rom;
      rom = NULL;
      return;
    }
    for ( int i = 0; i <= last; i++ ) {
      memset(offset, 0, sizeof(offset));
      rom->Position = base + 5 + i * 2;
      rom->Read(offset, 2);
      rom->Position = base + (offset[0] << 8 | offset[1]) * 2;
      state.signal = 0;
      state.step = 0;
      stream = new TMemoryStream;
      rom->Read(&code, 1);		// not used
      repeat = 0;
      repeat_pos = 0;
      nibbles = 0;
      end = false;
      do {
        if ( repeat ) {
          repeat--;
          rom->Position = repeat_pos;
        }
        if ( !repeat ) {
          if ( rom->Read(&code, 1) != 1 )
            break;
          nibbles = 0;
          switch ( code & 0xc0 ) {
            case 0x00:
              state.step = 0;
              if ( code )
                write_silence(stream, code * 4 + 4);
              else
                end = true;
              break;
            case 0x40:
              rate = frequency / ((code & 0x3f) + 1);
              nibbles = 0x100;
              break;
            case 0xc0:
              // v20.1 repeats the data, but also reads the next command there
              repeat = (code & 7) + 1;
              rom->Read(&code, 1);
            case 0x80:
              rate = frequency / ((code & 0x3f) + 1);
              count = 0;
              rom->Read(&count, 1);
              nibbles = count + 1;
              if ( repeat )
                repeat_pos = rom->Position;
              break;
          }
        }
        for ( int j = 0; j < nibbles; j++ )
          if ( j & 1 )
            write_sample(stream, DecodeUPD((Byte)(code & 15), &state));
          else {
            rom->Read(&code, 1);
            write_sample(stream, DecodeUPD((Byte)(code >> 4), &state));
          }
      } while ( !end );
      if ( !stream->Position )
        write_silence(stream, 0x80);
      if ( !rate )
        rate = SAMPLE_BASE;
      stream->Position = 0;
      AddSample(samples, nbr, stream, 0, 0, 0, rate);
      if ( slot < 8 )
        SampleMap[slot][i] = (Byte)nbr;
      nbr++;
    }
    slot += skip + 1;
    base += 0x20000;
  }
  bank_mask = (Byte)(bank == 1 ? 0 : bank == 2 ? 1 : 3);
  nbr_samples = nbr;
  delete rom;
  rom = NULL;
}
// 5f8ed8
//---------------------------------------------------------------------------

// YMZ 280B. The table of the phrases is found through the start of the ROM, the
// ROM itself is kept for phrases that aren't in the table.

void TEffects::LoadYMZ(TStringList *files)
{
  TMemoryStream *stream;
  TYMZState state;
  unsigned int address, length, stop;
  const Byte *ptr;
  Byte flags;
  int nbr = 0, position, rate;

  nbr_samples = 0;
  if ( !files->Count )
    return;
  files->Sort();
  LoadROM(files);
  rom->Position = 0;
  address = ReadBE(rom, 4);
  if ( address >= rom_size )
    return;
  rom->Position = address + 0x34;
  for ( ; nbr < NBR_SAMPLES; nbr++ ) {
    address = ReadBE(rom, 4);
    if ( !address || (address & 0xff000000) )
      break;
    ReadBE(rom, 4);
    ReadBE(rom, 4);
    stop = ReadBE(rom, 4);
    length = stop - address;
    ranges[nbr].start = address;
    ranges[nbr].stop = stop;
    rom->Read(&flags, 1);
    rate = ReadBE(rom, 1);
    if ( !rate )
      print("Bad Rate 0 pos %08x length %08x buff %08x", (int)rom->Position, length, rate);
    position = rom->Position;
    if ( length < YMZ_LONGEST && stop <= rom_size ) {
      stream = new TMemoryStream;
      stream->Size = length * 4;
      state.signal = 0;
      state.step = 0x7f;
      ptr = (const Byte *)rom->Memory + address;
      while ( length-- ) {
        write_sample(stream, DecodeYMZ(&state, *ptr >> 4));
        write_sample(stream, DecodeYMZ(&state, *ptr & 15));
        ptr++;
      }
      stream->Position = 0;
      AddSample(samples, nbr, stream, 0, 0, 1, rate * 1000);
    } else {
      ranges[nbr].start = 0;
      ranges[nbr].stop = 0;
    }
    rom->Position = position;
  }
  nbr_samples = nbr;
}
// 5f97e0
//---------------------------------------------------------------------------

// Samples of a processor that decodes OKI data itself. size is in bytes.

void TEffects::AddRecording(unsigned int address, const Byte *ptr, int size, int,
                            int frequency)
{
  TMemoryStream *stream;
  unsigned int stop = address + size * 2;

  if ( nbr_samples >= NBR_SAMPLES ) {
    print("Total Samples = %d!", NBR_SAMPLES);
    return;
  }
  for ( int i = 0; i < nbr_samples; i++ )
    if ( SampleRange[i][0] <= address && stop <= SampleRange[i][1] )
      return;
  SampleRange[nbr_samples][0] = address;
  SampleRange[nbr_samples][1] = stop;
  stream = new TMemoryStream;
  stream->Size = size * 2;
  ResetADPCM();
  for ( int i = 0; i < size; i++, ptr++ ) {
    write_sample(stream, DecodeOKI(*ptr >> 4) * 15);
    write_sample(stream, DecodeOKI(*ptr & 15) * 15);
  }
  stream->Position = 0;
  AddSample(samples, nbr_samples, stream, 0, 0, 0, frequency);
  UpdateSampleWindow();
  nbr_samples++;
}
// 5fc094
//---------------------------------------------------------------------------

// Returns NULL when the file can't be used

TMemoryStream *TEffects::LoadWAV(char *filename, int *frequency)
{
  MMCKINFO riff, chunk;
  XAudioFormat format;
  TMemoryStream *stream = NULL;
  HMMIO file;

  memset(&riff, 0, sizeof(riff));
  memset(&chunk, 0, sizeof(chunk));
  file = mmioOpen(filename, NULL, MMIO_ALLOCBUF);
  if ( !file )
    return NULL;
  riff.fccType = mmioFOURCC('W', 'A', 'V', 'E');
  chunk.ckid = mmioFOURCC('f', 'm', 't', ' ');
  if ( !mmioDescend(file, &riff, NULL, MMIO_FINDRIFF)
       && !mmioDescend(file, &chunk, &riff, 0)
       && mmioRead(file, (HPSTR)&format, sizeof(format)) == sizeof(format)
       && format.tag == 1 ) {
    *frequency = format.rate;
    if ( !mmioAscend(file, &chunk, 0) ) {
      chunk.ckid = mmioFOURCC('d', 'a', 't', 'a');
      if ( !mmioDescend(file, &chunk, &riff, MMIO_FINDCHUNK) ) {
        stream = new TMemoryStream;
        stream->Size = chunk.cksize;
        mmioRead(file, (HPSTR)stream->Memory, chunk.cksize);
      }
    }
  }
  mmioClose(file, 0);
  return stream;
}
// 5fb30c
//---------------------------------------------------------------------------

void TEffects::SaveWAV(TSample *sample, int frequency, AnsiString filename)
{
  static const Byte riff[44] = {				// ada2c0
    'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't', ' ',
    16, 0, 0, 0, 1, 0, 1, 0, 0x80, 0x3e, 0, 0, 0, 0x7d, 0, 0,
    2, 0, 16, 0, 'd', 'a', 't', 'a', 0, 0, 0, 0
  };
  int header[11];
  TMemoryStream *stream;

  if ( !sample )
    return;
  stream = new TMemoryStream;
  memcpy(header, riff, sizeof(header));
  header[10] = sample->stream->Size;
  header[1] = header[10] + 0x24;
  header[6] = frequency;
  header[7] = frequency * 2;
  stream->Write(header, sizeof(header));
  stream->CopyFrom(sample->stream, 0);
  stream->SaveToFile(filename);
  delete stream;
}
// 5f9558
//---------------------------------------------------------------------------

// Make data for the MPU 5 from a file

void TEffects::EncodeWAV(char *filename)
{
  TMemoryStream *stream, *output;
  int frequency, count;
  short value = 0;
  Byte data = 0;

  stream = LoadWAV(filename, &frequency);
  if ( !stream )
    return;
  output = new TMemoryStream;
  ResetADPCM();
  count = stream->Size / 2;
  for ( int i = 0; i < count; i++ ) {
    stream->Read(&value, 2);
    data = (Byte)(data | EncodeIMA(value));
    if ( i & 1 ) {
      output->Write(&data, 1);
      data = 0;
    } else
      data = (Byte)(data << 4);
  }
  output->SaveToFile("Encoded.bin");
  delete output;
  delete stream;
}
// 5fc368
//---------------------------------------------------------------------------

void TEffects::DeleteSamples(void)
{
  for ( int i = 0; i < NBR_SAMPLES; i++ ) {
    delete samples[i];
    samples[i] = NULL;
  }
  for ( int i = 0; i < NBR_SOUNDS; i++ ) {
    delete sounds[i];
    sounds[i] = NULL;
  }
  delete rom;
  rom = NULL;
}
// 5f9658
//---------------------------------------------------------------------------

// Stop everything and forget the samples of the game

void TEffects::DeleteAll(void)
{
  OnDone = NULL;
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( voices[i] && voices[i]->state == VS_PLAYING )
      voices[i]->StopAndWait();
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( effect_voices[i] && effect_voices[i]->state == VS_PLAYING )
      effect_voices[i]->StopAndWait();
  for ( int i = 0; i < NBR_STREAMS; i++ )
    if ( streams[i] )
      streams[i]->CloseStream(&silence);
  memset(SampleRange, 0, sizeof(SampleRange));
  memset(current, 0, sizeof(current));
  DeleteSamples();
  for ( int i = 0; i < NBR_EFFECT_SLOTS; i++ )
    for ( int j = 0; j < 2; j++ ) {
      slots[i][j].voice = NULL;
      slots[i][j].id = -1;
    }
  memset(ranges, 0, sizeof(ranges));
  nbr_samples = 0;
  rom_size = 0;
}
// 5facf8
//---------------------------------------------------------------------------

void TEffects::SetClock(int clock)
{
  for ( int i = 0; i < NBR_SAMPLES; i++ )
    if ( samples[i] )
      samples[i]->clock = clock;
}
// 5fcdf8
//---------------------------------------------------------------------------

TVoice *TEffects::FreeVoice(void)
{
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( voices[i]->state == VS_IDLE ) {
      if ( voices[i]->ended )
        return voices[i];
      print("Voice %d %d stream %p not ended", i, voices[i]->nbr, voices[i]);
    }
  print("No Free Voices!!");
  return NULL;
}
// 5fb4c0
//---------------------------------------------------------------------------

TVoice *TEffects::FreeEffectVoice(void)
{
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( effect_voices[i]->state == VS_IDLE )
      return effect_voices[i];
  print("No Free Effect Voices!!");
  return NULL;
}
// 5fb540
//---------------------------------------------------------------------------

void TEffects::Play(TPlayParams *params)
{
  TVoice *voice = FreeVoice();

  if ( !voice ) {
    print("Chan %d No Free Voices for tune %d!", params->channel, params->sample->nbr);
    return;
  }
  current[params->channel] = voice;
  voice->channel = params->channel;
  voice->Play(params);
}
// 5fb580
//---------------------------------------------------------------------------

// The end of a sound that wasn't stopped

void TEffects::Finished(TVoice *voice)
{
  if ( voice->notify ) {
    voice->notify = false;
    if ( voice->done )
      voice->done(voice->tag);
  } else if ( (unsigned int)voice->channel < NBR_CHANNELS ) {
    if ( irq_enable && (irq_mask & 1 << voice->channel) )
      irq_status |= (Byte)(1 << voice->channel);
    channel_ended[voice->channel] = 1;
    if ( OnDone )
      OnDone(voice->channel);
  }
}
// 5fb278
//---------------------------------------------------------------------------

// kind: 0 = sound effect, 1 = sample of the game

TSample *TEffects::GetSample(int nbr, int kind)
{
  return kind ? samples[nbr] : sounds[nbr];
}
// 5f8acc
//---------------------------------------------------------------------------

int TEffects::SampleLength(int sample)
{
  return samples[sample] ? (int)samples[sample]->stream->Size : 0;
}
// 5f8aa8
//---------------------------------------------------------------------------

// Sample 0 stops the first two channels. frequency 0 = as in the ROM, otherwise
// SAMPLE_BASE plays it as in the ROM. The chip has steps of attenuation, larger
// values are taken as they are.

void TEffects::PlaySample(int nbr, int channel, bool loop, int frequency, int atten)
{
  TSample *sample = samples[nbr];

  if ( !nbr ) {
    for ( int i = 0; i < 2; i++ )
      if ( current[i] && current[i]->state == VS_PLAYING ) {
        current[i]->Stop();
        if ( Fruit )
          Fruit->samplefinished(i);
      }
    return;
  }
  if ( !sample || !sample->size )
    return;
  if ( is_active(current[channel], channel) )
    current[channel]->Stop();
  if ( frequency )
    frequency = (unsigned int)(sample->frequency * frequency) / SAMPLE_BASE;
  else if ( sample->divider )
    frequency = sample->clock / sample->divider;
  else
    frequency = sample->frequency;
  if ( atten == 1 )
    atten = 50;
  else if ( atten == 2 )
    atten = 100;
  params.Clear();
  params.channel = channel;
  params.sample = sample;
  params.number = nbr;
  params.frequency = frequency;
  params.left = 0xff - atten;
  params.right = 0xff - atten;
  params.volume = volume_level(sample_volume);
  params.loop = loop;
  params.Play();
}
// 5f8c30
//---------------------------------------------------------------------------

// Does nothing while the channel is busy

void TEffects::PlayOnce(int nbr, int channel, int frequency)
{
  TSample *sample = samples[nbr];

  if ( !sample || !sample->size || is_active(current[channel], channel) )
    return;
  params.Clear();
  params.channel = channel;
  params.sample = sample;
  params.number = nbr;
  params.frequency = frequency;
  params.volume = volume_level(sample_volume);
  params.Play();
}
// 5f8d8c
//---------------------------------------------------------------------------

void TEffects::PlayRecording(TSample *sample, int volume, bool loop)
{
  TPlayParams params;
  TVoice *voice;

  if ( !sample->size )
    return;
  voice = FreeVoice();
  if ( !voice )
    return;
  params.sample = sample;
  params.frequency = sample->frequency;
  params.left = volume;
  params.right = volume;
  params.loop = loop;
  voice->Play(&params);
}
// 5f8b84
//---------------------------------------------------------------------------

void TEffects::StopSample(Byte channel)
{
  if ( is_active(current[channel], channel) ) {
    current[channel]->Stop();
    if ( OnDone )
      OnDone(current[channel]->channel);
  }
}
// 5f8e44
//---------------------------------------------------------------------------

bool TEffects::SamplePlaying(int channel)
{
  return is_active(current[channel], channel);
}
// 5f8eb0
//---------------------------------------------------------------------------

void TEffects::SetSampleVolume(int volume)
{
  sample_volume = volume;
  UpdateVolume();
}
// 5fac18
//---------------------------------------------------------------------------

void TEffects::ResetVolume(void)
{
  SetSampleVolume(0xff);
}
// 5fabac
//---------------------------------------------------------------------------

void TEffects::UpdateVolume(void)
{
  int volume = volume_level(sample_volume);

  if ( muted )
    return;
  for ( int i = 0; i < NBR_VOICES; i++ )
    voices[i]->SetVolume(volume);
  for ( int i = 0; i < NBR_STREAMS; i++ )
    streams[i]->SetVolume(volume);
}
// 5fabbc
//---------------------------------------------------------------------------

void TEffects::Mute(bool state)
{
  int volume = state ? 0 : volume_level(sample_volume);

  for ( int i = 0; i < NBR_VOICES; i++ )
    voices[i]->SetVolume(volume);
  for ( int i = 0; i < NBR_VOICES; i++ )
    effect_voices[i]->SetVolume(volume);
  for ( int i = 0; i < NBR_STREAMS; i++ )
    streams[i]->SetVolume(volume);
  muted = state;
}
// 5fac78
//---------------------------------------------------------------------------

void TEffects::SetDone(TEffectDone done)
{
  OnDone = done;
}
// 5fcad8
//---------------------------------------------------------------------------

void TEffects::StopAll(void)
{
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( voices[i]->state == VS_PLAYING )
      voices[i]->Stop();
  for ( int i = 0; i < NBR_VOICES; i++ )
    if ( effect_voices[i]->state == VS_PLAYING )
      effect_voices[i]->Stop();
}
// 5fd324
//---------------------------------------------------------------------------

// For the lists of samples. kind is used as in GetSample.

void TEffects::Preview(int nbr, int kind, int frequency, int volume, bool loop)
{
  TSample *sample = GetSample(nbr, kind);
  TPlayParams params;

  if ( !sample || kind >= NBR_PREVIEWS )
    return;
  if ( frequency < 1000 || frequency > 32000 )
    frequency = sample->frequency;
  if ( !sample->size )
    return;
  if ( previews[kind]->state == VS_PLAYING )
    previews[kind]->Stop();
  params.channel = nbr;
  params.number = nbr;
  params.frequency = frequency;
  params.left = volume;
  params.right = volume;
  params.loop = loop;
  params.sample = sample;
  previews[kind]->Play(&params);
}
// 5f8ae8
//---------------------------------------------------------------------------

void TEffects::StopPreview(int kind)
{
  if ( kind >= NBR_PREVIEWS )
    return;
  previews[kind]->Stop();
  while ( previews[kind]->state != VS_IDLE )
    Sleep(0);
}
// 5f8be0
//---------------------------------------------------------------------------

void TEffects::SetPreviewVolume(int kind, int volume)
{
  if ( kind < NBR_PREVIEWS && previews[kind] )
    previews[kind]->SetBalance(volume, volume);
}
// 5f8bfc
//---------------------------------------------------------------------------

bool TEffects::PreviewStopped(int kind)
{
  return kind >= NBR_PREVIEWS || !previews[kind] || previews[kind]->state == VS_IDLE;
}
// 5f8c14
//---------------------------------------------------------------------------

void TEffects::ResetYMZ(void)
{
  ymz_reg = 0;
  rom_address = 0;
  irq_enable = 0;
  irq_status = 0;
  irq_mask = 0;
  key_enable = 0;
  for ( int i = 0; i < NBR_CHANNELS; i++ ) {
    StopYMZ(i);
    memset(ymz[i].address, 0, sizeof(ymz[i].address));
    ymz[i].tune = 0;
    ymz[i].key_on = 0;
    ymz[i].level = 0;
    ymz[i].left = 0;
    ymz[i].right = 0;
    ymz[i].loop = false;
    ymz[i].channel = i;
    ymz[i].mask = 1 << i;
    ymz[i].pan = 8;
    channel_ended[i] = 0;
  }
  channel_busy = 0;
}
// 5fa254
//---------------------------------------------------------------------------

void TEffects::SelectYMZ(int reg)
{
  ymz_reg = reg;
}
// 5fa2ec
//---------------------------------------------------------------------------

void TEffects::StopYMZ(int channel)
{
  channel_busy &= (Byte)~(1 << channel);
  if ( is_active(current[channel], channel) )
    current[channel]->Stop();
}
// 5fa69c
//---------------------------------------------------------------------------

void TEffects::PanYMZ(int channel, TVoice *voice, TYMZChannel *ptr)
{
  ptr->right = ptr->level;
  ptr->left = ptr->level;
  switch ( StereoMode ) {
    case 0:
      if ( ptr->pan > 8 )
        ptr->left = (Byte)(ptr->left * (15 - ptr->pan) * 36 / 0xff);
      else if ( ptr->pan < 8 )
        ptr->right = (Byte)(ptr->right * (ptr->pan - 1) * 36 / 0xff);
      break;
    case 1:
      if ( ptr->pan > 8 )
        ptr->left = ptr->right = 0;
      break;
    case 2:
      if ( ptr->pan < 8 )
        ptr->left = ptr->right = 0;
      break;
  }
  if ( voice && voice->channel == channel )
    voice->SetBalance(ptr->left, ptr->right);
}
// 5faa14
//---------------------------------------------------------------------------

// Play the phrase of a channel. It is decoded when it isn't known yet.
// nbr is the first sample that is searched.

void TEffects::StartYMZ(TYMZChannel *ptr, int nbr)
{
  unsigned int start = ptr->address[0], loop_start = ptr->address[1];
  unsigned int loop_end = ptr->address[2], stop = ptr->address[3];
  int loop_nbr;

  if ( stop == start )
    return;
  while ( nbr < nbr_samples && !(ranges[nbr].start <= start && stop <= ranges[nbr].stop) )
    nbr++;
  if ( nbr >= nbr_samples ) {
    if ( stop < start )
      print("Bad tune data! Start %08X Stop %08X Mode %d ROM Size %08X", start, stop,
            ptr->mode, rom ? rom_size : 0);
    else if ( nbr_samples < NBR_SAMPLES ) {
      DecodeROM(start, stop - start, rom, nbr_samples, ptr->frequency, ptr->mode);
      ranges[nbr_samples].start = start;
      ranges[nbr_samples].stop = stop;
      nbr_samples++;
      StartYMZ(ptr, nbr_samples - 1);
      UpdateSampleWindow();
    }
    return;
  }
  if ( !samples[nbr] )
    return;
  if ( samples[nbr]->encoding != ptr->mode )
    print("Tune %d modes differ %d v %d", nbr, ptr->mode, samples[nbr]->encoding);
  ptr->tune = nbr;
  channel_busy |= (Byte)ptr->mask;
  loop_nbr = nbr;
  if ( !(ranges[nbr].start <= loop_start && loop_end <= ranges[nbr].stop) ) {
    print("Loop outside tune!");
    for ( loop_nbr = 0; loop_nbr < nbr_samples; loop_nbr++ )
      if ( ranges[loop_nbr].start <= loop_start && loop_end <= ranges[loop_nbr].stop ) {
        print("Found Loop Start in sample %d @ offset %d end %d", loop_nbr,
              loop_start - ranges[loop_nbr].start, ranges[loop_nbr].stop - loop_end);
        break;
      }
    if ( loop_nbr >= nbr_samples ) {
      if ( nbr_samples >= NBR_SAMPLES )
        return;
      DecodeROM(loop_start, loop_end - loop_start, rom, nbr_samples, ptr->frequency, ptr->mode);
      ranges[nbr_samples].start = loop_start;
      ranges[nbr_samples].stop = loop_end;
      nbr_samples++;
    }
  }
  params.Clear();
  params.channel = ptr->channel;
  params.frequency = ptr->frequency;
  params.left = ptr->left;
  params.right = ptr->right;
  params.volume = volume_level(sample_volume);
  params.loop = ptr->loop;
  params.start = start - ranges[nbr].start;
  params.cut_end = stop - ranges[nbr].stop;
  params.loop_start = loop_start - ranges[loop_nbr].start;
  params.loop_cut = ranges[loop_nbr].stop - loop_end;
  params.sample = samples[nbr];
  params.loop_sample = samples[loop_nbr];
  params.Play();
}
// 5fa2f4
//---------------------------------------------------------------------------

// mode: 1 = 4 bit ADPCM, 2 = 8 bit, 3 = 16 bit

void TEffects::DecodeROM(unsigned int start, unsigned int length, TMemoryStream *rom, int nbr,
                         int frequency, int mode)
{
  TMemoryStream *stream = new TMemoryStream;
  const Byte *ptr = NULL;
  unsigned int i = 0;
  TYMZState state;

  if ( rom ) {
    if ( start + length < rom_size && start + length >= start ) {
      ptr = (const Byte *)rom->Memory + start;
      while ( i < length && ptr[i] == 0xff )
        i++;
      if ( i == length ) {
        print("ROM data is blank! make silent");
        mode += 3;
      }
    } else {
      print("Sound ROM missing! ROM(s) size %06x but start is %06X!", rom_size, start);
      mode += 3;
      if ( length > 0x1000000 )
        length = 0;
    }
  }
  switch ( mode ) {
    case 1:
      state.signal = 0;
      state.step = 0x7f;
      stream->Size = length * 4;
      if ( !ptr )
        write_silence(stream, length * 2);
      else
        for ( i = 0; i < length; i++, ptr++ ) {
          write_sample(stream, DecodeYMZ(&state, *ptr >> 4));
          write_sample(stream, DecodeYMZ(&state, *ptr & 15));
        }
      break;
    case 2:
      stream->Size = length * 2;
      for ( i = 0; i < length; i++ )
        write_sample(stream, ptr ? ptr[i] << 8 : 0);
      break;
    case 3:
      stream->Size = length;
      for ( i = 0; i < length; i += 2 )
        write_sample(stream, ptr ? ptr[i] << 8 | ptr[i + 1] : 0);
      break;
    case 4:
      stream->Size = length * 4;
      write_silence(stream, length * 2);
      break;
    case 5:
      stream->Size = length * 2;
      write_silence(stream, length);
      break;
    case 6:
      write_silence(stream, (length + 1) / 2);
      break;
  }
  stream->Position = 0;
  AddSample(samples, nbr, stream, 0, 0, (Byte)(mode % 3), frequency);
}
// 5f9eec
//---------------------------------------------------------------------------

void TEffects::WriteYMZ(Byte data)
{
  int channel, shift;
  TYMZChannel *ptr;
  TVoice *voice;

  if ( ymz_reg < 0x80 ) {
    channel = (ymz_reg >> 2) & 7;
    ptr = &ymz[channel];
    voice = current[channel];
    if ( voice && voice->channel != channel )
      voice = NULL;
    switch ( ((ymz_reg & 0x60) >> 3) | (ymz_reg & 3) ) {
      case 0:
        ptr->pitch = (ptr->pitch & 0x100) | data;
        ptr->frequency = (ptr->pitch * 44100 + 44100) >> 8;
        if ( voice )
          voice->SetFrequency(ptr->frequency);
        break;
      case 1:
        ptr->pitch = (ptr->pitch & 0xff) | (data & 1) << 8;
        ptr->frequency = (ptr->pitch * 44100 + 44100) >> 8;
        ptr->loop = (data & 0x10) != 0;
        ptr->mode = (Byte)((data >> 5) & 3);
        if ( voice ) {
          voice->SetFrequency(ptr->frequency);
          voice->SetLoop(ptr->loop);
        }
        if ( ~ptr->key_on & data & key_enable & 0x80 ) {
          channel_ended[channel] = 0;
          StartYMZ(ptr, 0);
        } else if ( ~data & ptr->key_on & 0x80 )
          StopYMZ(channel);
        ptr->key_on = (Byte)(data & 0x80);
        break;
      case 2:
        ptr->level = data;
        PanYMZ(channel, voice, ptr);
        break;
      case 3:
        ptr->pan = data & 15;
        PanYMZ(channel, voice, ptr);
        break;
      default:		// start, loop start, loop end and stop, 3 bytes each
        shift = (3 - ((ymz_reg >> 5) & 3)) * 8;
        ptr->address[ymz_reg & 3] = (ptr->address[ymz_reg & 3] & ~(0xffu << shift)) | data << shift;
        break;
    }
    return;
  }
  switch ( ymz_reg ) {
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x87:
      break;
    case 0x84:
    case 0x85:
    case 0x86:
      shift = (2 - (ymz_reg & 3)) * 8;
      rom_address = (rom_address & ~(0xffu << shift)) | data << shift;
      break;
    case 0xfe:
      irq_mask = data;
      break;
    case 0xff:
      if ( ~data & key_enable & 0x80 ) {
        for ( int i = 0; i < NBR_CHANNELS; i++ )
          StopYMZ(i);
      } else if ( ~key_enable & data & 0x80 ) {
        for ( int i = 0; i < NBR_CHANNELS; i++ )
          if ( ymz[i].key_on )
            StartYMZ(&ymz[i], 0);
      }
      key_enable = data & 0x80;
      irq_enable = (Byte)((data & 0x10) >> 4);
      break;
    default:
      print("yamaha ??? %02x @ %02x", data, ymz_reg);
      break;
  }
}
// 5fa6d0
//---------------------------------------------------------------------------

// Returns the channels that came to their end

Byte TEffects::StatusYMZ(void)
{
  Byte result = 0;

  for ( int i = 0; i < NBR_CHANNELS; i++ )
    if ( (channel_busy & 1 << i) && channel_ended[i] ) {
      result |= (Byte)(1 << i);
      if ( current[i] )
        current[i]->playing = false;
      channel_busy &= (Byte)~(1 << i);
      channel_ended[i] = 0;
    }
  irq_status = 0;
  return result;
}
// 5faacc
//---------------------------------------------------------------------------

Byte TEffects::ReadYMZ(void)
{
  Byte data = 0;

  if ( rom ) {
    if ( rom_address < rom_size ) {
      rom->Position = rom_address++;
      rom->Read(&data, 1);
    } else
      print("YMZ Bad Read at %08x(%08x)", rom_address, rom_size);
  }
  return data;
}
// 5fab24
//---------------------------------------------------------------------------

// Find the samples of the ROM by their headers:
// SAMP, version, samples (4 bytes), frequency (2), encoding (0 = none, 1 = 4 bit)

void TEffects::LoadMPU5(const Byte *ptr, int size)
{
  const Byte *start = ptr, *end = ptr + size;
  TMemoryStream *stream;
  Byte encoding;
  int nbr = 0, count, frequency;
  int header;

  while ( end - ptr >= 16 ) {
    memcpy(&header, ptr, 4);
    if ( header != HEADER_SAMP
         || !((ptr[4] == 1 && ptr[5] == 0) || (ptr[4] == 0 && ptr[5] == 1)) ) {
      ptr++;
      continue;
    }
    count = ptr[6] << 24 | ptr[7] << 16 | ptr[8] << 8 | ptr[9];
    frequency = ptr[10] << 8 | ptr[11];
    encoding = ptr[12];
    ptr += 16;
    if ( nbr < NBR_SAMPLES )
      SampleRange[nbr][0] = ptr - start;
    ResetADPCM();
    if ( encoding > 1 )
      print("Sample %d Unknown enc %d", nbr, encoding);
    else if ( count >= 0 && count <= (end - ptr) * (encoding ? 2 : 1) / (encoding ? 1 : 2) ) {
      stream = new TMemoryStream;
      stream->Size = count * 2;
      if ( encoding == 0 ) {
        stream->Write(ptr, count * 2);
        ptr += count * 2;
      } else
        for ( int i = 0; i < count; i++ )
          if ( i & 1 )
            write_sample(stream, DecodeIMA(*ptr++ & 15));
          else {
            write_sample(stream, DecodeIMA(*ptr >> 4));
            if ( i == count - 1 )
              ptr++;
          }
      stream->Position = 0;
      if ( AddSample(samples, nbr, stream, 0, 0, encoding, frequency) )
        nbr++;
    }
    ptr -= 2;
  }
  nbr_samples = nbr;
}
// 5fae88
//---------------------------------------------------------------------------

void TEffects::PlayMPU5(int address, int channel, Byte left, Byte right, Word frequency)
{
  if ( channel >= 3 )
    return;
  for ( int i = 0; i < nbr_samples; i++ )
    if ( SampleRange[i][0] == (unsigned int)address ) {
      params.Clear();
      params.channel = channel;
      params.frequency = frequency;
      params.left = left;
      params.right = right;
      params.volume = volume_level(0xff);
      params.sample = samples[i];
      params.number = i;
      params.Play();
      return;
    }
  print("Sample Not Found");
}
// 5fb0b8
//---------------------------------------------------------------------------

void TEffects::ResumeMPU5(int channel)
{
  print("Resume channel %d", channel);
}
// 5fb184
//---------------------------------------------------------------------------

void TEffects::SetVolumeMPU5(int channel, Byte left, Byte right)
{
  if ( channel < 3 && is_active(current[channel], channel) )
    current[channel]->SetBalance(left, right);
}
// 5fb1ac
//---------------------------------------------------------------------------

void TEffects::StopMPU5(int channel)
{
  if ( channel < 3 && is_active(current[channel], channel) )
    current[channel]->Stop();
}
// 5fb1f4
//---------------------------------------------------------------------------

void TEffects::StopAllMPU5(void)
{
  for ( int i = 0; i < 3; i++ )
    StopMPU5(i);
}
// 5fb220
//---------------------------------------------------------------------------

// Returns one bit for each channel that plays

Byte TEffects::StatusMPU5(void)
{
  Byte status = 0;
  TVoice *voice;

  for ( int i = 0; i < 3; i++ ) {
    voice = current[i];
    if ( voice && voice->playing && voice->channel == i ) {
      if ( voice->finished )
        voice->playing = false;
      else
        status |= (Byte)(1 << i);
    }
  }
  return status;
}
// 5fb238
//---------------------------------------------------------------------------

// Sound of an emulated chip. read_index counts the buffers that were played.

void TEffects::PlayStream(int channel, short *ptr, int *read_index, unsigned int count)
{
  TVoice *voice;
  bool start = false;

  if ( channel >= NBR_STREAMS )
    return;
  voice = streams[channel];
  if ( voice->state == VS_IDLE ) {
    memset(&voice->stream_buffer, 0, sizeof(voice->stream_buffer));
    voice->state = VS_STREAM;
    voice->ended = false;
    if ( voice->source->SetOutputMatrix(NULL, 1, 2, both_channels, 0) )
      print("SetOutputMatrix failed");
    start = true;
  }
  if ( voice->state == VS_STREAM ) {
    voice->stream_buffer.context = read_index;
    voice->stream_buffer.data = (const Byte *)ptr;
    voice->stream_buffer.bytes = count * 2;
    voice->Submit(&voice->stream_buffer);
  }
  if ( start )
    voice->source->Start(0, 0);
}
// 5fc22c
//---------------------------------------------------------------------------

// Where the sound effects of the game are. Without a game they come from the
// directory of the program.

static AnsiString FindSound(const char *name)
{
  // V20TODO MainForm function at 5164b8: directories for the game and for the
  // machine (Custom) are searched first
  return ExtractFilePath(Application->ExeName) + "DefaultSounds\\" + name;
}
// 627dd4
//---------------------------------------------------------------------------

// Sound effects are loaded when they are needed

TSample *TEffects::LoadSound(int sound)
{
  AnsiString filename = FindSound(SoundFiles[sound].filename);
  TMemoryStream *stream;
  TSample *sample;
  int frequency;

  if ( !FileExists(filename) )
    return NULL;
  stream = LoadWAV(filename.c_str(), &frequency);
  if ( !stream )
    return NULL;
  sample = AddSample(sounds, sound, stream, 0, 0, 0, frequency);
  if ( sample && EffectWindow && EffectWindow->Visible && Fruit )
    Fruit->do_samples();
  return sample;
}
// 5fd00c
//---------------------------------------------------------------------------

// Take the file from the first directory that has it

bool TEffects::ReplaceSound(AnsiString filename, AnsiString path, AnsiString path2,
                            AnsiString path3, int sound)
{
  TMemoryStream *stream;
  int frequency;

  if ( FileExists(path + filename) )
    filename = path + filename;
  else if ( FileExists(path2 + filename) )
    filename = path2 + filename;
  else
    filename = path3 + filename;
  if ( !FileExists(filename) )
    return false;
  stream = LoadWAV(filename.c_str(), &frequency);
  if ( !stream )
    return false;
  AddSample(sounds, sound, stream, 0, 0, 0, frequency);
  return true;
}
// 5fc7ac
//---------------------------------------------------------------------------

void TEffects::ReplaceSounds(AnsiString path, AnsiString path2, AnsiString path3)
{
  for ( int i = 0; i < NBR_SOUNDS; i++ )
    ReplaceSound(SoundFiles[i].filename, path, path3, path2, i);
}
// 5fcaf4
//---------------------------------------------------------------------------

void TEffects::DeleteSounds(void)
{
  for ( int i = 0; i < NBR_SOUNDS; i++ ) {
    delete sounds[i];
    sounds[i] = NULL;
  }
  if ( Fruit )
    Fruit->do_samples();
}
// 5fd2c8
//---------------------------------------------------------------------------

TSample *TEffects::GetEffect(int effect)
{
  int sound;

  if ( effect >= NBR_EFFECTS )
    return NULL;
  sound = EffectList[effect].sound[0];
  return sounds[sound] ? sounds[sound] : LoadSound(sound);
}
// 5fc534
//---------------------------------------------------------------------------

// Play one sound file, done is called at its end

bool TEffects::PlayEffect(char effect, int tag, TEffectDone done)
{
  TSample *sample;
  TPlayParams params;
  TVoice *voice;

  if ( effect < 0 || effect >= NBR_SOUNDS )
    return false;
  sample = sounds[effect] ? sounds[effect] : LoadSound(effect);
  if ( !sample )
    return false;
  voice = FreeEffectVoice();
  if ( !voice )
    return false;
  voice->channel = NO_CHANNEL;
  voice->id = ++effect_id;
  if ( tag ) {
    voice->notify = true;
    voice->done = done;
    voice->tag = tag;
  }
  params.frequency = sample->frequency;
  params.volume = EffectVolume;
  params.sample = sample;
  voice->Play(&params);
  return tag != 0;
}
// 5fc560
//---------------------------------------------------------------------------

// Play the sounds of an effect and remember them, so that they can be stopped

void TEffects::StartEffect(char effect, int slot)
{
  const EffectEntry *entry;
  TSample *sample;
  TVoice *voice;
  int sound;

  if ( slot >= NBR_EFFECT_SLOTS || effect < 0 || effect >= NBR_EFFECTS )
    return;
  entry = &EffectList[effect];
  for ( int i = 0; i < entry->count; i++ ) {
    TPlayParams params;

    sound = entry->sound[i];
    sample = sounds[sound] ? sounds[sound] : LoadSound(sound);
    if ( !sample )
      continue;
    voice = FreeEffectVoice();
    if ( !voice )
      continue;
    voice->id = ++effect_id;
    if ( !SoundFiles[sound].keep || SoundFiles[sound].loop ) {
      slots[slot][i].voice = voice;
      slots[slot][i].id = voice->id;
    } else
      slots[slot][i].voice = NULL;
    params.frequency = sample->frequency;
    params.volume = EffectVolume;
    params.loop = SoundFiles[sound].loop != 0;
    params.sample = sample;
    voice->Play(&params);
  }
}
// 5fc620
//---------------------------------------------------------------------------

void TEffects::StopEffect(int slot)
{
  if ( slot >= NBR_EFFECT_SLOTS )
    return;
  for ( int i = 0; i < 2; i++ ) {
    EffectSlot *ptr = &slots[slot][i];

    if ( ptr->voice && ptr->voice->state == VS_PLAYING && ptr->voice->id == ptr->id )
      ptr->voice->Stop();
    ptr->voice = NULL;
  }
}
// 5fc768
//---------------------------------------------------------------------------

void TEffects::StartSound(TItemSound *item)
{
  TSample *sample;
  TVoice *voice;
  TPlayParams params;

  if ( item->sound < 0 || item->sound >= NBR_SOUNDS )
    return;
  sample = sounds[item->sound] ? sounds[item->sound] : LoadSound(item->sound);
  if ( !sample )
    return;
  voice = FreeEffectVoice();
  if ( !voice ) {
    item->voice = NULL;
    item->id = 0;
    return;
  }
  voice->id = ++effect_id;
  params.frequency = sample->frequency;
  params.volume = EffectVolume;
  params.loop = item->loop;
  params.sample = sample;
  voice->Play(&params);
  item->voice = voice;
  item->id = voice->id;
}
// 5fc4a0
//---------------------------------------------------------------------------

void TEffects::StopSound(TItemSound *item)
{
  TVoice *voice = item->voice;

  if ( voice && voice->state == VS_PLAYING && voice->id == item->id && !item->keep ) {
    voice->Stop();
    item->voice = NULL;
  }
}
// 5fc73c
//---------------------------------------------------------------------------

// Effects that were chosen for the outputs. When there is none for switching an
// output off, a looping sound is stopped.

void TEffects::TriacEffect(Word on, Word off)
{
  for ( int i = 0; on || off; i++, on >>= 1, off >>= 1 ) {
    if ( on & 1 ) {
      if ( TriacEffects[i][0] > 0 && EffectEnabled(EffectsEnabled, 4) )
        StartEffect((char)(TriacEffects[i][0] - 1), TRIAC_SLOT + i);
    } else if ( off & 1 ) {
      if ( TriacEffects[i][1] > 0 ) {
        StopEffect(TRIAC_SLOT + i);
        if ( EffectEnabled(EffectsEnabled, 4) )
          StartEffect((char)(TriacEffects[i][1] - 1), TRIAC_SLOT + i);
      } else if ( TriacEffects[i][0] > 0 ) {
        const EffectEntry *entry = &EffectList[TriacEffects[i][0] - 1];

        for ( int j = 0; j < entry->count; j++ )
          if ( SoundFiles[entry->sound[j]].loop ) {
            StopEffect(TRIAC_SLOT + i);
            break;
          }
      }
    }
  }
}
// 5fcbf0
//---------------------------------------------------------------------------

void TEffects::MeterEffect(Word on, Word off)
{
  for ( int i = 0; on || off; i++, on >>= 1, off >>= 1 ) {
    if ( on & 1 ) {
      if ( MeterEffects[i][0] > 0 && EffectEnabled(EffectsEnabled, 2) )
        StartEffect((char)(MeterEffects[i][0] - 1), METER_SLOT + i);
    } else if ( (off & 1) && MeterEffects[i][1] > 0 && EffectEnabled(EffectsEnabled, 2) )
      StartEffect((char)(MeterEffects[i][1] - 1), METER_SLOT + i);
  }
}
// 5fccf0
//---------------------------------------------------------------------------
