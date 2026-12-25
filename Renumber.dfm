object RenumberForm: TRenumberForm
  Left = 0
  Top = 0
  BorderIcons = []
  BorderStyle = bsSizeToolWin
  Caption = 'Renumber'
  ClientHeight = 84
  ClientWidth = 224
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object OKButton: TSpeedButton
    Left = 33
    Top = 57
    Width = 63
    Height = 24
    Caption = 'OK'
    OnClick = OKButtonClick
  end
  object CancelButton: TSpeedButton
    Left = 131
    Top = 57
    Width = 63
    Height = 24
    Caption = 'Cancel'
    OnClick = CancelButtonClick
  end
  object Offset: TLabeledEdit
    Left = 57
    Top = 19
    Width = 28
    Height = 21
    EditLabel.Width = 38
    EditLabel.Height = 13
    EditLabel.Caption = 'Offset: '
    LabelPosition = lpLeft
    MaxLength = 4
    TabOrder = 0
    Text = '0'
  end
end
