object SnapForm: TSnapForm
  Left = 502
  Top = 361
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Snap To Grid'
  ClientHeight = 120
  ClientWidth = 192
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 24
    Top = 11
    Width = 49
    Height = 13
    Caption = 'X Spacing'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
  end
  object Label2: TLabel
    Left = 24
    Top = 42
    Width = 49
    Height = 13
    Caption = 'Y Spacing'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    ParentFont = False
  end
  object X: TEdit
    Left = 104
    Top = 8
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 0
    Text = '5'
    OnChange = Change
  end
  object Y: TEdit
    Left = 104
    Top = 40
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 1
    Text = '5'
    OnChange = Change
  end
  object ShowGrid1: TCheckBox
    Left = 22
    Top = 90
    Width = 102
    Height = 21
    Alignment = taLeftJustify
    Caption = 'Show Grid'
    TabOrder = 2
    OnClick = Change
  end
  object SnapToGrid1: TCheckBox
    Left = 22
    Top = 70
    Width = 102
    Height = 21
    Alignment = taLeftJustify
    Caption = 'Snap To Grid'
    TabOrder = 3
    OnClick = Change
  end
end
