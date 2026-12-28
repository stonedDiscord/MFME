//---------------------------------------------------------------------------
#ifndef effectsH
#define effectsH
//---------------------------------------------------------------------------
//	Sound engine of v20.1: phrases from the sound ROMs, sound effects and the
//	streams of the emulated sound chips.

#include <vcl.h>
#include "typedefs.h"
#include "xaudio.h"

#define NBR_SAMPLES	400
#define NBR_SOUNDS	55		// files with sound effects
#define NBR_EFFECTS	57
#define NBR_EFFECT_SLOTS	45
#define NBR_VOICES	16
#define NBR_STREAMS	2
#define NBR_PREVIEWS	2
#define NBR_CHANNELS	8
#define CHUNK_BYTES	100
#define TAIL_SAMPLES	100

class TEffects;

typedef void __fastcall (__closure *TEffectDone)(int tag);

// Sound data, always 16 bit mono

struct TSample {
  int unk00;		// 00
  int size;		// 04	in bytes
  Byte *data;		// 08
  int unk0c[6];		// 0c
  int frequency;		// 24
  TMemoryStream *stream;		// 28
  int nbr;		// 2c
  Byte encoding;		// 30
  int clock;		// 34
  Byte divider;		// 38	0 = frequency is used instead of the clock

  TSample(void);
  ~TSample(void);
};

struct TPlayParams {
  int channel;		// 00
  int frequency;		// 04
  int left;		// 08	0 .. 0xff
  int right;		// 0c
  int volume;		// 10	0 .. 0xff
  bool loop;		// 14
  int start;		// 18	first sample that is played
  int cut_end;		// 1c	bytes left out at the end
  int loop_start;		// 20	in samples
  int loop_cut;		// 24	samples left out at the end of the loop
  int number;		// 28
  TSample *sample;		// 2c
  TSample *loop_sample;		// 30	NULL = same as sample

  TPlayParams(void) { Clear(); }
  void Clear(void);
  void Play(void);
};

enum Voice_states {
  VS_IDLE,
  VS_STREAM,
  VS_UNUSED,
  VS_PLAYING,
  VS_STOPPING,
  VS_TAIL
};

struct TVoice;

struct TVoiceCallback : public IXAudio2VoiceCallback {
  TVoice *voice;		// 04
  TEffects *effects;		// 08
  XAudioBuffer *buffer;		// 0c

  void __stdcall OnPassStart(unsigned int bytes);
  void __stdcall OnPassEnd(void);
  void __stdcall OnStreamEnd(void);
  void __stdcall OnBufferStart(void *context);
  void __stdcall OnBufferEnd(void *context);
  void __stdcall OnLoopEnd(void *context);
  void __stdcall OnError(void *context, long error);
};

struct TVoice {
  volatile char state;		// 00	Voice_states
  bool finished;		// 01
  bool loop;		// 02
  bool playing;		// 03
  int nbr;		// 04
  int id;		// 08	number of the effect it plays
  int rate;		// 0c
  int frequency;		// 10
  int left;		// 14
  int right;		// 18
  int position;		// 1c	in bytes
  unsigned int size;		// 20
  unsigned int chunk;		// 24
  int loop_start;		// 28
  int loop_cut;		// 2c
  TSample *loop_sample;		// 30
  short last;		// 34
  short tail[TAIL_SAMPLES];		// 36	fades to 0 after the sound
  bool looped;		// fe
  bool log;		// ff
  int tag;		// 100
  volatile bool ended;		// 104
  bool notify;		// 105
  XAudioBuffer buffer;		// 106
  XAudioBuffer tail_buffer;		// 12a
  XAudioBuffer stream_buffer;		// 14e
  int channel;		// 174	0xff = none
  IXAudio2SourceVoice *source;		// 178
  TVoiceCallback *callback;		// 17c
  TEffectDone done;		// 180

