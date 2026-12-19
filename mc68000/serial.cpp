//---------------------------------------------------------------------------

#include <stdio.h>
#include "Diag.h"
#include "serial.h"
#include "shared.h"

//---------------------------------------------------------------------------

void serial_module::write(uint offset, uint8 value)
{
  switch ( offset ) {
    case 0x0:
      mcr = ( value << 8 ) | ( mcr & 0xff);
      break;
    case 0x1:
      mcr = ( mcr & 0xff00 )  | ( value & 0xff);
      break;
    case 0x4:
      ilr = value;
      break;
    case 0x5:
      ivr = value;
      break;
    case 0x10:
      mr1a = value;
      break;
    case 0x11:
      csra = value;
      break;
    case 0x12:
      cra = value;
      if ( value & 1 ) {
        RxA = true;
      }
      if ( value & 2 ) {
        RxA = false;
      }
      if ( (value & 4) && TxA == false ) {
        TxA = true;
        isr |= TxRDYA;
        sra |= (TxRDY + TxEMP);
        if ( opcr & 0x40 )
          op &= 0xbf;
      }
      if ( (value & 8) && TxA == true ) {
        TxA = false;
        isr &= ~TxRDYA;
        sra &= ~TxRDY;
        if ( opcr & 0x40 )
          op |= 0x40;
      }
      switch ( value >> 4 ) {
        case 2:
          RxA = false;
          break;
        case 3:
          TxA = false;
          sra &= ~TxRDY;
          isr &= ~TxRDYA;
          if ( opcr & 0x40 )
            op |= 0x40;
          break;
        case 4:
          sra &= 0x0f; // Reset Error Status
          break;
        case 5:
          isr &= ~(DBA + DBB);
          break;
        case 6:
          // Start Break;
          break;
        case 7:
          // Stop Break
          break;
        case 8:
          rtsa = 1; // Assert RTS
          break;
        case 9:
          rtsa = 0;
          break;
      }
      break;
    case 0x13:
      tba = value;
      if ( (mr2a & 0x80) == 0x80 ) { // Local Loopback
        fifoA[fifo_countA++] = tba;
        sra |= RxRDY;
        isr |= RxRDYA;
        if ( opcr & 0x40 )
          op |= 0x40;  // T-RDYa
        if ( opcr & 0x10 )
          op &= 0xef;  // R-RDYa
        if ( fifo_countA > 2 ) {
          sra |= FFULL;
          if ( fifo_countA > 3 )
            fifo_countA = 3;
        }
      } else {
        sra &= ~(TxRDY + TxEMP);
        if ( opcr & 0x40 )
          op |= 0x40;  // T-RDYa
        isr &= ~TxRDYA; // T-RDYa
        printf("Char transmitted %d\n", tba);
      }
      break;
    case 0x14:
      acr = value;
      break;
    case 0x15:
      ier = value;
      break;
    case 0x18:
      mr1b = value;
      break;
    case 0x19:
      csrb = value;
      break;
    case 0x1a:
      crb = value;
      if ( value & 1 ) {
        RxB = true;
      }
      if ( value & 2 ) {
        RxB = false;
      }
      if ( (value & 4) && TxB == false ) {
        TxB = true;
        isr |= TxRDYB;
        srb |= (TxRDY + TxEMP);
        if ( opcr & 0x80 )
          op &= 0x7f;
      }
      if ( (value & 8) && TxB == true ) {
        TxB = false;
        isr &= ~TxRDYB;
        srb &= ~TxRDY;
        if ( opcr & 0x80 )
          op |= 0x80;
      }
      switch ( value >> 4 ) {
        case 2:
          RxB = false;
          break;
        case 3:
          TxB = false;
          srb &= ~TxRDY;
          isr &= ~TxRDYB;
          if ( opcr & 0x80 )
            op |= 0x80;
          break;
        case 4:
          srb &= 0x0f; // Reset Error Status
          break;
        case 5:
          isr &= ~(DBA + DBB);
          break;
        case 6:
          // Start Break;
          break;
        case 7:
          // Stop Break
          break;
        case 8:
          rtsb = 1; // Assert RTS
          break;
        case 9:
          rtsb = 0;
          break;
      }
      break;
    case 0x1b:
      tbb = value;
      if ( (mr2b & 0x80) == 0x80 ) { // Local Loopback
        fifoB[fifo_countB++] = tbb;
        srb |= RxRDY;
        isr |= RxRDYB;
        if ( opcr & 0x80 )
          op |= 0x80;  // T-RDYb
        if ( opcr & 0x20 )
          op &= 0xdf;  // R-RDYb
        if ( fifo_countB > 2 ) {
          srb |= FFULL;
          if ( fifo_countB > 3 )
            fifo_countB = 3;
        }
      } else {
        srb &= ~(TxRDY + TxEMP);
        if ( opcr & 0x80 )
          op |= 0x80;  // T-RDYa
        isr &= ~TxRDYB; // T-RDYa
        printf("Char transmitted %d\n", tbb);
      }
      break;
    case 0x1d:
      opcr = value;
      if ( opcr & 0x40 ) {
        if ( sra & 4 )
          op &= 0xbf;
        else
          op |= 0x40;
      }
      if ( opcr & 0x10 ) {
        if ( sra & 2 )
          op &= 0xef;
        else
          op |= 0x10;
      }
      if ( opcr & 0x80 ) {
        if ( sra & 4 )
          op &= 0x7f;
        else
          op |= 0x80;
      }
      if ( opcr & 0x20 ) {
        if ( sra & 2 )
          op &= 0xdf;
        else
          op |= 0x20;
      }
      break;
    case 0x1e:
      op |= value;
      break;
    case 0x1f:
      op &= ~value;
      break;
    case 0x20:
      mr2a = value;
      break;
    case 0x21:
      mr2b = value;
      break;
  }
}

