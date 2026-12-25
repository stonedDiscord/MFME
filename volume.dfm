object VolumeForm: TVolumeForm
  Left = 0
  Top = 0
  BorderStyle = bsNone
  Caption = 'VolumeForm'
  ClientHeight = 58
  ClientWidth = 250
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnKeyDown = FormKeyDown
  PixelsPerInch = 96
  TextHeight = 13
  object VolumeLabel: TLabel
    Left = 114
    Top = 37
    Width = 6
    Height = 13
    Caption = '0'
  end
  object Label1: TLabel
    Left = 13
    Top = 16
    Width = 6
    Height = 13
    Caption = '0'
  end
  object Label2: TLabel
    Left = 228
    Top = 16
    Width = 18
    Height = 13
    Caption = '200'
  end
  object Bar1: TImage32
    Left = 24
    Top = 12
    Width = 202
    Height = 21
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Color = clBtnFace
    ParentColor = False
    Scale = 1.000000000000000000
    ScaleMode = smNormal
    TabOrder = 0
  end
  object Timer1: TTimer
    OnTimer = Timer1Timer
    Left = 192
    Top = 27
  end
end
