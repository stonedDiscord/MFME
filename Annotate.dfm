object AnnotateForm: TAnnotateForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Label'
  ClientHeight = 133
  ClientWidth = 337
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
  object Label1: TLabel
    Left = 22
    Top = 13
    Width = 46
    Height = 16
    Caption = 'Address :'
  end
  object Label2: TLabel
    Left = 22
    Top = 52
    Width = 52
    Height = 16
    Caption = 'Comment :'
  end
  object SpeedButton1: TSpeedButton
    Left = 134
    Top = 100
    Width = 69
    Height = 25
    Caption = 'Apply'
    OnClick = SpeedButton1Click
  end
  object Label3: TLabel
    Left = 22
    Top = 82
    Width = 32
    Height = 13
    Caption = 'Label :'
  end
  object Comment: TEdit
    Left = 80
    Top = 52
    Width = 215
    Height = 16
    TabOrder = 0
    Text = 'Comment'
  end
  object Address: TEdit
    Left = 80
    Top = 13
    Width = 41
    Height = 16
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 4
    ParentFont = False
    TabOrder = 1
    Text = '1234'
    OnChange = AddressChange
  end
  object Label: TEdit
    Left = 80
    Top = 82
    Width = 215
    Height = 16
    TabOrder = 2
    Text = 'Label'
  end
end
