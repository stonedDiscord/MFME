object VideoViewerForm: TVideoViewerForm
  Left = 0
  Top = 0
  Caption = 'Video RAM Viewer'
  ClientHeight = 601
  ClientWidth = 1393
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poScreenCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object SpeedButton1: TSpeedButton
    Left = 124
    Top = 516
    Width = 71
    Height = 25
    OnClick = SpeedButton1Click
  end
  object SpeedButton2: TSpeedButton
    Left = 784
    Top = 516
    Width = 71
    Height = 25
    OnClick = SpeedButton2Click
  end
  object SpeedButton3: TSpeedButton
    Left = 784
    Top = 547
    Width = 71
    Height = 25
    OnClick = SpeedButton3Click
  end
  object SpeedButton4: TSpeedButton
    Left = 784
    Top = 574
    Width = 71
    Height = 25
    OnClick = SpeedButton4Click
  end
  object Image321: TImage32
    Left = 16
    Top = 14
    Width = 640
    Height = 480
    Bitmap.StretchFilter = sfLinear
    BitmapAlign = baTopLeft
    CheckerBoard = True
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smStretch
    TabOrder = 0
  end
  object Edit1: TEdit
    Left = 16
    Top = 516
    Width = 83
    Height = 21
    TabOrder = 1
    Text = '10000'
  end
  object Edit2: TEdit
    Left = 676
    Top = 520
    Width = 85
    Height = 21
    TabOrder = 2
    Text = '13c000'
  end
  object Image322: TImage32
    Left = 672
    Top = 14
    Width = 640
    Height = 480
    Bitmap.StretchFilter = sfLinear
    BitmapAlign = baTopLeft
    CheckerBoard = True
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smStretch
    TabOrder = 3
  end
  object Edit3: TEdit
    Left = 676
    Top = 547
    Width = 85
    Height = 21
    TabOrder = 4
    Text = '268000'
  end
  object Edit4: TEdit
    Left = 676
    Top = 574
    Width = 85
    Height = 21
    TabOrder = 5
    Text = '394000'
  end
  object ScrollBar1: TScrollBar
    Left = 1318
    Top = 14
    Width = 19
    Height = 477
    Kind = sbVertical
    LargeChange = 16384
    Max = 16777216
    Min = 65536
    PageSize = 0
    Position = 65536
    SmallChange = 4096
    TabOrder = 6
    OnChange = ScrollBar1Change
  end
end
