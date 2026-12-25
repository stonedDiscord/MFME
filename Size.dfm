object SizeForm: TSizeForm
  Left = 642
  Top = 316
  BorderStyle = bsToolWindow
  Caption = 'Size'
  ClientHeight = 142
  ClientWidth = 336
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poScreenCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Apply: TSpeedButton
    Left = 115
    Top = 120
    Width = 51
    Height = 21
    Caption = 'Apply'
    OnClick = ApplyClick
  end
  object Cancel: TSpeedButton
    Left = 170
    Top = 120
    Width = 51
    Height = 21
    Caption = 'Cancel'
    OnClick = CancelClick
  end
  object Width: TRadioGroup
    Left = 5
    Top = 0
    Width = 161
    Height = 116
    Caption = 'Width'
    ItemIndex = 0
    Items.Strings = (
      'No Change'
      'Shrink To Smallest'
      'Grow To Largest'
      'Width:')
    TabOrder = 0
    OnClick = CheckApply
  end
  object Height: TRadioGroup
    Left = 170
    Top = 0
    Width = 161
    Height = 116
    Caption = 'Height'
    ItemIndex = 0
    Items.Strings = (
      'No Change'
      'Shrink To Smallest'
      'Grow To Largest'
      'Height:')
    TabOrder = 1
    OnClick = CheckApply
  end
  object SetWidth: TEdit
    Left = 75
    Top = 88
    Width = 41
    Height = 21
    TabOrder = 2
    OnChange = CheckApply
  end
  object SetHeight: TEdit
    Left = 240
    Top = 88
    Width = 41
    Height = 21
    TabOrder = 3
    OnChange = CheckApply
  end
  object ResetOnClose: TCheckBox
    Left = 8
    Top = 120
    Width = 97
    Height = 17
    Caption = 'Reset On Close'
    Checked = True
    State = cbChecked
    TabOrder = 4
  end
end
