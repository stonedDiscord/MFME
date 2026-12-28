//---------------------------------------------------------------------------
#ifndef xaudioH
#define xaudioH
//---------------------------------------------------------------------------
//	The part of XAudio2 2.9 that is used here. The compiler's own headers are
//	too old for it.

struct IXAudio2;
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAudioFormat {		// WAVEFORMATEX
  unsigned short tag;		// 00	1 = PCM
  unsigned short channels;		// 02
  unsigned int rate;		// 04
  unsigned int byte_rate;		// 08
  unsigned short block_align;		// 0c
  unsigned short bits;		// 0e
  unsigned short extra;		// 10
};

struct XAudioBuffer {		// XAUDIO2_BUFFER
  unsigned int flags;		// 00
  unsigned int bytes;		// 04
  const unsigned char *data;		// 08
  unsigned int play_begin;		// 0c	in samples
  unsigned int play_length;		// 10
  unsigned int loop_begin;		// 14
  unsigned int loop_length;		// 18
  unsigned int loop_count;		// 1c
  void *context;		// 20
};

struct XAudioVoiceDetails {		// XAUDIO2_VOICE_DETAILS
  unsigned int creation_flags;		// 00
  unsigned int active_flags;		// 04
  unsigned int channels;		// 08
  unsigned int rate;		// 0c
};
#pragma pack(pop)

#define XAUDIO2_END_OF_STREAM	0x40
#define XAUDIO2_MAX_RATIO	2.0f
#define XAUDIO2_GAME_EFFECTS	6
#define XAUDIO2_ALL_PROCESSORS	1

// Called from the thread of XAudio2

struct IXAudio2VoiceCallback {
  virtual void __stdcall OnPassStart(unsigned int bytes) = 0;
  virtual void __stdcall OnPassEnd(void) = 0;
  virtual void __stdcall OnStreamEnd(void) = 0;
  virtual void __stdcall OnBufferStart(void *context) = 0;
  virtual void __stdcall OnBufferEnd(void *context) = 0;
  virtual void __stdcall OnLoopEnd(void *context) = 0;
  virtual void __stdcall OnError(void *context, long error) = 0;
};

struct IXAudio2Voice {
  virtual void __stdcall GetVoiceDetails(XAudioVoiceDetails *details) = 0;	// 00
  virtual long __stdcall SetOutputVoices(const void *list) = 0;		// 04
  virtual long __stdcall SetEffectChain(const void *chain) = 0;		// 08
  virtual long __stdcall EnableEffect(unsigned int index, unsigned int set) = 0;	// 0c
  virtual long __stdcall DisableEffect(unsigned int index, unsigned int set) = 0;	// 10
  virtual void __stdcall GetEffectState(unsigned int index, int *enabled) = 0;	// 14
  virtual long __stdcall SetEffectParameters(unsigned int index, const void *data,
                unsigned int size, unsigned int set) = 0;		// 18
  virtual long __stdcall GetEffectParameters(unsigned int index, void *data,
                unsigned int size) = 0;		// 1c
  virtual long __stdcall SetFilterParameters(const void *data, unsigned int set) = 0;	// 20
  virtual void __stdcall GetFilterParameters(void *data) = 0;		// 24
  virtual long __stdcall SetOutputFilterParameters(IXAudio2Voice *output,
                const void *data, unsigned int set) = 0;		// 28
  virtual void __stdcall GetOutputFilterParameters(IXAudio2Voice *output, void *data) = 0;	// 2c
  virtual long __stdcall SetVolume(float volume, unsigned int set) = 0;	// 30
  virtual void __stdcall GetVolume(float *volume) = 0;		// 34
  virtual long __stdcall SetChannelVolumes(unsigned int channels, const float *volumes,
                unsigned int set) = 0;		// 38
  virtual void __stdcall GetChannelVolumes(unsigned int channels, float *volumes) = 0;	// 3c
  virtual long __stdcall SetOutputMatrix(IXAudio2Voice *output, unsigned int inputs,
                unsigned int outputs, const float *matrix, unsigned int set) = 0;	// 40
  virtual void __stdcall GetOutputMatrix(IXAudio2Voice *output, unsigned int inputs,
                unsigned int outputs, float *matrix) = 0;		// 44
  virtual void __stdcall DestroyVoice(void) = 0;		// 48
};

struct IXAudio2SourceVoice : public IXAudio2Voice {
  virtual long __stdcall Start(unsigned int flags, unsigned int set) = 0;	// 4c
  virtual long __stdcall Stop(unsigned int flags, unsigned int set) = 0;	// 50
  virtual long __stdcall SubmitSourceBuffer(const XAudioBuffer *buffer,
                const void *wma) = 0;		// 54
  virtual long __stdcall FlushSourceBuffers(void) = 0;		// 58
  virtual long __stdcall Discontinuity(void) = 0;		// 5c
  virtual long __stdcall ExitLoop(unsigned int set) = 0;		// 60
  virtual void __stdcall GetState(void *state, unsigned int flags) = 0;	// 64
  virtual long __stdcall SetFrequencyRatio(float ratio, unsigned int set) = 0;	// 68
  virtual void __stdcall GetFrequencyRatio(float *ratio) = 0;		// 6c
  virtual long __stdcall SetSourceSampleRate(unsigned int rate) = 0;	// 70
};

struct IXAudio2 {
  virtual long __stdcall QueryInterface(const void *id, void **object) = 0;	// 00
  virtual unsigned long __stdcall AddRef(void) = 0;		// 04
  virtual unsigned long __stdcall Release(void) = 0;		// 08
  virtual long __stdcall RegisterForCallbacks(void *callback) = 0;	// 0c
  virtual void __stdcall UnregisterForCallbacks(void *callback) = 0;	// 10
  virtual long __stdcall CreateSourceVoice(IXAudio2SourceVoice **voice,
                const XAudioFormat *format, unsigned int flags, float max_ratio,
                IXAudio2VoiceCallback *callback, const void *send_list,
                const void *effects) = 0;		// 14
  virtual long __stdcall CreateSubmixVoice(IXAudio2Voice **voice, unsigned int channels,
                unsigned int rate, unsigned int flags, unsigned int stage,
                const void *send_list, const void *effects) = 0;		// 18
  virtual long __stdcall CreateMasteringVoice(IXAudio2Voice **voice, unsigned int channels,
                unsigned int rate, unsigned int flags, const wchar_t *device,
                const void *effects, int category) = 0;		// 1c
  virtual long __stdcall StartEngine(void) = 0;		// 20
  virtual void __stdcall StopEngine(void) = 0;		// 24
};
//---------------------------------------------------------------------------
#endif
