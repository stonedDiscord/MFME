//---------------------------------------------------------------------------
#include <vcl\vcl.h>
#pragma hdrstop

//---------------------------------------------------------------------------
USEFORM("interface.cpp", Form1);
USERES("MFME.res");
USEUNIT("Alpha.cpp");
USEUNIT("Lamp.cpp");
USEUNIT("Ls138.cpp");
USEUNIT("Mc6809.cpp");
USEUNIT("Mc6809in.cpp");
USEUNIT("Mc6821.cpp");
USEUNIT("Mc6840.cpp");
USEUNIT("Meter.cpp");
USEUNIT("Reels.cpp");
USEUNIT("Triac.cpp");
USEUNIT("mpu4.cpp");
USEFORM("property.cpp", PropertiesForm);
USEUNIT("dis6809.cpp");
USEUNIT("led.cpp");
USEUNIT("rs232.cpp");
USEFORM("reeleditor.cpp", Editor);
USEUNIT("m6376.cpp");
USEUNIT("scn68681.cpp");
USEFORM("credits.cpp", Credit);
USEUNIT("hopper.cpp");
USEFORM("configuration.cpp", Config);
USEUNIT("mpu3.cpp");
USEUNIT("Mc6800.cpp");
USEUNIT("various.cpp");
USEUNIT("system.cpp");
USEUNIT("6800dasm.cpp");
USEFORM("iomonitor.cpp", IOMonitor);
USEFORM("chredit.cpp", ChrEditor);
USEUNIT("sample.cpp");
USELIB("bcb\ecl\Lib\C++ Builder 5\ECLPackb5.lib");
USEFORM("samples.cpp", Sampler);
USEUNIT("asic.cpp");
USEUNIT("jpmhopper.cpp");
USEUNIT("JPMReels.cpp");
USEUNIT("pic.cpp");
USEUNIT("mc68000\m68kops.cpp");
USEUNIT("mc68000\m68000.cpp");
USEUNIT("mc68000\serial.cpp");
USEUNIT("mc68000\sim40.cpp");
USEUNIT("mc68000\timer.cpp");
USEUNIT("mc68000\d68k.cpp");
USEUNIT("mc68000\dma.cpp");
USEUNIT("mc68000\m68kcpu.cpp");
USEUNIT("mc68000\m68kopac.cpp");
USEUNIT("mc68000\m68kopdm.cpp");
USEUNIT("mc68000\m68kopnz.cpp");
USEUNIT("mpu5.cpp");
USEUNIT("impact.cpp");
USEUNIT("scn68681b.cpp");
USEFORM("Debug.cpp", DebugForm);
USEFORM("snap.cpp", SnapForm);
USEUNIT("MC68000\SIM.CPP");
USEUNIT("scorpion4.CPP");
USEUNIT("MC68000\68307Timer.CPP");
USEUNIT("ym2413.cpp");
USEUNIT("reel5.CPP");
USEUNIT("Components\Alphadisplay.cpp");
USEUNIT("Components\Reelunit.cpp");
USEFORM("band.cpp", LoadBandForm);
USEUNIT("m1a.cpp");
USEUNIT("I8279.cpp");
USEUNIT("ay8910.cpp");
USEUNIT("m1a6376.cpp");
USEUNIT("CanvasPanel.cpp");
USEUNIT("TMS\tms99xx.cpp");
USEUNIT("mps2.cpp");
USEFORM("Diag.cpp", DataWindow);
USEUNIT("ppi8255.cpp");
USEUNIT("TMS\tms9902.cpp");
USEUNIT("sn76496.cpp");
USEUNIT("COMPONENTS\DiscReel.cpp");
USEFORM("createband.cpp", CreateBandForm);
USEUNIT("COMPONENTS\FancyReel.cpp");
USEUNIT("Z80\z80.cpp");
USEUNIT("ace1.cpp");
USEUNIT("scorpion2.cpp");
USEUNIT("dotmatrix.cpp");
USEUNIT("Components\matrixdisplay.cpp");
USEUNIT("BFMAlpha.cpp");
USEUNIT("MC68000\68307serial.cpp");
USEUNIT("MC68000\mbus.cpp");
USEUNIT("sec.cpp");
USEUNIT("sys80.cpp");
USEUNIT("bfmhopper.cpp");
USEFORM("secmeter.cpp", SECForm);
USEUNIT("serialhopper.cpp");
USEUNIT("Components\matrixalpha.cpp");
USEUNIT("Components\bfmleddisplay.cpp");
USEUNIT("BFMColourLED.cpp");
USEUNIT("space.cpp");
USEUNIT("Components\BandReel.cpp");
USEUNIT("shared.cpp");
USEUNIT("proconn.cpp");
USEUNIT("Z80\z80support.cpp");
USEUNIT("ecoinsnd.cpp");
USELIB("C:\Source\dx8libs\dxguid.lib");
USELIB("C:\Source\dx8libs\dsound.lib");
USEUNIT("electrocoin.cpp");
USEUNIT("xmlwriter.cpp");
//---------------------------------------------------------------------------
WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    static const int SAVE_MAME_LAYOUT = 1;

    HANDLE mHandle = CreateMutex(NULL,true,"MFME");
    if ( GetLastError() == ERROR_ALREADY_EXISTS )
      return 0;

	try
	{
		Application->Initialize();
        Application->Title = "MFME";
        //if(!SAVE_MAME_LAYOUT)
        {
            Application->CreateForm(__classid(TForm1), &Form1);
         Application->CreateForm(__classid(TConfig), &Config);
         Application->CreateForm(__classid(TIOMonitor), &IOMonitor);
         Application->CreateForm(__classid(TSnapForm), &SnapForm);
         Application->CreateForm(__classid(TLoadBandForm), &LoadBandForm);
         Application->CreateForm(__classid(TCreateBandForm), &CreateBandForm);
         Application->CreateForm(__classid(TDataWindow), &DataWindow);
         Application->CreateForm(__classid(TSECForm), &SECForm);
         Application->CreateForm(__classid(TForm1), &Form1);
         }
        Application->Run();
	}
	catch (Exception &exception)
	{
		Application->ShowException(&exception);
	}
    if ( mHandle )
      CloseHandle(mHandle);
	return 0;
}
//---------------------------------------------------------------------------



