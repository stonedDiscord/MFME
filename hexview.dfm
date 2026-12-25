object HexViewerForm: THexViewerForm
  Left = 1267
  Top = 188
  BorderStyle = bsSizeToolWin
  Caption = 'Mem Viewer'
  ClientHeight = 701
  ClientWidth = 631
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  ScreenSnap = True
  Visible = True
  OnClose = FormClose
  OnMouseWheel = FormMouseWheel
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object ScrollBar: TScrollBar
    Left = 614
    Top = 71
    Width = 17
    Height = 630
    Align = alRight
    Kind = sbVertical
    LargeChange = 16
    PageSize = 0
    TabOrder = 0
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 631
    Height = 71
    Align = alTop
    DoubleBuffered = True
    ParentDoubleBuffered = False
    TabOrder = 1
    object Search: TSpeedButton
      Left = 311
      Top = 8
      Width = 53
      Height = 22
      Caption = 'Search'
      OnClick = SearchClick
    end
    object Type: TLabel
      Left = 21
      Top = 12
      Width = 27
      Height = 13
      Caption = 'Text :'
    end
    object Label2: TLabel
      Left = 21
      Top = 41
      Width = 44
      Height = 13
      Caption = 'Address :'
    end
    object Reset: TSpeedButton
      Left = 311
      Top = 36
      Width = 53
      Height = 22
      Caption = 'Reset'
      OnClick = ResetClick
    end
    object SearchText: TEdit
      Left = 71
      Top = 8
      Width = 234
      Height = 23
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentFont = False
      TabOrder = 0
    end
    object IgnoreCase: TCheckBox
      Left = 379
      Top = 10
      Width = 79
      Height = 19
      Caption = 'Ignore Case'
      TabOrder = 1
    end
    object TextSearch: TRadioButton
      Left = 472
      Top = 10
      Width = 85
      Height = 19
      Caption = 'Text Search'
      Checked = True
      TabOrder = 2
      TabStop = True
      OnClick = SearchTypeClick
    end
    object HexSearch: TRadioButton
      Left = 472
      Top = 31
      Width = 85
      Height = 19
      Caption = 'Hex Search'
      TabOrder = 3
      OnClick = SearchTypeClick
    end
    object Address: TEdit
      Left = 71
      Top = 37
      Width = 72
      Height = 23
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      MaxLength = 8
      ParentFont = False
      PopupMenu = PopupMenu1
      ReadOnly = True
      TabOrder = 4
    end
  end
  object Data: TPaintBox32
    Left = 0
    Top = 71
    Width = 614
    Height = 630
    Align = alClient
    PopupMenu = PopupMenu1
    TabOrder = 2
  end
  object PopupMenu1: TPopupMenu
    Left = 524
    Top = 594
    object DisplayCode1: TMenuItem
      Caption = 'Display Code'
      OnClick = DisplayCode1Click
    end
    object DisplayMemory1: TMenuItem
      Caption = 'Display Memory'
      OnClick = DisplayMemory1Click
    end
    object AddReadBP1: TMenuItem
      Caption = 'Add Read BP'
      OnClick = AddReadBP1Click
    end
    object AddWriteBP1: TMenuItem
      Caption = 'Add Write BP'
      OnClick = AddWriteBP1Click
    end
  end
end