uint serial_module::read8(uint offset)
{
uint8 value;

  switch ( offset ) {
    case 0x0:
      value = mcr >> 8;
      break;
    case 0x1:
      value = mcr & 0xff;
      break;
    case 0x4:
      value = ilr;
      break;
    case 0x5:
      value = ivr;
      break;
    case 0x10:
      value = mr1a;
      break;
    case 0x11:
      value = sra;
      break;
    case 0x13:
      value = fifoA[0];
      fifoA[0] = fifoA[1];
      fifoA[1] = fifoA[2];
      fifoA[2] = fifoA[3];
      if ( fifo_countA )
        fifo_countA--;
      if ( !fifo_countA ) {
        sra &= ~RxRDY; // Clear RxRDY
        isr &= ~RxRDYA;
        if ( opcr & 0x10 )
          op |= 0x10;
        if ( (mr2a & 0x80) == 0x80 ) {
          if ( opcr & 0x40 )
            op &= 0xbf;
        }
      }
      sra &= ~FFULL;
      break;
    case 0x14:
      value = ipcr;
      break;
    case 0x15:
      value = isr;
      break;
    case 0x18:
      value = mr1b;
      break;
    case 0x19:
      value = srb;
      break;
    case 0x1b:
      value = fifoB[0];
      fifoB[0] = fifoB[1];
      fifoB[1] = fifoB[2];
      fifoB[2] = fifoB[3];
      if ( fifo_countB )
        fifo_countB--;
      if ( !fifo_countB ) {
        srb &= ~RxRDY; // Clear RxRDY
        isr &= ~RxRDYB;
        if ( opcr & 0x20 )
          op |= 0x20;
        if ( (mr2b & 0x80) == 0x80 ) {
          if ( opcr & 0x80 )
            op &= 0x7f;
        }
      }
      srb &= ~FFULL;
      break;
    case 0x1d:
      value = ip;
      break;
    case 0x20:
      value = mr2a;
      break;
    case 0x21:
      value = mr2b;
      break;
    default:
      printf("Illegal access\n");
  }
  return value;
}

