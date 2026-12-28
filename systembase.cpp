//---------------------------------------------------------------------------
//	systembase.cpp
//
//	Addresses in comments refer to MFME v20.1. V20TODO marks what still has to
//	be translated: helpers of machines that are not in this version yet, and
//	the functions of the main window they need.
//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <io.h>
#include "systembase.h"
#include "sec.h"
#include "interface.h"
#include "debug.h"
#include "diag.h"
#include "shared.h"
#include "alpha.h"
#include "BFMAlpha.h"
#include "BFMDotAlpha.h"
#include "lamp.h"
#include "led.h"
#include "meter.h"
#include "reels.h"
#include "triac.h"

__int64 TicksPerFrame;
__int64 TicksPerMs;
hopper_drive LampHoppers[0x270];
hopper_drive TriacHoppers[16];
hopper_drive MeterHoppers[16];
hopper_drive SECHoppers[32];
//---------------------------------------------------------------------------

static bool InitTimer(void)
{
  LARGE_INTEGER t;

  if ( !QueryPerformanceFrequency(&t) )
    return false;
  if ( t.QuadPart == 0 )
    return false;
  TicksPerFrame = t.QuadPart / 100;
  TicksPerMs = t.QuadPart / 1000;
  if ( !QueryPerformanceCounter(&t) )
    return false;
  return true;
}
// 6249e4
//---------------------------------------------------------------------------

__fastcall TSystem::TSystem(void *AOwner, AnsiString AGame, AnsiString AGamePath,
                            TStringList *AROMList, TStringList *AROMList2, TStringList *AROMList3)
  : TThread(true)
{
  Owner = AOwner;
  Game = AGame;
  CurrGamePath = AGamePath;
  ROMList = new TStringList;
  ROMList->Assign(AROMList);
  ROMList2 = NULL;
  if ( AROMList2 ) {
    ROMList2 = new TStringList;
    ROMList2->Assign(AROMList2);
  }
  ROMList3 = NULL;
  if ( AROMList3 ) {
    ROMList3 = new TStringList;
    ROMList3->Assign(AROMList3);
  }
  sound_updates = 0;
  video_updates = 0;
  lamp_updates = 0;
  led_updates = 0;
  reel_updates = 0;
  alpha_updates = 0;
  sample_updates = 0;
  unk84 = 0;
  coin_bank = -1;
  coin_total = 0;
  coin_release = 0;
  coin_state = 0;
  note_bank = -1;
  note_total = 0;
  note_release = 0;
  unkd4 = false;
  busy = false;
  no_save = false;
  process1 = NULL;
  process2 = NULL;
  has_debugger = false;
  has_debugger2 = 0;
  mouse_input = false;
  lamp_links = MainForm->LampLinks;
  led_links = MainForm->LedLinks;
  led_display = (LampLink *)MainForm->LedDisplay;
  digit_links = MainForm->DigitLinks;
  reel_links = MainForm->ReelLinks;
  draws = 0;
  frames = 0;
  pending = 0;
  rom_error = 0;
}
// 624a5c
//---------------------------------------------------------------------------

void TSystem::SetProcess(debugr *first, debugr *second)
{
  process = first;
  first->system = this;
  process1 = first;
  process2 = second;
  if ( second )
    second->system = this;
}
// 624d2c
//---------------------------------------------------------------------------

void __fastcall TSystem::Execute(void)
{
  load_roms();
  if ( rom_error )
    do_rom_error();
  load_ram();
  InitTimer();
  coin_time = 0;
  note_time = 0;
  hard_reset();
  InitReels(true);
  Run();
  if ( !no_save && !Game.IsEmpty() )
    saveram(0);
  delete ROMList;
  delete ROMList2;
  delete ROMList3;
}
// 624d4c
//---------------------------------------------------------------------------

void TSystem::Run(void)
{
  if ( HasTwoProcessors() )
    debugr::run_both(process1, process2);
  else
    process1->run();
}
// 624e60
//---------------------------------------------------------------------------

bool __fastcall TSystem::HasTwoProcessors(void)
{
  return false;
}
// 624e88
//---------------------------------------------------------------------------

void __fastcall TSystem::saveram(int)
{
}
// 624e8c
//---------------------------------------------------------------------------

void TSystem::SetGame(AnsiString AGame)
{
  Game = AGame;
}
// 624e90
//---------------------------------------------------------------------------

// Save the RAM of a game, as the first unused Snapshot file when asked to

void TSystem::saveram(int snapshot, Byte *ptr, int size, Byte *ptr2, int size2, AnsiString ext)
{
  AnsiString filename;
  TMemoryStream *stream;
  int i;

  if ( snapshot ) {
    i = 0;
    do {
      i++;
      filename = CurrGamePath + "Snapshot" + IntToStr(i) + "." + ext;
    } while ( FileExists(filename) );
  } else {
    if ( Game.SubString(1, 4).LowerCase() == "http" )
      filename = Game;
    else
      filename = CurrGamePath + Game;
    filename = filename.SubString(1, filename.LastDelimiter(".")).LowerCase() + ext;
  }
  if ( filename.SubString(1, 4).LowerCase() != "http" )
    chmod(filename.c_str(), S_IWRITE);

  stream = new TMemoryStream;
  stream->Write(ptr, size);
  if ( ptr2 )
    stream->Write(ptr2, size2);
  if ( filename.SubString(1, 4).LowerCase() == "http" )
    MainForm->Upload(filename, stream);
  else
    stream->SaveToFile(filename);
  delete stream;
}
// 624efc
//---------------------------------------------------------------------------

