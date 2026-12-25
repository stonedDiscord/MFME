object GeneralConfig: TGeneralConfig
  Left = 630
  Top = 238
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Preferences'
  ClientHeight = 472
  ClientWidth = 483
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  ScreenSnap = True
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label8: TLabel
    Left = 168
    Top = 320
    Width = 54
    Height = 13
    Caption = 'Load Mode'
  end
  object Label9: TLabel
    Left = 175
    Top = 258
    Width = 44
    Height = 13
    Caption = 'Trackball'
  end
  object Label10: TLabel
    Left = 175
    Top = 273
    Width = 50
    Height = 13
    Caption = 'Resolution'
  end
  object Label11: TLabel
    Left = 168
    Top = 366
    Width = 35
    Height = 13
    Caption = 'Monitor'
  end
  object Label12: TLabel
    Left = 137
    Top = 294
    Width = 94
    Height = 13
    Caption = 'Slide Show Timeout'
  end
  object ClearHistory: TSpeedButton
    Left = 8
    Top = 435
    Width = 16
    Height = 16
    OnClick = ClearHistoryClick
  end
  object Label4: TLabel
    Left = 27
    Top = 437
    Width = 78
    Height = 13
    Caption = 'Clear File History'
  end
  object Label5: TLabel
    Left = 167
    Top = 449
    Width = 71
    Height = 13
    Caption = 'Effects Volume'
  end
  object EVolume: TLabel
    Left = 449
    Top = 449
    Width = 18
    Height = 13
    Caption = '127'
  end
  object ResetPositionInfo: TSpeedButton
    Left = 8
    Top = 453
    Width = 16
    Height = 16
    OnClick = ResetPositionInfoClick
  end
  object Label1: TLabel
    Left = 27
    Top = 455
    Width = 123
    Height = 13
    Caption = 'Reset All Layout Pos/Size'
  end
  object Label2: TLabel
    Left = 168
    Top = 391
    Width = 64
    Height = 13
    Caption = 'Audio Device'
  end
  object Label3: TLabel
    Left = 168
    Top = 416
    Width = 61
    Height = 13
    Caption = 'Sample Rate'
  end
  object ResetManager: TSpeedButton
    Left = 8
    Top = 418
    Width = 16
    Height = 16
    OnClick = ResetManagerClick
  end
  object Label6: TLabel
    Left = 27
    Top = 419
    Width = 115
    Height = 13
    Caption = 'Reset Manager Window'
  end
  object draggablereels: TCheckBox
    Left = 8
    Top = 12
    Width = 127
    Height = 17
    Caption = 'Draggable Reels, Limit:'
    TabOrder = 0
    OnClick = CheckboxClick
  end
  object startInGameManager: TCheckBox
    Tag = 7
    Left = 8
    Top = 159
    Width = 100
    Height = 17
    Caption = 'Start in Manager'
    TabOrder = 1
    OnClick = CheckboxClick
  end
  object meterPanelOff: TCheckBox
    Tag = 4
    Left = 8
    Top = 96
    Width = 97
    Height = 17
    Caption = 'Meter Panel Off'
    TabOrder = 2
    OnClick = CheckboxClick
  end
  object longTermMeters: TCheckBox
    Tag = 6
    Left = 8
    Top = 138
    Width = 113
    Height = 17
    Caption = 'Long Term Meters'
    TabOrder = 3
    OnClick = CheckboxClick
  end
  object escQuitsProgram: TCheckBox
    Tag = 8
    Left = 8
    Top = 180
    Width = 81
    Height = 17
    Caption = 'Exit on ESC'
    TabOrder = 4
    OnClick = CheckboxClick
  end
  object GroupBox1: TGroupBox
    Left = 365
    Top = 8
    Width = 110
    Height = 137
    Caption = 'CPU Properties'
    Enabled = False
    TabOrder = 5
    object Label7: TLabel
      Left = 8
      Top = 26
      Width = 40
      Height = 13
      Caption = 'Counter:'
    end
    object Counter: TLabel
      Left = 52
      Top = 26
      Width = 3
      Height = 13
    end
    object MMX: TCheckBox
      Left = 8
      Top = 56
      Width = 57
      Height = 17
      Alignment = taLeftJustify
      Caption = 'MMX'
      Enabled = False
      TabOrder = 0
    end
    object SSE: TCheckBox
      Left = 8
      Top = 104
      Width = 57
      Height = 17
      Alignment = taLeftJustify
      Caption = 'SSE'
      Enabled = False
      TabOrder = 1
    end
    object SSE2: TCheckBox
      Left = 8
      Top = 80
      Width = 57
      Height = 17
      Alignment = taLeftJustify
      Caption = 'SSE2'
      Enabled = False
      TabOrder = 2
    end
  end
  object dragmove: TCheckBox
    Tag = 2
    Left = 8
    Top = 33
    Width = 109
    Height = 17
    Caption = 'Drag Move in Edit'
    TabOrder = 6
    OnClick = CheckboxClick
  end
  object DefaultScreenMode: TComboBox
    Left = 244
    Top = 316
    Width = 227
    Height = 21
    Style = csDropDownList
    ItemIndex = 0
    TabOrder = 7
    Text = 'Normal'
    OnChange = DefaultScreenModeChange
    Items.Strings = (
      'Normal'
      'Maximised'
      'Borderless'
      'Full Screen'
      'Full Screen Max'
      'Full Screen Max Stretch')
  end
  object TrackBallRes: TEdit
    Left = 244
    Top = 262
    Width = 27
    Height = 21
    MaxLength = 3
    TabOrder = 8
    OnChange = TrackBallResChange
  end
  object NativeMonitor: TComboBox
    Left = 244
    Top = 363
    Width = 227
    Height = 21
    Style = csDropDownList
    ItemIndex = 0
    ParentShowHint = False
    ShowHint = True
    TabOrder = 9
    Text = 'Default'
    OnChange = NativeMonitorChange
    Items.Strings = (
      'Default'
      '1'
      '2')
  end
  object SlideShow: TEdit
    Left = 244
    Top = 289
    Width = 22
    Height = 21
    MaxLength = 2
    TabOrder = 10
    OnChange = SlideShowChange
  end
  object BMPJPGConvert: TCheckBox
    Tag = 10
    Left = 8
    Top = 201
    Width = 137
    Height = 17
    Caption = 'bmp/png -> jpg on Drop'
    TabOrder = 11
    OnClick = CheckboxClick
  end
  object EnableMagnifier: TCheckBox
    Tag = 11
    Left = 8
    Top = 222
    Width = 100
    Height = 17
    Caption = 'Enable Magnifier'
    TabOrder = 12
    OnClick = CheckboxClick
  end
  object HideCursor: TCheckBox
    Tag = 12
    Left = 8
    Top = 243
    Width = 81
    Height = 17
    Caption = 'Hide Cursor'
    TabOrder = 13
    OnClick = CheckboxClick
  end
  object Dragoffscreen: TCheckBox
    Tag = 3
    Left = 8
    Top = 54
    Width = 130
    Height = 17
    Caption = 'Drag Off Screen in Edit'
    TabOrder = 14
    OnClick = CheckboxClick
  end
  object reelbounce: TCheckBox
    Tag = 5
    Left = 8
    Top = 117
    Width = 82
    Height = 17
    Caption = 'Reel Bounce'
    TabOrder = 15
    OnClick = CheckboxClick
  end
  object SoundOff: TCheckBox
    Tag = 13
    Left = 8
    Top = 264
    Width = 54
    Height = 17
    Caption = 'Muted'
    TabOrder = 16
    OnClick = CheckboxClick
  end
  object ClickPropertiesEdit: TCheckBox
    Tag = 14
    Left = 8
    Top = 75
    Width = 130
    Height = 17
    Caption = 'Click Properties in Edit'
    TabOrder = 17
    OnClick = CheckboxClick
  end
  object EffectsSlider: TTrackBar
    Left = 244
    Top = 444
    Width = 199
    Height = 24
    Max = 255
    Position = 127
    TabOrder = 18
    TickStyle = tsNone
    OnChange = EffectsSliderChange
  end
  object ButtonEffects: TCheckBox
    Tag = 16
    Left = 8
    Top = 306
    Width = 88
    Height = 17
    Caption = 'Button Effects'
    TabOrder = 19
    OnClick = CheckboxClick
  end
  object CoinNoteEffects: TCheckBox
    Tag = 17
    Left = 8
    Top = 327
    Width = 105
    Height = 17
    Caption = 'Coin/Note Effects'
    TabOrder = 20
    OnClick = CheckboxClick
  end
  object MeterTriacEffects: TCheckBox
    Tag = 18
    Left = 8
    Top = 348
    Width = 113
    Height = 17
    Caption = 'Meter/Triac Effects'
    TabOrder = 21
    OnClick = CheckboxClick
  end
  object ReelEffects: TCheckBox
    Tag = 15
    Left = 8
    Top = 285
    Width = 88
    Height = 17
    Caption = 'Reel Effects'
    TabOrder = 22
    OnClick = CheckboxClick
  end
  object UseDesktop: TCheckBox
    Tag = 19
    Left = 8
    Top = 369
    Width = 109
    Height = 17
    Caption = 'Dual Screen Mode'
    TabOrder = 23
    OnClick = CheckboxClick
  end
  object IgnorePosition: TCheckBox
    Tag = 20
    Left = 175
    Top = 12
    Width = 178
    Height = 17
    Caption = 'Override Layout Size and Position'
    TabOrder = 24
    OnClick = CheckboxClick
  end
  object RandomTiled: TCheckBox
    Tag = 21
    Left = 175
    Top = 33
    Width = 85
    Height = 17
    Caption = 'Random Tile'
    TabOrder = 25
    OnClick = CheckboxClick
  end
  object RandomBackdrop: TCheckBox
    Tag = 22
    Left = 175
    Top = 54
    Width = 118
    Height = 17
    Caption = 'Random Backdrop'
    TabOrder = 26
    OnClick = CheckboxClick
  end
  object IgnoreBackgrounds: TCheckBox
    Tag = 23
    Left = 175
    Top = 75
    Width = 178
    Height = 17
    Caption = 'Override Layout Tiles/Backdrops'
    TabOrder = 28
    OnClick = CheckboxClick
  end
  object NativeAudio: TComboBox
    Left = 244
    Top = 388
    Width = 227
    Height = 21
    Style = csDropDownList
    ParentShowHint = False
    ShowHint = True
    TabOrder = 27
    OnChange = NativeAudioChange
  end
  object SampleRate: TEdit
    Left = 244
    Top = 413
    Width = 53
    Height = 21
    Enabled = False
    MaxLength = 2
    ReadOnly = True
    TabOrder = 29
    OnChange = SlideShowChange
  end
  object UnpackLamps: TCheckBox
    Tag = 24
    Left = 175
    Top = 96
    Width = 136
    Height = 17
    Caption = 'Unpack Blended Lamps'
    TabOrder = 30
    OnClick = CheckboxClick
  end
  object CroppedLoad: TCheckBox
    Tag = 25
    Left = 168
    Top = 340
    Width = 91
    Height = 17
    Alignment = taLeftJustify
    Caption = 'Load Cropped'
    TabOrder = 31
    OnClick = CheckboxClick
  end
  object LocalEffects: TCheckBox
    Tag = 26
    Left = 175
    Top = 117
    Width = 132
    Height = 17
    Caption = 'Override Layout Effects'
    TabOrder = 32
    OnClick = CheckboxClick
  end
  object NoScreenSaver: TCheckBox
    Tag = 27
    Left = 175
    Top = 138
    Width = 124
    Height = 17
    Caption = 'Disable Screen Saver'
    TabOrder = 33
    OnClick = CheckboxClick
  end
  object CheckForUpdates: TCheckBox
    Tag = 28
    Left = 175
    Top = 201
    Width = 166
    Height = 17
    Caption = 'Check For Updates on Start Up'
    TabOrder = 34
    OnClick = CheckboxClick
  end
  object SnapshotReminder: TCheckBox
    Tag = 29
    Left = 175
    Top = 159
    Width = 118
    Height = 17
    Caption = 'Snapshot Reminder'
    TabOrder = 35
    OnClick = CheckboxClick
  end
  object AddGame: TCheckBox
    Tag = 30
    Left = 175
    Top = 180
    Width = 156
    Height = 17
    Caption = 'Add new games to Game DB'
    TabOrder = 36
    OnClick = CheckboxClick
  end
  object DragLimit: TEdit
    Left = 141
    Top = 12
    Width = 22
    Height = 17
    Enabled = False
    MaxLength = 2
    TabOrder = 37
    OnChange = DragLimitChange
  end
end