void serial_module::reset(void)
{
  mr1a = mr1b = 0;
  csra = csrb = 0;
  sra = srb = 0;
  cra = crb = 0;
  tba = tbb = 0;
  rba = rbb = 0;
  mcr = 0;
  ilr = 0;
  ivr = 0;
  acr = 0;
  ipcr = 0;
  ier = 0;
  isr = 0;
  opcr = 0;
  op = 0;
  ip = 0;
  mr2a = 0;
  mr2b = 0;
  txa = 0;
  TxA = RxA = false;
  TxB = RxB = false;
  buffposA = lenA = buffposB = lenB =0;
  fifo_countA = fifo_countB =0;
  opto = 0x1e;
  roto = 0x1;
  roto2 = 0x1e;
  reelpos = 0x5e;
}

void serial_module::tick(uint num_clks)
{
uint8 unit, flag;

  if ( txa ) {
    txa--;
    if ( !txa && (sra & TxRDY) ) {
      sra |= TxEMP; // TEmp
      lenA = buffposA;
      buffposA = 0;
      if ( mr2a & 0x20 ) {
        TxA = false;
        rtsa = 0;
        isr &= ~TxRDYA;
        sra &= ~TxRDY;
        if ( opcr & 0x40 )
          op |= 0x40;
      }
      printf("Timed out\n"); // Timed out
    }
  } else {
    if ( (sra & TxRDY) == 0 && TxA ) {
      bufferA[buffposA++] = tba;
      txa = 100;  //100
      sra |= TxRDY;
      op &= ~0x40;
      isr |= TxRDYA;
    }
  }
  if ( txb ) {
    txb--;
    if ( !txb && (srb & TxRDY) ) {
      srb |= TxEMP; // TEmp
      lenB = buffposB;
      buffposB = 0;
      if ( mr2b & 0x20 ) {
        TxB = false;
        rtsb = 0;
        isr &= ~TxRDYB;
        srb &= ~TxRDY;
        if ( opcr & 0x80 )
          op |= 0x80;
      }
      printf("Timed out\n"); // Timed out
    }
  } else {
    if ( (srb & TxRDY) == 0 && TxB ) {
      bufferB[buffposB++] = tbb;
      txb = 100;
      srb |= TxRDY;
      op &= ~0x80;
      isr |= TxRDYB;
    }
  }
  messageA = false;
  if ( !rtsa && lenA ) {
    messageA = true;
    if ( send_countA )
      printf("Oops message is still being sent!\n");
//    printf("Received Message\n");
    if ( bufferA[0] == 0x7f ) {
      char fred[50];
      String line = "-> ";
      for ( int f = 0; f < lenA; f++ ) {
        sprintf(fred," %02X", bufferA[f]);
        line += AnsiString(fred);
      }
      DataWindow->AddMessage(AnsiString(line), bufferA[1]);
      for ( int i = 0; i < lenA - 1; i++ )
        if ( bufferA[i] == 0x7f && bufferA[i+1] == 0x7f ) {
          for ( int j = i; j < lenA - 1; j++ )
            bufferA[j] = bufferA[j+1];
          lenA--;
        }
      unit = (bufferA[1] & 0xf0) >> 4;
      flag = bufferA[1] >> 1;
      if ( unit == 1 /*|| flag > 0 */)
        return;
      if ( unit < 2 ) {
        send_buffA[0] = 0x7f;
        send_buffA[1] = bufferA[1];
        switch ( bufferA[2] ) {
          default:
            send_buffA[2] = 0x00;
            cksum(send_buffA, 2);
            send_countA = 5;
            send_posA = 0;
            send_delayA = 0;
            break;
        case 0: // Reset ?
//            send_buffA[2] = 0x00;
//            cksum(send_buffA, 2);
//            send_countA = 5;
            send_buffA[2] = 0xf1;
            send_buffA[3] = 0xf0;
            cksum(send_buffA, 3);
            send_countA = 6;
            send_posA = 0;
            send_delayA = 0;
            break;
          case 0x70:
            switch ( bufferA[3] ) {
              case 0x0c:  // Version Info
                send_buffA[2] = 0x02;
                send_buffA[3] = opto;//0x1e;
                send_buffA[4] = roto;//0x1f;
                cksum(send_buffA, 4);
                send_countA = 7;
                send_posA = 0;
                send_delayA = 0;
                break;
              case 0x0d:
                send_buffA[2] = 0x02;
                send_buffA[3] = opto;
                send_buffA[4] = roto2;
                cksum(send_buffA, 4);
                send_countA = 7;
                send_posA = 0;
                send_delayA = 0;
                break;
            }
            break;
          case 0xb0:
          case 0xb1:
          case 0xb2:
          case 0xb3:
          case 0xb4:
          case 0xb5:
          case 0xb6:
          case 0xb7:
          case 0xb8:
          case 0xb9:
          case 0xba:
          case 0xbb:
          case 0xbc:
          case 0xbd:
          case 0xbe:
          case 0xbf:
            if ( unit == 0 ) {
              send_buffA[2] = 0x02;
              send_buffA[3] = matrix[4 + 2 * flag];
              send_buffA[4] = matrix[5 + 2 * flag];
              cksum(send_buffA, 4);
              send_countA = 7;
              send_posA = 0;
              send_delayA = 0;
            } else {
              send_buffA[2] = 0x00;
              cksum(send_buffA, 2);
              send_countA = 5;
              send_posA = 0;
              send_delayA = 0;
            }
            break;
          case 0xd0:
            send_buffA[2] = 0x01;
            send_buffA[3] = 0x80;
            cksum(send_buffA, 3);
            send_countA = 6;
            send_posA = 0;
            send_delayA = 0;
            break;
          case 0xa0:
          case 0xa1:
          case 0xa2:
          case 0xa3:
          case 0xa4:
          case 0xa5:
          case 0xa6:
          case 0xa7:
          case 0xa8:
          case 0xa9:
          case 0xaa:
          case 0xab:
          case 0xac:
          case 0xad:
          case 0xae:
          case 0xaf:
            if ( unit == 1 ) {
              if ( bufferA[2] == 0xa1 ) {
                send_buffA[2] = 0x02;
                send_buffA[3] = 0xff;
                send_buffA[4] = reelpos;
                cksum(send_buffA, 4);
                send_countA = 7;
                send_posA = 0;
                send_delayA = 0;
              } else {
                send_buffA[2] = 0x00;
                cksum(send_buffA, 2);
                send_countA = 5;
                send_posA = 0;
                send_delayA = 0;
              }
            } else {
              send_buffA[2] = 0x00;
              cksum(send_buffA, 2);
              send_countA = 5;
              send_posA = 0;
              send_delayA = 0;
            }
            break;
          case 0x9e:
            if ( unit == 1 ) {
              if ( bufferA[3] == 4 ) {
                roto = 0x1f;
                roto2 = 0x1f;
              }
              roto2 &= ~(0x10 >> ( 4 - bufferA[3]));
            }
            send_buffA[2] = 0x00;
            cksum(send_buffA, 2);
            send_countA = 5;
            send_posA = 0;
            send_delayA = 0;
            break;
          case 0x98:
            if ( unit == 1 ) {
              if ( bufferA[3] == 4 ) {
                opto = 0;
                roto = 0x1f;
                roto2 = 0x1f;
                reelpos = 0;
              }
            }
            send_buffA[2] = 0x00;
            cksum(send_buffA, 2);
            send_countA = 5;
            send_posA = 0;
            send_delayA = 0;
            break;
          case 0xf1:
            switch ( bufferA[3] ) {
              case 0x12:  // Version Info
                send_buffA[2] = 0x03;
                if ( unit == 0 ) {
                  send_buffA[3] = 0x01;
                  send_buffA[4] = 0x00;
                  send_buffA[5] = 0x03;
                } else {
                  send_buffA[3] = 0x01;
                  send_buffA[4] = 0x00;
                  send_buffA[5] = 0x03;
                }
                cksum(send_buffA, 5);
                send_countA = 8;
                send_posA = 0;
                send_delayA = 0;
                break;
              case 0xfa:
                if ( unit == 1 ) {
                  send_buffA[2] = 0x04;
                  send_buffA[3] = 0x00;
                  send_buffA[4] = 0xe0;
                  send_buffA[5] = 0xd8;
                  send_buffA[6] = 0xe0;
                  cksum(send_buffA, 6);
                  send_countA = 9;
                  send_posA = 0;
                  send_delayA = 0;
                }
                break;
              case 0xfd:
                if ( unit == 1 ) {
                  send_buffA[2] = 0x02;
                  send_buffA[3] = 0x00;
                  send_buffA[4] = 0x12;
                  cksum(send_buffA, 4);
                  send_countA = 7;
                  send_posA = 0;
                  send_delayA = 0;
                } else {
                  send_buffA[2] = 0x00;
                  cksum(send_buffA, 2);
                  send_countA = 5;
                  send_posA = 0;
                  send_delayA = 0;
                }
                break;
              default:
                printf("Unrecognised\n");
                send_buffA[2] = 0x00;
                cksum(send_buffA, 2);
                send_countA = 5;
                send_posA = 0;
                send_delayA = 0;
                break;
            }
            break;
          }
      }
    }

//    len = 0;
    if ( send_countA ) {
      char fred[50];
      String line = "<- ";
      for ( int f = 0; f < send_countA; f++ ) {
        sprintf(fred," %02X", send_buffA[f]);
        line += AnsiString(fred);
      }
      DataWindow->AddMessage(line, bufferA[1]);
    }
  }
  if ( !rtsa && send_countA ) {
    if ( !send_delayA ) {
      send_char(send_buffA[send_posA++]);
      send_countA--;
      send_delayA = 100;
    } else
      send_delayA--;
  }
}

