object UnpackNameForm: TUnpackNameForm
  Left = 0
  Top = 0
  BorderIcons = []
  BorderStyle = bsSingle
  Caption = 'Original ROM Name'
  ClientHeight = 224
  ClientWidth = 380
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 4
    Top = 24
    Width = 31
    Height = 13
    Caption = 'Name:'
  end
  object SpeedButton1: TSpeedButton
    Left = 52
    Top = 190
    Width = 53
    Height = 25
    Caption = 'Save'
    OnClick = SpeedButton1Click
  end
  object SpeedButton2: TSpeedButton
    Left = 116
    Top = 190
    Width = 53
    Height = 25
    Caption = 'Cancel'
    OnClick = SpeedButton2Click
  end
  object Label2: TLabel
    Left = 4
    Top = 54
    Width = 192
    Height = 13
    Caption = 'Please be sure to use the correct name!'
  end
  object OrigName: TEdit
    Left = 60
    Top = 20
    Width = 167
    Height = 19
    TabOrder = 0
  end
  object DataPak: TCheckBox
    Left = 252
    Top = 193
    Width = 67
    Height = 17
    Caption = 'DataPak'
    TabOrder = 1
  end
  object ROMTypes: TRadioGroup
    Left = 248
    Top = 8
    Width = 123
    Height = 165
    Caption = 'ROM Types'
    ItemIndex = 0
    Items.Strings = (
      'Standard S'
      'Gala A'
      'Bingo B'
      'Message H'
      'Arcade K'
      'Rank R'
      'Key Y'
      'Casino Z')
    TabOrder = 2
  end
end
