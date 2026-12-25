object Sampler: TSampler
  Left = 484
  Top = 308
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSizeToolWin
  ClientHeight = 278
  ClientWidth = 273
  Color = clBtnFace
  Constraints.MinHeight = 210
  Constraints.MinWidth = 258
  DoubleBuffered = True
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnShow = FormShow
  DesignSize = (
    273
    278)
  PixelsPerInch = 96
  TextHeight = 13
  object Save: TSpeedButton
    Left = 216
    Top = 162
    Width = 49
    Height = 23
    Anchors = [akRight, akBottom]
    Caption = 'Save As'
    OnClick = SaveClick
    ExplicitLeft = 185
  end
  object Label3: TLabel
    Left = 8
    Top = 217
    Width = 23
    Height = 13
    Anchors = [akLeft, akBottom]
    Caption = 'Rate'
  end
  object SaveAll: TSpeedButton
    Left = 216
    Top = 185
    Width = 49
    Height = 21
    Anchors = [akRight, akBottom]
    Caption = 'Save All'
    OnClick = SaveClickAllClick
    ExplicitLeft = 185
  end
  object Stop: TSpeedButton
    Left = 61
    Top = 162
    Width = 45
    Height = 44
    Anchors = [akLeft, akBottom]
    Caption = 'Stop'
    OnClick = StopClick
    ExplicitTop = 161
  end
  object Vol: TLabel
    Left = 0
    Top = 240
    Width = 273
    Height = 13
    Align = alBottom
    Alignment = taCenter
    Caption = 'Volume : 127'
    ExplicitWidth = 62
  end
  object All: TSpeedButton
    Left = 5
    Top = 162
    Width = 49
    Height = 44
    Anchors = [akLeft, akBottom]
    Caption = 'Play All'
    OnClick = AllClick
    ExplicitTop = 161
  end
  object Refresh: TSpeedButton
    Left = 216
    Top = 213
    Width = 49
    Height = 21
    Anchors = [akRight, akBottom]
    Caption = 'Refresh'
    OnClick = RefreshClick
  end
  object Loop: TSpeedButton
    Left = 115
    Top = 162
    Width = 45
    Height = 44
    Anchors = [akLeft, akBottom]
    Caption = 'Loop'
    OnClick = LoopClick
  end
  object Rate: TEdit
    Left = 37
    Top = 213
    Width = 54
    Height = 21
    Anchors = [akLeft, akBottom]
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    MaxLength = 5
    ParentFont = False
    TabOrder = 0
  end
  object SampleList: TListView
    Left = 5
    Top = 8
    Width = 263
    Height = 148
    Anchors = [akLeft, akTop, akRight, akBottom]
    Columns = <
      item
        Caption = 'Number'
        Width = 75
      end
      item
        Caption = 'Samples'
        Width = 60
      end
      item
        Caption = 'Rate'
      end
      item
        Caption = 'Length'
      end>
    GridLines = True
    HideSelection = False
    ReadOnly = True
    RowSelect = True
    TabOrder = 1
    TabStop = False
    ViewStyle = vsReport
    OnClick = SampleListClick
    OnColumnClick = SampleListColumnClick
    OnKeyUp = SampleListKeyUp
    OnSelectItem = SampleListSelectItem
  end
  object Volume: TTrackBar
    Left = 0
    Top = 253
    Width = 273
    Height = 25
    Align = alBottom
    Max = 255
    Position = 127
    TabOrder = 2
    OnChange = VolumeChange
  end
  object Override: TCheckBox
    Left = 97
    Top = 216
    Width = 66
    Height = 18
    Anchors = [akLeft, akBottom]
    Caption = 'Override'
    TabOrder = 3
  end
  object SaveDialog1: TSaveDialog
    DefaultExt = 'wav'
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 114
    Top = 98
  end
  object Timer1: TTimer
    Enabled = False
    Interval = 100
    OnTimer = Timer1Timer
    Left = 180
    Top = 72
  end
end
