object DataWindow: TDataWindow
  Left = 467
  Top = 325
  BorderIcons = [biSystemMenu]
  Caption = 'Diagnostics'
  ClientHeight = 566
  ClientWidth = 468
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Data: TMemo
    Left = 0
    Top = 41
    Width = 468
    Height = 525
    Align = alClient
    DoubleBuffered = True
    ParentDoubleBuffered = False
    ScrollBars = ssVertical
    TabOrder = 0
    WordWrap = False
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 468
    Height = 41
    Align = alTop
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 1
    object ClearButton: TSpeedButton
      Left = 8
      Top = 8
      Width = 57
      Height = 25
      Caption = 'Clear'
      OnClick = ClearButtonClick
    end
    object Mux5: TCheckBox
      Tag = 32
      Left = 253
      Top = 2
      Width = 57
      Height = 17
      Caption = 'Mux'
      TabOrder = 0
      OnClick = BoxClick
    end
    object Reel5: TCheckBox
      Tag = 64
      Left = 253
      Top = 19
      Width = 57
      Height = 17
      Caption = 'Reel'
      TabOrder = 1
      OnClick = BoxClick
    end
    object Pic: TCheckBox
      Tag = 4
      Left = 139
      Top = 2
      Width = 41
      Height = 17
      Caption = 'Pic'
      TabOrder = 2
      OnClick = BoxClick
    end
    object Misc: TCheckBox
      Tag = 1
      Left = 71
      Top = 1
      Width = 41
      Height = 17
      Caption = 'Misc'
      TabOrder = 3
      OnClick = BoxClick
    end
    object DataPak: TCheckBox
      Tag = 2
      Left = 71
      Top = 19
      Width = 58
      Height = 17
      Caption = 'DataPak'
      TabOrder = 4
      OnClick = BoxClick
    end
    object Eye: TCheckBox
      Tag = 512
      Left = 362
      Top = 2
      Width = 42
      Height = 17
      Caption = 'Eye'
      TabOrder = 5
      Visible = False
      OnClick = BoxClick
    end
    object Led: TCheckBox
      Tag = 1024
      Left = 362
      Top = 19
      Width = 42
      Height = 17
      Caption = 'Led'
      TabOrder = 6
      Visible = False
      OnClick = BoxClick
    end
    object RGB: TCheckBox
      Tag = 2048
      Left = 410
      Top = 2
      Width = 42
      Height = 17
      Caption = 'RGB'
      TabOrder = 7
      Visible = False
      OnClick = BoxClick
    end
    object Barbus: TCheckBox
      Tag = 16
      Left = 193
      Top = 2
      Width = 54
      Height = 17
      Caption = 'Barbus'
      TabOrder = 8
      OnClick = BoxClick
    end
    object Mux6: TCheckBox
      Tag = 128
      Left = 302
      Top = 2
      Width = 54
      Height = 17
      Caption = 'Mux6'
      TabOrder = 9
      Visible = False
      OnClick = BoxClick
    end
    object Reel6: TCheckBox
      Tag = 256
      Left = 302
      Top = 19
      Width = 54
      Height = 17
      Caption = 'Reel6'
      TabOrder = 10
      Visible = False
      OnClick = BoxClick
    end
    object ccTalk: TCheckBox
      Tag = 8
      Left = 139
      Top = 19
      Width = 54
      Height = 17
      Caption = 'ccTalk'
      TabOrder = 11
      OnClick = BoxClick
    end
  end
end