// Load a list of ROM files, one after the other. When at_top is set they are
// loaded last file first, so that together they end at 0xffff. Returns the
// number of bytes read.

int TSystem::LoadROMs(TStrings *list, Byte *ptr, bool at_top, unsigned int size,
                      unsigned int limit, unsigned int mirror)
{
  TStream *file[20];
  unsigned int count = list->Count;
  unsigned int length = 0;
  unsigned int address = 0;
  unsigned int i;
  int index = 0;
  int direction = 1;
  int total = 0;
  bool limited = false;
  bool too_long = false;

  for ( i = 0; i < count; i++ ) {
    file[i] = OpenROM(list->Strings[i]);
    if ( file[i] )
      length += file[i]->Size;
  }
  if ( limit && size < length )
    limited = true;
  if ( at_top && count ) {
    if ( (int)length < 0x10000 )
      address = 0x10000 - length;
    index = count - 1;
    direction = -1;
  }

  for ( i = 0; i < count && address < size; i++ ) {
    if ( file[index] && file[index]->Size ) {
      length = file[index]->Size;
      if ( limited )
        length = limit;
      if ( address + length > size ) {
        too_long = true;
        length = size - address;
        if ( (int)length < 0 )
          length = 0;
      }
      file[index]->Read(ptr + address, length);
      if ( length < mirror ) {
        memcpy(ptr + address + length, ptr + address, length);
        address += length;
      }
      address += length;
    }
    delete file[index];
    index += direction;
    total += length;
  }
  if ( i < count )
    rom_error = 1;
  if ( too_long )
    rom_error = 2;
  return total;
}
// 6253d8
//---------------------------------------------------------------------------

// Loads a whole file, returns its size

int LoadBytes(AnsiString filename, Byte *ptr)
{
  TMemoryStream *stream = new TMemoryStream;
  int length = 0;

  LoadFile(filename, stream);
  if ( stream->Size ) {
    length = stream->Size;
    stream->Read(ptr, length);
  }
  delete stream;
  return length;
}
// 6255e8
//---------------------------------------------------------------------------

// Load ROMs in pairs of even and odd bytes, size is the length of each one or 0
// to use that of the file. A single ROM is not split. Returns the bytes read.

int LoadPairs(TStrings *list, Byte *ptr, unsigned int size, bool swap,
              int offset, int first, int count)
{
  TMemoryStream *stream = new TMemoryStream;
  Byte  data;
  Byte *dest;
  int   i, j, length = 0;
  int   total = 0;

  if ( !count )
    count = list->Count;
  for ( i = 0; i < count; i++ ) {
    LoadFile(list->Strings[first + i], stream);
    if ( stream->Size ) {
      length = stream->Size;
      if ( size == 0 )
        size = length;
      if ( list->Count < 2 )
        stream->Read(ptr + offset, length);
      else {
        dest = ptr + size * 2 * ( i / 2 ) + offset + ( ( i ^ (int)swap ) & 1 );
        for ( j = 0; j < length; j++, dest += 2 ) {
          stream->Read(&data, 1);
          *dest = data;
        }
      }
    }
    total += length;
  }
  delete stream;
  return total;
}
// 6256ac
//---------------------------------------------------------------------------

// Load the RAM saved the last time the game was played

void TSystem::LoadRAM(AnsiString ext, Byte *ptr, int size, Byte *ptr2, int size2, bool clear)
{
  TMemoryStream *stream = new TMemoryStream;
  AnsiString filename;
  int length;

  filename = CurrGamePath + Game.SubString(1, Game.LastDelimiter(".")).LowerCase() + ext;
  LoadFile(filename, stream);
  length = stream->Size;
  if ( length ) {
    if ( size < length ) {
      stream->Position = length - size;
      size = length - size;				// as in v20.1, size would be expected
    } else if ( size > length )
      size = length;
    stream->Read(ptr, size);
    if ( ptr2 )
      stream->Read(ptr2, size2);
  } else if ( clear ) {
    memset(ptr, 0, size);
    if ( ptr2 )
      memset(ptr2, 0, size2);
  }
  delete stream;
}
// 6259cc
//---------------------------------------------------------------------------

// Have the main thread call Dispatch

void TSystem::Post(System_updates update)
{
  SendMessage(MainForm->Handle, WM_SYSTEM, update, 0);
}
//---------------------------------------------------------------------------

void TSystem::do_autolamp(void)
{
  Post(SU_AUTOLAMP);
}
// 625c30
//---------------------------------------------------------------------------

void TSystem::do_meter(void)
{
  Post(SU_METER);
}
// 625c4c
//---------------------------------------------------------------------------

