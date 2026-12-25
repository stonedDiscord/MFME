object FilterForm: TFilterForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Filters'
  ClientHeight = 553
  ClientWidth = 394
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poDefaultSizeOnly
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object ResetButton: TSpeedButton
    Left = 326
    Top = 8
    Width = 55
    Height = 20
    Caption = 'Reset'
    Transparent = False
    OnClick = ResetButtonClick
  end
  object RefreshButton: TSpeedButton
    Left = 326
    Top = 31
    Width = 55
    Height = 20
    Caption = 'Refresh'
    Transparent = False
    OnClick = RefreshButtonClick
  end
  object IncludedTechs: TGroupBox
    Left = 4
    Top = 127
    Width = 385
    Height = 420
    Caption = 'Platforms'
    TabOrder = 0
    object ClearAllButton: TSpeedButton
      Left = 324
      Top = 13
      Width = 55
      Height = 20
      Caption = 'Clear All'
      Transparent = False
      OnClick = ClearAllButtonClick
    end
    object SelectAllButton: TSpeedButton
      Left = 324
      Top = 33
      Width = 55
      Height = 20
      Caption = 'Select All'
      Transparent = False
      OnClick = SelectAllButtonClick
    end
  end
  object GroupBox1: TGroupBox
    Left = 4
    Top = 60
    Width = 385
    Height = 65
    Caption = 'Custom Filter'
    TabOrder = 1
    object Label1: TLabel
      Left = 8
      Top = 17
      Width = 34
      Height = 13
      Caption = 'Name :'
    end
    object Label2: TLabel
      Left = 8
      Top = 39
      Width = 30
      Height = 13
      Caption = 'Tags :'
    end
    object FilterName: TEdit
      Left = 48
      Top = 14
      Width = 323
      Height = 21
      TabOrder = 0
      OnChange = FilterChange
    end
    object FilterTags: TComboBox
      Left = 48
      Top = 38
      Width = 323
      Height = 21
      TabOrder = 1
      OnChange = FilterTagsChange
      OnCloseUp = FilterTagsCloseUp
    end
  end
  object GroupBox2: TGroupBox
    Left = 4
    Top = 2
    Width = 90
    Height = 55
    Caption = 'Or'
    TabOrder = 2
    object ShowWIPs: TCheckBox
      Left = 6
      Top = 20
      Width = 48
      Height = 14
      Caption = 'WIP'
      TabOrder = 0
      OnClick = RefreshClick
    end
    object ShowNonRunners: TCheckBox
      Left = 6
      Top = 36
      Width = 87
      Height = 14
      Caption = 'Non Runner'
      TabOrder = 1
      OnClick = RefreshClick
    end
  end
  object GroupBox3: TGroupBox
    Left = 100
    Top = 2
    Width = 220
    Height = 55
    Caption = 'And'
    TabOrder = 3
    object DXs: TCheckBox
      Left = 6
      Top = 20
      Width = 35
      Height = 14
      Caption = 'DX'
      TabOrder = 0
      OnClick = RefreshClick
    end
    object NotDXs: TCheckBox
      Left = 6
      Top = 36
      Width = 58
      Height = 14
      Caption = 'Classic'
      TabOrder = 1
      OnClick = RefreshClick
    end
    object LoTechs: TCheckBox
      Left = 61
      Top = 36
      Width = 60
      Height = 14
      Caption = 'Lo Tech'
      TabOrder = 2
      OnClick = RefreshClick
    end
    object NotLoTechs: TCheckBox
      Left = 61
      Top = 20
      Width = 60
      Height = 14
      Caption = 'Hi Tech'
      TabOrder = 3
      OnClick = RefreshClick
    end
    object NotMultiPlayers: TCheckBox
      Left = 132
      Top = 20
      Width = 80
      Height = 14
      Caption = 'Single Player'
      TabOrder = 4
      OnClick = RefreshClick
    end
    object MultiPlayers: TCheckBox
      Left = 132
      Top = 36
      Width = 80
      Height = 14
      Caption = 'Multi Player'
      TabOrder = 5
      OnClick = RefreshClick
    end
  end
  object RefreshTimer: TTimer
    Enabled = False
    Interval = 500
    OnTimer = RefreshTimerTimer
    Left = 318
    Top = 353
  end
end