  TVoice(TEffects *effects, int nbr, int rate, IXAudio2 *engine);
  ~TVoice(void);
  void CloseStream(XAudioBuffer *silence);
  void Play(TPlayParams *params);
  void Stop(void);
  void StopAndWait(void);
  void SetBalance(int left, int right);
  void SetVolume(int volume);
  void SetLoop(bool state) { loop = state; }		// 5fbb78
  void SetFrequency(int frequency);
  void MakeTail(void);
  long Submit(XAudioBuffer *buffer);
};

// A sound that an item of the layout can switch on and off

struct TItemSound {
  int sound;		// 00	-1 = none
  bool loop;		// 04
  bool keep;		// 05	plays to the end
  TVoice *voice;		// 08
  int id;		// 0c
};

// One channel of the YMZ 280B

struct TYMZChannel {
  unsigned int address[4];		// 00	start, loop start, loop end, stop
  int pitch;		// 10
  int channel;		// 14
  int mask;		// 18
  int pan;		// 1c
  int tune;		// 20
  int frequency;		// 24
  Byte mode;		// 28
  Byte key_on;		// 29
  Byte level;		// 2a
  Byte left;		// 2b
  Byte right;		// 2c
  bool loop;		// 2d
};

struct TYMZState {
  int signal;
  int step;
};

struct TUPDState {
  short signal;
  signed char step;
};

class TEffects
{
public:
    struct EffectSlot {
      TVoice *voice;		// 00
      int id;		// 04
    };
    struct Range {
      unsigned int start, stop;		// addresses in the ROM
    };
    int  nbr_samples;		// 00
    int  unk04;		// 04
    Byte bank_mask;		// 08	1 when there is a second bank of phrases
    Byte irq_mask;		// 09
    Byte irq_enable;		// 0a
    Byte irq_status;		// 0b
    Byte channel_ended[NBR_CHANNELS];		// 0c
    Byte channel_busy;		// 14
    TStringList *devices;		// 18	first one is the default
    short signal;		// 1c	ADPCM decoder
    int  step;		// 20
    short signal2;		// 24	second ADPCM decoder
    int  step2;		// 28
    TVoice *voices[NBR_VOICES];		// 2c
    TVoice *effect_voices[NBR_VOICES];		// 6c
    TVoice *streams[NBR_STREAMS];		// ac
    TVoice *current[NBR_CHANNELS];		// b4
    TSample *samples[NBR_SAMPLES];		// d4
    TSample *sounds[NBR_SOUNDS];		// 714
    TVoice *previews[NBR_PREVIEWS];		// 7f0
    TEffectDone OnDone;		// 7f8
    TMemoryStream *rom;		// 800
    unsigned int rom_address;		// 804
    int  ymz_reg;		// 808
    Range ranges[NBR_SAMPLES];		// 80c
    int  unk148c;		// 148c
    int  key_enable;		// 1490
    int  sample_volume;		// 1494
    int  unk1498;		// 1498
    unsigned int rom_size;		// 149c
    TYMZChannel ymz[NBR_CHANNELS];		// 14a0
    EffectSlot slots[NBR_EFFECT_SLOTS][2];		// 1620
    bool muted;		// 18f0
    TPlayParams params;		// 18f4
    XAudioVoiceDetails details;		// 1928
    XAudioBuffer silence;		// 1938

    TEffects(void);
    ~TEffects(void);
    int  FindDevices(void);
    int  Open(int *device);
    void Close(void);
    void Reopen(int *device);
    int  GetSampleRate(void);

    void ResetADPCM(void);
    void ResetADPCM2(void);
    void ResetOKI(int decoder);
    short DecodeOKI(int code);
    short DecodeOKI2(int code);
    short DecodeIMA(int code);
    Byte EncodeIMA(short value);
    int  DecodeOKI(char decoder, Byte code, Byte volume);
    short DecodeUPD(Byte code, TUPDState *state);
    short DecodeYMZ(TYMZState *state, int code);
    void InitYMZ(void);
    unsigned int ReadBE(TStream *stream, unsigned int size);
    TMemoryStream *LoadWAV(char *filename, int *frequency);
    void SaveWAV(TSample *sample, int frequency, AnsiString filename);
    void EncodeWAV(char *filename);

