object ProgressForm: TProgressForm
  Left = 598
  Top = 465
  BorderIcons = []
  BorderStyle = bsToolWindow
  Caption = 'Save Progress ...'
  ClientHeight = 91
  ClientWidth = 427
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 4
    Top = 22
    Width = 25
    Height = 13
    Caption = 'Save'
  end
  object Label2: TLabel
    Left = 4
    Top = 52
    Width = 46
    Height = 13
    Caption = 'Compress'
  end
  object Size: TLabel
    Left = 370
    Top = 22
    Width = 20
    Height = 13
    Caption = 'Size'
  end
  object CompSize: TLabel
    Left = 370
    Top = 52
    Width = 32
    Height = 13
    Caption = 'Label3'
  end
  object Bar1: TImage32
    Left = 54
    Top = 18
    Width = 311
    Height = 20
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smNormal
    TabOrder = 0
  end
  object Bar2: TImage32
    Left = 54
    Top = 49
    Width = 311
    Height = 20
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smNormal
    TabOrder = 1
  end
end
