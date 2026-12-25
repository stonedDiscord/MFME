object WatchForm: TWatchForm
  Left = 404
  Top = 119
  BorderStyle = bsSizeToolWin
  Caption = 'Watch'
  ClientHeight = 159
  ClientWidth = 679
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 679
    Height = 35
    Align = alTop
    BevelEdges = []
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 0
    DesignSize = (
      679
      35)
    object Label17: TLabel
      Left = 6
      Top = 10
      Width = 38
      Height = 13
      Caption = 'Address'
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object Label1: TLabel
      Left = 148
      Top = 11
      Width = 24
      Height = 13
      Caption = 'Type'
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object Reset: TSpeedButton
      Left = 630
      Top = 8
      Width = 43
      Height = 21
      Anchors = [akTop, akRight]
      Caption = 'Reset'
      OnClick = ResetClick
    end
    object Label2: TLabel
      Left = 313
      Top = 11
      Width = 40
      Height = 13
      Caption = 'Columns'
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object Label: TSpeedButton
      Left = 578
      Top = 8
      Width = 43
      Height = 21
      Anchors = [akTop, akRight]
      Caption = 'Label'
      OnClick = LabelClick
    end
    object Selection: TLabel
      Left = 426
      Top = 12
      Width = 50
      Height = 13
      Caption = 'Selection: '
    end
    object MemAddress: TEdit
      Left = 66
      Top = 6
      Width = 72
      Height = 23
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      MaxLength = 8
      ParentFont = False
      TabOrder = 0
      Text = '0'
    end
    object Type: TComboBox
      Left = 182
      Top = 8
      Width = 117
      Height = 21
      Style = csDropDownList
      DoubleBuffered = False
      ItemIndex = 0
      ParentDoubleBuffered = False
      TabOrder = 1
      Text = 'Combined Map'
      OnChange = TypeChange
      Items.Strings = (
        'Combined Map'
        'Code ROM'
        'External RAM'
        'Internal RAM'
        'Special Func RAM'
        'EEPROM'
        'Flash ROM'
        'Senet'
        'Reel/Version ROM'
        'Sprite ROM'
        'Gfx Ram 1'
        'Gfx Ram 2'
        'Character ROM'
        'EEPROM2'
        'WSP')
    end
    object Columns: TComboBox
      Left = 362
      Top = 8
      Width = 37
      Height = 21
      Style = csDropDownList
      DoubleBuffered = False
      ItemIndex = 1
      ParentDoubleBuffered = False
      TabOrder = 2
      Text = '16'
      OnChange = ColumnsChange
      Items.Strings = (
        '8'
        '16'
        '32')
    end
  end
  object Scroll: TScrollBar
    Left = 662
    Top = 35
    Width = 17
    Height = 124
    Align = alRight
    Kind = sbVertical
    LargeChange = 256
    Max = 65536
    PageSize = 0
    Position = 32768
    SmallChange = 16
    TabOrder = 1
  end
  object Data: TPaintBox32
    Left = 0
    Top = 35
    Width = 662
    Height = 124
    Align = alClient
    Options = [pboAutoFocus]
    TabOrder = 2
    OnMouseWheel = DataMouseWheel
  end
end
