object LabelForm: TLabelForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Set Label'
  ClientHeight = 97
  ClientWidth = 322
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  KeyPreview = True
  OldCreateOrder = False
  OnKeyPress = FormKeyPress
  PixelsPerInch = 96
  TextHeight = 13
  object Label: TEdit
    Left = 18
    Top = 14
    Width = 283
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
  end
  object Apply: TButton
    Left = 122
    Top = 58
    Width = 71
    Height = 25
    Caption = 'Apply'
    TabOrder = 1
    OnClick = ApplyClick
  end
end
