object CustomSizeForm: TCustomSizeForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Adjust Size'
  ClientHeight = 149
  ClientWidth = 346
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 22
    Top = 34
    Width = 28
    Height = 13
    Caption = 'Width'
  end
  object Label2: TLabel
    Left = 22
    Top = 66
    Width = 31
    Height = 13
    Caption = 'Height'
  end
  object Label3: TLabel
    Left = 50
    Top = 5
    Width = 144
    Height = 13
    Caption = 'Range: 100x50 to 5120x2880'
  end
  object Undo: TSpeedButton
    Left = 136
    Top = 110
    Width = 72
    Height = 23
    Caption = 'Undo'
    Enabled = False
    OnClick = UndoClick
  end
  object SpeedButton1: TSpeedButton
    Tag = -100
    Left = 158
    Top = 31
    Width = 57
    Height = 21
    Caption = '-100'
    OnClick = SpeedButtonClick
  end
  object SpeedButton2: TSpeedButton
    Tag = 100
    Left = 226
    Top = 31
    Width = 57
    Height = 21
    Caption = '+100'
    OnClick = SpeedButtonClick
  end
  object SpeedButton3: TSpeedButton
    Tag = -100
    Left = 158
    Top = 62
    Width = 57
    Height = 21
    Caption = '-100'
    OnClick = SpeedButtonClick
  end
  object SpeedButton4: TSpeedButton
    Tag = 100
    Left = 226
    Top = 62
    Width = 57
    Height = 21
    Caption = '+100'
    OnClick = SpeedButtonClick
  end
  object ResWidth: TEdit
    Left = 63
    Top = 31
    Width = 54
    Height = 21
    MaxLength = 4
    TabOrder = 0
    Text = '100'
    OnChange = ResWidthChange
  end
  object ResHeight: TEdit
    Left = 63
    Top = 62
    Width = 54
    Height = 21
    MaxLength = 4
    TabOrder = 1
    Text = '50'
    OnChange = ResWidthChange
  end
  object UpDown1: TUpDown
    Left = 117
    Top = 31
    Width = 17
    Height = 21
    Associate = ResWidth
    Min = 100
    Max = 5120
    Position = 100
    TabOrder = 2
    Thousands = False
  end
  object UpDown2: TUpDown
    Tag = 1
    Left = 117
    Top = 62
    Width = 17
    Height = 21
    Associate = ResHeight
    Min = 50
    Max = 2880
    Position = 50
    TabOrder = 3
    Thousands = False
  end
end