    TSample *AddSample(TSample **list, int nbr, TMemoryStream *stream, Byte divider,
                       int clock, Byte encoding, int frequency);
    void LoadROM(TStringList *files);
    void LoadM6376(TStringList *files, int frequency);
    void LoadM6295(TStringList *files, int frequency);
    void LoadM6295Banks(TStringList *files);
    void LoadUPD(TStringList *files, int frequency);
    void LoadYMZ(TStringList *files);
    void AddRecording(unsigned int address, const Byte *ptr, int size, int unused,
                      int frequency);
    void DeleteSamples(void);
    void DeleteAll(void);
    void SetClock(int clock);

    TVoice *FreeVoice(void);
    TVoice *FreeEffectVoice(void);
    void Play(TPlayParams *params);
    void Finished(TVoice *voice);
    TSample *GetSample(int nbr, int kind);
    int  SampleLength(int sample);
    void PlaySample(int sample, int channel, bool loop, int frequency, int atten);
    void PlayOnce(int sample, int channel, int frequency);
    void PlayRecording(TSample *sample, int volume, bool loop);
    void StopSample(Byte channel);
    bool SamplePlaying(int channel);
    void SetSampleVolume(int volume);
    void ResetVolume(void);
    void UpdateVolume(void);
    void Mute(bool state);
    void SetDone(TEffectDone done);
    void StopAll(void);
    void Preview(int nbr, int kind, int frequency, int volume, bool loop);
    void StopPreview(int kind);
    void SetPreviewVolume(int kind, int volume);
    bool PreviewStopped(int kind);

    void ResetYMZ(void);
    void SelectYMZ(int reg);
    void WriteYMZ(Byte data);
    Byte StatusYMZ(void);
    Byte ReadYMZ(void);
    void StartYMZ(TYMZChannel *channel, int nbr);
    void StopYMZ(int channel);
    void PanYMZ(int channel, TVoice *voice, TYMZChannel *ptr);
    void DecodeROM(unsigned int start, unsigned int length, TMemoryStream *rom, int nbr,
                   int frequency, int mode);

    void LoadMPU5(const Byte *ptr, int size);
    void PlayMPU5(int address, int channel, Byte left, Byte right, Word frequency);
    void ResumeMPU5(int channel);
    void SetVolumeMPU5(int channel, Byte left, Byte right);
    void StopMPU5(int channel);
    void StopAllMPU5(void);
    Byte StatusMPU5(void);

    void PlayStream(int channel, short *ptr, int *read_index, unsigned int count);
    void CloseStreams(void);

    TSample *LoadSound(int sound);
    bool ReplaceSound(AnsiString filename, AnsiString path, AnsiString path2,
                      AnsiString path3, int sound);
    void ReplaceSounds(AnsiString path, AnsiString path2, AnsiString path3);
    void DeleteSounds(void);
    TSample *GetEffect(int effect);
    bool PlayEffect(char effect, int tag = 0, TEffectDone done = NULL);
    void StartEffect(char effect, int slot);
    void StopEffect(int slot);
    void StartSound(TItemSound *item);
    void StopSound(TItemSound *item);
    void TriacEffect(Word on, Word off);
    void MeterEffect(Word on, Word off);
};

// Files with the sound effects

struct SoundFile {
  const char *filename;		// 00
  const char *label;		// 04
  Byte loop;		// 08
  Byte keep;		// 09	plays to the end when the effect stops
  Byte unk0a[2];
};
extern const SoundFile SoundFiles[NBR_SOUNDS];		// ada2ec

// The effects that can be chosen, each has one or two sounds

struct EffectEntry {
  const char *name;		// 00
  int count;		// 04
  int sound[2];		// 08
};
extern const EffectEntry EffectList[NBR_EFFECTS];		// ada580

extern TEffects *Effects;		// a86b58
//---------------------------------------------------------------------------
#endif
