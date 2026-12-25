//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "systembase.h"
#include "Debug.h"
#include "mpu3.h"
#include "mpu4.h"
#include "mpu5.h"
#include "impact.h"
#include "scorpion2.h"
#include "scorpion4.h"
#include "m1a.h"
#include "ace1.h"
#include "mps2.h"
#include "sys80.h"
#include "space.h"
#include "proconn.h"
#include "dotmatrix.h"
#include "shared.h"

#pragma package(smart_init)
#pragma resource "*.dfm"

TDebugForm *MainDebug;
TDebugForm *MatrixDebug;
//---------------------------------------------------------------------------
__fastcall TDebugForm::TDebugForm(TComponent* Owner)
    : TForm(Owner)
{
  offset = 0;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::SetProcess(TSystem *Process, int Type)
{
  process = Process;
  type = Type;
  if ( type == 1 )
    Caption = "MainBoard";
  else
    Caption = "DotMatrix Board";
  FormShow(NULL);
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ClearProcess()
{
  process = NULL;
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::StopClick(TObject *Sender)
{
  if ( process != NULL ) {
    Timer2->Enabled = false;
    process->state = 4;
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::StepClick(TObject *Sender)
{
  if ( process != NULL ) {
    process->in_int = 0;
    process->state = 1;
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::RunClick(TObject *Sender)
{
  if ( process != NULL ) {
    process->state = 0;
    Run->Enabled = FALSE;
    Step->Enabled = FALSE;
    FastStep->Enabled = FALSE;
    Reset->Enabled = FALSE;
    Stop->Enabled = TRUE;
    if ( Update->Checked )
      Timer1->Enabled = TRUE;
  }
}
//---------------------------------------------------------------------------


void __fastcall TDebugForm::Timer1Timer(TObject *Sender)
{
  if ( process != NULL )
    process->do_debug();
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ResetClick(TObject *Sender)
{
  if ( process != NULL ) {
    Timer2->Enabled = false;
    process->hard_reset();
    process->do_debug();
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::CodeClick(TObject *Sender)
{
String address;

  address = Code->Items->Strings[Code->ItemIndex];
  Break1->Text = address.SubString(1,address.Pos(" ")-1);
  CbExecute->Checked = true;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::CbExecuteClick(TObject *Sender)
{

  if ( process != NULL ) {
    if ( !CbExecute->Checked ) {
      process->bp = -1;
    } else
      process->bp = StrToHex(Break1->Text);
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::Halt(void)
{
  if ( !Timer2->Enabled )
    Stop->Enabled = false;
  Step->Enabled = true;
  FastStep->Enabled = true;
  Run->Enabled = true;
  Reset->Enabled = true;
  Timer1->Enabled = false;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::RegChange(TObject *Sender)
{
DWORD value;

  if ( process != NULL && !updating ) {
    value = StrToHex(((TEdit *)Sender)->Text);
    if ( Sender == M6809_A )
      ((TMPU4 *)process)->board.dd.b.h = value;
    else if ( Sender == M6809_B )
      ((TMPU4 *)process)->board.dd.b.l = value;
    else if ( Sender == M6809_D )
      ((TMPU4 *)process)->board.dd.w.l = value;
    else if ( Sender == M6809_X )
      ((TMPU4 *)process)->board.x.w.l = value;
    else if ( Sender == M6809_Y )
      ((TMPU4 *)process)->board.y.w.l = value;
    else if ( Sender == M6809_U )
      ((TMPU4 *)process)->board.u.w.l = value;
    else if ( Sender == M6809_S )
      ((TMPU4 *)process)->board.s.w.l = value;
    else if ( Sender == M6809_PC )
      ((TMPU4 *)process)->board.pc.w.l = value;
    else if ( Sender == M6809_flags )
      ((TMPU4 *)process)->board.cc = StrToBin(M6809_flags->Text.c_str());
    else if ( Sender == Pagelatch )
      ((TMPU4 *)process)->board.page = value;
    else if ( Sender == M6800_A )
      ((TMPU3 *)process)->board.m6800.d.b.h = value;
    else if ( Sender == M6800_B )
      ((TMPU3 *)process)->board.m6800.d.b.l = value;
    else if ( Sender == M6800_D )
      ((TMPU3 *)process)->board.m6800.d.w.l = value;
    else if ( Sender == M6800_X )
      ((TMPU3 *)process)->board.m6800.x.w.l = value;
    else if ( Sender == M6800_S )
      ((TMPU3 *)process)->board.m6800.s.w.l = value;
    else if ( Sender == M6800_PC )
      ((TMPU3 *)process)->board.m6800.pc.w.l = value;
    else if ( Sender == M6800_flags )
      ((TMPU3 *)process)->board.m6800.cc = StrToBin(M6800_flags->Text.c_str());
    else if ( Sender == M68340PC )
      ((TMPU5 *)process)->board.m68k_cpu.pc = value;
    else if ( Sender == M68340D0 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[0] = value;
    else if ( Sender == M68340D1 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[1] = value;
    else if ( Sender == M68340D2 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[2] = value;
    else if ( Sender == M68340D3 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[3] = value;
    else if ( Sender == M68340D4 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[4] = value;
    else if ( Sender == M68340D5 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[5] = value;
    else if ( Sender == M68340D6 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[6] = value;
    else if ( Sender == M68340D7 )
      ((TMPU5 *)process)->board.m68k_cpu.dr[7] = value;
    else if ( Sender == M68340A0 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[0] = value;
    else if ( Sender == M68340A1 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[1] = value;
    else if ( Sender == M68340A2 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[2] = value;
    else if ( Sender == M68340A3 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[3] = value;
    else if ( Sender == M68340A4 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[4] = value;
    else if ( Sender == M68340A5 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[5] = value;
    else if ( Sender == M68340A6 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[6] = value;
    else if ( Sender == M68340A7 )
      ((TMPU5 *)process)->board.m68k_cpu.ar[7] = value;
    else if ( Sender == M68000PC )
      ((TIMPACT *)process)->board.m68k_cpu.pc = value;
    else if ( Sender == M68000D0 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[0] = value;
    else if ( Sender == M68000D1 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[1] = value;
    else if ( Sender == M68000D2 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[2] = value;
    else if ( Sender == M68000D3 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[3] = value;
    else if ( Sender == M68000D4 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[4] = value;
    else if ( Sender == M68000D5 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[5] = value;
    else if ( Sender == M68000D6 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[6] = value;
    else if ( Sender == M68000D7 )
      ((TIMPACT *)process)->board.m68k_cpu.dr[7] = value;
    else if ( Sender == M68000A0 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[0] = value;
    else if ( Sender == M68000A1 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[1] = value;
    else if ( Sender == M68000A2 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[2] = value;
    else if ( Sender == M68000A3 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[3] = value;
    else if ( Sender == M68000A4 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[4] = value;
    else if ( Sender == M68000A5 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[5] = value;
    else if ( Sender == M68000A6 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[6] = value;
    else if ( Sender == M68000A7 )
      ((TIMPACT *)process)->board.m68k_cpu.ar[7] = value;
    else if ( Sender == TMS9995_PC )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_PC, value);
    else if ( Sender == TMS9995_WP )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_WP, value);
    else if ( Sender == TMS9995_R0 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R0, value);
    else if ( Sender == TMS9995_R1 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R1, value);
    else if ( Sender == TMS9995_R2 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R2, value);
    else if ( Sender == TMS9995_R3 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R3, value);
    else if ( Sender == TMS9995_R4 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R4, value);
    else if ( Sender == TMS9995_R5 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R5, value);
    else if ( Sender == TMS9995_R6 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R6, value);
    else if ( Sender == TMS9995_R7 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R7, value);
    else if ( Sender == TMS9995_R8 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R8, value);
    else if ( Sender == TMS9995_R9 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R9, value);
    else if ( Sender == TMS9995_R10 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R10, value);
    else if ( Sender == TMS9995_R11 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R11, value);
    else if ( Sender == TMS9995_R12 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R12, value);
    else if ( Sender == TMS9995_R13 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R13, value);
    else if ( Sender == TMS9995_R14 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R14, value);
    else if ( Sender == TMS9995_R15 )
      ((TMPS2 *)Fruit)->board.set_reg(TMS9900_R15, value);
    else if ( Sender == Z80_PC )
      ((TACE1 *)Fruit)->board.R.PC.D = value;
    else if ( Sender == Z80_AF )
      ((TACE1 *)Fruit)->board.R.AF.D = value;
    else if ( Sender == Z80_BC )
      ((TACE1 *)Fruit)->board.R.BC.D = value;
    else if ( Sender == Z80_DE )
      ((TACE1 *)Fruit)->board.R.DE.D = value;
    else if ( Sender == Z80_HL )
      ((TACE1 *)Fruit)->board.R.HL.D = value;
    else if ( Sender == Z80_AAF )
      ((TACE1 *)Fruit)->board.R.AF2.D = value;
    else if ( Sender == Z80_ABC )
      ((TACE1 *)Fruit)->board.R.BC2.D = value;
    else if ( Sender == Z80_ADE )
      ((TACE1 *)Fruit)->board.R.DE2.D = value;
    else if ( Sender == Z80_AHL )
      ((TACE1 *)Fruit)->board.R.HL2.D = value;
    else if ( Sender == Z80_IX )
      ((TACE1 *)Fruit)->board.R.IX.D = value;
    else if ( Sender == Z80_IY )
      ((TACE1 *)Fruit)->board.R.IY.D = value;
    else if ( Sender == Z80_SP )
      ((TACE1 *)Fruit)->board.R.SP.D = value;
    //else if ( Sender == Z80_FLAGS )
    //  ((TACE1 *)Fruit)->board.R.AF.B.l = StrToBin(Z80_FLAGS->Text);
  }

}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::UpdateClick(TObject *Sender)
{
  if ( !Update->Checked )
    Timer1->Enabled = FALSE;
  else
    if ( process != NULL )
      if ( process->state == 0 )
        Timer1->Enabled = TRUE;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::BreakChange(TObject *Sender)
{
unsigned int addr, mask;

  if ( process != NULL ) {
    StrToHex(((TEdit *)Sender)->Text, &addr, &mask);
    if ( Sender == Break1 && CbExecute->Checked )
      process->bp = addr;
    else if ( Sender == Break2 ) {
      process->read_bp = addr;
      process->read_mask = mask;
    } else if ( Sender == Break3 ) {
      process->write_bp = addr;
      process->write_mask = mask;
    } else if ( Sender == ReadValue ) {
      process->read_value_bp = addr;
      process->read_value_mask = mask;
    } else if ( Sender == WriteValue ) {
      process->write_value_bp = addr;
      process->write_value_mask = mask;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::TraceClick(TObject *Sender)
{
  if ( process != NULL )
    process->do_trace();
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::Debug_Display(void)
{
char buffer[80];
int count;
int addr;

  Raddr->Text = "";
  Rvalue->Text = "";
  Waddr->Text = "";
  Wvalue->Text = "";

  if ( !process )
    return;
    
  ReadCount->Text = IntToStr(process->read_count);
  WriteCount->Text = IntToStr(process->write_count);
  switch ( process->state ) {
    case 2:
      Raddr->Text = IntToHex(process->read_addr,8);
      Rvalue->Text = IntToHex(process->read_value,8);
      break;
    case 3:
      Waddr->Text = IntToHex(process->write_addr,8);
      Wvalue->Text = IntToHex(process->write_value,8);
      break;
  }

  addr = process->getpc();
  Code->Items->Clear();
  for ( count = 0; count < 20; count++ ) {
    addr += process->dasm( addr, buffer);
    Code->Items->Add(buffer);
  }
  Cycles->Text = IntToStr(process->Total_cycles);
//  Speed->Text = IntToStr(Form1->Delay);
  Display_RAM();

  updating = true;
  switch ( process->board_type ) {
    case BARCREST_MPU4:
      {
      MPU4 *ptr = &((TMPU4 *)process)->board;
      M6809_PC->Text     = IntToHex(ptr->pc.w.l,4);
      M6809_A->Text      = IntToHex(ptr->dd.b.h,2);
      M6809_B->Text      = IntToHex(ptr->dd.b.l,2);
      M6809_DP->Text     = IntToHex(ptr->dp.b.h,2);
      M6809_D->Text      = IntToHex(ptr->dd.w.l,4);
      M6809_X->Text      = IntToHex(ptr->x.w.l,4);
      M6809_Y->Text      = IntToHex(ptr->y.w.l,4);
      M6809_U->Text      = IntToHex(ptr->u.w.l,4);
      M6809_S->Text      = IntToHex(ptr->s.w.l,4);
      M6809_flags->Text  = IntToBin(ptr->cc);
      MPU4_mux->Text     = IntToHex(ptr->decoder.column,1);
      Pagelatch->Text    = IntToHex(ptr->page,2);
      PTM_CNT1->Text     = IntToHex(ptr->ptm.cnt1,4);
      PTM_CNT2->Text     = IntToHex(ptr->ptm.cnt2,4);
      PTM_CNT3->Text     = IntToHex(ptr->ptm.cnt3,4);
      PTM_LAT1->Text     = IntToHex(ptr->ptm.lat1,4);
      PTM_LAT2->Text     = IntToHex(ptr->ptm.lat2,4);
      PTM_LAT3->Text     = IntToHex(ptr->ptm.lat3,4);
      PTM_CR1->Text      = IntToHex(ptr->ptm.cr1,2);
      PTM_CR2->Text      = IntToHex(ptr->ptm.cr2,2);
      PTM_CR3->Text      = IntToHex(ptr->ptm.cr3,2);
      PTM_SR->Text       = IntToHex(ptr->ptm.sr,2);
      }
      break;
    case BARCREST_MPU3:
      {
      MPU3 *ptr = &((TMPU3 *)process)->board;
      M6800_PC->Text     = IntToHex(ptr->m6800.pc.w.l,4);
      M6800_A->Text      = IntToHex(ptr->m6800.d.b.h,2);
      M6800_B->Text      = IntToHex(ptr->m6800.d.b.l,2);
      M6800_D->Text      = IntToHex(ptr->m6800.d.w.l,4);
      M6800_X->Text      = IntToHex(ptr->m6800.x.w.l,4);
      M6800_S->Text      = IntToHex(ptr->m6800.s.w.l,4);
      M6800_flags->Text  = IntToBin(ptr->m6800.cc);
      MPU3_mux->Text     = IntToHex(ptr->decoder.column,1);
      }
      break;
    case ACE_SPACE:
      {
      SPACE *ptr = &((TSPACE *)process)->board;
      M6800_PC->Text     = IntToHex(ptr->m6800.pc.w.l,4);
      M6800_A->Text      = IntToHex(ptr->m6800.d.b.h,2);
      M6800_B->Text      = IntToHex(ptr->m6800.d.b.l,2);
      M6800_D->Text      = IntToHex(ptr->m6800.d.w.l,4);
      M6800_X->Text      = IntToHex(ptr->m6800.x.w.l,4);
      M6800_S->Text      = IntToHex(ptr->m6800.s.w.l,4);
      M6800_flags->Text  = IntToBin(ptr->m6800.cc);
      //MPU3_mux->Text     = IntToHex(ptr->decoder.column,1);
      }
      break;
    case BARCREST_MPU5:
      {
      MPU5 *ptr = &((TMPU5 *)process)->board;
      M68340PC->Text    = IntToHex((int)ptr->m68k_cpu.pc,8);
      M68340D0->Text    = IntToHex((int)ptr->m68k_cpu.dr[0],8);
      M68340D1->Text    = IntToHex((int)ptr->m68k_cpu.dr[1],8);
      M68340D2->Text    = IntToHex((int)ptr->m68k_cpu.dr[2],8);
      M68340D3->Text    = IntToHex((int)ptr->m68k_cpu.dr[3],8);
      M68340D4->Text    = IntToHex((int)ptr->m68k_cpu.dr[4],8);
      M68340D5->Text    = IntToHex((int)ptr->m68k_cpu.dr[5],8);
      M68340D6->Text    = IntToHex((int)ptr->m68k_cpu.dr[6],8);
      M68340D7->Text    = IntToHex((int)ptr->m68k_cpu.dr[7],8);
      M68340SCR->Text   = IntToHex((int)ptr->getccr(),4);
      M68340CCR->Text   = IntToBin((unsigned char)(ptr->getccr() & 0xff));
      M68340A0->Text    = IntToHex((int)ptr->m68k_cpu.ar[0],8);
      M68340A1->Text    = IntToHex((int)ptr->m68k_cpu.ar[1],8);
      M68340A2->Text    = IntToHex((int)ptr->m68k_cpu.ar[2],8);
      M68340A3->Text    = IntToHex((int)ptr->m68k_cpu.ar[3],8);
      M68340A4->Text    = IntToHex((int)ptr->m68k_cpu.ar[4],8);
      M68340A5->Text    = IntToHex((int)ptr->m68k_cpu.ar[5],8);
      M68340A6->Text    = IntToHex((int)ptr->m68k_cpu.ar[6],8);
      M68340A7->Text    = IntToHex((int)ptr->m68k_cpu.ar[7],8);
      M68340VBR->Text   = IntToHex((int)ptr->m68k_cpu.vbr,8);
      M68340CNTR0->Text = IntToHex((int)ptr->timer->timer.regs[1].cntr,4);
      M68340CNTR1->Text = IntToHex((int)ptr->timer->timer.regs[0].cntr,4);
      M68340PIT->Text   = IntToHex((int)ptr->sim40->modulus,2);
      M68340SFC->Text   = IntToHex((int)ptr->m68k_cpu.sfc,2);
      M68340DFC->Text   = IntToHex((int)ptr->m68k_cpu.dfc,2);
      Cntr1->Text       = IntToHex((int)ptr->timer->timer.regs[1].cntr,4);
      Prel11->Text      = IntToHex((int)ptr->timer->timer.regs[1].prel1,4);
      Prel21->Text      = IntToHex((int)ptr->timer->timer.regs[1].prel2,4);
      Sr1->Text         = IntToHex((int)ptr->timer->timer.regs[1].sr,4);
      Cr1->Text         = IntToHex((int)ptr->timer->timer.regs[1].cr,4);
      Ir1->Text         = IntToHex((int)ptr->timer->timer.regs[1].ir,4);
      Com1->Text        = IntToHex((int)ptr->timer->timer.regs[1].com,4);
      Mcr1->Text        = IntToHex((int)ptr->timer->timer.regs[1].mcr,4);
      Cntr2->Text       = IntToHex((int)ptr->timer->timer.regs[0].cntr,4);
      Prel12->Text      = IntToHex((int)ptr->timer->timer.regs[0].prel1,4);
      Prel22->Text      = IntToHex((int)ptr->timer->timer.regs[0].prel2,4);
      Sr2->Text         = IntToHex((int)ptr->timer->timer.regs[0].sr,4);
      Cr2->Text         = IntToHex((int)ptr->timer->timer.regs[0].cr,4);
      Ir2->Text         = IntToHex((int)ptr->timer->timer.regs[0].ir,4);
      Com2->Text        = IntToHex((int)ptr->timer->timer.regs[0].com,4);
      Mcr2->Text        = IntToHex((int)ptr->timer->timer.regs[0].mcr,4);
      DmaCcr1->Text     = IntToHex((int)ptr->dma->dma.regs[1].ccr,4);
      DmaIr1->Text      = IntToHex((int)ptr->dma->dma.regs[1].intr,4);
      DmaMcr1->Text     = IntToHex((int)ptr->dma->dma.regs[1].mcr,4);
      DmaCcr2->Text     = IntToHex((int)ptr->dma->dma.regs[0].ccr,4);
      DmaIr2->Text      = IntToHex((int)ptr->dma->dma.regs[0].intr,4);
      DmaMcr2->Text     = IntToHex((int)ptr->dma->dma.regs[0].mcr,4);
      SimMcr->Text      = IntToHex((int)ptr->sim40->sim40.reg.mcr,4);
      SimPicr->Text     = IntToHex((int)ptr->sim40->sim40.reg.picr,4);
      SimPitr->Text     = IntToHex((int)ptr->sim40->sim40.reg.pitr,4);
      }
      break;
    case JPM_IMPACT:
      {
      IMPACT *ptr = &((TIMPACT *)process)->board;
      M68000PC->Text     = IntToHex((int)ptr->m68k_cpu.pc,8);
      M68000D0->Text     = IntToHex((int)ptr->m68k_cpu.dr[0],8);
      M68000D1->Text     = IntToHex((int)ptr->m68k_cpu.dr[1],8);
      M68000D2->Text     = IntToHex((int)ptr->m68k_cpu.dr[2],8);
      M68000D3->Text     = IntToHex((int)ptr->m68k_cpu.dr[3],8);
      M68000D4->Text     = IntToHex((int)ptr->m68k_cpu.dr[4],8);
      M68000D5->Text     = IntToHex((int)ptr->m68k_cpu.dr[5],8);
      M68000D6->Text     = IntToHex((int)ptr->m68k_cpu.dr[6],8);
      M68000D7->Text     = IntToHex((int)ptr->m68k_cpu.dr[7],8);
      M68000SCR->Text    = IntToHex((int)ptr->getccr(),4);
      M68000CCR->Text    = IntToBin((unsigned char)(ptr->getccr() & 0xff));
      M68000A0->Text     = IntToHex((int)ptr->m68k_cpu.ar[0],8);
      M68000A1->Text     = IntToHex((int)ptr->m68k_cpu.ar[1],8);
      M68000A2->Text     = IntToHex((int)ptr->m68k_cpu.ar[2],8);
      M68000A3->Text     = IntToHex((int)ptr->m68k_cpu.ar[3],8);
      M68000A4->Text     = IntToHex((int)ptr->m68k_cpu.ar[4],8);
      M68000A5->Text     = IntToHex((int)ptr->m68k_cpu.ar[5],8);
      M68000A6->Text     = IntToHex((int)ptr->m68k_cpu.ar[6],8);
      M68000A7->Text     = IntToHex((int)ptr->m68k_cpu.ar[7],8);
      M68000SFC->Text    = IntToHex((int)ptr->m68k_cpu.sfc,2);
      M68000DFC->Text    = IntToHex((int)ptr->m68k_cpu.dfc,2);
      }
      break;
    case BFM_SCORPION4:
      {
      SCORPION4 *ptr = &((TSCORPION4 *)process)->board;
      M68340PC->Text    = IntToHex((int)ptr->m68k_cpu.pc,8);
      M68340D0->Text    = IntToHex((int)ptr->m68k_cpu.dr[0],8);
      M68340D1->Text    = IntToHex((int)ptr->m68k_cpu.dr[1],8);
      M68340D2->Text    = IntToHex((int)ptr->m68k_cpu.dr[2],8);
      M68340D3->Text    = IntToHex((int)ptr->m68k_cpu.dr[3],8);
      M68340D4->Text    = IntToHex((int)ptr->m68k_cpu.dr[4],8);
      M68340D5->Text    = IntToHex((int)ptr->m68k_cpu.dr[5],8);
      M68340D6->Text    = IntToHex((int)ptr->m68k_cpu.dr[6],8);
      M68340D7->Text    = IntToHex((int)ptr->m68k_cpu.dr[7],8);
      M68340SCR->Text   = IntToHex((int)ptr->getccr(),4);
      M68340CCR->Text   = IntToBin((unsigned char)(ptr->getccr() & 0xff));
      M68340A0->Text    = IntToHex((int)ptr->m68k_cpu.ar[0],8);
      M68340A1->Text    = IntToHex((int)ptr->m68k_cpu.ar[1],8);
      M68340A2->Text    = IntToHex((int)ptr->m68k_cpu.ar[2],8);
      M68340A3->Text    = IntToHex((int)ptr->m68k_cpu.ar[3],8);
      M68340A4->Text    = IntToHex((int)ptr->m68k_cpu.ar[4],8);
      M68340A5->Text    = IntToHex((int)ptr->m68k_cpu.ar[5],8);
      M68340A6->Text    = IntToHex((int)ptr->m68k_cpu.ar[6],8);
      M68340A7->Text    = IntToHex((int)ptr->m68k_cpu.ar[7],8);
      M68340VBR->Text   = IntToHex((int)ptr->m68k_cpu.vbr,8);
//      M68340CNTR0->Text = IntToHex((int)ptr->timer->timer.regs[1].cntr,8);
//      M68340CNTR1->Text = IntToHex((int)ptr->timer->timer.regs[0].cntr,8);
//      M68340PIT->Text   = IntToHex((int)ptr->sim40->modulus,2);
//      M68340SFC->Text   = IntToHex((int)ptr->m68k_cpu.sfc,2);
//      M68340DFC->Text   = IntToHex((int)ptr->m68k_cpu.dfc,2);
      }
      break;
    case MAYGAY_M1A:
      {
      M1A *ptr = &((TM1A *)process)->board;
      M6809_PC->Text     = IntToHex(ptr->pc.w.l,4);
      M6809_A->Text      = IntToHex(ptr->dd.b.h,2);
      M6809_B->Text      = IntToHex(ptr->dd.b.l,2);
      M6809_DP->Text     = IntToHex(ptr->dp.b.h,2);
      M6809_D->Text      = IntToHex(ptr->dd.w.l,4);
      M6809_X->Text      = IntToHex(ptr->x.w.l,4);
      M6809_Y->Text      = IntToHex(ptr->y.w.l,4);
      M6809_U->Text      = IntToHex(ptr->u.w.l,4);
      M6809_S->Text      = IntToHex(ptr->s.w.l,4);
      M6809_flags->Text  = IntToBin(ptr->cc);
      scnCnt->Text       = IntToHex(ptr->duart.counter,4);
//      MPU4_mux->Text     = IntToHex(ptr->decoder.column,1);
//      MPU4_page->Text    = IntToHex(ptr->page,2);
//      PTM_CNT1->Text     = IntToHex(ptr->ptm.cnt1,4);
//      PTM_CNT2->Text     = IntToHex(ptr->ptm.cnt2,4);
//      PTM_CNT3->Text     = IntToHex(ptr->ptm.cnt3,4);
//      PTM_LAT1->Text     = IntToHex(ptr->ptm.lat1,4);
//      PTM_LAT2->Text     = IntToHex(ptr->ptm.lat2,4);
//      PTM_LAT3->Text     = IntToHex(ptr->ptm.lat3,4);
//      PTM_CR1->Text      = IntToHex(ptr->ptm.cr1,2);
//      PTM_CR2->Text      = IntToHex(ptr->ptm.cr2,2);
//      PTM_CR3->Text      = IntToHex(ptr->ptm.cr3,2);
//     PTM_SR->Text       = IntToHex(ptr->ptm.sr,2);
      }
      break;
    case BFM_SCORPION2:
      {
      SCORPION2 *ptr = &((TSCORPION2 *)process)->board;
      M6809_PC->Text     = IntToHex(ptr->pc.w.l,4);
      M6809_A->Text      = IntToHex(ptr->dd.b.h,2);
      M6809_B->Text      = IntToHex(ptr->dd.b.l,2);
      M6809_DP->Text     = IntToHex(ptr->dp.b.h,2);
      M6809_D->Text      = IntToHex(ptr->dd.w.l,4);
      M6809_X->Text      = IntToHex(ptr->x.w.l,4);
      M6809_Y->Text      = IntToHex(ptr->y.w.l,4);
      M6809_U->Text      = IntToHex(ptr->u.w.l,4);
      M6809_S->Text      = IntToHex(ptr->s.w.l,4);
      M6809_flags->Text  = IntToBin(ptr->cc);
      Pagelatch->Text    = IntToHex(ptr->page,2);
      }
      break;
    case JPM_MPS2:
      {
      MPS2 *ptr = &((TMPS2 *)process)->board;
      TMS9995_PC->Text   = IntToHex(ptr->get_reg(TMS9900_PC),4);
      TMS9995_WP->Text   = IntToHex(ptr->get_reg(TMS9900_WP),4);
      TMS9995_R0->Text   = IntToHex(ptr->get_reg(TMS9900_R0),4);
      TMS9995_R1->Text   = IntToHex(ptr->get_reg(TMS9900_R1),4);
      TMS9995_R2->Text   = IntToHex(ptr->get_reg(TMS9900_R2),4);
      TMS9995_R3->Text   = IntToHex(ptr->get_reg(TMS9900_R3),4);
      TMS9995_R4->Text   = IntToHex(ptr->get_reg(TMS9900_R4),4);
      TMS9995_R5->Text   = IntToHex(ptr->get_reg(TMS9900_R5),4);
      TMS9995_R6->Text   = IntToHex(ptr->get_reg(TMS9900_R6),4);
      TMS9995_R7->Text   = IntToHex(ptr->get_reg(TMS9900_R7),4);
      TMS9995_R8->Text   = IntToHex(ptr->get_reg(TMS9900_R8),4);
      TMS9995_R9->Text   = IntToHex(ptr->get_reg(TMS9900_R9),4);
      TMS9995_R10->Text  = IntToHex(ptr->get_reg(TMS9900_R10),4);
      TMS9995_R11->Text  = IntToHex(ptr->get_reg(TMS9900_R11),4);
      TMS9995_R12->Text  = IntToHex(ptr->get_reg(TMS9900_R12),4);
      TMS9995_R13->Text  = IntToHex(ptr->get_reg(TMS9900_R13),4);
      TMS9995_R14->Text  = IntToHex(ptr->get_reg(TMS9900_R14),4);
      TMS9995_R15->Text  = IntToHex(ptr->get_reg(TMS9900_R15),4);
      DuartTimer1->Text  = IntToHex(ptr->duart1.prescaler,6);
      DuartTimer2->Text  = IntToHex(ptr->duart2.prescaler,6);
      Count1->Text       = IntToHex(ptr->duart1.timer,2);
      Count2->Text       = IntToHex(ptr->duart2.timer,2);
      Pending1->Text     = IntToHex(ptr->duart1.pending,2);
      Pending2->Text     = IntToHex(ptr->duart2.pending,2);
      ST->Text           = IntToBin(ptr->STATUS);
      Dec->Text          = IntToHex(ptr->decrementer/16,4);
      }
      break;
    case JPM_SYS80:
      {
      SYS80 *ptr = &((TSYS80 *)Fruit)->board;
      TMS9995_PC->Text   = IntToHex(ptr->get_reg(TMS9900_PC),4);
      TMS9995_WP->Text   = IntToHex(ptr->get_reg(TMS9900_WP),4);
      TMS9995_R0->Text   = IntToHex(ptr->get_reg(TMS9900_R0),4);
      TMS9995_R1->Text   = IntToHex(ptr->get_reg(TMS9900_R1),4);
      TMS9995_R2->Text   = IntToHex(ptr->get_reg(TMS9900_R2),4);
      TMS9995_R3->Text   = IntToHex(ptr->get_reg(TMS9900_R3),4);
      TMS9995_R4->Text   = IntToHex(ptr->get_reg(TMS9900_R4),4);
      TMS9995_R5->Text   = IntToHex(ptr->get_reg(TMS9900_R5),4);
      TMS9995_R6->Text   = IntToHex(ptr->get_reg(TMS9900_R6),4);
      TMS9995_R7->Text   = IntToHex(ptr->get_reg(TMS9900_R7),4);
      TMS9995_R8->Text   = IntToHex(ptr->get_reg(TMS9900_R8),4);
      TMS9995_R9->Text   = IntToHex(ptr->get_reg(TMS9900_R9),4);
      TMS9995_R10->Text  = IntToHex(ptr->get_reg(TMS9900_R10),4);
      TMS9995_R11->Text  = IntToHex(ptr->get_reg(TMS9900_R11),4);
      TMS9995_R12->Text  = IntToHex(ptr->get_reg(TMS9900_R12),4);
      TMS9995_R13->Text  = IntToHex(ptr->get_reg(TMS9900_R13),4);
      TMS9995_R14->Text  = IntToHex(ptr->get_reg(TMS9900_R14),4);
      TMS9995_R15->Text  = IntToHex(ptr->get_reg(TMS9900_R15),4);
//      DuartTimer1->Text  = IntToHex(ptr->duart1.prescaler,6);
//      DuartTimer2->Text  = IntToHex(ptr->duart2.prescaler,6);
//      Count1->Text       = IntToHex(ptr->duart1.timer,2);
//      Count2->Text       = IntToHex(ptr->duart2.timer,2);
      ST->Text           = IntToBin(ptr->STATUS);
      Dec->Text          = IntToHex(ptr->decrementer/16,4);
      }
      break;
    case BFM_DOTMATRIX:
      {
      DOTMATRIX *ptr = &((TDOTMATRIX *)process)->board;
      M6809_PC->Text     = IntToHex(ptr->pc.w.l,4);
      M6809_A->Text      = IntToHex(ptr->dd.b.h,2);
      M6809_B->Text      = IntToHex(ptr->dd.b.l,2);
      M6809_DP->Text     = IntToHex(ptr->dp.b.h,2);
      M6809_D->Text      = IntToHex(ptr->dd.w.l,4);
      M6809_X->Text      = IntToHex(ptr->x.w.l,4);
      M6809_Y->Text      = IntToHex(ptr->y.w.l,4);
      M6809_U->Text      = IntToHex(ptr->u.w.l,4);
      M6809_S->Text      = IntToHex(ptr->s.w.l,4);
      M6809_flags->Text  = IntToBin(ptr->cc);
      }
      break;
    case PROJECT_PROCONN:
     {
        Proconn *ptr2 = &((TProconn *)process)->board;
        Z80CTC_Cnt1->Text = IntToHex(ptr2->ctc.down[0], 4);
        Z80CTC_Cnt2->Text = IntToHex(ptr2->ctc.down[1], 4);
        Z80CTC_Cnt3->Text = IntToHex(ptr2->ctc.down[2], 4);
        Z80CTC_Cnt4->Text = IntToHex(ptr2->ctc.down[3], 4);
        Z80CTC_Const1->Text = IntToHex(ptr2->ctc.tconst[0], 4);
        Z80CTC_Const2->Text = IntToHex(ptr2->ctc.tconst[1], 4);
        Z80CTC_Const3->Text = IntToHex(ptr2->ctc.tconst[2], 4);
        Z80CTC_Const4->Text = IntToHex(ptr2->ctc.tconst[3], 4);
        Z80CTC_IState1->Text = IntToHex(ptr2->ctc.int_state[0], 4);
        Z80CTC_IState2->Text = IntToHex(ptr2->ctc.int_state[1], 4);
        Z80CTC_IState3->Text = IntToHex(ptr2->ctc.int_state[2], 4);
        Z80CTC_IState4->Text = IntToHex(ptr2->ctc.int_state[3], 4);
        Z80CTC_IVector->Text = IntToHex(ptr2->ctc.vector, 2);
        Z80CTC_NoTimer->Text = IntToHex(ptr2->ctc.notimer, 2);
     }
    case ACE_SYSTEM1:
    case ECOIN_SOUND:
    case ECOIN_BARX:
      {
      ACE1 *ptr = &((TACE1 *)process)->board;
      Z80_PC->Text     = IntToHex(ptr->R.PC.W.l,4);
      Z80_AF->Text      = IntToHex(ptr->R.AF.W.l,4);
      Z80_BC->Text      = IntToHex(ptr->R.BC.W.l,4);
      Z80_DE->Text     = IntToHex(ptr->R.DE.W.l,4);
      Z80_HL->Text      = IntToHex(ptr->R.HL.W.l,4);
      Z80_IX->Text      = IntToHex(ptr->R.IX.W.l,4);
      Z80_IY->Text      = IntToHex(ptr->R.IY.W.l,4);
      Z80_SP->Text      = IntToHex(ptr->R.SP.W.l,4);
      Z80_FLAGS->Text  = IntToBin(ptr->R.AF.B.l);
      Z80_AAF->Text      = IntToHex(ptr->R.AF2.W.l,4);
      Z80_ABC->Text      = IntToHex(ptr->R.BC2.W.l,4);
      Z80_ADE->Text     = IntToHex(ptr->R.DE2.W.l,4);
      Z80_AHL->Text      = IntToHex(ptr->R.HL2.W.l,4);
      Z80_IM->Text     = IntToHex((int)ptr->R.IM,1);
      Z80_I->Text      = IntToHex((int)ptr->R.I,2);
      }
      break;
  }
  LampUpdates->Text = IntToStr(process->lamp_updates);
  ReelUpdates->Text = IntToStr(process->reel_updates);
  LEDUpdates->Text = IntToStr(process->led_updates);
  AlphaUpdates->Text = IntToStr(process->alpha_updates);
  SoundUpdates->Text = IntToStr(process->sound_updates);
  process->sound_updates = 0;
  updating = false;

}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::Display_RAM(void)
{
unsigned int addr;
unsigned int count, count2;
char *ptr;
char buffer[100];
int mem, i;

  if ( process != NULL ) {
    Data->Items->Clear();
    addr = StrToHex(MemAddress->Text);
    count = addr;
    for ( i = 0; i < 8; i++, count+=16 ) {
      ptr = buffer;
      ptr += sprintf(ptr, "%08X ", count);
      for ( count2 = 0; count2 < 16; count2++ ) {
        mem = process->getmemory(count2+count);
        if ( mem >= 0 )
          ptr+=sprintf(ptr, " %02X", mem);
        else
          ptr+=sprintf(ptr, " --");
      }
      ptr+=sprintf(ptr, "  ");
      for ( count2 = 0; count2 < 16; count2++ ) {
        unsigned char c = process->getmemory(count2+count);
        if ( isprint(c) )
          ptr+=sprintf(ptr, "%c", c);
        else
          ptr+=sprintf(ptr,".");
      }
      Data->Items->Add(buffer);
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::MemAddressChange(TObject *Sender)
{
unsigned int addr;

  updating = true;
  addr = StrToHex(MemAddress->Text);
  offset = addr % 16;
  ScrollBar1->Position = addr / 16;
  updating = false;
  Display_RAM();
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::WriteClick(TObject *Sender)
{
int addr;

  if ( process ) {
    addr = StrToHex(WriteAddress->Text);
    if ( DWordWise->Checked ) {
      process->setmemory(addr, StrToHex(Value->Text) >> 24);
      process->setmemory(addr+1, (StrToHex(Value->Text) >> 16) & 0xff);
      process->setmemory(addr+2, (StrToHex(Value->Text) >> 8) & 0xff);
      process->setmemory(addr+3, StrToHex(Value->Text) & 0xff);
    } else if ( WordWise->Checked ) {
      process->setmemory(addr, StrToHex(Value->Text) >> 8);
      process->setmemory(addr+1, StrToHex(Value->Text) & 0xff);
    } else
      process->setmemory(addr, StrToHex(Value->Text) & 0xff);
    Display_RAM();
  }

}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::FormShow(TObject *Sender)
{
  if ( process != NULL ) {
    m6809->Enabled = false;
    m6800->Enabled = false;
    m68000->Enabled = false;
    tms9995->Enabled = false;
    Z80->Enabled=false;
    switch ( process->board_type) {
      case BARCREST_MPU3:
        Registers->ActivePage = m6800;
        m6800->Enabled = true;
        break;
      case BARCREST_MPU4:
      case BFM_SCORPION2:
      case BFM_DOTMATRIX:
      case MAYGAY_M1A:
        Registers->ActivePage = m6809;
        m6809->Enabled = true;
        break;
      case BARCREST_MPU5:
      case BFM_SCORPION4:
        Registers->ActivePage = m68340;
        m68340->Enabled = true;
        break;
      case JPM_IMPACT:
        Registers->ActivePage = m68000;
        m68000->Enabled = true;
        break;
      case JPM_MPS2:
      case JPM_SYS80:
        Registers->ActivePage = tms9995;
        tms9995->Enabled = true;
        break;
      case ACE_SYSTEM1:
      case PROJECT_PROCONN:
        Registers->ActivePage = Z80;
        Z80->Enabled = true;
        break;
    }
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::CodeAddressChange(TObject *Sender)
{
char buffer[80];
int count;
int addr;

  if ( process != NULL ) {
    addr = StrToHex(CodeAddress->Text);
    Code->Items->Clear();
    for ( count = 0; count < 40; count++ ) {
      addr += process->dasm( addr, buffer);
      Code->Items->Add(buffer);
    }
  }

}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::StrToHex(String s, unsigned int *addr, unsigned int *mask)
{
int count, mask2;
char *ch_ptr;

  count = 0;
  mask2 = 0xffffffff;
  ch_ptr = s.c_str();
  if ( *ch_ptr ) {
    while ( *ch_ptr ) {
      if ( isxdigit(*ch_ptr) ) {
        count = count * 16 + ( *ch_ptr >= '0' &&
                               *ch_ptr <= '9' ? *ch_ptr-'0' :
                               toupper(*ch_ptr)-'A' + 10);
      } else if ( *ch_ptr == '*' ) {
        count = count * 16;
        mask2 = mask2 << 4;
      }
      ch_ptr++;
    }
  } else
    mask2 = 0;
  *addr = count;
  *mask = mask2;
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::CbReadClick(TObject *Sender)
{
  if ( process != NULL )
    process->readbp = CbRead->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::CbWriteClick(TObject *Sender)
{
  if ( process != NULL )
    process->writebp = CbWrite->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::Timer2Timer(TObject *Sender)
{
  if ( process != NULL ) {
    process->state = 1;
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::FastStepClick(TObject *Sender)
{
  if ( process != NULL ) {
    Timer2->Enabled = true;
    Stop->Enabled = true;
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ClearReadClick(TObject *Sender)
{
  if ( process ) {
    process->read_count = 0;
    ReadCount->Text = "0";
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ClearWriteClick(TObject *Sender)
{
  if ( process ) {
    process->write_count = 0;
    WriteCount->Text = "0";
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::CatchErrorsClick(TObject *Sender)
{
  if ( process ) {
    if ( CatchErrors->Checked )
      process->errors = true;
    else
      process->errors = false;
  }
}
//--------------------------------------------------------------------------

void __fastcall TDebugForm::TraceonClick(TObject *Sender)
{
  Trace->Enabled = Traceon->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ScrollBar1Change(TObject *Sender)
{
int addr = offset + ScrollBar1->Position * 16;

  if ( !updating )
    MemAddress->Text = IntToHex(addr,8);
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::ClearCyclesClick(TObject *Sender)
{
  if ( process ) {
    process->Total_cycles = 0;
    Cycles->Text = "0";
  }
}
//---------------------------------------------------------------------------

void __fastcall TDebugForm::SpeedButton1Click(TObject *Sender)
{
Byte value;

//  value = (Byte)StrToHex(Edit1->Text);
//  Form1->SendChar(value);
}
//---------------------------------------------------------------------------
int __fastcall TDebugForm::StrToHex(String s)
{
int count;
char *ch_ptr;

  count = 0;
  ch_ptr = s.c_str();
  if ( *ch_ptr ) {
    while ( *ch_ptr ) {
      if ( isxdigit(*ch_ptr) )
        count = count * 16 + ( *ch_ptr >= '0' &&
                               *ch_ptr <= '9' ? *ch_ptr-'0' :
                               toupper(*ch_ptr)-'A' + 10);
      ch_ptr++;
    }
    return count;
  } else
    return -1;
}
//---------------------------------------------------------------------------

String __fastcall TDebugForm::IntToBin(unsigned char value)
{
int count;
char buff[9];

  buff[8] = '\0';

  for ( count = 0; count < 8; count++ ) {
    if ( value & 128 )
      buff[count] = '1';
    else
      buff[count] = '0';
    value = value << 1;
  }

  return AnsiString(buff);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// v20.1 handlers
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FastStepTimerTimer(TObject *Sender)
{
  // V20TODO 451280 (23 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::locktopcClick(TObject *Sender)
{
  // V20TODO 4518a4 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::SearchClick(TObject *Sender)
{
  // V20TODO 4518ac (882 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FormClose(TObject *Sender, TCloseAction &Action)
{
  // V20TODO 451c20 (27 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::WatchClick(TObject *Sender)
{
  // V20TODO 451c3c (254 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FormResize(TObject *Sender)
{
  // V20TODO 451e58 (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddWatch1Click(TObject *Sender)
{
  // V20TODO 45204c (56 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::SaveAnnotationClick(TObject *Sender)
{
  // V20TODO 452d38 (263 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::TypeChange(TObject *Sender)
{
  // V20TODO 452238 (42 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::CreateWatchClick(TObject *Sender)
{
  // V20TODO 452264 (254 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::SaveWatchClick(TObject *Sender)
{
  // V20TODO 452364 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::LoadWatchClick(TObject *Sender)
{
  // V20TODO 452508 (664 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DeleteWatchClick(TObject *Sender)
{
  // V20TODO 4527b0 (72 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::SaveToFile1Click(TObject *Sender)
{
  // V20TODO 4527f8 (612 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::Panel1Resize(TObject *Sender)
{
  // V20TODO 452a5c (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddClick(TObject *Sender)
{
  // V20TODO 452a64 (723 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::LoadAnnotationClick(TObject *Sender)
{
  // V20TODO 452e40 (364 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::HexViewer1Click(TObject *Sender)
{
  // V20TODO 452fac (65 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FormDestroy(TObject *Sender)
{
  // V20TODO 452ff0 (191 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::Save1Click(TObject *Sender)
{
  // V20TODO 4530d4 (828 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddReadBPClick(TObject *Sender)
{
  // V20TODO 453410 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddWriteBPClick(TObject *Sender)
{
  // V20TODO 453544 (6 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::Load1Click(TObject *Sender)
{
  // V20TODO 453678 (1768 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::EnableAll2Click(TObject *Sender)
{
  // V20TODO 453d60 (446 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DeleteAll1Click(TObject *Sender)
{
  // V20TODO 453f20 (787 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::ClearExecuteClick(TObject *Sender)
{
  // V20TODO 4512dc (72 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddReadBP1Click(TObject *Sender)
{
  // V20TODO 454260 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddWriteBP1Click(TObject *Sender)
{
  // V20TODO 4542c4 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::AddExecuteBP1Click(TObject *Sender)
{
  // V20TODO 454328 (97 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DeleteBPClick(TObject *Sender)
{
  // V20TODO 45438c (527 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DisplayCodeClick(TObject *Sender)
{
  // V20TODO 4545f4 (192 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DisplayMemoryClick(TObject *Sender)
{
  // V20TODO 4546b4 (101 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::Splitter1Moved(TObject *Sender)
{
  // V20TODO 45471c (33 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::DisplayBP1Click(TObject *Sender)
{
  // V20TODO 454740 (290 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::RegistersChange(TObject *Sender)
{
  // V20TODO 454b80 (108 bytes)
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FormatText(TObject *Sender)
{
  // V20TODO 454c78 (436 bytes) signature assumed
}
//---------------------------------------------------------------------------
void __fastcall TDebugForm::FormMouseWheel(TObject *Sender, TShiftState Shift, int WheelDelta, TPoint &MousePos, bool &Handled)
{
  // V20TODO 4551bc (164 bytes)
}
//---------------------------------------------------------------------------
