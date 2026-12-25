object Config: TConfig
  Left = 551
  Top = 313
  BorderStyle = bsToolWindow
  Caption = 'Game Configuration'
  ClientHeight = 593
  ClientWidth = 594
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  KeyPreview = True
  OldCreateOrder = True
  Position = poScreenCenter
  Scaled = False
  ShowHint = True
  OnDestroy = FormDestroy
  OnKeyDown = FormKeyDown
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 463
    Width = 594
    Height = 130
    Align = alBottom
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 0
    object GroupBox4: TGroupBox
      Left = 5
      Top = 5
      Width = 353
      Height = 124
      Caption = 'Game Details'
      TabOrder = 0
      object Label45: TLabel
        Left = 6
        Top = 20
        Width = 36
        Height = 13
        Caption = 'Caption'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label46: TLabel
        Left = 6
        Top = 56
        Width = 42
        Height = 13
        Caption = 'Manager'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label47: TLabel
        Left = 6
        Top = 74
        Width = 35
        Height = 13
        Caption = 'Version'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label49: TLabel
        Left = 143
        Top = 74
        Width = 61
        Height = 13
        Caption = 'Rating ( 0-5 )'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object ClearRAM: TSpeedButton
        Left = 278
        Top = 98
        Width = 65
        Height = 25
        Caption = 'Clear RAM'
        OnClick = RamclearClick
      end
      object Label27: TLabel
        Left = 6
        Top = 43
        Width = 40
        Height = 13
        Caption = 'Name In'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label30: TLabel
        Left = 6
        Top = 102
        Width = 24
        Height = 13
        Caption = 'Tags'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object TGameName: TEdit
        Tag = 1
        Left = 67
        Top = 16
        Width = 275
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 100
        ParentFont = False
        TabOrder = 0
        OnChange = TGameNameChange
      end
      object TGameVersion: TEdit
        Left = 67
        Top = 70
        Width = 70
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 7
        ParentFont = False
        TabOrder = 2
        OnChange = TGameVersionChange
        OnKeyPress = TGameVersionKeyPress
      end
      object ShortName: TEdit
        Tag = 1
        Left = 67
        Top = 41
        Width = 275
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 100
        ParentFont = False
        TabOrder = 1
        OnChange = ShortNameChange
      end
      object Rate: TEdit
        Left = 210
        Top = 70
        Width = 17
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 1
        ParentFont = False
        TabOrder = 3
        OnChange = WIPBoxClick
      end
      object WIPBox: TCheckBox
        Left = 238
        Top = 72
        Width = 40
        Height = 17
        Alignment = taLeftJustify
        Caption = 'WIP'
        TabOrder = 4
        OnClick = WIPBoxClick
      end
      object LoTechBox: TCheckBox
        Left = 282
        Top = 72
        Width = 60
        Height = 17
        Alignment = taLeftJustify
        Caption = 'Lo Tech'
        TabOrder = 5
        OnClick = WIPBoxClick
      end
      object GameTags: TEdit
        Left = 67
        Top = 98
        Width = 159
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 100
        ParentFont = False
        TabOrder = 6
        OnChange = GameTagsChange
      end
    end
    object GroupBox7: TGroupBox
      Left = 425
      Top = 5
      Width = 165
      Height = 123
      Caption = 'Statistics'
      TabOrder = 1
      object Label31: TLabel
        Left = 6
        Top = 24
        Width = 36
        Height = 13
        Caption = 'Total In'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label32: TLabel
        Left = 7
        Top = 50
        Width = 44
        Height = 13
        Caption = 'Total Out'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object Label33: TLabel
        Left = 7
        Top = 76
        Width = 55
        Height = 13
        Caption = 'Percentage'
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentFont = False
      end
      object TPercentage: TEdit
        Left = 80
        Top = 73
        Width = 25
        Height = 21
        Enabled = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 2
        OnChange = MeterChange
      end
      object InMeter: TEdit
        Left = 80
        Top = 19
        Width = 73
        Height = 21
        Enabled = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 8
        ParentFont = False
        TabOrder = 0
        Text = '0'
        OnChange = MeterChange
      end
      object OutMeter: TEdit
        Left = 80
        Top = 46
        Width = 73
        Height = 21
        Enabled = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 8
        ParentFont = False
        TabOrder = 1
        Text = '0'
        OnChange = MeterChange
      end
    end
    object Effects: TGroupBox
      Left = 358
      Top = 4
      Width = 65
      Height = 124
      Caption = 'Effects'
      TabOrder = 2
      object ReelSounds: TCheckBox
        Tag = 1
        Left = 6
        Top = 20
        Width = 49
        Height = 17
        Caption = 'Reels'
        TabOrder = 0
        OnClick = SoundsClick
      end
      object MeterSounds: TCheckBox
        Tag = 2
        Left = 6
        Top = 37
        Width = 49
        Height = 17
        Caption = 'Meters'
        TabOrder = 1
        OnClick = SoundsClick
      end
      object TriacSounds: TCheckBox
        Tag = 4
        Left = 6
        Top = 54
        Width = 49
        Height = 17
        Caption = 'Triacs'
        TabOrder = 2
        OnClick = SoundsClick
      end
      object ButtonSounds: TCheckBox
        Tag = 8
        Left = 6
        Top = 71
        Width = 56
        Height = 17
        Caption = 'Buttons'
        TabOrder = 3
        OnClick = SoundsClick
      end
      object CoinSounds: TCheckBox
        Tag = 16
        Left = 6
        Top = 89
        Width = 47
        Height = 17
        Caption = 'Coins'
        TabOrder = 4
        OnClick = SoundsClick
      end
    end
  end
  object Select: TTabControl
    Left = 0
    Top = 0
    Width = 594
    Height = 463
    Align = alClient
    DoubleBuffered = True
    ParentDoubleBuffered = False
    TabOrder = 1
    Tabs.Strings = (
      'None')
    TabIndex = 0
    OnChange = SelectChange
    object TabPanel: TPanel
      Left = 4
      Top = 24
      Width = 586
      Height = 435
      Margins.Left = 0
      Margins.Top = 0
      Margins.Right = 0
      Margins.Bottom = 0
      Align = alClient
      BevelEdges = []
      BevelOuter = bvNone
      FullRepaint = False
      ParentColor = True
      ShowCaption = False
      TabOrder = 0
      object BBTestRunType: TRadioGroup
        Left = 440
        Top = 338
        Width = 79
        Height = 73
        Caption = 'Test/Run'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'C3'
          'C5'
          'C6')
        ParentCtl3D = False
        TabOrder = 57
        Visible = False
        OnClick = BBTestRunTypeClick
      end
      object Reel5Jumpers: TGroupBox
        Left = 409
        Top = 68
        Width = 152
        Height = 153
        Caption = 'Reel Jumpers 1'
        TabOrder = 16
        Visible = False
        object ReelLabel11: TLabel
          Left = 76
          Top = 26
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '1'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel12: TLabel
          Left = 76
          Top = 51
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '2'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel13: TLabel
          Left = 76
          Top = 76
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '3'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel14: TLabel
          Left = 76
          Top = 101
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '4'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel15: TLabel
          Left = 76
          Top = 126
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '5'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Reel1: TComboBox
          Tag = 8
          Left = 11
          Top = 21
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnClick = ReelClick
        end
        object Reel2: TComboBox
          Tag = 16
          Left = 11
          Top = 46
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 1
          OnClick = ReelClick
        end
        object Reel3: TComboBox
          Tag = 32
          Left = 11
          Top = 71
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 2
          OnClick = ReelClick
        end
        object Reel4: TComboBox
          Tag = 64
          Left = 11
          Top = 97
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 3
          OnClick = ReelClick
        end
        object Reel5: TComboBox
          Tag = 128
          Left = 11
          Top = 121
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 4
          OnClick = ReelClick
        end
        object Old1: TRadioButton
          Left = 112
          Top = 22
          Width = 38
          Height = 13
          Caption = 'Old1'
          Checked = True
          TabOrder = 5
          TabStop = True
          OnClick = Old1Click
        end
        object New1_1: TRadioButton
          Tag = 1
          Left = 112
          Top = 38
          Width = 38
          Height = 13
          Caption = 'V1a'
          TabOrder = 6
          OnClick = Old1Click
        end
        object New1_2: TRadioButton
          Tag = 2
          Left = 112
          Top = 53
          Width = 38
          Height = 13
          Caption = 'V1b'
          TabOrder = 7
          OnClick = Old1Click
        end
        object Reel1J1: TCheckBox
          Left = 12
          Top = 23
          Width = 45
          Height = 17
          Caption = 'J1 or'
          TabOrder = 8
          OnClick = Reel1JClick
        end
        object Reel1J2: TCheckBox
          Tag = 1
          Left = 63
          Top = 23
          Width = 37
          Height = 17
          Caption = 'J2'
          TabOrder = 9
          OnClick = Reel1JClick
        end
        object Reel1J3: TCheckBox
          Tag = 2
          Left = 12
          Top = 45
          Width = 45
          Height = 17
          Caption = 'J3 or'
          TabOrder = 10
          OnClick = Reel1JClick
        end
        object Reel1J4: TCheckBox
          Tag = 3
          Left = 63
          Top = 45
          Width = 38
          Height = 17
          Caption = 'J4'
          TabOrder = 11
          OnClick = Reel1JClick
        end
        object Reel1J5: TCheckBox
          Tag = 4
          Left = 12
          Top = 67
          Width = 45
          Height = 17
          Caption = 'J5 or'
          TabOrder = 12
          OnClick = Reel1JClick
        end
        object Reel1J6: TCheckBox
          Tag = 5
          Left = 63
          Top = 67
          Width = 33
          Height = 17
          Caption = 'J6'
          TabOrder = 13
          OnClick = Reel1JClick
        end
        object Reel1J7: TCheckBox
          Tag = 6
          Left = 12
          Top = 89
          Width = 45
          Height = 17
          Caption = 'J7 or'
          TabOrder = 14
          OnClick = Reel1JClick
        end
        object Reel1J8: TCheckBox
          Tag = 7
          Left = 63
          Top = 89
          Width = 33
          Height = 17
          Caption = 'J8'
          TabOrder = 15
          OnClick = Reel1JClick
        end
      end
      object Reel5Jumpers2: TGroupBox
        Left = 259
        Top = 247
        Width = 152
        Height = 153
        Caption = 'Reel Jumpers 2'
        TabOrder = 36
        Visible = False
        object ReelLabel21: TLabel
          Left = 76
          Top = 26
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '1'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel22: TLabel
          Left = 76
          Top = 51
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '2'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel23: TLabel
          Left = 76
          Top = 76
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '3'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel24: TLabel
          Left = 76
          Top = 101
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '4'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ReelLabel25: TLabel
          Left = 76
          Top = 126
          Width = 13
          Height = 13
          AutoSize = False
          Caption = '5'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Reel21: TComboBox
          Tag = 8
          Left = 11
          Top = 21
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnClick = Reel2Click
        end
        object Reel22: TComboBox
          Tag = 16
          Left = 11
          Top = 46
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 1
          OnClick = Reel2Click
        end
        object Reel23: TComboBox
          Tag = 32
          Left = 11
          Top = 71
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 2
          OnClick = Reel2Click
        end
        object Reel24: TComboBox
          Tag = 64
          Left = 11
          Top = 96
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 3
          OnClick = Reel2Click
        end
        object Reel25: TComboBox
          Tag = 128
          Left = 11
          Top = 121
          Width = 60
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 4
          OnClick = Reel2Click
        end
        object Old2: TRadioButton
          Left = 112
          Top = 21
          Width = 38
          Height = 13
          Caption = 'Old'
          Checked = True
          TabOrder = 5
          TabStop = True
          OnClick = Old2Click
        end
        object New2_1: TRadioButton
          Tag = 1
          Left = 112
          Top = 38
          Width = 38
          Height = 13
          Caption = 'V1a'
          TabOrder = 6
          OnClick = Old2Click
        end
        object New2_2: TRadioButton
          Tag = 2
          Left = 112
          Top = 53
          Width = 38
          Height = 13
          Caption = 'V1b'
          TabOrder = 7
          OnClick = Old2Click
        end
        object Reel2J1: TCheckBox
          Left = 12
          Top = 23
          Width = 45
          Height = 17
          Caption = 'J1 or'
          TabOrder = 8
          OnClick = Reel2JClick
        end
        object Reel2J2: TCheckBox
          Tag = 1
          Left = 63
          Top = 23
          Width = 37
          Height = 17
          Caption = 'J2'
          TabOrder = 9
          OnClick = Reel2JClick
        end
        object Reel2J3: TCheckBox
          Tag = 2
          Left = 12
          Top = 45
          Width = 45
          Height = 17
          Caption = 'J3 or'
          TabOrder = 10
          OnClick = Reel2JClick
        end
        object Reel2J4: TCheckBox
          Tag = 3
          Left = 63
          Top = 45
          Width = 38
          Height = 17
          Caption = 'J4'
          TabOrder = 11
          OnClick = Reel2JClick
        end
        object Reel2J5: TCheckBox
          Tag = 4
          Left = 12
          Top = 67
          Width = 45
          Height = 17
          Caption = 'J5 or'
          TabOrder = 12
          OnClick = Reel2JClick
        end
        object Reel2J6: TCheckBox
          Tag = 5
          Left = 63
          Top = 67
          Width = 33
          Height = 17
          Caption = 'J6'
          TabOrder = 13
          OnClick = Reel2JClick
        end
        object Reel2J7: TCheckBox
          Tag = 6
          Left = 12
          Top = 89
          Width = 45
          Height = 17
          Caption = 'J7 or'
          TabOrder = 14
          OnClick = Reel2JClick
        end
        object Reel2J8: TCheckBox
          Tag = 7
          Left = 63
          Top = 89
          Width = 33
          Height = 17
          Caption = 'J8'
          TabOrder = 15
          OnClick = Reel2JClick
        end
      end
      object OKIRate: TGroupBox
        Left = 257
        Top = 152
        Width = 131
        Height = 58
        Caption = 'Sample Clock Rate'
        TabOrder = 91
        object Label29: TLabel
          Left = 61
          Top = 27
          Width = 13
          Height = 13
          Caption = 'Hz'
        end
        object OKIClockReset: TSpeedButton
          Left = 81
          Top = 25
          Width = 42
          Height = 21
          Caption = 'Reset'
          OnClick = OKIClockResetClick
        end
        object oki_rate: TEdit
          Left = 12
          Top = 24
          Width = 43
          Height = 21
          MaxLength = 6
          TabOrder = 0
          Text = '128000'
          OnChange = oki_rateChange
        end
      end
      object ccTalk: TGroupBox
        Left = 95
        Top = 100
        Width = 305
        Height = 140
        Caption = 'ccTalk'
        TabOrder = 42
        Visible = False
        object Hopper2: TGroupBox
          Left = 229
          Top = 16
          Width = 69
          Height = 121
          Caption = 'Hopper 2'
          TabOrder = 3
          object Hop2Trusted: TCheckBox
            Tag = 3
            Left = 10
            Top = 84
            Width = 58
            Height = 17
            Caption = 'Trusted'
            TabOrder = 0
            OnClick = TrustedClick
          end
          object Hop2DES: TCheckBox
            Tag = 3
            Left = 10
            Top = 69
            Width = 52
            Height = 17
            Caption = 'DES'
            TabOrder = 1
            OnClick = DESClick
          end
          object Hop2Type: TComboBox
            Tag = 9
            Left = 8
            Top = 18
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 2
            Text = 'None'
            OnChange = Hop2TypeChange
            Items.Strings = (
              'None'
              'SCH 2'
              'SCH 3'
              'SCH 5')
          end
        end
        object Mech: TGroupBox
          Left = 7
          Top = 16
          Width = 69
          Height = 121
          Caption = 'Coin Mech'
          TabOrder = 0
          object MechDES: TCheckBox
            Left = 10
            Top = 69
            Width = 52
            Height = 17
            Caption = 'DES'
            TabOrder = 0
            OnClick = DESClick
          end
          object MechTrusted: TCheckBox
            Left = 10
            Top = 84
            Width = 58
            Height = 17
            Caption = 'Trusted'
            TabOrder = 1
            OnClick = TrustedClick
          end
          object CoinSetType: TComboBox
            Tag = 9
            Left = 9
            Top = 44
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 2
            Text = 'GB 1'
            OnChange = CoinSetTypeChange
            Items.Strings = (
              'GB 1'
              'GB 2'
              'EU')
          end
          object SerialMechType: TComboBox
            Tag = 9
            Left = 9
            Top = 18
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 3
            Text = 'None'
            OnChange = SerialMechTypeChange
            Items.Strings = (
              'None'
              'SR5i')
          end
        end
        object Note: TGroupBox
          Left = 82
          Top = 16
          Width = 69
          Height = 121
          Caption = 'Note Acc'
          TabOrder = 1
          object NoteDES: TCheckBox
            Tag = 1
            Left = 10
            Top = 69
            Width = 52
            Height = 17
            Caption = 'DES'
            TabOrder = 0
            OnClick = DESClick
          end
          object NoteTrusted: TCheckBox
            Tag = 1
            Left = 10
            Top = 84
            Width = 58
            Height = 17
            Caption = 'Trusted'
            TabOrder = 1
            OnClick = TrustedClick
          end
          object NoteSetType: TComboBox
            Tag = 9
            Left = 9
            Top = 44
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 2
            Text = 'GB 1'
            OnChange = NoteSetTypeChange
            Items.Strings = (
              'GB 1'
              'GB 2'
              'EU')
          end
          object BillMechType: TComboBox
            Tag = 9
            Left = 9
            Top = 18
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 3
            Text = 'None'
            OnChange = BillMechTypeChange
            Items.Strings = (
              'None'
              'JCM EBA'
              'VEGA'
              'NV11')
          end
        end
        object Hopper1: TGroupBox
          Left = 155
          Top = 16
          Width = 69
          Height = 121
          Caption = 'Hopper 1'
          TabOrder = 2
          object Hop1DES: TCheckBox
            Tag = 2
            Left = 10
            Top = 69
            Width = 52
            Height = 17
            Caption = 'DES'
            TabOrder = 0
            OnClick = DESClick
          end
          object Hop1Trusted: TCheckBox
            Tag = 2
            Left = 10
            Top = 84
            Width = 58
            Height = 17
            Caption = 'Trusted'
            TabOrder = 1
            OnClick = TrustedClick
          end
          object Hop1Type: TComboBox
            Tag = 9
            Left = 9
            Top = 18
            Width = 55
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            Font.Charset = ANSI_CHARSET
            Font.Color = clWindowText
            Font.Height = -11
            Font.Name = 'MS Sans Serif'
            Font.Style = []
            ItemIndex = 0
            ParentDoubleBuffered = False
            ParentFont = False
            TabOrder = 2
            Text = 'None'
            OnChange = Hop1TypeChange
            Items.Strings = (
              'None'
              'SCH 2'
              'SCH 3'
              'SCH 5')
          end
        end
      end
      object Switches: TGroupBox
        Left = 313
        Top = 5
        Width = 101
        Height = 391
        Caption = 'Switches'
        TabOrder = 12
        object DoorLabel: TLabel
          Left = 38
          Top = 23
          Width = 36
          Height = 13
          Caption = 'Service'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object CashLabel: TLabel
          Tag = 1
          Left = 38
          Top = 46
          Width = 24
          Height = 13
          Caption = 'Cash'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object RefillLabel: TLabel
          Tag = 2
          Left = 38
          Top = 69
          Width = 23
          Height = 13
          Caption = 'Refill'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object TestLabel: TLabel
          Tag = 3
          Left = 38
          Top = 92
          Width = 21
          Height = 13
          Caption = 'Test'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object OptoLabel: TLabel
          Tag = 4
          Left = 38
          Top = 115
          Width = 23
          Height = 13
          Caption = 'Opto'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object JPResetLabel: TLabel
          Tag = 5
          Left = 38
          Top = 137
          Width = 43
          Height = 13
          Caption = 'JP Reset'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Test2Label: TLabel
          Tag = 6
          Left = 38
          Top = 160
          Width = 30
          Height = 13
          Caption = 'Test 2'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object LockLabel: TLabel
          Tag = 7
          Left = 38
          Top = 184
          Width = 24
          Height = 13
          Caption = 'Lock'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object PayS4: TLabel
          Tag = 11
          Left = 38
          Top = 276
          Width = 60
          Height = 13
          Caption = 'Pay Sense 4'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object PayS3: TLabel
          Tag = 10
          Left = 38
          Top = 253
          Width = 60
          Height = 13
          Caption = 'Pay Sense 3'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object PayS2: TLabel
          Tag = 9
          Left = 38
          Top = 230
          Width = 60
          Height = 13
          Caption = 'Pay Sense 2'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object PayS1: TLabel
          Tag = 8
          Left = 39
          Top = 207
          Width = 60
          Height = 13
          Caption = 'Pay Sense 1'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object TopUpLabel: TLabel
          Tag = 12
          Left = 38
          Top = 299
          Width = 36
          Height = 13
          Caption = 'Top Up'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DMBusyLabel: TLabel
          Tag = 13
          Left = 38
          Top = 322
          Width = 43
          Height = 13
          Caption = 'DM Busy'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DemoLabel: TLabel
          Tag = 14
          Left = 38
          Top = 345
          Width = 28
          Height = 13
          Caption = 'Demo'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object TestAltLabel: TLabel
          Tag = 15
          Left = 38
          Top = 368
          Width = 30
          Height = 13
          Caption = 'Test 2'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Door: TEdit
          Left = 8
          Top = 19
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 0
          OnChange = SwitchChange
        end
        object CashBox: TEdit
          Tag = 1
          Left = 8
          Top = 42
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 1
          OnChange = SwitchChange
        end
        object Refill: TEdit
          Tag = 2
          Left = 8
          Top = 65
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 2
          OnChange = SwitchChange
        end
        object Test: TEdit
          Tag = 3
          Left = 8
          Top = 88
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 3
          OnChange = SwitchChange
        end
        object Opto: TEdit
          Tag = 4
          Left = 8
          Top = 111
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 4
          OnChange = SwitchChange
        end
        object JPReset: TEdit
          Tag = 5
          Left = 8
          Top = 134
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 5
          OnChange = SwitchChange
        end
        object Test2: TEdit
          Tag = 6
          Left = 8
          Top = 157
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 6
          OnChange = SwitchChange
        end
        object Lock: TEdit
          Tag = 7
          Left = 8
          Top = 181
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 7
          OnChange = SwitchChange
        end
        object Sense1: TEdit
          Tag = 8
          Left = 8
          Top = 203
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 8
          OnChange = SwitchChange
        end
        object Sense2: TEdit
          Tag = 9
          Left = 8
          Top = 226
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 9
          OnChange = SwitchChange
        end
        object Sense3: TEdit
          Tag = 10
          Left = 8
          Top = 249
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 10
          OnChange = SwitchChange
        end
        object Sense4: TEdit
          Tag = 11
          Left = 8
          Top = 272
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 11
          OnChange = SwitchChange
        end
        object TopUp: TEdit
          Tag = 12
          Left = 8
          Top = 295
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 12
          OnChange = SwitchChange
        end
        object DMBusy: TEdit
          Tag = 13
          Left = 8
          Top = 318
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 13
          OnChange = SwitchChange
        end
        object Demo: TEdit
          Tag = 14
          Left = 8
          Top = 341
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 14
          OnChange = SwitchChange
        end
        object TestAlt: TEdit
          Tag = 15
          Left = 8
          Top = 364
          Width = 26
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 15
          OnChange = SwitchChange
        end
      end
      object MeterEffects: TGroupBox
        Left = 140
        Top = 6
        Width = 247
        Height = 424
        Caption = 'Meter Effects'
        TabOrder = 49
        object Label97: TLabel
          Left = 82
          Top = 29
          Width = 14
          Height = 13
          Caption = 'On'
        end
        object Label98: TLabel
          Left = 184
          Top = 29
          Width = 14
          Height = 13
          Caption = 'Off'
        end
        object Label99: TLabel
          Left = 24
          Top = 52
          Width = 6
          Height = 13
          Caption = '1'
        end
        object Label100: TLabel
          Left = 24
          Top = 74
          Width = 6
          Height = 13
          Caption = '2'
        end
        object Label101: TLabel
          Left = 24
          Top = 96
          Width = 6
          Height = 13
          Caption = '3'
        end
        object Label102: TLabel
          Left = 24
          Top = 116
          Width = 6
          Height = 13
          Caption = '4'
        end
        object Label103: TLabel
          Left = 24
          Top = 138
          Width = 6
          Height = 13
          Caption = '5'
        end
        object Label104: TLabel
          Left = 24
          Top = 160
          Width = 6
          Height = 13
          Caption = '6'
        end
        object Label105: TLabel
          Left = 24
          Top = 182
          Width = 6
          Height = 13
          Caption = '7'
        end
        object Label106: TLabel
          Left = 24
          Top = 204
          Width = 6
          Height = 13
          Caption = '8'
        end
        object Label107: TLabel
          Left = 24
          Top = 226
          Width = 6
          Height = 13
          Caption = '9'
        end
        object Label108: TLabel
          Left = 24
          Top = 248
          Width = 12
          Height = 13
          Caption = '10'
        end
        object Label109: TLabel
          Left = 24
          Top = 270
          Width = 12
          Height = 13
          Caption = '11'
        end
        object Label110: TLabel
          Left = 24
          Top = 292
          Width = 12
          Height = 13
          Caption = '12'
        end
        object Label111: TLabel
          Left = 24
          Top = 314
          Width = 12
          Height = 13
          Caption = '13'
        end
        object Label112: TLabel
          Left = 24
          Top = 336
          Width = 12
          Height = 13
          Caption = '14'
        end
        object Label113: TLabel
          Left = 24
          Top = 358
          Width = 12
          Height = 13
          Caption = '15'
        end
        object Label114: TLabel
          Left = 24
          Top = 380
          Width = 12
          Height = 13
          Caption = '16'
        end
        object SpeedButton1: TSpeedButton
          Left = 116
          Top = 18
          Width = 53
          Height = 21
          Caption = 'Clear'
          OnClick = MeterEffectClearClick
        end
        object Label115: TLabel
          Left = 14
          Top = 29
          Width = 37
          Height = 13
          Caption = 'Meter #'
        end
        object AddMeterEffects: TSpeedButton
          Left = 21
          Top = 401
          Width = 19
          Height = 19
          OnClick = AddEffectsClick
        end
        object Label16: TLabel
          Left = 52
          Top = 404
          Width = 141
          Height = 13
          Caption = 'Set Meter Effects From Config'
        end
        object ComboBox33: TComboBox
          Left = 53
          Top = 48
          Width = 87
          Height = 21
          TabOrder = 0
          OnChange = MeterEffectChange
        end
        object ComboBox34: TComboBox
          Tag = 1
          Left = 151
          Top = 48
          Width = 87
          Height = 21
          TabOrder = 1
          OnChange = MeterEffectChange
        end
        object ComboBox35: TComboBox
          Tag = 2
          Left = 53
          Top = 70
          Width = 87
          Height = 21
          TabOrder = 2
          OnChange = MeterEffectChange
        end
        object ComboBox36: TComboBox
          Tag = 3
          Left = 151
          Top = 70
          Width = 87
          Height = 21
          TabOrder = 3
          OnChange = MeterEffectChange
        end
        object ComboBox37: TComboBox
          Tag = 4
          Left = 53
          Top = 92
          Width = 87
          Height = 21
          TabOrder = 4
          OnChange = MeterEffectChange
        end
        object ComboBox38: TComboBox
          Tag = 5
          Left = 151
          Top = 92
          Width = 87
          Height = 21
          TabOrder = 5
          OnChange = MeterEffectChange
        end
        object ComboBox39: TComboBox
          Tag = 6
          Left = 53
          Top = 114
          Width = 87
          Height = 21
          TabOrder = 6
          OnChange = MeterEffectChange
        end
        object ComboBox40: TComboBox
          Tag = 7
          Left = 151
          Top = 114
          Width = 87
          Height = 21
          TabOrder = 7
          OnChange = MeterEffectChange
        end
        object ComboBox41: TComboBox
          Tag = 8
          Left = 53
          Top = 136
          Width = 87
          Height = 21
          TabOrder = 8
          OnChange = MeterEffectChange
        end
        object ComboBox42: TComboBox
          Tag = 9
          Left = 151
          Top = 136
          Width = 87
          Height = 21
          TabOrder = 9
          OnChange = MeterEffectChange
        end
        object ComboBox43: TComboBox
          Tag = 10
          Left = 53
          Top = 158
          Width = 87
          Height = 21
          TabOrder = 10
          OnChange = MeterEffectChange
        end
        object ComboBox44: TComboBox
          Tag = 11
          Left = 151
          Top = 158
          Width = 87
          Height = 21
          TabOrder = 11
          OnChange = MeterEffectChange
        end
        object ComboBox45: TComboBox
          Tag = 12
          Left = 53
          Top = 180
          Width = 87
          Height = 21
          TabOrder = 12
          OnChange = MeterEffectChange
        end
        object ComboBox46: TComboBox
          Tag = 13
          Left = 151
          Top = 180
          Width = 87
          Height = 21
          TabOrder = 13
          OnChange = MeterEffectChange
        end
        object ComboBox47: TComboBox
          Tag = 14
          Left = 53
          Top = 202
          Width = 87
          Height = 21
          TabOrder = 14
          OnChange = MeterEffectChange
        end
        object ComboBox48: TComboBox
          Tag = 15
          Left = 151
          Top = 202
          Width = 87
          Height = 21
          TabOrder = 15
          OnChange = MeterEffectChange
        end
        object ComboBox49: TComboBox
          Tag = 16
          Left = 53
          Top = 224
          Width = 87
          Height = 21
          TabOrder = 16
          OnChange = MeterEffectChange
        end
        object ComboBox50: TComboBox
          Tag = 17
          Left = 151
          Top = 224
          Width = 87
          Height = 21
          TabOrder = 17
          OnChange = MeterEffectChange
        end
        object ComboBox51: TComboBox
          Tag = 18
          Left = 53
          Top = 246
          Width = 87
          Height = 21
          TabOrder = 18
          OnChange = MeterEffectChange
        end
        object ComboBox52: TComboBox
          Tag = 19
          Left = 151
          Top = 246
          Width = 87
          Height = 21
          TabOrder = 19
          OnChange = MeterEffectChange
        end
        object ComboBox53: TComboBox
          Tag = 20
          Left = 53
          Top = 268
          Width = 87
          Height = 21
          TabOrder = 20
          OnChange = MeterEffectChange
        end
        object ComboBox54: TComboBox
          Tag = 21
          Left = 151
          Top = 268
          Width = 87
          Height = 21
          TabOrder = 21
          OnChange = MeterEffectChange
        end
        object ComboBox55: TComboBox
          Tag = 22
          Left = 53
          Top = 290
          Width = 87
          Height = 21
          TabOrder = 22
          OnChange = MeterEffectChange
        end
        object ComboBox56: TComboBox
          Tag = 23
          Left = 151
          Top = 290
          Width = 87
          Height = 21
          TabOrder = 23
          OnChange = MeterEffectChange
        end
        object ComboBox57: TComboBox
          Tag = 24
          Left = 53
          Top = 312
          Width = 87
          Height = 21
          TabOrder = 24
          OnChange = MeterEffectChange
        end
        object ComboBox58: TComboBox
          Tag = 25
          Left = 151
          Top = 312
          Width = 87
          Height = 21
          TabOrder = 25
          OnChange = MeterEffectChange
        end
        object ComboBox59: TComboBox
          Tag = 26
          Left = 53
          Top = 334
          Width = 87
          Height = 21
          TabOrder = 26
          OnChange = MeterEffectChange
        end
        object ComboBox60: TComboBox
          Tag = 27
          Left = 151
          Top = 334
          Width = 87
          Height = 21
          TabOrder = 27
          OnChange = MeterEffectChange
        end
        object ComboBox61: TComboBox
          Tag = 28
          Left = 53
          Top = 356
          Width = 87
          Height = 21
          TabOrder = 28
          OnChange = MeterEffectChange
        end
        object ComboBox62: TComboBox
          Tag = 29
          Left = 151
          Top = 356
          Width = 87
          Height = 21
          TabOrder = 29
          OnChange = MeterEffectChange
        end
        object ComboBox63: TComboBox
          Tag = 30
          Left = 53
          Top = 378
          Width = 87
          Height = 21
          TabOrder = 30
          OnChange = MeterEffectChange
        end
        object ComboBox64: TComboBox
          Tag = 31
          Left = 151
          Top = 378
          Width = 87
          Height = 21
          TabOrder = 31
          OnChange = MeterEffectChange
        end
      end
      object ShowTime: TRadioGroup
        Left = 128
        Top = 109
        Width = 90
        Height = 49
        Caption = 'Showtime/Mux2'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'Enabled'
          'Disabled')
        ParentCtl3D = False
        TabOrder = 73
        Visible = False
        OnClick = ShowTimeClick
      end
      object TriacEffects: TGroupBox
        Left = 318
        Top = 6
        Width = 247
        Height = 424
        Caption = 'Triac Effects'
        TabOrder = 48
        object Label58: TLabel
          Left = 82
          Top = 29
          Width = 14
          Height = 13
          Caption = 'On'
        end
        object Label59: TLabel
          Left = 184
          Top = 29
          Width = 14
          Height = 13
          Caption = 'Off'
        end
        object Label60: TLabel
          Left = 24
          Top = 52
          Width = 6
          Height = 13
          Caption = '1'
        end
        object Label61: TLabel
          Left = 24
          Top = 74
          Width = 6
          Height = 13
          Caption = '2'
        end
        object Label62: TLabel
          Left = 24
          Top = 96
          Width = 6
          Height = 13
          Caption = '3'
        end
        object Label63: TLabel
          Left = 24
          Top = 116
          Width = 6
          Height = 13
          Caption = '4'
        end
        object Label64: TLabel
          Left = 24
          Top = 138
          Width = 6
          Height = 13
          Caption = '5'
        end
        object Label65: TLabel
          Left = 24
          Top = 160
          Width = 6
          Height = 13
          Caption = '6'
        end
        object Label66: TLabel
          Left = 24
          Top = 182
          Width = 6
          Height = 13
          Caption = '7'
        end
        object Label67: TLabel
          Left = 24
          Top = 204
          Width = 6
          Height = 13
          Caption = '8'
        end
        object Label68: TLabel
          Left = 24
          Top = 226
          Width = 6
          Height = 13
          Caption = '9'
        end
        object Label69: TLabel
          Left = 24
          Top = 248
          Width = 12
          Height = 13
          Caption = '10'
        end
        object Label70: TLabel
          Left = 24
          Top = 270
          Width = 12
          Height = 13
          Caption = '11'
        end
        object Label71: TLabel
          Left = 24
          Top = 292
          Width = 12
          Height = 13
          Caption = '12'
        end
        object Label72: TLabel
          Left = 24
          Top = 314
          Width = 12
          Height = 13
          Caption = '13'
        end
        object Label73: TLabel
          Left = 24
          Top = 336
          Width = 12
          Height = 13
          Caption = '14'
        end
        object Label74: TLabel
          Left = 24
          Top = 358
          Width = 12
          Height = 13
          Caption = '15'
        end
        object Label75: TLabel
          Left = 24
          Top = 380
          Width = 12
          Height = 13
          Caption = '16'
        end
        object Clear: TSpeedButton
          Left = 116
          Top = 18
          Width = 53
          Height = 21
          Caption = 'Clear'
          OnClick = TriacEffectClearClick
        end
        object Label95: TLabel
          Left = 14
          Top = 29
          Width = 34
          Height = 13
          Caption = 'Triac #'
        end
        object ComboBox1: TComboBox
          Left = 53
          Top = 48
          Width = 87
          Height = 21
          TabOrder = 0
          OnChange = TriacEffectChange
        end
        object ComboBox2: TComboBox
          Tag = 1
          Left = 151
          Top = 48
          Width = 87
          Height = 21
          TabOrder = 1
          OnChange = TriacEffectChange
        end
        object ComboBox3: TComboBox
          Tag = 2
          Left = 53
          Top = 70
          Width = 87
          Height = 21
          TabOrder = 2
          OnChange = TriacEffectChange
        end
        object ComboBox4: TComboBox
          Tag = 3
          Left = 151
          Top = 70
          Width = 87
          Height = 21
          TabOrder = 3
          OnChange = TriacEffectChange
        end
        object ComboBox5: TComboBox
          Tag = 4
          Left = 53
          Top = 92
          Width = 87
          Height = 21
          TabOrder = 4
          OnChange = TriacEffectChange
        end
        object ComboBox6: TComboBox
          Tag = 5
          Left = 151
          Top = 92
          Width = 87
          Height = 21
          TabOrder = 5
          OnChange = TriacEffectChange
        end
        object ComboBox7: TComboBox
          Tag = 6
          Left = 53
          Top = 114
          Width = 87
          Height = 21
          TabOrder = 6
          OnChange = TriacEffectChange
        end
        object ComboBox8: TComboBox
          Tag = 7
          Left = 151
          Top = 114
          Width = 87
          Height = 21
          TabOrder = 7
          OnChange = TriacEffectChange
        end
        object ComboBox9: TComboBox
          Tag = 8
          Left = 53
          Top = 136
          Width = 87
          Height = 21
          TabOrder = 8
          OnChange = TriacEffectChange
        end
        object ComboBox10: TComboBox
          Tag = 9
          Left = 151
          Top = 136
          Width = 87
          Height = 21
          TabOrder = 9
          OnChange = TriacEffectChange
        end
        object ComboBox11: TComboBox
          Tag = 10
          Left = 53
          Top = 158
          Width = 87
          Height = 21
          TabOrder = 10
          OnChange = TriacEffectChange
        end
        object ComboBox12: TComboBox
          Tag = 11
          Left = 151
          Top = 158
          Width = 87
          Height = 21
          TabOrder = 11
          OnChange = TriacEffectChange
        end
        object ComboBox13: TComboBox
          Tag = 12
          Left = 53
          Top = 180
          Width = 87
          Height = 21
          TabOrder = 12
          OnChange = TriacEffectChange
        end
        object ComboBox14: TComboBox
          Tag = 13
          Left = 151
          Top = 180
          Width = 87
          Height = 21
          TabOrder = 13
          OnChange = TriacEffectChange
        end
        object ComboBox15: TComboBox
          Tag = 14
          Left = 53
          Top = 202
          Width = 87
          Height = 21
          TabOrder = 14
          OnChange = TriacEffectChange
        end
        object ComboBox16: TComboBox
          Tag = 15
          Left = 151
          Top = 202
          Width = 87
          Height = 21
          TabOrder = 15
          OnChange = TriacEffectChange
        end
        object ComboBox17: TComboBox
          Tag = 16
          Left = 53
          Top = 224
          Width = 87
          Height = 21
          TabOrder = 16
          OnChange = TriacEffectChange
        end
        object ComboBox18: TComboBox
          Tag = 17
          Left = 151
          Top = 224
          Width = 87
          Height = 21
          TabOrder = 17
          OnChange = TriacEffectChange
        end
        object ComboBox19: TComboBox
          Tag = 18
          Left = 53
          Top = 246
          Width = 87
          Height = 21
          TabOrder = 18
          OnChange = TriacEffectChange
        end
        object ComboBox20: TComboBox
          Tag = 19
          Left = 151
          Top = 246
          Width = 87
          Height = 21
          TabOrder = 19
          OnChange = TriacEffectChange
        end
        object ComboBox21: TComboBox
          Tag = 20
          Left = 53
          Top = 268
          Width = 87
          Height = 21
          TabOrder = 20
          OnChange = TriacEffectChange
        end
        object ComboBox22: TComboBox
          Tag = 21
          Left = 151
          Top = 268
          Width = 87
          Height = 21
          TabOrder = 21
          OnChange = TriacEffectChange
        end
        object ComboBox23: TComboBox
          Tag = 22
          Left = 53
          Top = 290
          Width = 87
          Height = 21
          TabOrder = 22
          OnChange = TriacEffectChange
        end
        object ComboBox24: TComboBox
          Tag = 23
          Left = 151
          Top = 290
          Width = 87
          Height = 21
          TabOrder = 23
          OnChange = TriacEffectChange
        end
        object ComboBox25: TComboBox
          Tag = 24
          Left = 53
          Top = 312
          Width = 87
          Height = 21
          TabOrder = 24
          OnChange = TriacEffectChange
        end
        object ComboBox26: TComboBox
          Tag = 25
          Left = 151
          Top = 312
          Width = 87
          Height = 21
          TabOrder = 25
          OnChange = TriacEffectChange
        end
        object ComboBox27: TComboBox
          Tag = 26
          Left = 53
          Top = 334
          Width = 87
          Height = 21
          TabOrder = 26
          OnChange = TriacEffectChange
        end
        object ComboBox28: TComboBox
          Tag = 27
          Left = 151
          Top = 334
          Width = 87
          Height = 21
          TabOrder = 27
          OnChange = TriacEffectChange
        end
        object ComboBox29: TComboBox
          Tag = 28
          Left = 53
          Top = 356
          Width = 87
          Height = 21
          TabOrder = 28
          OnChange = TriacEffectChange
        end
        object ComboBox30: TComboBox
          Tag = 29
          Left = 151
          Top = 356
          Width = 87
          Height = 21
          TabOrder = 29
          OnChange = TriacEffectChange
        end
        object ComboBox31: TComboBox
          Tag = 30
          Left = 53
          Top = 378
          Width = 87
          Height = 21
          TabOrder = 30
          OnChange = TriacEffectChange
        end
        object ComboBox32: TComboBox
          Tag = 31
          Left = 151
          Top = 378
          Width = 87
          Height = 21
          TabOrder = 31
          OnChange = TriacEffectChange
        end
      end
      object StakePrize: TGroupBox
        Left = 246
        Top = 198
        Width = 177
        Height = 73
        BiDiMode = bdLeftToRight
        Caption = 'Stake / Prize'
        ParentBiDiMode = False
        TabOrder = 4
        Visible = False
        object Label1: TLabel
          Left = 14
          Top = 49
          Width = 28
          Height = 13
          Caption = 'Stake'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label2: TLabel
          Left = 71
          Top = 49
          Width = 23
          Height = 13
          Caption = 'Prize'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label5: TLabel
          Left = 134
          Top = 49
          Width = 8
          Height = 13
          Caption = '%'
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object StakeKey: TComboBox
          Left = 6
          Top = 22
          Width = 44
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Enabled = False
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 0
          TabStop = False
          OnChange = StakeKeyChange
          Items.Strings = (
            ''
            '5p'
            '10p'
            '20p'
            '25p'
            '30p'
            '50p'
            #163'1')
        end
        object JackpotKey: TComboBox
          Left = 54
          Top = 22
          Width = 63
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Enabled = False
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 1
          TabStop = False
          OnChange = JackpotKeyChange
        end
        object PercentKey: TComboBox
          Left = 121
          Top = 22
          Width = 44
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Enabled = False
          Font.Charset = DEFAULT_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ItemIndex = 0
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 2
          TabStop = False
          OnChange = PercentKeyChange
          Items.Strings = (
            ''
            '70%'
            '72%'
            '74%'
            '76%'
            '78%'
            '80%'
            '82%'
            '84%'
            '86%'
            '88%'
            '90%'
            '92%'
            '94%'
            '96%'
            '98%')
        end
      end
      object IOMapping: TGroupBox
        Left = 211
        Top = 47
        Width = 201
        Height = 375
        Caption = 'Output Mappings'
        TabOrder = 1
        object Label37: TLabel
          Left = 12
          Top = 25
          Width = 19
          Height = 13
          Caption = 'Port'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label38: TLabel
          Left = 133
          Top = 25
          Width = 27
          Height = 13
          Caption = 'Value'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object ResetAll: TSpeedButton
          Left = 98
          Top = 62
          Width = 17
          Height = 17
          OnClick = ResetAllClick
        end
        object Label39: TLabel
          Left = 122
          Top = 64
          Width = 42
          Height = 13
          Caption = 'Reset All'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object PortHex: TLabel
          Left = 101
          Top = 27
          Width = 30
          Height = 13
          AutoSize = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Set3Reel: TSpeedButton
          Left = 98
          Top = 82
          Width = 17
          Height = 17
          OnClick = SetReelsClick
        end
        object Label17: TLabel
          Left = 122
          Top = 84
          Width = 66
          Height = 13
          Caption = 'Set 3 reel 012'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Set4Reel: TSpeedButton
          Tag = 2
          Left = 98
          Top = 122
          Width = 17
          Height = 17
          OnClick = SetReelsClick
        end
        object Label18: TLabel
          Left = 122
          Top = 124
          Width = 45
          Height = 13
          Caption = 'Set 4 reel'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object SpeedButton2: TSpeedButton
          Tag = 1
          Left = 98
          Top = 102
          Width = 17
          Height = 17
          OnClick = SetReelsClick
        end
        object Label21: TLabel
          Left = 122
          Top = 104
          Width = 66
          Height = 13
          Caption = 'Set 3 reel 123'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Port: TEdit
          Left = 42
          Top = 23
          Width = 33
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 3
          ParentFont = False
          TabOrder = 0
          Text = '0'
          OnChange = PortChange
        end
        object UpDown2: TUpDown
          Left = 75
          Top = 23
          Width = 16
          Height = 21
          Associate = Port
          Max = 511
          TabOrder = 1
          Thousands = False
        end
        object lamp: TRadioButton
          Left = 10
          Top = 109
          Width = 57
          Height = 17
          Caption = 'Lamp'
          TabOrder = 2
          OnClick = TypeClick
        end
        object triac: TRadioButton
          Tag = 3
          Left = 10
          Top = 141
          Width = 57
          Height = 17
          Caption = 'Triac'
          TabOrder = 4
          OnClick = TypeClick
        end
        object ledseg: TRadioButton
          Tag = 4
          Left = 10
          Top = 157
          Width = 81
          Height = 17
          Caption = 'LED Seg'
          TabOrder = 5
          OnClick = TypeClick
        end
        object ledsegdigit: TRadioButton
          Tag = 6
          Left = 81
          Top = 157
          Width = 97
          Height = 17
          Caption = 'LED (Seg) Digit'
          TabOrder = 6
          OnClick = TypeClick
        end
        object Value: TEdit
          Left = 168
          Top = 23
          Width = 23
          Height = 21
          Enabled = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          TabOrder = 7
          Text = '0'
          OnChange = ValueChange
        end
        object unused: TRadioButton
          Tag = 1
          Left = 10
          Top = 60
          Width = 73
          Height = 17
          Caption = 'Un-Used'
          TabOrder = 8
          OnClick = TypeClick
        end
        object ledbcd: TRadioButton
          Tag = 5
          Left = 10
          Top = 173
          Width = 73
          Height = 17
          Caption = 'LED BCD'
          TabOrder = 9
          OnClick = TypeClick
        end
        object sound: TRadioButton
          Tag = 8
          Left = 10
          Top = 189
          Width = 57
          Height = 17
          Caption = 'Sound'
          TabOrder = 11
          OnClick = TypeClick
        end
        object hopper: TRadioButton
          Tag = 9
          Left = 10
          Top = 205
          Width = 91
          Height = 17
          Caption = 'Hopper Motor'
          TabOrder = 12
          OnClick = TypeClick
        end
        object ExtClock: TRadioButton
          Tag = 10
          Left = 10
          Top = 221
          Width = 96
          Height = 17
          Caption = 'Extender Clock'
          TabOrder = 13
          OnClick = TypeClick
        end
        object ExtData: TRadioButton
          Tag = 11
          Left = 10
          Top = 237
          Width = 89
          Height = 17
          Caption = 'Extender Data'
          TabOrder = 14
          OnClick = TypeClick
        end
        object ExtAddress: TRadioButton
          Tag = 12
          Left = 10
          Top = 253
          Width = 107
          Height = 17
          Caption = 'Extender Address'
          TabOrder = 15
          OnClick = TypeClick
        end
        object ExtReset: TRadioButton
          Tag = 13
          Left = 10
          Top = 269
          Width = 97
          Height = 17
          Caption = 'Extender Reset'
          TabOrder = 16
          OnClick = TypeClick
        end
        object ledbcddigit: TRadioButton
          Tag = 7
          Left = 81
          Top = 173
          Width = 105
          Height = 17
          Caption = 'LED (BCD) Digit'
          TabOrder = 10
          OnClick = TypeClick
        end
        object meter: TRadioButton
          Tag = 2
          Left = 10
          Top = 125
          Width = 57
          Height = 17
          Caption = 'Meter'
          TabOrder = 3
          OnClick = TypeClick
        end
        object Rreel: TRadioButton
          Tag = 14
          Left = 10
          Top = 93
          Width = 57
          Height = 17
          Caption = 'Reel'
          TabOrder = 17
          OnClick = TypeClick
        end
        object DisplayClock: TRadioButton
          Tag = 15
          Left = 10
          Top = 285
          Width = 89
          Height = 17
          Caption = 'Display Clock'
          TabOrder = 18
          OnClick = TypeClick
        end
        object DisplayData: TRadioButton
          Tag = 16
          Left = 10
          Top = 301
          Width = 89
          Height = 17
          Caption = 'Display Data'
          TabOrder = 19
          OnClick = TypeClick
        end
        object DisplayStrobe: TRadioButton
          Tag = 17
          Left = 10
          Top = 317
          Width = 89
          Height = 17
          Caption = 'Display Strobe'
          TabOrder = 20
          OnClick = TypeClick
        end
        object IODebug: TRadioButton
          Tag = 18
          Left = 10
          Top = 77
          Width = 57
          Height = 17
          Caption = 'Debug'
          TabOrder = 21
          OnClick = TypeClick
        end
        object TriacAndLamp: TRadioButton
          Tag = 19
          Left = 10
          Top = 333
          Width = 89
          Height = 17
          Caption = 'Triac && Lamp'
          TabOrder = 22
          OnClick = TypeClick
        end
        object Page: TRadioButton
          Tag = 20
          Left = 10
          Top = 349
          Width = 78
          Height = 17
          Caption = 'ROM Page'
          TabOrder = 23
          OnClick = TypeClick
        end
      end
      object TSECFitted: TRadioGroup
        Left = 175
        Top = 277
        Width = 52
        Height = 63
        Caption = 'SEC'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 11
        Visible = False
        OnClick = TSECFittedClick
      end
      object PitchBox: TGroupBox
        Left = 328
        Top = 204
        Width = 243
        Height = 58
        Caption = 'Sound Pitch'
        TabOrder = 46
        Visible = False
        object PitchSlider: TTrackBar
          Left = 14
          Top = 17
          Width = 209
          Height = 29
          Max = 100
          Position = 50
          TabOrder = 0
          TickStyle = tsNone
          OnChange = PitchSliderChange
        end
      end
      object Mouse_Mode: TGroupBox
        Left = 417
        Top = 192
        Width = 90
        Height = 103
        Caption = 'Mouse Mode'
        TabOrder = 54
        object Label19: TLabel
          Left = 39
          Top = 24
          Width = 37
          Height = 13
          Caption = 'Left But'
        end
        object Label20: TLabel
          Left = 39
          Top = 52
          Width = 44
          Height = 13
          Caption = 'Right But'
        end
        object LeftButton: TEdit
          Left = 7
          Top = 22
          Width = 26
          Height = 21
          TabOrder = 0
          OnChange = MouseButtonChange
        end
        object RightButton: TEdit
          Left = 7
          Top = 49
          Width = 26
          Height = 21
          TabOrder = 1
          OnChange = MouseButtonChange
        end
        object NoCursor: TCheckBox
          Left = 9
          Top = 76
          Width = 71
          Height = 15
          Caption = 'No Cursor'
          TabOrder = 2
          OnClick = NoCursorClick
        end
      end
      object DIPSwitch3: TGroupBox
        Left = 255
        Top = 197
        Width = 177
        Height = 89
        Caption = 'DIP Switch 3'
        TabOrder = 2
        Visible = False
        object DIPLabel19: TLabel
          Tag = 18
          Left = 99
          Top = 66
          Width = 6
          Height = 13
          Caption = '3'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel18: TLabel
          Tag = 17
          Left = 67
          Top = 66
          Width = 6
          Height = 13
          Caption = '2'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel17: TLabel
          Tag = 16
          Left = 35
          Top = 66
          Width = 6
          Height = 13
          Caption = '1'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel20: TLabel
          Tag = 19
          Left = 131
          Top = 66
          Width = 6
          Height = 13
          Caption = '4'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Dip33: TzcLightOnOff
          Tag = 16
          Left = 24
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 0
          OnClick = Dip3Click
        end
        object Dip32: TzcLightOnOff
          Tag = 17
          Left = 56
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 1
          OnClick = Dip3Click
        end
        object Dip31: TzcLightOnOff
          Tag = 18
          Left = 88
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 2
          OnClick = Dip3Click
        end
        object Dip30: TzcLightOnOff
          Tag = 19
          Left = 120
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 3
          OnClick = Dip3Click
        end
      end
      object Aux: TRadioGroup
        Left = 87
        Top = 317
        Width = 81
        Height = 65
        Caption = 'Display Port'
        ItemIndex = 0
        Items.Strings = (
          'Displays'
          'Meters'
          'bwb')
        TabOrder = 13
        Visible = False
        OnClick = AuxClick
      end
      object PICType: TRadioGroup
        Left = 375
        Top = 283
        Width = 39
        Height = 62
        Caption = 'PIC'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2'
          '3')
        TabOrder = 29
        Visible = False
        OnClick = PICTypeClick
      end
      object CharacterAddr: TGroupBox
        Left = 439
        Top = 341
        Width = 65
        Height = 49
        Caption = 'Chr Addr'
        TabOrder = 7
        Visible = False
        object ChrAddress: TEdit
          Left = 8
          Top = 18
          Width = 49
          Height = 23
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          MaxLength = 5
          ParentFont = False
          TabOrder = 0
          OnChange = ChrAddressChange
        end
      end
      object J2: TRadioGroup
        Left = 407
        Top = 5
        Width = 58
        Height = 55
        Caption = 'J2'
        ItemIndex = 0
        Items.Strings = (
          'IRQ3'
          'IRQ5')
        TabOrder = 10
        Visible = False
        OnClick = J2Click
      end
      object sys5sound: TRadioGroup
        Left = 471
        Top = 337
        Width = 81
        Height = 57
        Caption = 'Sound Type'
        ItemIndex = 0
        Items.Strings = (
          'Std'
          'Yamaha')
        TabOrder = 24
        Visible = False
        OnClick = sys5soundClick
      end
      object RotaryCtl: TRadioGroup
        Left = 436
        Top = 380
        Width = 89
        Height = 57
        Caption = 'Rotary Switch'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 27
        OnClick = RotaryCtlClick
      end
      object AceExtender: TRadioGroup
        Left = 87
        Top = 365
        Width = 81
        Height = 60
        Caption = 'Extender'
        ItemIndex = 0
        Items.Strings = (
          'Sound'
          'Reels'
          '5 Reel')
        TabOrder = 28
        Visible = False
        OnClick = AceExtenderClick
      end
      object ReelBoard: TRadioGroup
        Left = 341
        Top = 338
        Width = 71
        Height = 56
        Caption = 'Reel Board'
        ItemIndex = 0
        Items.Strings = (
          '3/4'
          '6')
        TabOrder = 19
        Visible = False
        OnClick = ReelBoardClick
      end
      object Palette_Type: TRadioGroup
        Left = 112
        Top = 372
        Width = 89
        Height = 57
        Caption = 'Palette Type'
        ItemIndex = 0
        Items.Strings = (
          'ef9369'
          'bt481')
        TabOrder = 34
        Visible = False
        OnClick = Palette_TypeClick
      end
      object xram: TRadioGroup
        Left = 207
        Top = 372
        Width = 89
        Height = 57
        Caption = 'XRam'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 35
        Visible = False
        OnClick = xramClick
      end
      object PCKeyLoc: TRadioGroup
        Left = 160
        Top = 372
        Width = 89
        Height = 49
        Caption = 'PC Key Location'
        ItemIndex = 0
        Items.Strings = (
          'Main Board'
          'Video Board')
        TabOrder = 37
        Visible = False
        OnClick = PCKeyLocClick
      end
      object Misc: TGroupBox
        Left = 439
        Top = 197
        Width = 84
        Height = 73
        Caption = 'Misc'
        TabOrder = 5
        Visible = False
        object Aux2inv: TCheckBox
          Left = 8
          Top = 32
          Width = 72
          Height = 17
          Caption = 'Aux2 Invert'
          TabOrder = 0
          OnClick = AuxinvClick
        end
        object TDoorInvert: TCheckBox
          Left = 8
          Top = 48
          Width = 72
          Height = 17
          Caption = 'Door Invert'
          TabOrder = 1
          OnClick = TDoorInvertClick
        end
        object Aux1inv: TCheckBox
          Left = 8
          Top = 16
          Width = 72
          Height = 17
          Caption = 'Aux1 Invert'
          TabOrder = 2
          OnClick = AuxinvClick
        end
      end
      object GameType: TGroupBox
        Left = 454
        Top = 4
        Width = 116
        Height = 64
        Caption = 'PIC Type'
        TabOrder = 39
        object BFMPicType: TComboBox
          Left = 7
          Top = 22
          Width = 95
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnChange = BFMPicTypeChange
          Items.Strings = (
            'Normal'
            'Gamestec'
            'Leisure Link')
        end
      end
      object AutoLampTest: TRadioGroup
        Left = 246
        Top = 371
        Width = 65
        Height = 56
        Caption = 'Lamp Test'
        ItemIndex = 0
        Items.Strings = (
          'Pass'
          'Fail')
        TabOrder = 31
        OnClick = AutoLampTestClick
      end
      object MPU2Relay: TGroupBox
        Left = 454
        Top = 50
        Width = 105
        Height = 64
        Caption = 'Relay'
        TabOrder = 40
        object MPU2Triac: TComboBox
          Left = 10
          Top = 23
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnChange = MPU2TriacChange
          Items.Strings = (
            'No Relay'
            'Triac 1'
            'Triac 2'
            'Triac 3'
            'Triac 4'
            'Triac 5'
            'Triac 6'
            'Triac 7'
            'Triac 8'
            'Triac 9'
            'Triac 10'
            'Triac 11'
            'Triac 12'
            'Triac 13'
            'Triac 14'
            '')
        end
      end
      object BBNVRam: TRadioGroup
        Left = 310
        Top = 292
        Width = 89
        Height = 57
        Caption = 'NVRAM'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 43
        Visible = False
        OnClick = BBNVRamClick
      end
      object BBReelType: TRadioGroup
        Left = 308
        Top = 359
        Width = 89
        Height = 57
        Caption = 'Reel Type'
        ItemIndex = 0
        Items.Strings = (
          'Solenoid'
          'Stepper')
        TabOrder = 44
        Visible = False
        OnClick = BBReelTypeClick
      end
      object Sys1ReelType: TRadioGroup
        Left = 183
        Top = 321
        Width = 97
        Height = 73
        Caption = 'Reel Type'
        ItemIndex = 0
        Items.Strings = (
          '4 Reel'
          '6 Reel A'
          '6 Reel B')
        TabOrder = 0
        Visible = False
        OnClick = Sys1ReelTypeClick
      end
      object ProconnType: TRadioGroup
        Left = 17
        Top = 364
        Width = 89
        Height = 69
        Caption = 'Type'
        ItemIndex = 0
        Items.Strings = (
          'PC92'
          'PC90'
          'PC Plus')
        TabOrder = 33
        Visible = False
        OnClick = ProconnTypeClick
      end
      object ECoinLED: TRadioGroup
        Left = 451
        Top = 322
        Width = 89
        Height = 57
        Caption = '7Seg'
        ItemIndex = 0
        Items.Strings = (
          'Type 1'
          'Type 2')
        TabOrder = 45
        OnClick = ECoinLEDClick
      end
      object SampledSound: TRadioGroup
        Left = 389
        Top = 333
        Width = 93
        Height = 66
        Caption = 'Sampled Sound'
        ItemIndex = 0
        Items.Strings = (
          'NEC'
          'OKI'
          'Global')
        TabOrder = 38
        Visible = False
        OnClick = SampledSoundClick
      end
      object BBSoundType: TRadioGroup
        Left = 308
        Top = 355
        Width = 89
        Height = 66
        Caption = 'Sound Type'
        ItemIndex = 0
        Items.Strings = (
          'NE566'
          'NE555'
          'NE555-2')
        TabOrder = 47
        Visible = False
        OnClick = BBSoundTypeClick
      end
      object PicCode: TGroupBox
        Left = 95
        Top = 148
        Width = 56
        Height = 54
        Caption = 'PIC Code'
        TabOrder = 30
        Visible = False
        object PIC: TEdit
          Left = 7
          Top = 20
          Width = 38
          Height = 23
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          MaxLength = 4
          ParentFont = False
          TabOrder = 0
          OnChange = PICChange
        end
      end
      object MPS2Specific: TRadioGroup
        Left = 484
        Top = 286
        Width = 85
        Height = 51
        Caption = 'Game'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'Other'
          'Reel Bonus')
        ParentCtl3D = False
        TabOrder = 41
        Visible = False
        OnClick = MPS2SpecificClick
      end
      object ccTalkEn: TRadioGroup
        Left = 464
        Top = 372
        Width = 55
        Height = 56
        Caption = 'ccTalk'
        Ctl3D = True
        ItemIndex = 1
        Items.Strings = (
          'No'
          'Yes')
        ParentCtl3D = False
        TabOrder = 50
        Visible = False
        OnClick = ccTalkEnClick
      end
      object RotarySwitch: TGroupBox
        Left = 167
        Top = 317
        Width = 81
        Height = 49
        Caption = 'Rotary Switch'
        TabOrder = 15
        Visible = False
        object UpDown1: TUpDown
          Left = 40
          Top = 20
          Width = 16
          Height = 21
          Associate = RotarySW
          Max = 15
          TabOrder = 0
          OnClick = UpDown1Click
        end
        object RotarySW: TEdit
          Left = 15
          Top = 20
          Width = 25
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          ReadOnly = True
          TabOrder = 1
          Text = '0'
        end
      end
      object RNG: TRadioGroup
        Left = 393
        Top = 371
        Width = 74
        Height = 63
        Caption = 'RNG'
        ItemIndex = 0
        Items.Strings = (
          'None'
          'Type 1'
          'Type 2')
        TabOrder = 32
        OnClick = RNGClick
      end
      object S4LEDS: TRadioGroup
        Left = 213
        Top = 328
        Width = 92
        Height = 63
        Caption = 'LEDS'
        ItemIndex = 0
        Items.Strings = (
          'Normal'
          'LED board'
          'Reflex'
          'Upside Down')
        TabOrder = 22
        Visible = False
        OnClick = S4LEDSClick
      end
      object CoinMech: TRadioGroup
        Left = 103
        Top = 181
        Width = 66
        Height = 63
        Caption = 'Coin Mech'
        ItemIndex = 0
        Items.Strings = (
          'Parallel'
          'Binary')
        TabOrder = 9
        Visible = False
        OnClick = CoinMechClick
      end
      object PayoutSense: TGroupBox
        Left = 439
        Top = 277
        Width = 120
        Height = 97
        Caption = 'Meter Payout/Sense'
        TabOrder = 6
        Visible = False
        object Label3: TLabel
          Left = 41
          Top = 20
          Width = 27
          Height = 13
          Caption = 'Meter'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label4: TLabel
          Left = 85
          Top = 20
          Width = 24
          Height = 13
          Caption = 'Triac'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label14: TLabel
          Left = 8
          Top = 69
          Width = 26
          Height = 13
          Caption = 'Mask'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label15: TLabel
          Left = 6
          Top = 42
          Width = 31
          Height = 13
          Caption = 'Button'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object TMeterSense: TEdit
          Left = 44
          Top = 39
          Width = 19
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          TabOrder = 0
          Text = '19'
          OnChange = SenseChange
        end
        object TTriacSense: TEdit
          Left = 86
          Top = 39
          Width = 19
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          TabOrder = 1
          OnChange = SenseChange
        end
        object TMeterMask: TEdit
          Left = 44
          Top = 66
          Width = 19
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          TabOrder = 2
          Text = '3F'
          OnChange = MaskChange
        end
        object TTriacMask: TEdit
          Left = 86
          Top = 66
          Width = 19
          Height = 21
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          MaxLength = 2
          ParentFont = False
          TabOrder = 3
          OnChange = MaskChange
        end
      end
      object EpochHop: TRadioGroup
        Left = 91
        Top = 328
        Width = 101
        Height = 96
        Caption = 'Hopper'
        ItemIndex = 0
        Items.Strings = (
          'Coin Controls'
          'Universal'
          'Coin Controls II'
          'Other'
          'Universal II')
        TabOrder = 23
        OnClick = EpochHopClick
      end
      object MPU4Alpha: TRadioGroup
        Left = 17
        Top = 61
        Width = 72
        Height = 55
        Caption = 'Alpha Cable'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'Normal'
          'C <-> R')
        ParentCtl3D = False
        TabOrder = 52
        Visible = False
        OnClick = MPU4AlphaClick
      end
      object DIPSwitch1: TGroupBox
        Left = 255
        Top = 5
        Width = 297
        Height = 89
        Caption = 'DIP Switch 1'
        TabOrder = 3
        Visible = False
        object DIPLabel2: TLabel
          Tag = 1
          Left = 67
          Top = 66
          Width = 6
          Height = 13
          Caption = '2'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel1: TLabel
          Left = 35
          Top = 66
          Width = 6
          Height = 13
          Caption = '1'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel3: TLabel
          Tag = 2
          Left = 99
          Top = 66
          Width = 6
          Height = 13
          Caption = '3'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel4: TLabel
          Tag = 3
          Left = 131
          Top = 66
          Width = 6
          Height = 13
          Caption = '4'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel5: TLabel
          Tag = 4
          Left = 163
          Top = 66
          Width = 6
          Height = 13
          Caption = '5'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel6: TLabel
          Tag = 5
          Left = 195
          Top = 66
          Width = 6
          Height = 13
          Caption = '6'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel7: TLabel
          Tag = 6
          Left = 227
          Top = 66
          Width = 6
          Height = 13
          Caption = '7'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel8: TLabel
          Tag = 7
          Left = 259
          Top = 66
          Width = 6
          Height = 13
          Caption = '8'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Dip17: TzcLightOnOff
          Left = 24
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 0
          OnClick = Dip1Click
        end
        object Dip16: TzcLightOnOff
          Tag = 1
          Left = 56
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 1
          OnClick = Dip1Click
        end
        object Dip15: TzcLightOnOff
          Tag = 2
          Left = 88
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 2
          OnClick = Dip1Click
        end
        object Dip14: TzcLightOnOff
          Tag = 3
          Left = 120
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 3
          OnClick = Dip1Click
        end
        object Dip13: TzcLightOnOff
          Tag = 4
          Left = 152
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 4
          OnClick = Dip1Click
        end
        object Dip12: TzcLightOnOff
          Tag = 5
          Left = 184
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 5
          OnClick = Dip1Click
        end
        object Dip11: TzcLightOnOff
          Tag = 6
          Left = 216
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 6
          OnClick = Dip1Click
        end
        object Dip10: TzcLightOnOff
          Tag = 7
          Left = 248
          Top = 24
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 7
          OnClick = Dip1Click
        end
      end
      object DIPSwitch2: TGroupBox
        Left = 255
        Top = 101
        Width = 297
        Height = 89
        Caption = 'DIP Switch 2'
        TabOrder = 17
        Visible = False
        object DIPLabel16: TLabel
          Tag = 15
          Left = 259
          Top = 66
          Width = 6
          Height = 13
          Caption = '8'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel15: TLabel
          Tag = 14
          Left = 227
          Top = 66
          Width = 6
          Height = 13
          Caption = '7'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel14: TLabel
          Tag = 13
          Left = 195
          Top = 66
          Width = 6
          Height = 13
          Caption = '6'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel13: TLabel
          Tag = 12
          Left = 163
          Top = 66
          Width = 6
          Height = 13
          Caption = '5'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel12: TLabel
          Tag = 11
          Left = 131
          Top = 66
          Width = 6
          Height = 13
          Caption = '4'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel11: TLabel
          Tag = 10
          Left = 99
          Top = 66
          Width = 6
          Height = 13
          Caption = '3'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel10: TLabel
          Tag = 9
          Left = 67
          Top = 66
          Width = 6
          Height = 13
          Caption = '2'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object DIPLabel9: TLabel
          Tag = 8
          Left = 35
          Top = 66
          Width = 6
          Height = 13
          Caption = '1'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Dip27: TzcLightOnOff
          Tag = 8
          Left = 24
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 0
          OnClick = Dip2Click
        end
        object Dip26: TzcLightOnOff
          Tag = 9
          Left = 56
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 1
          OnClick = Dip2Click
        end
        object Dip25: TzcLightOnOff
          Tag = 10
          Left = 88
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 2
          OnClick = Dip2Click
        end
        object Dip24: TzcLightOnOff
          Tag = 11
          Left = 120
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 3
          OnClick = Dip2Click
        end
        object Dip23: TzcLightOnOff
          Tag = 12
          Left = 152
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 4
          OnClick = Dip2Click
        end
        object Dip22: TzcLightOnOff
          Tag = 13
          Left = 184
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 5
          OnClick = Dip2Click
        end
        object Dip21: TzcLightOnOff
          Tag = 14
          Left = 216
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 6
          OnClick = Dip2Click
        end
        object Dip20: TzcLightOnOff
          Tag = 15
          Left = 248
          Top = 22
          Width = 28
          Height = 43
          Cursor = crHandPoint
          PopupMenu = DIPMenu
          ParentColor = False
          TabOrder = 7
          OnClick = Dip2Click
        end
      end
      object ProconnDisplay: TRadioGroup
        Left = 473
        Top = 365
        Width = 79
        Height = 56
        Caption = 'Display Type'
        Ctl3D = True
        ItemIndex = 1
        Items.Strings = (
          'VFD'
          'LCD')
        ParentCtl3D = False
        TabOrder = 53
        Visible = False
        OnClick = ProconnDisplayClick
      end
      object MachineID: TRadioGroup
        Left = 456
        Top = 241
        Width = 79
        Height = 86
        Caption = 'Machine ID'
        ItemIndex = 0
        Items.Strings = (
          'Master'
          'ID 2'
          'ID 3'
          'ID 4')
        TabOrder = 51
        Visible = False
        OnClick = MachineIDClick
      end
      object BBRelayType: TRadioGroup
        Left = 508
        Top = 370
        Width = 79
        Height = 56
        Caption = 'Motor Relay'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'None'
          'M8')
        ParentCtl3D = False
        TabOrder = 56
        Visible = False
        OnClick = BBRelayTypeClick
      end
      object LVD: TRadioGroup
        Left = 7
        Top = 213
        Width = 52
        Height = 49
        Caption = 'LVD'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 18
        Visible = False
        OnClick = LVDClick
      end
      object IOType: TRadioGroup
        Left = 231
        Top = 22
        Width = 81
        Height = 47
        Caption = 'Multiplex Type'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2')
        TabOrder = 59
        Visible = False
        OnClick = IOTypeClick
      end
      object A1IOType: TRadioGroup
        Left = 233
        Top = 24
        Width = 81
        Height = 47
        Caption = 'Multiplex Type'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2')
        TabOrder = 60
        Visible = False
        OnClick = IOTypeClick
      end
      object FPGAType: TRadioGroup
        Left = 208
        Top = 6
        Width = 81
        Height = 49
        Caption = 'FPGA Type'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2')
        TabOrder = 58
        Visible = False
        OnClick = FPGATypeClick
      end
      object ID_Detect: TRadioGroup
        Left = 233
        Top = 25
        Width = 81
        Height = 62
        Caption = 'ID Detect'
        ItemIndex = 0
        Items.Strings = (
          'None'
          'Reel4'
          'Matrix')
        TabOrder = 62
        Visible = False
        OnClick = ID_DetectClick
      end
      object A1FPGAType: TRadioGroup
        Left = 210
        Top = 8
        Width = 81
        Height = 49
        Caption = 'FPGA Type'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2')
        TabOrder = 63
        Visible = False
        OnClick = FPGATypeClick
      end
      object MODType: TRadioGroup
        Left = 231
        Top = 35
        Width = 68
        Height = 49
        Caption = 'Mod Type'
        ItemIndex = 0
        Items.Strings = (
          '2'
          '4')
        TabOrder = 64
        Visible = False
        OnClick = MODTypeClick
      end
      object MAXI_ReelType: TRadioGroup
        Left = 41
        Top = 337
        Width = 106
        Height = 85
        Caption = 'Reel Type'
        ItemIndex = 0
        Items.Strings = (
          '3 Reel Stepper'
          '4 Reel Stepper'
          '3 Reel Motor'
          '4 Reel Motor')
        TabOrder = 65
        Visible = False
        OnClick = MAXI_ReelTypeClick
      end
      object SYS1Stepper: TRadioGroup
        Left = 81
        Top = 340
        Width = 78
        Height = 60
        Caption = 'Step Mode'
        ItemIndex = 0
        Items.Strings = (
          'Full Step'
          'Half Step')
        TabOrder = 67
        Visible = False
        OnClick = SYS1StepperClick
      end
      object SpaceDongleType: TRadioGroup
        Left = 462
        Top = 344
        Width = 77
        Height = 55
        Caption = 'Serial Dongle'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        ParentCtl3D = False
        TabOrder = 69
        Visible = False
        OnClick = SpaceDongleTypeClick
      end
      object Meters: TGroupBox
        Left = 128
        Top = 277
        Width = 305
        Height = 97
        Caption = 'Meters'
        TabOrder = 26
        Visible = False
        object Label9: TLabel
          Left = 92
          Top = 26
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object Label10: TLabel
          Left = 244
          Top = 26
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object Label11: TLabel
          Left = 244
          Top = 50
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object Label12: TLabel
          Left = 92
          Top = 50
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object Label6: TLabel
          Left = 70
          Top = 8
          Width = 9
          Height = 13
          Caption = 'In'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label13: TLabel
          Left = 222
          Top = 8
          Width = 17
          Height = 13
          Caption = 'Out'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentFont = False
        end
        object Label7: TLabel
          Left = 92
          Top = 74
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object Label8: TLabel
          Left = 244
          Top = 74
          Width = 8
          Height = 15
          Caption = '*'
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'Fixedsys'
          Font.Style = []
          ParentFont = False
        end
        object CashInSource: TComboBox
          Left = 8
          Top = 24
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 0
          OnChange = TotalInChange
        end
        object CashInMult: TComboBox
          Tag = 6
          Left = 104
          Top = 24
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 1
          OnChange = TotalInChange
        end
        object CashOutMult: TComboBox
          Tag = 9
          Left = 256
          Top = 24
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 2
          OnChange = TotalOutChange
        end
        object CashOutSource: TComboBox
          Tag = 3
          Left = 160
          Top = 24
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 3
          OnChange = TotalOutChange
        end
        object TokenInSource: TComboBox
          Tag = 1
          Left = 8
          Top = 48
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 4
          OnChange = TotalInChange
        end
        object TokenInMult: TComboBox
          Tag = 7
          Left = 104
          Top = 48
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 5
          OnChange = TotalInChange
        end
        object TokenOutMult: TComboBox
          Tag = 10
          Left = 256
          Top = 48
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 6
          OnChange = TotalOutChange
        end
        object TokenOutSource: TComboBox
          Tag = 4
          Left = 160
          Top = 48
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 7
          OnChange = TotalOutChange
        end
        object CashInSource2: TComboBox
          Tag = 2
          Left = 8
          Top = 72
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 8
          OnChange = TotalInChange
        end
        object CashInMult2: TComboBox
          Tag = 8
          Left = 104
          Top = 72
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 9
          OnChange = TotalInChange
        end
        object CashOutSource2: TComboBox
          Tag = 5
          Left = 160
          Top = 72
          Width = 81
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 10
          OnChange = TotalOutChange
        end
        object CashOutMult2: TComboBox
          Tag = 11
          Left = 256
          Top = 72
          Width = 41
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          Font.Charset = ANSI_CHARSET
          Font.Color = clWindowText
          Font.Height = -11
          Font.Name = 'MS Sans Serif'
          Font.Style = []
          ParentDoubleBuffered = False
          ParentFont = False
          TabOrder = 11
          OnChange = TotalOutChange
        end
      end
      object AstraDM: TRadioGroup
        Left = 48
        Top = 216
        Width = 52
        Height = 49
        Caption = 'DM Type'
        ItemIndex = 0
        Items.Strings = (
          '1'
          '2')
        TabOrder = 71
        Visible = False
        OnClick = AstraDMClick
      end
      object ECoinHopper: TGroupBox
        Left = 482
        Top = 114
        Width = 81
        Height = 127
        Caption = 'Hopper IO'
        TabOrder = 68
        object Label22: TLabel
          Left = 8
          Top = 25
          Width = 33
          Height = 13
          Caption = 'Motor1'
        end
        object Label23: TLabel
          Left = 8
          Top = 48
          Width = 29
          Height = 13
          Caption = 'Opto1'
        end
        object Label24: TLabel
          Left = 8
          Top = 77
          Width = 33
          Height = 13
          Caption = 'Motor2'
        end
        object Label25: TLabel
          Left = 8
          Top = 100
          Width = 29
          Height = 13
          Caption = 'Opto2'
        end
        object ECoinMotor1: TEdit
          Left = 45
          Top = 22
          Width = 26
          Height = 21
          MaxLength = 3
          TabOrder = 0
          OnChange = ECoinMotorChange
        end
        object ECoinOpto1: TEdit
          Left = 45
          Top = 45
          Width = 26
          Height = 21
          MaxLength = 3
          TabOrder = 1
          OnChange = ECoinOptoChange
        end
        object ECoinMotor2: TEdit
          Tag = 1
          Left = 45
          Top = 74
          Width = 26
          Height = 21
          MaxLength = 3
          TabOrder = 2
          OnChange = ECoinMotorChange
        end
        object ECoinOpto2: TEdit
          Tag = 1
          Left = 45
          Top = 97
          Width = 26
          Height = 21
          MaxLength = 3
          TabOrder = 3
          OnChange = ECoinOptoChange
        end
      end
      object CabinetType: TRadioGroup
        Left = 95
        Top = 65
        Width = 72
        Height = 64
        Caption = 'Cabinet Style'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'Default'
          'Rio'
          'Genesis')
        ParentCtl3D = False
        TabOrder = 72
        Visible = False
        OnClick = CabinetTypeClick
      end
      object NoteAcc: TRadioGroup
        Left = 176
        Top = 333
        Width = 65
        Height = 63
        Caption = 'NV4 Note'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 20
        OnClick = NoteAccClick
      end
      object AstraR5Optos: TRadioGroup
        Left = 347
        Top = 15
        Width = 86
        Height = 47
        Caption = 'Reel 56 Optos'
        ItemIndex = 0
        Items.Strings = (
          'Type 1'
          'Type 2')
        TabOrder = 75
        Visible = False
        OnClick = AstraR5OptosClick
      end
      object BBMotorType: TRadioGroup
        Left = 482
        Top = 321
        Width = 79
        Height = 56
        Caption = 'Motor Drive'
        Ctl3D = True
        ItemIndex = 0
        Items.Strings = (
          'B10'
          'B13')
        ParentCtl3D = False
        TabOrder = 55
        Visible = False
        OnClick = BBMotorTypeClick
      end
      object SegmentDisplay: TGroupBox
        Left = 279
        Top = 235
        Width = 101
        Height = 47
        Caption = '7 Seg Display'
        TabOrder = 78
        Visible = False
        OnClick = SegmentDisplayTypeClick
        object SegmentDisplayType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnClick = SegmentDisplayTypeClick
          Items.Strings = (
            'Barcrest'
            'Extended'
            'Extended 2'
            'Extended 3'
            'SWP'
            'Extended 4'
            'Extended 5'
            'Extended 6')
        end
      end
      object Extender: TGroupBox
        Left = 282
        Top = 285
        Width = 101
        Height = 47
        Caption = 'Extender Aux1'
        TabOrder = 79
        Visible = False
        OnClick = SegmentDisplayTypeClick
        object ExtenderType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'None'
          OnClick = ExtenderClick
          Items.Strings = (
            'None'
            'Small'
            'Large 1'
            'Large 2'
            'Large 3'
            'Sml BWB'
            'Crystal')
        end
      end
      object Reels: TGroupBox
        Left = 279
        Top = 125
        Width = 101
        Height = 47
        Caption = 'Reels'
        TabOrder = 80
        Visible = False
        object ReelsType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = '3/4'
          OnClick = ReelsClick
          Items.Strings = (
            '3/4'
            '5a'
            '6'
            '5b'
            '5c'
            '7'
            '6b'
            '3/4/5')
        end
      end
      object Encryption: TGroupBox
        Left = 169
        Top = 252
        Width = 101
        Height = 47
        Caption = 'Encryption'
        TabOrder = 82
        Visible = False
        object EncryptionType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'Normal'
          OnClick = EncryptionClick
          Items.Strings = (
            'Normal'
            'Crystal'
            'Crystal 2'
            'None')
        end
      end
      object CharType: TGroupBox
        Left = 62
        Top = 207
        Width = 101
        Height = 47
        Caption = 'Character'
        TabOrder = 83
        Visible = False
        object CharacterType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'Barcrest'
          OnClick = CharTypeClick
          Items.Strings = (
            'Barcrest'
            'BWB'
            'BWB Early'
            'Coinworld')
        end
      end
      object THopperMPU5: TGroupBox
        Left = 39
        Top = 160
        Width = 101
        Height = 47
        Caption = 'Hopper Type'
        TabOrder = 85
        Visible = False
        object THopperMPU5Type: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnClick = THopperMPU5Click
          Items.Strings = (
            'Compact'
            'Universal'
            'Twin'
            'New'
            'Serial'
            'Compact 2'
            'Twin 2'
            'None')
        end
      end
      object Paging: TGroupBox
        Left = 69
        Top = 260
        Width = 102
        Height = 47
        Caption = 'ROM Paging'
        TabOrder = 86
        Visible = False
        object Paging_Type: TComboBox
          Left = 7
          Top = 17
          Width = 92
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = '1/4/8 pages'
          OnClick = PagingClick
          Items.Strings = (
            '1/4/8 pages'
            '2 pages'
            '8 pages 2')
        end
      end
      object MPU4Type: TRadioGroup
        Left = 255
        Top = 345
        Width = 60
        Height = 49
        Caption = 'Type'
        ItemIndex = 0
        Items.Strings = (
          'Reel'
          'Video')
        TabOrder = 25
        Visible = False
        OnClick = MPU4TypeClick
      end
      object Snd: TGroupBox
        Left = 170
        Top = 199
        Width = 101
        Height = 47
        Caption = 'Sound'
        TabOrder = 81
        Visible = False
        object SndType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'Sample'
          OnClick = SndClick
          Items.Strings = (
            'Sample'
            'Yamaha'
            'Crystal'
            'AY Only'
            'Serial'
            'Coinworld'
            'Sample Only')
        end
      end
      object THoppers: TGroupBox
        Left = 3
        Top = 310
        Width = 86
        Height = 57
        Caption = 'Hoppers'
        TabOrder = 8
        Visible = False
        object THopper1: TCheckBox
          Left = 10
          Top = 16
          Width = 64
          Height = 19
          Caption = 'Hopper 1'
          TabOrder = 0
          OnClick = HopperClick
        end
        object THopper2: TCheckBox
          Left = 10
          Top = 36
          Width = 64
          Height = 19
          Caption = 'Hopper 2'
          TabOrder = 1
          OnClick = HopperClick
        end
      end
      object Adder5Screens: TGroupBox
        Left = 365
        Top = 134
        Width = 101
        Height = 68
        Caption = 'Adder5 Screens'
        TabOrder = 87
        Visible = False
        object Adder5Screen1: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = '600 x 800 V'
          OnClick = Adder5ScreenClick
          Items.Strings = (
            '600 x 800 V'
            '480 x 600 V'
            '800 x 600 H'
            '640 x 480 H')
        end
        object Adder5Screen2: TComboBox
          Tag = 1
          Left = 6
          Top = 40
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 1
          Text = '600 x 800 V'
          OnClick = Adder5ScreenClick
          Items.Strings = (
            '600 x 800 V'
            '480 x 600 V'
            '800 x 600 H'
            '640 x 480 H')
        end
      end
      object Payout: TGroupBox
        Left = 279
        Top = 179
        Width = 101
        Height = 47
        Caption = 'Payout'
        TabOrder = 77
        Visible = False
        object PayoutType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'Tube'
          OnClick = PayoutClick
          Items.Strings = (
            'Tube'
            'Hopper 1'
            'Hopper 2'
            'Hopper 3'
            'Hopper 4'
            'Hopper 5'
            'Global Twin'
            'Prize'
            'Hopper 6'
            'Hopper 7'
            'Hopper 8'
            'Crystal Srl'
            'Prize 2'
            'Crystal 2')
        end
      end
      object DataPak: TGroupBox
        Left = 37
        Top = 108
        Width = 101
        Height = 47
        Caption = 'DataPak'
        TabOrder = 84
        Visible = False
        object DataPakType: TComboBox
          Left = 7
          Top = 17
          Width = 83
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ItemIndex = 0
          ParentDoubleBuffered = False
          TabOrder = 0
          Text = 'No'
          OnClick = DataPakClick
          Items.Strings = (
            'No'
            'Yes'
            'LoopBack')
        end
      end
      object Network: TGroupBox
        Left = 12
        Top = 129
        Width = 103
        Height = 62
        Caption = 'Network Id'
        TabOrder = 66
        Visible = False
        object NetId: TComboBox
          Left = 6
          Top = 25
          Width = 87
          Height = 21
          Style = csDropDownList
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnChange = NetIdChange
          Items.Strings = (
            'None'
            'Master'
            'Slave 2'
            'Slave 3'
            'Slave 4'
            'Slave 5'
            'Slave 6'
            'Slave 7'
            'Slave 8'
            'Slave 9'
            'Slave 10'
            'Slave 11'
            'Community1'
            'Community2'
            'Community3'
            'Community4'
            'Community5'
            'Community6')
        end
      end
      object VideoBrightness: TGroupBox
        Left = 257
        Top = 256
        Width = 160
        Height = 68
        Caption = 'Screen Brightness'
        TabOrder = 88
        Visible = False
        object VideoLev: TLabel
          Left = 69
          Top = 43
          Width = 18
          Height = 13
          Caption = '255'
        end
        object VideoLevel: TTrackBar
          Left = 13
          Top = 19
          Width = 136
          Height = 23
          Max = 255
          TabOrder = 0
          OnChange = VideoLevelChange
        end
      end
      object VolumeControl: TRadioGroup
        Left = 169
        Top = 228
        Width = 85
        Height = 51
        Caption = 'Volume Control'
        ItemIndex = 0
        Items.Strings = (
          'Auto'
          'Manual')
        TabOrder = 70
        Visible = False
        OnClick = VolumeControlClick
      end
      object S4SerialPort: TRadioGroup
        Left = 101
        Top = 297
        Width = 84
        Height = 52
        Caption = 'Serial Port'
        ItemIndex = 0
        Items.Strings = (
          'DataPak'
          'LJpot')
        TabOrder = 76
        Visible = False
        OnClick = S4SerialPortClick
      end
      object SYS85Irq: TRadioGroup
        Left = 180
        Top = 296
        Width = 84
        Height = 52
        Caption = 'IRQ'
        ItemIndex = 0
        Items.Strings = (
          'Normal'
          'ACIA')
        TabOrder = 89
        Visible = False
        OnClick = SYS85IrqClick
      end
      object Sys5CoinIf: TRadioGroup
        Left = 407
        Top = 291
        Width = 84
        Height = 52
        Caption = 'Coin Interface'
        ItemIndex = 0
        Items.Strings = (
          'MS129'
          'Parallel')
        TabOrder = 90
        Visible = False
        OnClick = Sys5CoinIfClick
      end
      object A1HopperType: TRadioGroup
        Left = 271
        Top = 13
        Width = 81
        Height = 78
        Caption = 'Hopper Opto'
        ItemIndex = 0
        Items.Strings = (
          'Normal'
          'Inverted'
          'Reversed'
          'Rev Inv')
        TabOrder = 61
        Visible = False
        OnClick = A1HopperTypeClick
      end
      object USBDriver: TGroupBox
        Left = 13
        Top = 20
        Width = 564
        Height = 418
        Caption = 'PAC Drive Assignments'
        TabOrder = 74
        object Label76: TLabel
          Left = 14
          Top = 21
          Width = 33
          Height = 13
          Caption = 'Boards'
        end
        object Reset: TSpeedButton
          Left = 484
          Top = 196
          Width = 76
          Height = 21
          Caption = 'Reset'
          OnClick = ResetClick
        end
        object Reset2: TSpeedButton
          Tag = 1
          Left = 484
          Top = 218
          Width = 76
          Height = 21
          Caption = 'Reset All'
          OnClick = ResetClick
        end
        object Number1Label: TLabel
          Left = 321
          Top = 343
          Width = 33
          Height = 13
          Caption = 'Value1'
        end
        object Label94: TLabel
          Left = 227
          Top = 343
          Width = 59
          Height = 13
          Caption = 'Output Type'
        end
        object TestLamp: TSpeedButton
          Tag = 1
          Left = 484
          Top = 60
          Width = 76
          Height = 21
          Caption = 'Test Lamps'
          OnMouseDown = TestMouseDown
          OnMouseUp = TestMouseUp
        end
        object TestTriac: TSpeedButton
          Tag = 2
          Left = 484
          Top = 82
          Width = 76
          Height = 21
          Caption = 'Test Triacs'
          OnMouseDown = TestMouseDown
          OnMouseUp = TestMouseUp
        end
        object TestAll: TSpeedButton
          Left = 484
          Top = 38
          Width = 76
          Height = 21
          Caption = 'Test All'
          OnMouseDown = TestMouseDown
          OnMouseUp = TestMouseUp
        end
        object Number2Label: TLabel
          Left = 363
          Top = 343
          Width = 33
          Height = 13
          Caption = 'Value2'
        end
        object ShortcutLabel: TLabel
          Left = 409
          Top = 343
          Width = 40
          Height = 13
          Caption = 'Shortcut'
        end
        object Label28: TLabel
          Left = 17
          Top = 343
          Width = 32
          Height = 13
          Caption = 'Output'
        end
        object AddEntry: TSpeedButton
          Left = 222
          Top = 387
          Width = 60
          Height = 21
          Caption = 'Add'
          Enabled = False
          OnClick = AddEntryClick
        end
        object DeleteEntry: TSpeedButton
          Left = 350
          Top = 388
          Width = 60
          Height = 21
          Caption = 'Delete'
          Enabled = False
          OnClick = DeleteEntryClick
        end
        object IntensityLabel: TLabel
          Left = 505
          Top = 382
          Width = 39
          Height = 13
          Caption = 'Intensity'
          Visible = False
        end
        object ReplaceEntry: TSpeedButton
          Left = 284
          Top = 387
          Width = 60
          Height = 21
          Caption = 'Replace'
          Enabled = False
          OnClick = ReplaceEntryClick
        end
        object ConfigButton: TSpeedButton
          Tag = 2
          Left = 484
          Top = 145
          Width = 76
          Height = 21
          Caption = 'Config'
          OnClick = ConfigButtonClick
        end
        object ShortcutClear: TSpeedButton
          Left = 457
          Top = 362
          Width = 21
          Height = 21
          OnClick = ShortcutClearClick
        end
        object TestHopper: TSpeedButton
          Tag = 2
          Left = 484
          Top = 104
          Width = 76
          Height = 21
          Caption = 'Test Hoppers'
          OnClick = TestHopperClick
        end
        object TestSelected: TSpeedButton
          Left = 484
          Top = 16
          Width = 76
          Height = 21
          Caption = 'Test'
          OnMouseDown = TestSelectedMouseDown
          OnMouseUp = TestMouseUp
        end
        object Label26: TLabel
          Left = 102
          Top = 343
          Width = 26
          Height = 13
          Caption = 'Label'
        end
        object LoadTemplate: TSpeedButton
          Left = 484
          Top = 248
          Width = 76
          Height = 21
          Caption = 'Load Template'
          OnClick = LoadTemplateClick
        end
        object SaveTemplate: TSpeedButton
          Left = 484
          Top = 270
          Width = 76
          Height = 21
          Caption = 'Save Template'
          OnClick = SaveTemplateClick
        end
        object NumberOfOutputs: TLabel
          Left = 396
          Top = 20
          Width = 46
          Height = 13
          Caption = '0 Outputs'
        end
        object OutputType: TComboBox
          Tag = 1
          Left = 191
          Top = 362
          Width = 122
          Height = 21
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 0
          OnChange = IOTypeChange
        end
        object BoardType1: TEdit
          Left = 85
          Top = 18
          Width = 69
          Height = 21
          ReadOnly = True
          TabOrder = 1
        end
        object Number1: TEdit
          Left = 319
          Top = 362
          Width = 39
          Height = 21
          MaxLength = 3
          NumbersOnly = True
          TabOrder = 2
          OnChange = NumberChange
        end
        object Number2: TEdit
          Tag = 1
          Left = 361
          Top = 362
          Width = 39
          Height = 21
          MaxLength = 3
          NumbersOnly = True
          TabOrder = 3
          OnChange = NumberChange
        end
        object Shortcut: TEdit
          Left = 406
          Top = 362
          Width = 48
          Height = 21
          MaxLength = 3
          TabOrder = 4
          OnChange = ShortcutChange
          OnKeyDown = EditKeyDown
          OnKeyPress = ShortcutKeyPress
        end
        object Clock: TCheckBox
          Left = 486
          Top = 342
          Width = 48
          Height = 18
          Caption = 'Clock'
          TabOrder = 5
          Visible = False
          OnClick = ClockClick
        end
        object DisplayIntensity: TTrackBar
          Left = 487
          Top = 362
          Width = 71
          Height = 21
          Max = 15
          TabOrder = 6
          Visible = False
          OnChange = DisplayIntensityChange
        end
        object BoardsInstalled: TEdit
          Left = 55
          Top = 18
          Width = 20
          Height = 21
          ReadOnly = True
          TabOrder = 7
        end
        object TestDisplays: TCheckBox
          Left = 486
          Top = 296
          Width = 64
          Height = 18
          Caption = 'Test Disp'
          TabOrder = 8
          Visible = False
          OnClick = TestDisplaysClick
        end
        object TestInputs: TCheckBox
          Left = 486
          Top = 320
          Width = 64
          Height = 18
          Caption = 'Test I/O'
          TabOrder = 9
          Visible = False
          OnClick = TestInputsClick
        end
        object Output: TEdit
          Tag = 1
          Left = 14
          Top = 362
          Width = 27
          Height = 21
          MaxLength = 3
          NumbersOnly = True
          TabOrder = 11
          Text = '1'
          OnChange = OutputChange
        end
        object UpDown4: TUpDown
          Left = 41
          Top = 362
          Width = 16
          Height = 21
          Associate = Output
          Min = 1
          Max = 255
          Position = 1
          TabOrder = 12
        end
        object BoardType2: TEdit
          Left = 163
          Top = 18
          Width = 69
          Height = 21
          ReadOnly = True
          TabOrder = 13
        end
        object BoardType3: TEdit
          Left = 241
          Top = 17
          Width = 69
          Height = 21
          ReadOnly = True
          TabOrder = 14
        end
        object BoardType4: TEdit
          Left = 321
          Top = 17
          Width = 69
          Height = 21
          ReadOnly = True
          TabOrder = 15
        end
        object Label: TEdit
          Left = 63
          Top = 362
          Width = 122
          Height = 21
          MaxLength = 20
          TabOrder = 16
          OnChange = LabelChange
        end
        object Assignments: TListView
          Left = 14
          Top = 44
          Width = 457
          Height = 292
          Columns = <
            item
              Caption = 'Output'
              Width = 45
            end
            item
              Caption = 'Label'
              Width = 120
            end
            item
              Caption = 'Type'
              Width = 100
            end
            item
              Caption = 'Value 1'
              Width = 48
            end
            item
              Caption = 'Value 2'
              Width = 48
            end
            item
              Caption = 'Shortcut'
              Width = 55
            end>
          ColumnClick = False
          HideSelection = False
          ReadOnly = True
          RowSelect = True
          TabOrder = 10
          ViewStyle = vsReport
          OnSelectItem = AssignmentsSelectItem
        end
      end
      object Channels: TRadioGroup
        Left = 271
        Top = 277
        Width = 92
        Height = 66
        Caption = 'Audio'
        ItemIndex = 0
        Items.Strings = (
          'Stereo'
          'Mono - Left'
          'Mono - Right')
        TabOrder = 14
        Visible = False
        OnClick = ChannelsClick
      end
      object S5Alpha: TRadioGroup
        Left = 47
        Top = 280
        Width = 92
        Height = 51
        Caption = 'Alpha Type'
        ItemIndex = 0
        Items.Strings = (
          'BFM'
          'Betcom')
        TabOrder = 92
        Visible = False
        OnClick = S5AlphaClick
      end
      object Reelsmoothing: TRadioGroup
        Left = 132
        Top = 261
        Width = 92
        Height = 51
        Caption = 'Reel Smoothing'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 93
        Visible = False
        OnClick = ReelsmoothingClick
      end
      object MUX5E: TRadioGroup
        Left = 416
        Top = 337
        Width = 50
        Height = 55
        Caption = 'MUX5E'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 21
        Visible = False
        OnClick = MUX5EClick
      end
      object MPU5Ramsize: TRadioGroup
        Left = 413
        Top = 272
        Width = 59
        Height = 55
        Caption = 'RAM Size'
        ItemIndex = 0
        Items.Strings = (
          '64K'
          '128K')
        TabOrder = 94
        Visible = False
        OnClick = MPU5RamsizeClick
      end
      object M1ADongle: TRadioGroup
        Left = 46
        Top = 223
        Width = 80
        Height = 51
        Caption = 'Dongle Fitted'
        ItemIndex = 0
        Items.Strings = (
          'No'
          'Yes')
        TabOrder = 95
        Visible = False
        OnClick = M1ADongleClick
      end
    end
  end
  object DIPMenu: TPopupMenu
    AutoPopup = False
    Left = 532
    Top = 12
    object DIPLabel: TMenuItem
      Caption = 'Label'
      OnClick = DIPLabelClick
    end
    object CopyAll1: TMenuItem
      Caption = 'Copy Labels'
      OnClick = CopyAll1Click
    end
    object PasteAll1: TMenuItem
      Caption = 'Paste Labels'
      Enabled = False
      OnClick = PasteAll1Click
    end
    object DIPClearAll: TMenuItem
      Caption = 'Clear All Labels'
      OnClick = DIPClearAllClick
    end
    object N1: TMenuItem
      Caption = '-'
    end
    object DIPAllOn: TMenuItem
      Tag = 1
      Caption = 'Set All On'
      OnClick = SetAllDips
    end
    object DIPAllOff: TMenuItem
      Caption = 'Set All Off'
      OnClick = SetAllDips
    end
  end
  object SaveDialog1: TSaveDialog
    DefaultExt = 'pac'
    Filter = 'PAC template (*.pac)|*.PAC'
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 430
    Top = 12
  end
  object OpenDialog1: TOpenDialog
    DefaultExt = 'pac'
    Filter = 'PAC template (*.pac)|*.PAC'
    Options = [ofHideReadOnly, ofPathMustExist, ofFileMustExist, ofEnableSizing]
    Left = 489
    Top = 10
  end
end