void TSystem::do_triac(void)
{
  Post(SU_TRIAC);
}
// 625c68
//---------------------------------------------------------------------------

void TSystem::do_rom_error(void)
{
  Post(SU_ROM_ERROR);
}
// 625c84
//---------------------------------------------------------------------------

void TSystem::do_debug(TDebugForm *form)
{
  if ( form == MainForm->DebugForm1 )
    Post(SU_DEBUG);
  else if ( form == MainForm->DebugForm2 )
    Post(SU_DEBUG2);
}
// 625ca0
//---------------------------------------------------------------------------

void TSystem::do_display(void)
{
  alpha_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_DISPLAY);
  }
}
// 625cf0
//---------------------------------------------------------------------------

void TSystem::do_led_display(void)
{
  led_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_LED);
  }
}
// 625d20
//---------------------------------------------------------------------------

void TSystem::do_reel(void)
{
  reel_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_REEL);
  }
}
// 625d50
//---------------------------------------------------------------------------

void TSystem::do_lamp(void)
{
  lamp_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_LAMP);
  }
}
// 625d80
//---------------------------------------------------------------------------

void TSystem::do_matrix(void)
{
  led_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_MATRIX);
  }
}
// 625db0
//---------------------------------------------------------------------------

void TSystem::do_matrix2(void)
{
  led_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_MATRIX2);
  }
}
// 625de0
//---------------------------------------------------------------------------

void TSystem::do_video2(void)
{
  video_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_VIDEO2);
  }
}
// 625e10
//---------------------------------------------------------------------------

void TSystem::do_video3(void)
{
  video_updates++;
  if ( DesignMode ) {
    pending++;
    Post(SU_VIDEO3);
  }
}
// 625e3c
//---------------------------------------------------------------------------

void TSystem::do_sec(void)
{
  Post(SU_SEC);
}
// 625e68
//---------------------------------------------------------------------------

void TSystem::do_status(void)
{
  Post(SU_STATUS);
}
// 625e84
//---------------------------------------------------------------------------

void TSystem::do_pak(void)
{
  Post(SU_PAK);
}
// 625ea0
//---------------------------------------------------------------------------

void TSystem::do_unused13(void)
{
  Post(SU_UNUSED13);
}
// 625ebc
//---------------------------------------------------------------------------

void TSystem::do_samples(void)
{
  Post(SU_SAMPLES);
}
// 625ed8
//---------------------------------------------------------------------------

// Show the changes made to one or more displays. only is the number of the
// display to update, 0xff = all.

void TSystem::UpdateDisplays(alpha *alpha_ptr, int nbr, int only)
{
  LampLink *link;
  alpha::change *ptr;
  int i;

  for ( i = 0; i < nbr; i++, alpha_ptr++ )
    while ( alpha_ptr->queue_out != alpha_ptr->queue_in ) {
      ptr = &alpha_ptr->queue[alpha_ptr->queue_out];
      for ( link = MainForm->AlphaLinks; link; link = link->next )
        if ( ( link->index == i && only == 0xff ) || only == link->index )
          if ( link->lamp->Type != 0x0c && link->lamp->Type != 0x1a ) {
            if ( ptr->intensity_changed )
              link->lamp->SetIntensity(ptr->intensity);
            if ( ptr->text_changed )
              link->lamp->SetText(&ptr->text);
          }
      if ( ++alpha_ptr->queue_out >= ALPHA_QUEUE )
        alpha_ptr->queue_out = 0;
      draws++;
    }
}
// 625fd4
//---------------------------------------------------------------------------

// The same for a BFM display, whose components have types of their own

void TSystem::UpdateDisplays(BFMalpha *alpha_ptr, int nbr)
{
  LampLink *link;
  alpha::change *ptr;

  while ( alpha_ptr->queue_out != alpha_ptr->queue_in ) {
    ptr = &alpha_ptr->queue[alpha_ptr->queue_out];
    for ( link = MainForm->AlphaLinks; link; link = link->next )
      if ( link->index == nbr )
        switch ( link->lamp->Type ) {
          case 0x07:
          case 0x0c:
          case 0x16:
          case 0x19:
            if ( ptr->text_changed )
              link->lamp->SetText(&ptr->text);
            if ( ptr->intensity_changed )
              link->lamp->SetIntensity(ptr->intensity);
            break;
        }
    if ( ++alpha_ptr->queue_out >= ALPHA_QUEUE )
      alpha_ptr->queue_out = 0;
    draws++;
  }
}
// 6260ec
//---------------------------------------------------------------------------

void TSystem::UpdateDotAlphas(BFMDotAlpha *alpha_ptr, int nbr)
{
  LampLink *link;
  BFMDotAlpha::change *ptr;

  while ( alpha_ptr->queue_out != alpha_ptr->queue_in ) {
    ptr = &alpha_ptr->queue[alpha_ptr->queue_out++];
    if ( alpha_ptr->queue_out >= DOTALPHA_QUEUE )
      alpha_ptr->queue_out = 0;
    for ( link = MainForm->AlphaLinks; link; link = link->next )
      if ( link->index == nbr && (link->lamp->Type == 0x13 || link->lamp->Type == 0x1a) ) {
        if ( ptr->text_changed )
          link->lamp->SetDots(&ptr->text, 0, sizeof(dot_text) - 1);
        if ( ptr->intensity_changed )
          link->lamp->SetIntensity(ptr->intensity);
      }
    draws++;
  }
}
// 6261bc
//---------------------------------------------------------------------------

