object DataWindow: TDataWindow
  Left = 467
  Top = 325
  Width = 300
  Height = 600
  BorderIcons = [biSystemMenu]
  Caption = 'Diagnostics'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  PixelsPerInch = 96
  TextHeight = 13
  object Data: TMemo
    Left = 0
    Top = 41
    Width = 292
    Height = 532
    Align = alClient
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 292
    Height = 41
    Align = alTop
    TabOrder = 1
    object SpeedButton1: TSpeedButton
      Left = 8
      Top = 8
      Width = 57
      Height = 25
      Caption = 'Clear'
      OnClick = SpeedButton1Click
    end
    object Mux5: TCheckBox
      Left = 72
      Top = 12
      Width = 57
      Height = 17
      Caption = 'Mux5'
      TabOrder = 0
    end
    object Reel5: TCheckBox
      Left = 128
      Top = 12
      Width = 57
      Height = 17
      Caption = 'Reel5'
      TabOrder = 1
    end
    object Pic: TCheckBox
      Left = 184
      Top = 12
      Width = 41
      Height = 17
      Caption = 'Pic'
      TabOrder = 2
    end
    object Misc: TCheckBox
      Left = 232
      Top = 12
      Width = 41
      Height = 17
      Caption = 'Misc'
      TabOrder = 3
    end
  end
end
