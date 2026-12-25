object FontCheckForm: TFontCheckForm
  Left = 765
  Top = 500
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Layout Font Check'
  ClientHeight = 270
  ClientWidth = 278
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
  object okButton: TSpeedButton
    Left = 104
    Top = 237
    Width = 65
    Height = 25
    Caption = 'OK'
    OnClick = okButtonClick
  end
  object Label1: TLabel
    Left = 16
    Top = 20
    Width = 74
    Height = 13
    Caption = 'Fonts in layout :'
  end
  object Label2: TLabel
    Left = 16
    Top = 4
    Width = 68
    Height = 13
    Caption = 'Fonts Loaded:'
  end
  object FontCount: TLabel
    Left = 90
    Top = 4
    Width = 6
    Height = 13
    Caption = '0'
  end
  object FontList: TRichEdit
    Left = 16
    Top = 40
    Width = 245
    Height = 191
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    HideScrollBars = False
    ParentFont = False
    ReadOnly = True
    ScrollBars = ssBoth
    TabOrder = 0
    Zoom = 100
  end
  object ShowFont: TCheckBox
    Left = 184
    Top = 21
    Width = 77
    Height = 13
    Caption = 'Show Font'
    Checked = True
    State = cbChecked
    TabOrder = 1
    OnClick = ShowFontClick
  end
  object LoadedFonts: TCheckBox
    Left = 184
    Top = 5
    Width = 77
    Height = 13
    Caption = 'Loaded Fonts'
    TabOrder = 2
    OnClick = LoadedFontsClick
  end
end