// Shows a picture on the dot matrix displays of one type

void TSystem::UpdateMatrixs(Byte type, const Byte *data, int size)
{
  LampLink *link;

  for ( link = MainForm->AlphaLinks; link; link = link->next )
    if ( link->lamp->Type == type ) {
      link->lamp->SetFrame(data, size);
      draws++;
    }
}
// 62660c
//---------------------------------------------------------------------------

// The same for the LED matrix displays, which have one brightness for each chip

void TSystem::UpdateLedMatrixs(Byte type, const Byte *data, const Byte *brightness)
{
  LampLink *link;

  for ( link = MainForm->AlphaLinks; link; link = link->next )
    if ( link->lamp->Type == type ) {
      link->lamp->SetLevels(data, brightness);
      draws++;
    }
}
// 626664
//---------------------------------------------------------------------------

// Shows the picture of the Ace video board

void TSystem::UpdateScreens(Gr32::TBitmap32 *screen)
{
  LampLink *link;

  for ( link = MainForm->ScreenLinks; link; link = link->next )
    link->lamp->SetScreen(screen);
  draws++;
}
// 625f1c
//---------------------------------------------------------------------------

// Shows the picture of the Maygay M1 video board

void TSystem::UpdateVideos(const Word *reg, Word *ram, bool blink)
{
  LampLink *link;

  for ( link = MainForm->VideoLinks; link; link = link->next )
    link->lamp->SetVideo(reg, ram, blink);
  draws++;
}
// 625f90
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateDebug(void)
{
  MainForm->DebugForm1->Debug_Display();
}
// 62656c
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateDebug2(void)
{
  MainForm->DebugForm2->Debug_Display();
}
// 626580
//---------------------------------------------------------------------------

void TSystem::UpdateReels(reels *reel_ptr)
{
  LampLink *link;
  reels::change *ptr;
  int i = reel_ptr->queue_out;

  if ( i == reel_ptr->queue_in )
    return;
  while ( i != reel_ptr->queue_in ) {
    ptr = &reel_ptr->queue[i];
    if ( ++i >= REEL_QUEUE )
      i = 0;
    for ( link = reel_links[ptr->nbr]; link; link = link->next )
      if ( ptr->is_bounce )
        link->lamp->SetBounce(ptr->bounce);
      else
        link->lamp->SetPosition(ptr->pos);
    draws++;
  }
  reel_ptr->queue_out = i;
}
// 6266e0
//---------------------------------------------------------------------------

// Draw everything that has changed. Returns the number of components drawn.

// Count the pulses of a SEC meter

void TSystem::UpdateSEC(SEC *sec)
{
  // V20TODO SECForm->Update(sec->meter), 61018c
  CountIn(TotalInSECMult[sec->meter & 0x1f] * sec->value);
  CountOut(TotalOutSECMult[sec->meter & 0x1f] * sec->value);
  sec->updated = false;
}
// 626bf8
//---------------------------------------------------------------------------

void TSystem::UpdateStatus(Byte status)
{
  MainForm->UpdateStatus(status);
}
// 625efc
//---------------------------------------------------------------------------

// Pass a character of a serial port on to a program or a device outside

void TSystem::SendExternal(Byte, Byte, Word)
{
  sample_updates++;
  // V20TODO MainForm function at 50ed54
}
// 627d60
//---------------------------------------------------------------------------

void TSystem::SendExternal2(Byte, Byte, Word)
{
  sample_updates++;
  // V20TODO MainForm function at 50ee4c
}
// 627d84
//---------------------------------------------------------------------------

void TSystem::SendExternal3(Byte, Byte, Byte, Word)
{
  sample_updates++;
  // V20TODO MainForm function at 50edcc
}
// 627da8
//---------------------------------------------------------------------------

int TSystem::UpdateLayout(TCanvasPanel *panel)
{
  panel->Canvas->Lock();
  draws = 0;
  frames++;
  UpdateReel();
  UpdateLamp();
  UpdateDisplay();
  UpdateVideo();
  UpdateLedDisplay();
  UpdateMatrix();
  UpdateMatrix2();
  UpdateVideo2();
  UpdateVideo3();
  draws += MainForm->UpdateLayout();
  panel->Canvas->Unlock();
  Fruit->pending += draws;
  return draws;
}
// 62678c
//---------------------------------------------------------------------------

