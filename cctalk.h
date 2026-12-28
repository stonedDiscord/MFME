//---------------------------------------------------------------------------
//	cctalk.h
//
//	Base of the devices on a ccTalk bus: messages, replies, encryption
//	Offsets and addresses in comments refer to MFME v20.1.
//---------------------------------------------------------------------------
#ifndef cctalkH
#define cctalkH

#include "typedefs.h"

#define CCTALK_BUFFER	0x100

class TSystem;
//---------------------------------------------------------------------------
// Settings that the devices share, in the order coin mech, hopper 1, hopper 2
// except where noted

struct cctalk_settings			// b93b2c
{
  Byte note_bnv[6];				// b93b2c
  Byte coin_bnv[6];				// b93b32
  Byte hopper_bnv[2][6];		// b93b38
  Byte note_des[8];				// b93b44
  Byte coin_des[8];				// b93b4c
  Byte hopper_des[2][8];		// b93b54
  int  trusted;					// b93b64	1 = coin mech, 2 = validator, 4 and 8 = hoppers
};

extern cctalk_settings ccTalkSettings;
extern int CoinMechSet;			// b93b74	country
extern int ValidatorSet;		// b93b78
extern int SerialHopperType[2];	// b93b7c	0 = none, 1 = SCH2, 2 = SCH3, 3 = SCH5
extern int CoinMechType;		// b93cd0	0 = none
extern int ValidatorType;		// b93cd4	0 = none, 1 = EBA-22, 2 = VEGA, 3 = NV11
//---------------------------------------------------------------------------
class des_cipher				// 80 bytes hex
{
public:
  unsigned int schedule[32];

  void set_key(const Byte *key);
  void crypt(Byte *block, int decrypt);
private:
  static void make_tables(void);
};
//---------------------------------------------------------------------------
// The last five events and the number of the newest one, 1 to ff

struct cctalk_events			// 0c bytes hex
{
  Byte count;					// 00
  Word event[5];				// 02

  cctalk_events() { clear(); }						// 41bfc0
  void clear(void);
  void add(Byte high, Byte low);
};
//---------------------------------------------------------------------------
class ccTalk					// 34c bytes hex
{
public:
  char          product_code[30];	// 004
  char          category[30];		// 022
  char          manufacturer[30];	// 040
  char          build_code[30];		// 05e
  char          software[30];		// 07c
  Byte          comms_revision[3];	// 09a
  char          name[30];			// 09d	only for the log
  Byte          variables[30];		// 0bb
  Byte          blocks[4][8];		// 0d9
  Byte          encryption[0x11];	// 0f9	reply to "request encryption support"
  Byte          unk10a[3];
  Byte          des_key[8];			// 10d
  Byte          old_des_key[8];		// 115
  int           serial_number;		// 120
  int           rx_count;			// 124
  Byte          unk128;
  Byte          tx_pos;				// 129
  Byte          address;			// 12a
  Byte          default_address;	// 12b
  Byte          rx[CCTALK_BUFFER];	// 12c	to, length, from, command, data, checksum
  Byte          tx[30];				// 22c
  Byte          data[30];			// 24a	for the reply
  Byte          challenge[3];		// 268
  int           remaining;			// 26c	bytes to the end of the message
  int           rx_time;			// 270
  int           reply_delay;		// 274
  int           timer;				// 278
  Byte          bnv_key[6];			// 27c
  Byte          tx_count;			// 282
  Byte          checksum;			// 283
  cctalk_events events;				// 284
  bool          enabled;			// 290
  bool          encrypted;			// 291
  bool          unk292;
  bool          absent;				// 293
  bool          in_reset;			// 294
  des_cipher    des;				// 298
  bool          use_des;			// 318
  int           trusted;			// 31c	the keys can be read
  bool          has_encryption;		// 320
  Byte          master_inhibit;		// 321	0 = everything is inhibited
  Word          inhibit;			// 322	one bit for each coin or note, 1 = accepted
  Byte          event_high;			// 324
  Byte          event_low;			// 325
  bool          event_pending;		// 326
  int           type;				// 328
  ccTalk       *next;				// 32c
  int           index;				// 330
  int           mask;				// 334
  int           bus;				// 338
  Byte          rx_timeouts;		// 33c
  Byte          rx_overruns;		// 33d
  Byte          rx_errors;			// 33e
  TSystem      *system;				// 340
  unsigned int  busy;				// 344	1 = reply, 2 = timer, 4 = second timer
  Word          shown_inhibit;		// 348	8000 = nothing is accepted
  bool          inhibit_changed;	// 34a
  bool          reply_ready;		// 34b

  ccTalk(Byte Aaddress);
  ~ccTalk();

  virtual void Message(void);						// 00
  virtual void Tick(int cycles) {}					// 04	41a858
  virtual void DeviceReset(void) {}					// 08	41a7e8
  virtual void Update(int cycles);					// 0c
  virtual void LoadKeys(void) {}					// 10	41c148

  void Reset(void);
  void ClearKeys(void);

// The bus
  static void Receive(Byte ch, int now, int Abus);
  static void UpdateAll(int cycles);
  static bool Transmit(Byte &ch);
  static void SetClock(int clock);
  static void SetReset(bool state);
  static void ResetAddresses(void);

  static ccTalk      *devices;			// a4ccb8
  static unsigned int busy_devices;		// a4ccbc	one bit for each device
  static unsigned int event_devices;	// a4ccc0
  static unsigned int ready_devices;	// a4ccc4
  static int          active_bus;		// a4ccc8
  static int          nbr_devices;		// a4cccc
  static int          byte_timeout;		// a4ccd0	cycles in 50ms

protected:
  void set_busy(int what);
  void clear_busy(int what);
  void receive(Byte ch, int now);
  void decode(void);
  void Reply(Byte header, const char *str);
  void Reply(Byte header, int size, const void *ptr = NULL, bool crypt = true);
  void ReplyEvents(void);
  void ReplyEncryptedEvents(void);
  void send_event(void);
  void encrypt_reply(Byte size);
  Byte next_byte(void);
  Word crc(const Byte *ptr, int size, bool skip);
  void bnv_encrypt(Byte *ptr, int size);
  void bnv_decrypt(Byte *ptr, int size);
  void log_data(const Byte *ptr, int size);
  void inhibits_changed(void);
};
//---------------------------------------------------------------------------
#endif