void serial_module::SendMessage(uint8 *message, int length)
{
char fred[50], *ch, *ch2;
String line = "<- ";
int newlength;

  for ( int f = 0; f < length; f++ ) {
    sprintf(fred," %02X", message[f]);
    line += AnsiString(fred);
  }
  DataWindow->AddMessage(line, message[1]);
  newlength = length;
  ch = fred;
  ch2 = message;
  *ch++ = *ch2++;
  for ( int i = 1; i < length; i++ ) {
    *ch++ = *ch2;
    if ( *ch2 == 0x7F ) {
      *ch++ = 0x7F;
      newlength++;
    }
    ch2++;
  }

  send_countA = newlength;
  memcpy( send_buffA, fred, newlength);
  send_posA = 0;
  send_char(send_buffA[send_posA++]);
  send_countA--;
  send_delayA = 100;
}

void serial_module::send_char(uint8 ch)
{
  fifoA[fifo_countA++] = ch;
  sra |= RxRDY;
  isr |= RxRDYA;
  if ( opcr & 0x10 )
    op &= 0x10;  // rxRDY
  if ( fifo_countA > 2 )
    sra |= FFULL;
  if ( fifo_countA > 3 )
    fifo_countA = 3;
}

void serial_module::cksum(uint8 *buff, int length)
{
int loop;

  total = 0;
  buff++;
  roll(0x9b);
  roll(0xd9);
  for ( loop = 0; loop < length; loop++ )
    roll(*buff++);
  *buff++ = total & 0xff;
  roll(total & 0xff);
  *buff = total & 0xff;
}

void serial_module::roll(uint8 value)
{
int count;

    for ( count = 0; count < 8; count++ ) {
      if ( ( total ^ value) & 0x1 )
        total = (total >> 1) ^ 0xa001;
      else
        total = total >> 1;
      value = value >> 1;
    }
}