void TSystem::UpdateLamps(lamps *lamp_ptr)
{
  LampLink *link;
  lamps::change *ptr;
  int i = lamp_ptr->queue_out;

  if ( i == lamp_ptr->queue_in )
    return;
  while ( i != lamp_ptr->queue_in ) {
    ptr = &lamp_ptr->queue[i];
    for ( link = lamp_links[ptr->nbr]; link; link = link->next )
      link->lamp->SetState(link->index, ptr->on, ptr->brightness);
    if ( ++i >= LAMP_QUEUE )
      i = 0;
    draws++;
  }
  lamp_ptr->queue_out = i;
}
// 626828
//---------------------------------------------------------------------------

// Switch the meter sense input. Bits 8-14 of MeterSense give its number.

void TSystem::MeterSensed(meters *meter_ptr)
{
  bool on = meter_ptr->meter_on && MeterSense != -1 && (meter_ptr->state & MeterMask);

  MainForm->SetInput((MeterSense & 0xff00) >> 8 & 0x7f, on, -1, false);
}
// 6268c0
//---------------------------------------------------------------------------

// Add the coins counted by the meters

void TSystem::UpdateMeters(meters *meter_ptr)
{
  Word mask = 1;
  int i;

  if ( !meter_ptr->pulsed )
    return;
  for ( i = 0; i < 16; i++, mask <<= 1 )
    if ( meter_ptr->pulsed & mask ) {
      CountIn(TotalInMeterMult[i]);
      CountOut(TotalOutMeterMult[i]);
      meter_ptr->pulsed &= ~mask;
    }
}
// 626920
//---------------------------------------------------------------------------

void TSystem::UpdateTriacs(triacs *triac_ptr)
{
  Word mask = 1;
  int i;

  for ( i = 0; i < 16; i++, mask <<= 1 )
    if ( triac_ptr->on & mask ) {
      if ( triac_ptr->value & mask ) {
        if ( TriacSense != -1 && (triac_ptr->value & mask & TriacMask) )
          MainForm->SetInput((TriacSense & 0xff00) >> 8 & 0x7f, false, -1, false);
        CountIn(TotalInTriacMult[i]);
        CountOut(TotalOutTriacMult[i]);
      } else if ( TriacSense != -1 && (triac_ptr->value & mask & TriacMask) )
        MainForm->SetInput((TriacSense & 0xff00) >> 8 & 0x7f, true, -1, false);
    }
}
// 6269b0
//---------------------------------------------------------------------------

void TSystem::UpdateLedDisplays(led *led_ptr)
{
  LampLink *link;
  led::change *ptr;
  Word segments;

  while ( led_ptr->queue_out != led_ptr->queue_in ) {
    ptr = &led_ptr->queue[led_ptr->queue_out];
    if ( ptr->is_digit ) {
      for ( link = digit_links[ptr->digit]; link; link = link->next )
        link->lamp->SetSegments(link->index, ptr->segments, ptr->levels, 0);
      link = led_display;
      if ( link ) {
        segments = led_ptr->digits[ptr->digit];
        for ( ; link; link = link->next )
          link->lamp->SetState(ptr->digit, (Byte)((Byte)segments * 2 | segments >> 7), 0xff);
      }
    }
    if ( ptr->is_led )
      for ( link = led_links[ptr->led->nbr]; link; link = link->next )
        if ( ptr->led->on )
          link->lamp->SetState(link->index, 1, ptr->led->brightness);
        else
          link->lamp->SetState(link->index, 0, 0xff);
    if ( ++led_ptr->queue_out >= LED_QUEUE )
      led_ptr->queue_out = 0;
    draws++;
  }
}
// 626aa8
//---------------------------------------------------------------------------

// Remember where the reels are, for InitReels

void TSystem::SaveReelPositions(void)
{
  int i;

  for ( i = 0; i < 10; i++ )
    if ( reel_links[i] ) {
      ReelPositions[i] = GetReelPosition(i);
      ReelTags[i] = reel_links[i]->lamp->Tag2;
    } else
      ReelPositions[i] = -1;
}
// 626ca4
//---------------------------------------------------------------------------

// Set up the reels from the components of the layout

