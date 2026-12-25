object ExportForm: TExportForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Export Game List'
  ClientHeight = 100
  ClientWidth = 215
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poDefaultSizeOnly
  PixelsPerInch = 96
  TextHeight = 13
  object FilteredButton: TSpeedButton
    Left = 37
    Top = 70
    Width = 60
    Height = 22
    Caption = 'Filtered List'
    OnClick = FilteredButtonClick
  end
  object FullButton: TSpeedButton
    Tag = 1
    Left = 109
    Top = 70
    Width = 60
    Height = 22
    Caption = 'FullList'
    OnClick = FilteredButtonClick
  end
  object CustomNonRunners: TCheckBox
    Left = 11
    Top = 14
    Width = 123
    Height = 14
    Caption = 'Export Non Runners'
    TabOrder = 0
  end
  object CustomWIPs: TCheckBox
    Left = 11
    Top = 30
    Width = 87
    Height = 14
    Caption = 'Export WIP''s'
    TabOrder = 1
  end
end
