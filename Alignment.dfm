object AlignmentForm: TAlignmentForm
  Left = 653
  Top = 500
  BorderStyle = bsToolWindow
  Caption = 'Alignment'
  ClientHeight = 191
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
    Top = 167
    Width = 51
    Height = 21
    Caption = 'Apply'
    OnClick = ApplyClick
  end
  object Cancel: TSpeedButton
    Left = 172
    Top = 167
    Width = 51
    Height = 21
    Caption = 'Cancel'
    OnClick = CancelClick
  end
  object Undo: TSpeedButton
    Left = 270
    Top = 167
    Width = 51
    Height = 21
    Caption = 'Undo'
    Enabled = False
    OnClick = UndoClick
  end
  object Horizontal: TRadioGroup
    Left = 5
    Top = 0
    Width = 161
    Height = 161
    Caption = 'Horizontal'
    ItemIndex = 0
    Items.Strings = (
      'No Change'
      'Left Sides'
      'Centres'
      'Right Sides'
      'Space Equally:'
      'Space Pixels:'
      'Centre in Window')
    TabOrder = 0
    OnClick = CheckApply
  end
  object Vertical: TRadioGroup
    Left = 170
    Top = 0
    Width = 161
    Height = 161
    Caption = 'Vertical'
    ItemIndex = 0
    Items.Strings = (
      'No Change'
      'Tops'
      'Centres'
      'Bottoms'
      'Space Equally:'
      'Space Pixels:'
      'Centre in Window')
    TabOrder = 1
    OnClick = CheckApply
  end
  object SpaceX: TEdit
    Left = 115
    Top = 104
    Width = 41
    Height = 21
    TabOrder = 2
    Text = '0'
    OnChange = CheckApply
  end
  object SpaceY: TEdit
    Left = 280
    Top = 104
    Width = 41
    Height = 21
    TabOrder = 3
    Text = '0'
    OnChange = CheckApply
  end
  object ResetOnClose: TCheckBox
    Left = 8
    Top = 168
    Width = 97
    Height = 17
    Caption = 'Reset on Close'
    Checked = True
    State = cbChecked
    TabOrder = 4
  end
end