void TSystem::SetReels(reels *reel_ptr, int nbr, int offset, int)
{
  static const Byte optos_default[12][2] = {
    { 6, 8 }, { 4, 6 }, { 1, 4 }, { 0, 4 }, { 6, 10 }, { 0, 2 },
    { 0x76, 2 }, { 2, 4 }, { 2, 0x0e }, { 4, 8 }, { 0, 7 }, { 0, 2 }
  };
  static const Byte optos_1[5][2] = {
    { 4, 8 }, { 4, 6 }, { 6, 8 }, { 8, 10 }, { 10, 12 }
  };
  static const Byte optos_2[7][2] = {
    { 0x5c, 4 }, { 4, 0x0c }, { 0x5c, 3 }, { 0x5d, 2 }, { 0x5f, 1 }, { 0, 5 }, { 0x5e, 2 }
  };
  static const Byte optos_4[5][2] = {
    { 0, 2 }, { 2, 4 }, { 4, 6 }, { 0, 4 }, { 6, 10 }
  };
  static const Byte optos_26[5][2] = {
    { 0x5e, 2 }, { 0x5f, 1 }, { 3, 5 }, { 1, 3 }, { 5, 7 }
  };
  reel_t *ptr = reel_ptr->reel;
  const Byte *opto;
  int i;

  if ( busy )
    return;
  reel_ptr->unk4f0 = 0;
  reel_ptr->opto_mask = 0;
  for ( i = 0; i < nbr; i++, ptr++ ) {
    if ( !reel_links[i] )
      continue;
    reel_ptr->opto_mask |= 1 << i;
    reel_ptr->unk4f0++;
    reel_links[i]->lamp->GetReel(ptr, offset);		// opto type, steps, stops, ...

    opto = NULL;
    switch ( board_type ) {
      default:
        opto = optos_default[(unsigned int)ptr->unk08 < 12 ? ptr->unk08 : 0];
        break;
      case 1:
        opto = optos_1[(unsigned int)ptr->unk08 < 5 ? ptr->unk08 : 0];
        break;
      case 2:
      case 0x20:
        opto = optos_2[(unsigned int)ptr->unk08 < 7 ? ptr->unk08 : 0];
        break;
      case 3:
        opto = ptr->unk08 == 1 ? optos_default[9] : optos_default[0];
        break;
      case 4:
        if ( (unsigned int)ptr->unk08 < 5 )
          opto = optos_4[ptr->unk08];
        break;
      case 0x18:
        opto = optos_default[9];
        break;
      case 0x19:
      case 0x1d:
        ptr->opto_start = 0;
        ptr->opto_end = 0;
        break;
      case 0x26:
      case 0x2e:
        opto = optos_26[(unsigned int)ptr->unk08 < 5 ? ptr->unk08 : 0];
        break;
    }
    if ( opto ) {
      ptr->opto_start = opto[0];
      ptr->opto_end = opto[1];
    }
    reel_ptr->set_position(i, ReelPositions[i]);
    ReelPositions[i] = -1;
  }
  do_reel();
}
// 626cfc
//---------------------------------------------------------------------------

void TSystem::SetCoinTimes(int bank, int time, int release, int gap)
{
  coin_bank = bank;
  coin_total = release + time;
  coin_release = release;
  coin_gap = gap;
}
// 62762c
//---------------------------------------------------------------------------

void TSystem::SetNoteTimes(int bank, int time, int release, int)
{
  note_bank = bank;
  note_total = release + time;
  note_release = release;
}
// 62764c
//---------------------------------------------------------------------------

// Press a coin input. When bit 8 of value is set bits 0-6 are the number of the
// input. Bits 12 and up are the next one.

bool TSystem::InsertCoin(unsigned int value, int button)
{
  if ( ( coin_state != 0 && coin_state != 3 ) || coin_total == 0 )
    return false;
  coin_value = value;
  if ( value & 0x100 ) {
    matrix[(value & 0x78) >> 3] |= 1 << (value & 7);
    coin_time = coin_total - 30;
  } else if ( coin_bank >= 0 ) {
    if ( button < 7 )
      coin_value = CoinCode(coin_value);
    matrix[coin_bank] |= (Byte)coin_value;
    coin_time = coin_total;
  }
  coin_state = 1;
  process->start_coin_timer();
  coin_start = process->cycles;
  return true;
}
// 627664
//---------------------------------------------------------------------------

// Called every millisecond while a coin is being inserted

void TSystem::CoinTick(void)
{
  coin_time--;
  if ( coin_state == 1 && coin_time == coin_release ) {
    coin_state = 2;
    if ( coin_value & 0x100 )
      matrix[(coin_value & 0x78) >> 3] &= ~(1 << (coin_value & 7));
    else
      matrix[coin_bank] &= ~(Byte)coin_value;
    coin_start = process->cycles;
  }
  if ( coin_time == 0 ) {
    coin_value >>= 12;
    if ( coin_value ) {
      coin_state = 3;
      InsertCoin(coin_value, -1);
    } else if ( coin_state == 2 && coin_gap ) {
      coin_start = process->cycles;
      coin_state = 4;
      coin_time = coin_gap;
      process->start_coin_timer();
    } else {
      coin_state = 0;
      process->stop_coin_timer();
    }
  } else
    process->start_coin_timer();
}
// 627714
//---------------------------------------------------------------------------

void __fastcall TSystem::InsertNote(int value)
{
  if ( note_time == 0 && note_bank >= 0 && note_bank < 16 ) {
    note_value = NoteCode(value);
    matrix[note_bank] |= (Byte)note_value;
    note_time = note_total;
    process->start_note_timer();
    sprintf(buffer, "NoteIn %02x", matrix[note_bank]);
    DataWindow->AddMessage(buffer, 0xb0);
    note_start = process->cycles;
  }
}
// 6277f4
//---------------------------------------------------------------------------

void TSystem::NoteTick(void)
{
  note_time--;
  if ( note_time == note_release ) {
    matrix[note_bank] &= ~(Byte)note_value;
    sprintf(buffer, "NoteIn %02x duration %dmS", matrix[note_bank],
            (process->cycles - note_start) * 1000 / (unsigned int)process->clock);
    DataWindow->AddMessage(buffer, 0xb0);
  }
  if ( note_time == 0 )
    process->stop_note_timer();
  else
    process->start_note_timer();
}
// 627884
//---------------------------------------------------------------------------

