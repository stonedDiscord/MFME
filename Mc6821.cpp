//
//
//	mc6821.cpp
//
//	(C) C.J.Wren 2000
//
//  Addresses in comments refer to MFME v20.1
//

#include "typedefs.h"
#include "mc6821.h"
#include "diag.h"

//---------------------------------------------------------------------------
mc6821::mc6821()                                                    // 5b5640
{
    irq_ptr = NULL;
    id = 0;
	reset();
}
//---------------------------------------------------------------------------
void mc6821::set_irq(Byte Aid, unsigned int *Airq_ptr)              // 5b5674
{
    id = Aid;
    irq_ptr = Airq_ptr;
}
//---------------------------------------------------------------------------
void mc6821::reset()                                                // 5b567c
{
	cra = 0;		// Clear Control Reg A
	crb = 0;		// Clear Control Reg B
	Dda = 0;		// Port A set to input
	Ddb = 0;		// Port B set to input
	ora = 0;		// Clear output reg A
	orb = 0;		// Clear output reg B
	cb2 = cb1 = ca2 = ca1 = 0;
	cb2_changed = ca2_changed = false;
	cb2_strobed = ca2_strobed = false;
	orb_changed = ora_changed = 0;
	ora_in = 0;
	orb_in = 0;
    ca2_in = 1;
    cb2_in = 1;
    irq = 0;
    irqb = false;
    irqa = false;
    if ( irq_ptr )
      *irq_ptr &= ~(3 << (id * 2));
}
//---------------------------------------------------------------------------
Byte mc6821::read(Word offset)                                      // 5b56f4
{
Byte ret;

    ca2_strobed = false;
	switch ( offset & 3 ) {
   	  case 0:
		if ( cra & 4 ) {
		  ret = ( ora & Dda ) | ( ~Dda & ora_in );
          cra &= 0x3f;
          update_irqa();
          if ( (cra & 0x30) == 0x20 ) {
            DataWindow->AddMessage(0xb0, "PIA%d Read Strobe ora %02x", id, ret);
            ca2_strobed = true;
            set_ca2(0);
          }
        } else
          ret = Dda;
		break;
	  case 1:
		ret = cra;
		break;
	  case 2:
		if ( crb & 4 ) {
          ret = ( orb & Ddb ) | ( ~Ddb & orb_in );
          crb &= 0x3f;
          update_irqb();
		} else
          ret = Ddb;
		break;
	  case 3:
		ret = crb;
		break;
	}
	return ret;
}
//---------------------------------------------------------------------------
void mc6821::set_ca1(Byte val)                                      // 5b57b0
{
  val = val ? 1 : 0;
  if ( val != ca1 ) {
    ca1 = val;
    if ( ((cra & 2) && ca1) || (!(cra & 2) && !ca1) ) {
      cra |= 0x80;
      update_irqa();
      if ( ca2_strobed && (cra & 0x38) == 0x20 ) {
        DataWindow->AddMessage(0xb0, "PIA%d Read Strobe ca1 transition", id);
        ca2_strobed = false;
        set_ca2(1);
      }
    }
  }
}
//---------------------------------------------------------------------------
void mc6821::set_ca2(Byte val)                                      // 5b5824
{
  val = val ? 1 : 0;
  ca2_in = val;
  if ( val != ca2 ) {
    ca2 = val;
    if ( ((cra & 0x10) && ca2) || (!(cra & 0x10) && !ca2) ) {
      cra |= 0x40;
      update_irqa();
    }
  }
}
//---------------------------------------------------------------------------
void mc6821::set_cb1(Byte val)                                      // 5b5854
{
  val = val ? 1 : 0;
  if ( val != cb1 ) {
    cb1 = val;
    if ( ((crb & 2) && cb1) || (!(crb & 2) && !cb1) ) {
      crb |= 0x80;
      update_irqb();
      if ( cb2_strobed && (crb & 0x38) == 0x20 ) {
        DataWindow->AddMessage(0xb0, "PIA%d Write Strobe cb1 transition", id);
        cb2_strobed = false;
        set_cb2(1);
      }
    }
  }
}
//---------------------------------------------------------------------------
void mc6821::set_cb2(Byte val)                                      // 5b58cc
{
  val = val ? 1 : 0;
  cb2_in = val;
  if ( val != cb2 ) {
    cb2 = val;
    if ( ((crb & 0x10) && cb2) || (!(crb & 0x10) && !cb2) ) {
      crb |= 0x40;
      update_irqb();
    }
  }
}
//---------------------------------------------------------------------------
void mc6821::write(Word offset, Byte val)                           // 5b5900
{
	orb_changed = ora_changed = 0;
    cb2_changed = ca2_changed = false;
    orb_updated = ora_updated = cb2_updated = ca2_updated = false;
    cb2_strobed = false;
	switch ( offset & 3 ) {
	case 0:
      if ( cra & 4 ) {
        ora_updated = true;
        ora_changed = ( ora ^ val ) & Dda;
        ora = val;
      } else {
        // Pins switched between input (pulled up) and a low output
        ora_changed = ( ~Dda & val & ~ora ) | ( ~ora & Dda & ~val );
        ora_updated = ora_changed != 0;
        Dda = val;
      }
      break;
	case 1:
      cra = ( cra & 0xc0 ) | ( val & 0x3f );
      if ( val & 0x20 ) {  // Output
        if ( val & 0x10 ) {
          ca2_strobed = false;
          ca2_updated = true;
          if ( cra & 0x08 ) {
            if ( !ca2 )
              ca2_changed = true;
            ca2 = 1;
          } else {
            if ( ca2 )
              ca2_changed = true;
            ca2 = 0;
          }
        } else if ( cra & 0x08 )
          DataWindow->AddMessage(0xb0, "PIA%d Read Strobe E restore mode not supported %02x", id, cra & 0x38);
      } else {      // Input
        if ( ca2 != ca2_in ) {
          ca2_updated = true;
          ca2_changed = true;
        }
        ca2 = ca2_in;
      }
      update_irqa();
      break;
	case 2:
      if ( crb & 4 ) {
        orb_updated = true;
        orb_changed = ( orb ^ val ) & Ddb;
        orb = val;
        if ( (crb & 0x30) == 0x20 ) {
          cb2_strobed = true;
          DataWindow->AddMessage(0xb0, "PIA%d Write Strobe orb %02x", id, val);
          set_cb2(0);
        }
      } else {
        orb_changed = ( ~Ddb & val & ~orb ) | ( ~orb & Ddb & ~val );
        orb_updated = orb_changed != 0;
        Ddb = val;
      }
      break;
	case 3:
      crb = ( crb & 0xc0 ) | ( val & 0x3f );
      if ( val & 0x20 ) {  // Output
        if ( val & 0x10 ) {
          cb2_strobed = false;
          cb2_updated = true;
          if ( crb & 0x08 ) {
            if ( !cb2 )
              cb2_changed = true;
            cb2 = 1;
          } else {
            if ( cb2 )
              cb2_changed = true;
            cb2 = 0;
          }
        } else if ( crb & 0x08 )
          DataWindow->AddMessage(0xb0, "PIA%d Write Strobe E restore  mode not supported %02x", id, crb & 0x38);
      }
      update_irqb();
      break;
	}
}
//---------------------------------------------------------------------------
void mc6821::update_irqa(void)                                      // 5b5b40
{
  if ( (cra & 0x81) == 0x81 || (cra & 0x68) == 0x48 ) {
    irqa = true;
    irq |= 1;
    if ( irq_ptr )
      *irq_ptr |= 1 << (id * 2);
  } else {
    irqa = false;
    irq &= ~1;
    if ( irq_ptr )
      *irq_ptr &= ~(1 << (id * 2));
  }
}
//---------------------------------------------------------------------------
void mc6821::update_irqb(void)                                      // 5b5ba4
{
  if ( (crb & 0x81) == 0x81 || (crb & 0x68) == 0x48 ) {
    irqb = true;
    irq |= 2;
    if ( irq_ptr )
      *irq_ptr |= 2 << (id * 2);
  } else {
    irqb = false;
    irq &= ~2;
    if ( irq_ptr )
      *irq_ptr &= ~(2 << (id * 2));
  }
}
//---------------------------------------------------------------------------