// Undo the scrambling of the address and data lines of a security device

void TSystem::Decode(Byte *ptr, const Word *address_lines, unsigned int start, const Byte *data_lines)
{
  Byte data[0x100];
  Byte copy[0x10000];
  unsigned int i, address;
  int bit;

  for ( i = 0; i < 0x100; i++ ) {
    data[i] = 0;
    for ( bit = 0; bit < 8; bit++ )
      if ( i & (1 << bit) )
        data[i] |= data_lines[bit];
  }
  memcpy(copy, ptr, start);		// v20.1 leaves what was on the stack there
  for ( i = start; i < 0x10000; i++ ) {
    address = 0;
    for ( bit = 0; bit < 16; bit++ )
      if ( i & (1 << bit) )
        address |= address_lines[bit];
    copy[address] = data[ptr[i]];
    if ( address < start )
      DataWindow->AddMessage(0xb0, "Address %04x => %04x", i, address);
  }
  memcpy(ptr, copy, sizeof(copy));
}
// 627938
//---------------------------------------------------------------------------

void TSystem::Halt(void)
{
  old_state = GetState();
  SetState(MS_HALTED);
}
// 627a34
//---------------------------------------------------------------------------

void TSystem::Resume(void)
{
  SetState(old_state);
}
// 627a50
//---------------------------------------------------------------------------

void TSystem::SetNoSave(bool state)
{
  no_save = state;
}
// 627a8c
//---------------------------------------------------------------------------

void TSystem::Stop(void)
{
  if ( CanTerminate() )
    Terminate();
}
// 627aa4
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateStatus(void)
{
}
// 625ef8
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateDisplay(void)
{
}
// 625f10
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateVideo(void)
{
}
// 625f14
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateVideo2(void)
{
}
// 626bd4
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateVideo3(void)
{
}
// 626bd8
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdatePak(void)
{
  // V20TODO MainForm function at 4fd3b0
}
// 626c7c
//---------------------------------------------------------------------------

void __fastcall TSystem::Update48(void)
{
  // V20TODO MainForm function at 4fd3f4
}
// 626c88
//---------------------------------------------------------------------------

void __fastcall TSystem::Update4c(void)
{
}
// 625f18
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateMatrix(void)
{
}
// 626594
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateMatrix2(void)
{
}
// 626598
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateReel(void)
{
}
// 6266bc
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateLamp(void)
{
}
// 626820
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateMeter(void)
{
}
// 6268bc
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateTriac(void)
{
}
// 6269ac
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateLedDisplay(void)
{
}
// 626aa4
//---------------------------------------------------------------------------

void __fastcall TSystem::UpdateSEC(void)
{
}
// 625ef4
//---------------------------------------------------------------------------

void __fastcall TSystem::hard_reset(void)
{
}
// 626c94
//---------------------------------------------------------------------------

char __fastcall TSystem::GetState(void)
{
  return 7;
}
// 626824
//---------------------------------------------------------------------------

int __fastcall TSystem::GetReelPosition(int)
{
  return -1;
}
// 626ca0
//---------------------------------------------------------------------------

void __fastcall TSystem::samplefinished(int)
{
}
// 626c98
//---------------------------------------------------------------------------

bool __fastcall TSystem::AutoLamp(int, int &, int &)
{
  return true;
}
// 6272fc
//---------------------------------------------------------------------------

void __fastcall TSystem::InitReels(bool)
{
}
// 626c9c
//---------------------------------------------------------------------------

void __fastcall TSystem::SetPitch(void)
{
}
// 627628
//---------------------------------------------------------------------------

void __fastcall TSystem::Insert8c(int)
{
}
// 627930
//---------------------------------------------------------------------------

bool __fastcall TSystem::Insert90(int)
{
  return false;
}
// 627934
//---------------------------------------------------------------------------

void __fastcall TSystem::Set94(bool state)
{
  unkd4 = state;
}
// 62791c
//---------------------------------------------------------------------------

bool __fastcall TSystem::Get98(int)
{
  return false;
}
// 627918
//---------------------------------------------------------------------------

bool __fastcall TSystem::Get9c(int)
{
  return false;
}
// 627928
//---------------------------------------------------------------------------

bool __fastcall TSystem::Geta0(TObject *, int)
{
  return false;
}
// 62792c
//---------------------------------------------------------------------------

Byte __fastcall TSystem::Geta4(void)
{
  return 0;
}
// 627924
//---------------------------------------------------------------------------

void __fastcall TSystem::Seta8(int)
{
}
// 627a80
//---------------------------------------------------------------------------

void __fastcall TSystem::Setac(int, int, int)
{
}
// 627a84
//---------------------------------------------------------------------------

Byte __fastcall TSystem::CoinCode(Byte value)
{
  return value;
}
// 62770c
//---------------------------------------------------------------------------

Byte __fastcall TSystem::NoteCode(Byte value)
{
  return value;
}
// 627710
//---------------------------------------------------------------------------

bool __fastcall TSystem::CanTerminate(void)
{
  return true;
}
// 627ac0
//---------------------------------------------------------------------------

bool __fastcall TSystem::Getbc(int)
{
  return false;
}
// 627dd0
//---------------------------------------------------------------------------

// Returns false when the drive is a pair of output words, already written

static bool Drive(const hopper_drive *ptr, bool state, bool pair)
{
  Word *output = (Word *)ptr->drive;

  if ( ptr->nbr )
    return state;
  if ( state ) {
    output[0] |= ptr->mask;
    if ( pair )
      output[1] |= ptr->mask2;
  } else {
    output[0] &= ~ptr->mask;
    if ( pair )
      output[1] &= ~ptr->mask2;
  }
  return false;
}

static void AddCoins(const hopper_drive *ptr, bool log)
{
  int *entry = (int *)((Byte *)ptr->drive + ptr->nbr * 0x18);

  entry[-3] += ptr->coins - 1;
  if ( log )
    DataWindow->AddMessage(0xb0, "Hopper %d Add Coin(s) %d To Pay %d Empty %d", entry[-1], ptr->coins - 1, entry[-3], *((Byte *)entry + 4));
}
//---------------------------------------------------------------------------

void DriveLampHopper(int nbr, bool state)
{
  hopper_drive *ptr = &LampHoppers[nbr];

  if ( ptr->drive )
    if ( Drive(ptr, state, true) )
      AddCoins(ptr, true);
}
// 627ac4
//---------------------------------------------------------------------------

void DriveTriacHopper(int nbr, bool state)
{
  hopper_drive *ptr = &TriacHoppers[nbr];

  if ( ptr->drive )
    if ( Drive(ptr, state, false) )
      AddCoins(ptr, true);
}
// 627b50
//---------------------------------------------------------------------------

void DriveMeterHopper(int nbr, bool state)
{
  hopper_drive *ptr = &MeterHoppers[nbr];

  if ( ptr->drive )
    if ( Drive(ptr, state, false) )
      AddCoins(ptr, false);
}
// 627bc8
//---------------------------------------------------------------------------

// Hoppers on the SEC counter always count coins, the entry number is not checked

void DriveSECHopper(int nbr, bool state)
{
  hopper_drive *ptr = &SECHoppers[nbr];

  if ( ptr->drive && state )
    AddCoins(ptr, true);
}
// 627c08
//---------------------------------------------------------------------------

// Called by the main window for each WM_SYSTEM

void TSystem::Dispatch(Byte update)
{
  switch ( update ) {
    case SU_AUTOLAMP:
      // V20TODO CreateAutoLamp, 627308
      break;
    case SU_METER:
      UpdateMeter();
      break;
    case SU_TRIAC:
      UpdateTriac();
      break;
    case SU_DEBUG:
      UpdateDebug();
      break;
    case SU_DEBUG2:
      UpdateDebug2();
      break;
    case SU_SEC:
      UpdateSEC();
      break;
    case SU_STATUS:
      UpdateStatus();
      break;
    case SU_PAK:
      UpdatePak();
      break;
    case SU_SAMPLES:
      // V20TODO 6266c0
      break;
    case SU_LAMP:
      UpdateLamp();
      break;
    case SU_REEL:
      UpdateReel();
      break;
    case SU_DISPLAY:
      UpdateDisplay();
      break;
    case SU_VIDEO:
      UpdateVideo();
      break;
    case SU_LED:
      UpdateLedDisplay();
      break;
    case SU_MATRIX:
      UpdateMatrix();
      break;
    case SU_MATRIX2:
      UpdateMatrix2();
      break;
    case SU_VIDEO2:
      UpdateVideo2();
      break;
    case SU_VIDEO3:
      UpdateVideo3();
      break;
    case SU_ROM_ERROR:
      MainForm->ROMError();
      break;
    case SU_UNUSED13:
      Update48();
      break;
  }
}
// 627c84
//---------------------------------------------------------------------------

// Read a file, which can be on the web. A file that isn't there gives an empty
// stream.

void LoadFile(AnsiString filename, TMemoryStream *stream)
{
  if ( filename.SubString(1, 4).LowerCase() == "http" ) {
    // V20TODO MainForm download function at 517068
  } else if ( FileExists(filename) )
    stream->LoadFromFile(filename);
  // V20TODO files that are missing are looked up at 51d26c and downloaded
  stream->Position = 0;
}
// 62839c
//---------------------------------------------------------------------------

TStream *OpenROM(AnsiString filename)
{
  TMemoryStream *stream = new TMemoryStream;

  if ( filename.SubString(1, 4).LowerCase() != "http" && FileExists(filename) )
    stream->LoadFromFile(filename);
  // V20TODO files on the web, and the download of missing ROMs
  return stream;
}
// 627e80
//---------------------------------------------------------------------------

// Move CursorX and CursorY, returns the number of movements read or -1

int TSystem::ReadMouse(void)
{
  mouse_reads++;
  if ( mouse_input )
    return MainForm->ReadMouse();
  return -1;
}
// 626bdc
//---------------------------------------------------------------------------
