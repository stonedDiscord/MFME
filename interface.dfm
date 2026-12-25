object MainForm: TMainForm
  Left = 0
  Top = 7
  HorzScrollBar.Tracking = True
  HorzScrollBar.Visible = False
  VertScrollBar.Tracking = True
  VertScrollBar.Visible = False
  AlphaBlendValue = 128
  Anchors = []
  BorderIcons = [biSystemMenu, biMinimize]
  Caption = '-'
  ClientHeight = 689
  ClientWidth = 1008
  Color = clBtnFace
  DefaultMonitor = dmMainForm
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -10
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  Icon.Data = {
    0000010001002020080000000000A80800001600000028000000200000004000
    0000010008000000000000040000000000000000000000000000000000000000
    00004000000080000000FF000000002000004020000080200000FF2000000040
    00004040000080400000FF400000006000004060000080600000FF6000000080
    00004080000080800000FF80000000A0000040A0000080A00000FFA0000000C0
    000040C0000080C00000FFC0000000FF000040FF000080FF0000FFFF00000000
    20004000200080002000FF002000002020004020200080202000FF2020000040
    20004040200080402000FF402000006020004060200080602000FF6020000080
    20004080200080802000FF80200000A0200040A0200080A02000FFA0200000C0
    200040C0200080C02000FFC0200000FF200040FF200080FF2000FFFF20000000
    40004000400080004000FF004000002040004020400080204000FF2040000040
    40004040400080404000FF404000006040004060400080604000FF6040000080
    40004080400080804000FF80400000A0400040A0400080A04000FFA0400000C0
    400040C0400080C04000FFC0400000FF400040FF400080FF4000FFFF40000000
    60004000600080006000FF006000002060004020600080206000FF2060000040
    60004040600080406000FF406000006060004060600080606000FF6060000080
    60004080600080806000FF80600000A0600040A0600080A06000FFA0600000C0
    600040C0600080C06000FFC0600000FF600040FF600080FF6000FFFF60000000
    80004000800080008000FF008000002080004020800080208000FF2080000040
    80004040800080408000FF408000006080004060800080608000FF6080000080
    80004080800080808000FF80800000A0800040A0800080A08000FFA0800000C0
    800040C0800080C08000FFC0800000FF800040FF800080FF8000FFFF80000000
    A0004000A0008000A000FF00A0000020A0004020A0008020A000FF20A0000040
    A0004040A0008040A000FF40A0000060A0004060A0008060A000FF60A0000080
    A0004080A0008080A000FF80A00000A0A00040A0A00080A0A000FFA0A00000C0
    A00040C0A00080C0A000FFC0A00000FFA00040FFA00080FFA000FFFFA0000000
    C0004000C0008000C000FF00C0000020C0004020C0008020C000FF20C0000040
    C0004040C0008040C000FF40C0000060C0004060C0008060C000FF60C0000080
    C0004080C0008080C000FF80C00000A0C00040A0C00080A0C000FFA0C00000C0
    C00040C0C00080C0C000FFC0C00000FFC00040FFC00080FFC000FFFFC0000000
    FF004000FF008000FF00FF00FF000020FF004020FF008020FF00FF20FF000040
    FF004040FF008040FF00FF40FF000060FF004060FF008060FF00FF60FF000080
    FF004080FF008080FF00FF80FF0000A0FF0040A0FF0080A0FF00FFA0FF0000C0
    FF0040C0FF0080C0FF00FFC0FF0000FFFF0040FFFF0080FFFF00FFFFFF000000
    000000000000DBDBDB4DDBDBDBDBDBDBDBDBDBDBDB0000000000000000000000
    000000000000DBDB24000000000000000000004DDB0000000000000000000000
    000000000000DBDB200000000000000000000000DB0000000000000000000000
    000000000000DB24000000000000000025252525DB0000000000000000000000
    000000000000DB4900000000002525252525254DDB0000000000000000000000
    000000000000DB49000000000000002525252525DB0000000000000000000000
    000000000000DB24000000000000252525252525DB0000000000000000000000
    000000000000DB24000000000000252525252525DB0000000000000000000000
    000000000000DB24000000000000002525252525DB0000000000000000000000
    000000000000DB49000000000000000025252525DB0000000000000000000000
    000000000000DB49000000000000000025252525DB0000000000000000000000
    000000000000DB49200000000000000000252525DB0000000000000000000000
    000000000000DB49000000000000000000000000DB0000000000000000000000
    000000000000DB24200000000000000000252525000000000000000000000000
    000000000000DB49000000000000000000000000000000000000000000000000
    000000000000DB242400000000DB250000000000000000000000000000000000
    000000000000DB24840080008040806060000000250000000000000000000000
    000000000000DB2480ECA8240020606084FEFEFEFE0000000000000000000000
    000000000000DB24604468FEB0D5B06824B049B0400000000000000000000000
    000000000000DB6960252069EC60D56025844D698D0000000000000000000000
    000000000000DB8400204084A8B08DB060446960DB0000000000000000000000
    000000000000DB84F868848000250044606E4D80DB0000000000000000000000
    00000000000096A884DBB0D580B0804D686EA880DB0000000000000000000000
    000000000000DBA84444806080F88040808D4D80DB0000000000000000000000
    00000000000096A88DDB04EC84EC8448006E6E80DB0000000000000000000000
    0000000000009680B0692424FEF8680004689680DB0000000000000000000000
    0000000000009680B08D04040404842420606080DB0000000000000000000000
    0000000000009680EC9604046084046804006E80DB0000000000000000000000
    0000000000009680A8698D4804004949B0608080DB0000000000000000000000
    0000000000006E80B06968240404244D40202080DB0000000000000000000000
    0000000000006E60802520440404400040252580DB0000000000000000000000
    0000000000006E608460606060606060000000A8DB000000000000000000FF00
    01FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF00
    01FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF00
    01FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF00
    01FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FFFF0001FF}
  KeyPreview = True
  Menu = MainMenu
  OldCreateOrder = False
  Position = poDesigned
  Scaled = False
  SnapBuffer = 5
  OnCanResize = FormCanResize
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnKeyDown = FormKeyDown
  OnKeyUp = FormKeyUp
  OnResize = FormResize
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object MeterPanel: TPanel
    Left = 0
    Top = 0
    Width = 1008
    Height = 33
    Align = alTop
    BevelInner = bvRaised
    BevelOuter = bvNone
    Ctl3D = True
    DoubleBuffered = True
    ParentBackground = False
    ParentCtl3D = False
    ParentDoubleBuffered = False
    ShowCaption = False
    TabOrder = 0
    DesignSize = (
      1008
      33)
    object InLabel: TLabel
      Left = 276
      Top = 8
      Width = 16
      Height = 16
      Caption = 'IN'
      Font.Charset = ANSI_CHARSET
      Font.Color = clBlack
      Font.Height = -15
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object OutLabel: TLabel
      Left = 370
      Top = 8
      Width = 33
      Height = 16
      Caption = 'OUT'
      Font.Charset = ANSI_CHARSET
      Font.Color = clBlack
      Font.Height = -15
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object PercLabel: TLabel
      Left = 550
      Top = 8
      Width = 14
      Height = 16
      Caption = '%'
      Font.Charset = ANSI_CHARSET
      Font.Color = clBlack
      Font.Height = -15
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object Meterlabel: TLabel
      Left = 659
      Top = 8
      Width = 29
      Height = 16
      Caption = 'Drift'
      Font.Charset = ANSI_CHARSET
      Font.Color = clBlack
      Font.Height = -15
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object VTPLabel: TLabel
      Left = 872
      Top = 8
      Width = 31
      Height = 16
      Hint = 'Value of Total Play'
      Anchors = [akTop, akRight]
      Caption = 'VTP'
      Font.Charset = ANSI_CHARSET
      Font.Color = clBlack
      Font.Height = -15
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object Status: TShape
      Left = 988
      Top = 9
      Width = 15
      Height = 15
      Anchors = [akTop, akRight]
      Brush.Color = clSilver
      Shape = stCircle
    end
    object TopUp: TSpeedButton
      Left = 70
      Top = 16
      Width = 15
      Height = 15
      AllowAllUp = True
      GroupIndex = 1
      Caption = ' '
      OnClick = ButtonUpClick
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object TopUpLabel: TLabel
      Left = 87
      Top = 17
      Width = 33
      Height = 13
      Caption = 'TopUp'
      Color = clBtnFace
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -10
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentColor = False
      ParentFont = False
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object TestLabel: TLabel
      Tag = 1
      Left = 150
      Top = 2
      Width = 21
      Height = 13
      Caption = 'Test'
      Color = clBtnFace
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -10
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentColor = False
      ParentFont = False
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object JPReset: TSpeedButton
      Tag = 2
      Left = 132
      Top = 16
      Width = 15
      Height = 15
      AllowAllUp = True
      GroupIndex = 3
      OnClick = ButtonUpClick
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object Test: TSpeedButton
      Tag = 1
      Left = 132
      Top = 1
      Width = 15
      Height = 15
      AllowAllUp = True
      GroupIndex = 2
      OnClick = ButtonUpClick
      OnMouseDown = ButtonMouseDown
      OnMouseUp = ButtonMouseUp
    end
    object JPResetLabel: TLabel
      Tag = 2
      Left = 150
      Top = 17
      Width = 40
      Height = 13
      Caption = 'JPReset'
      Color = clBtnFace
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -10
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentColor = False
      ParentFont = False
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object Demo: TSpeedButton
      Tag = 4
      Left = 196
      Top = 16
      Width = 15
      Height = 15
      AllowAllUp = True
      GroupIndex = 5
      OnClick = ButtonUpClick
      OnMouseDown = ButtonMouseDown
      OnMouseUp = ButtonMouseUp
    end
    object DemoLabel: TLabel
      Tag = 4
      Left = 214
      Top = 16
      Width = 28
      Height = 13
      Caption = 'Demo'
      Color = clBtnFace
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -10
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentColor = False
      ParentFont = False
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object Test2: TSpeedButton
      Tag = 3
      Left = 196
      Top = 1
      Width = 15
      Height = 15
      AllowAllUp = True
      GroupIndex = 4
      OnClick = ButtonUpClick
      OnMouseDown = ButtonMouseDown
      OnMouseUp = ButtonMouseUp
    end
    object Test2Label: TLabel
      Tag = 3
      Left = 214
      Top = 2
      Width = 30
      Height = 13
      Caption = 'Test 2'
      Color = clBtnFace
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -10
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentColor = False
      ParentFont = False
      OnMouseDown = ButtonLabelMouseDown
      OnMouseUp = ButtonLabelMouseUp
    end
    object TotalInMeter: TEdit
      Left = 298
      Top = 6
      Width = 63
      Height = 21
      Hint = 'Total In'
      TabStop = False
      Alignment = taRightJustify
      AutoSize = False
      DoubleBuffered = False
      Enabled = False
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      ParentShowHint = False
      ShowHint = True
      TabOrder = 0
      Text = '0'
    end
    object TotalOutMeter: TEdit
      Left = 405
      Top = 6
      Width = 63
      Height = 21
      Hint = 'Total Out'
      TabStop = False
      Alignment = taRightJustify
      AutoSize = False
      DoubleBuffered = False
      Enabled = False
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      ParentShowHint = False
      ShowHint = True
      TabOrder = 1
      Text = '0'
    end
    object DriftMeter: TEdit
      Left = 579
      Top = 6
      Width = 73
      Height = 21
      Hint = 'Cash Drift'
      TabStop = False
      Alignment = taRightJustify
      AutoSize = False
      DoubleBuffered = False
      Enabled = False
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      ParentShowHint = False
      ReadOnly = True
      ShowHint = True
      TabOrder = 2
      Text = '0.00'
    end
    object PercentMeter: TEdit
      Left = 479
      Top = 6
      Width = 65
      Height = 21
      Hint = 'Current Percentage'
      TabStop = False
      Alignment = taRightJustify
      AutoSize = False
      DoubleBuffered = False
      Enabled = False
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      ParentShowHint = False
      ReadOnly = True
      ShowHint = True
      TabOrder = 3
      Text = '0.00'
    end
    object BackDoor: TCheckBox
      Left = 8
      Top = 2
      Width = 53
      Height = 14
      TabStop = False
      Caption = 'S Door'
      DoubleBuffered = True
      ParentDoubleBuffered = False
      TabOrder = 4
      OnClick = ToggleClick
    end
    object Refill: TCheckBox
      Tag = 2
      Left = 71
      Top = 2
      Width = 44
      Height = 14
      TabStop = False
      Caption = 'Refill'
      DoubleBuffered = True
      ParentDoubleBuffered = False
      TabOrder = 5
      OnClick = ToggleClick
    end
    object VTPmeter: TEdit
      Left = 910
      Top = 6
      Width = 73
      Height = 21
      Hint = 'Value of Total Play'
      TabStop = False
      Alignment = taRightJustify
      Anchors = [akTop, akRight]
      AutoSize = False
      DoubleBuffered = False
      Enabled = False
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'Fixedsys'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      ParentShowHint = False
      ReadOnly = True
      ShowHint = True
      TabOrder = 6
      Text = '0'
    end
    object CashDoor: TCheckBox
      Tag = 1
      Left = 8
      Top = 17
      Width = 53
      Height = 14
      TabStop = False
      Caption = 'C Door'
      DoubleBuffered = True
      ParentDoubleBuffered = False
      TabOrder = 7
      OnClick = ToggleClick
    end
  end
  object MainMenu: TMainMenu
    AutoLineReduction = maManual
    Left = 654
    Top = 123
    object File: TMenuItem
      Caption = 'File'
      object LoadGame1: TMenuItem
        Caption = 'Load Game...'
        OnClick = LoadGame1Click
      end
      object RandomGame: TMenuItem
        Caption = 'Random Game...'
        OnClick = RandomGameClick
      end
      object QuitGame: TMenuItem
        Caption = 'Exit Game'
        OnClick = QuitGameClick
      end
      object N10: TMenuItem
        Caption = '-'
      end
      object CheckForUpdates1: TMenuItem
        Caption = 'Check For Updates'
        OnClick = CheckForUpdates1Click
      end
      object Preferences1: TMenuItem
        Caption = 'Preferences'
        OnClick = GeneralClick
      end
      object N12: TMenuItem
        Caption = '-'
      end
      object H1: TMenuItem
        Caption = '&1'
        Visible = False
        OnClick = LoadHistory
      end
      object H2: TMenuItem
        Tag = 1
        Caption = '&2'
        Visible = False
        OnClick = LoadHistory
      end
      object H3: TMenuItem
        Tag = 2
        Caption = '&3'
        Visible = False
        OnClick = LoadHistory
      end
      object H4: TMenuItem
        Tag = 3
        Caption = '&4'
        Visible = False
        OnClick = LoadHistory
      end
      object H5: TMenuItem
        Tag = 4
        Caption = '&5'
        Visible = False
        OnClick = LoadHistory
      end
      object H6: TMenuItem
        Tag = 5
        Caption = '&6'
        Visible = False
        OnClick = LoadHistory
      end
      object H7: TMenuItem
        Tag = 6
        Caption = '&7'
        Visible = False
        OnClick = LoadHistory
      end
      object H8: TMenuItem
        Tag = 7
        Caption = '&8'
        Visible = False
        OnClick = LoadHistory
      end
      object H9: TMenuItem
        Tag = 8
        Caption = '&9'
        Visible = False
        OnClick = LoadHistory
      end
      object H10: TMenuItem
        Tag = 9
        Caption = '1&0'
        Visible = False
        OnClick = LoadHistory
      end
      object N8: TMenuItem
        Caption = '-'
      end
      object ExitWithoutSave1: TMenuItem
        Caption = 'Exit No RAM Save'
        OnClick = ExitWithoutSave1Click
      end
      object Exit: TMenuItem
        Caption = 'Exit'
        OnClick = Exit1Click
      end
    end
    object GameManager1: TMenuItem
      Caption = 'Game Manager'
      OnClick = GameManager1Click
    end
    object Design1: TMenuItem
      Caption = 'Design'
      object EditMenu: TMenuItem
        Caption = 'Edit Mode'
        OnClick = EditModeClick
      end
      object SnapToGrid: TMenuItem
        Caption = 'Snap To / Show Grid'
        Visible = False
        OnClick = SnapToGridClick
      end
      object LayoutGame1: TMenuItem
        Caption = 'Layout / Game'
        object SaveGame1: TMenuItem
          Caption = 'Save Game'
          OnClick = SaveGameClick
        end
        object LoadLayout2: TMenuItem
          Caption = 'Load Layout'
          OnClick = LoadLayoutClick
        end
        object SaveLayout1: TMenuItem
          Caption = 'Save Layout'
          OnClick = SaveLayoutClick
        end
        object PublishLayout: TMenuItem
          Tag = 1
          Caption = 'Publish Layout'
          OnClick = SaveLayoutClick
        end
        object ClearPublished1: TMenuItem
          Caption = 'UnPublish Layout'
          Visible = False
          OnClick = ClearPublished1Click
        end
        object ClearLayout: TMenuItem
          Caption = 'New Layout'
          OnClick = ClearLayoutClick
        end
        object N21: TMenuItem
          Caption = '-'
        end
        object HiddenFromManager: TMenuItem
          Caption = 'Hide From Manager'
          OnClick = HiddenFromManagerClick
        end
      end
      object Platform: TMenuItem
        Caption = 'ROM Loader'
        Visible = False
        OnClick = PlatformClick
      end
      object GroupBrowser1: TMenuItem
        Caption = 'Group Browser'
        Visible = False
        OnClick = GroupBrowser1Click
      end
      object ReelEditor1: TMenuItem
        Caption = 'Reel Symbol Editor'
        Visible = False
        OnClick = ReelEditor1Click
      end
      object CharacterEditor1: TMenuItem
        Caption = 'Character File Editor'
        Visible = False
        OnClick = CharacterEditor1Click
      end
      object CheckFonts1: TMenuItem
        Caption = 'Check Fonts'
        OnClick = CheckFonts1Click
      end
      object AutoPlay1: TMenuItem
        Caption = 'Auto Play'
        OnClick = AutoPlay1Click
      end
      object ComponentList1: TMenuItem
        Caption = 'Component List'
        Visible = False
        OnClick = ComponentList1Click
      end
      object LoadSoundROMs1: TMenuItem
        Caption = 'Load Sound ROM(s)'
        object OKI1: TMenuItem
          Caption = 'OKI (MPU4)'
          OnClick = LoadSoundROMs1Click
        end
        object NEC1: TMenuItem
          Tag = 1
          Caption = 'NEC (IMPACT)'
          OnClick = LoadSoundROMs1Click
        end
        object YMZ1: TMenuItem
          Tag = 2
          Caption = 'YMZ (S4)'
          OnClick = LoadSoundROMs1Click
        end
        object DSPMPU51: TMenuItem
          Tag = 3
          Caption = 'DSP (MPU5)'
          OnClick = LoadSoundROMs1Click
        end
      end
      object EMEditor1: TMenuItem
        Caption = 'EM Editor'
        OnClick = EMEditor1Click
      end
      object GraphicEditor: TMenuItem
        Caption = 'Graphic Editor'
        OnClick = GraphicEditorClick
      end
      object PictureViewer: TMenuItem
        Caption = 'Picture Viewer'
        Visible = False
        OnClick = PictureViewerClick
      end
      object LampImageEditor1: TMenuItem
        Caption = 'Lamp Mask/Export'
        Visible = False
        OnClick = LampImageEditor1Click
      end
      object LampCreator1: TMenuItem
        Caption = 'DX Lamp Creator'
        Visible = False
        OnClick = LampCreator1Click
      end
      object Tools: TMenuItem
        Caption = 'Misc Tools'
        Visible = False
        object ReverseReels1: TMenuItem
          Caption = 'ReverseReels'
          Visible = False
          object ReverseReelsMPU5: TMenuItem
            Caption = 'Reverse Reels (MPU5)'
            OnClick = ReverseReelsMPU5Click
          end
          object ReverseReelsMPS2: TMenuItem
            Caption = 'Reverse Reels (MPS2)'
            OnClick = ReverseReelsMPS2Click
          end
        end
        object ConvertAlpha: TMenuItem
          Caption = 'Convert Alpha'
          OnClick = ConvertAlphaClick
        end
        object ConvertButtonstoLamps1: TMenuItem
          Caption = 'Convert Buttons to Lamps'
          OnClick = ConvertButtonstoLamps1Click
        end
        object ConsolidateLamps1: TMenuItem
          Caption = 'Amalgamate Lamps'
          OnClick = ConsolidateLamps1Click
        end
        object UnpackBlendedLamps1: TMenuItem
          Caption = 'Unpack Blended Lamps'
          OnClick = UnpackBlendedLamps3Click
        end
        object DeleteAllBorders: TMenuItem
          Caption = 'Delete all Borders'
          OnClick = DeleteAllBordersClick
        end
        object DeleteAllOverlays1: TMenuItem
          Caption = 'Delete all Overlays'
          OnClick = DeleteAllOverlays1Click
        end
        object DeleteOffScreenComps1: TMenuItem
          Caption = 'Delete off screen Comps'
          OnClick = DeleteOffScreenCompsClick
        end
        object DeleteUnusedBitmaps1: TMenuItem
          Caption = 'Delete Unused Bitmaps'
          OnClick = DeleteUnusedBitmapsClick
        end
        object DeleteAllShortcuts1: TMenuItem
          Caption = 'Delete all Shortcuts'
          OnClick = DeleteAllShortcuts1Click
        end
        object ClearAllLampNumbers: TMenuItem
          Caption = 'Clear all Lamp Numbers'
          OnClick = ClearAllLampNumbersClick
        end
        object RebaseLamps: TMenuItem
          Caption = 'Rebase Lamps'
          OnClick = RebaseLampsClick
        end
        object CopyOffImagestoBG1: TMenuItem
          Caption = 'Copy Off Images to BG'
          OnClick = CopyImagestoBGClick
        end
        object CopyOnImagestoBG1: TMenuItem
          Tag = 1
          Caption = 'Copy On Images to BG'
          OnClick = CopyImagestoBGClick
        end
        object SpriteViewer1: TMenuItem
          Caption = 'Sprite Viewer'
          OnClick = SpriteViewer1Click
        end
        object EncodeMPU5Sample: TMenuItem
          Caption = 'Encode MPU5 Sample'
          Visible = False
          OnClick = EncodeMPU5SampleClick
        end
        object OKISoundROMeditor1: TMenuItem
          Caption = 'OKI Sound ROM editor'
          Visible = False
          OnClick = OKISoundROMeditor1Click
        end
        object MaygayM1FTU1: TMenuItem
          Caption = 'Maygay M1 FTU'
          Visible = False
          OnClick = MaygayM1FTU1Click
        end
        object SplitROM: TMenuItem
          Caption = 'Unpack ROM (MPU5)'
          OnClick = SplitROMClick
        end
        object MoveMux2Lamps1: TMenuItem
          Caption = 'Move Mux2 Lamps'
          Visible = False
          OnClick = MoveMux2Lamps1Click
        end
        object A5VideoViewer1: TMenuItem
          Caption = 'A5 Video Viewer'
          OnClick = A5VideoViewer1Click
        end
      end
    end
    object Configuration: TMenuItem
      Caption = 'Configuration'
      OnClick = ConfigurationClick
    end
    object Debug1: TMenuItem
      Caption = 'Debug'
      object MainBoard1: TMenuItem
        Caption = 'Main Board'
        OnClick = MainBoard1Click
      end
      object DotMatrixBoard1: TMenuItem
        Caption = 'Slave Board'
        OnClick = DotMatrixBoard1Click
      end
      object GetFile1: TMenuItem
        Caption = 'Get Game 1'
        Visible = False
        OnClick = GetFile1Click
      end
      object GetGame21: TMenuItem
        Caption = 'Get Game 2'
        Visible = False
        OnClick = GetGame21Click
      end
      object GetGame31: TMenuItem
        Caption = 'Get Game 3'
        Visible = False
        OnClick = GetGame31Click
      end
      object SendTrigger: TMenuItem
        Caption = 'Send Trigger'
        Visible = False
        OnClick = SendTriggerClick
      end
      object SendTrigger2: TMenuItem
        Tag = 1
        Caption = 'Send Trigger 2'
        Visible = False
        OnClick = SendTriggerClick
      end
    end
    object Samples1: TMenuItem
      Caption = 'Samples'
      OnClick = Samples1Click
    end
    object Effects1: TMenuItem
      Caption = 'Effects'
      OnClick = Effects1Click
    end
    object SEC1: TMenuItem
      Caption = 'SEC'
      OnClick = SEC1Click
    end
    object Notes1: TMenuItem
      Caption = 'Notes'
      OnClick = Notes1Click
    end
    object Diag1: TMenuItem
      Caption = 'Diag'
      OnClick = Diag1Click
    end
    object Window1: TMenuItem
      Caption = 'Window'
      object FullScreen1: TMenuItem
        Caption = 'Full Screen'
        OnClick = FullScreen1Click
      end
      object Cropped1: TMenuItem
        Caption = 'Cropped'
        OnClick = Cropped1Click
      end
      object OriginalSize: TMenuItem
        Caption = 'Original Size'
        OnClick = OriginalSizeClick
      end
      object Borderless1: TMenuItem
        Caption = 'Borderless'
        object Normal: TMenuItem
          Caption = 'Normal'
          OnClick = NormalBorderlessClick
        end
        object FullScreen2: TMenuItem
          Caption = 'Full Screen'
          OnClick = FullScreenBorderlessClick
        end
        object FullScreenMax: TMenuItem
          Caption = 'Full Screen Max'
          OnClick = FullScreenBorderlessMaxClick
        end
        object FullScreenStretch1: TMenuItem
          Caption = 'Full Screen Stretch'
          OnClick = FullScreenStretch1Click
        end
      end
      object SetCrop1: TMenuItem
        Caption = 'Set Cropped Region'
        OnClick = SetCrop1Click
      end
      object ResetCrop1: TMenuItem
        Caption = 'Reset Crop'
        OnClick = ResetCrop1Click
      end
    end
    object About1: TMenuItem
      Caption = 'About'
      OnClick = About1Click
    end
  end
  object OpenDialog: TOpenDialog
    Options = [ofPathMustExist, ofFileMustExist]
    Left = 510
    Top = 62
  end
  object PropertiesMenu: TPopupMenu
    AutoPopup = False
    OnPopup = PropertiesMenuPopup
    Left = 511
    Top = 121
    object Properties1: TMenuItem
      Caption = 'Properties'
      OnClick = Properties1Click
    end
    object N1: TMenuItem
      Caption = '-'
    end
    object Copy1: TMenuItem
      Caption = 'Copy'
      object CopyComponent: TMenuItem
        Caption = 'Component'
        OnClick = CopyComponentClick
      end
      object N19: TMenuItem
        Caption = '-'
      end
      object CopyAllProperties: TMenuItem
        Tag = 31
        Caption = 'All'
        OnClick = CopyPropertiesClick
      end
      object TextFont1: TMenuItem
        Tag = 3
        Caption = 'Text and Font'
        OnClick = CopyPropertiesClick
      end
      object Text1: TMenuItem
        Tag = 1
        Caption = 'Text'
        OnClick = CopyPropertiesClick
      end
      object Font1: TMenuItem
        Tag = 2
        Caption = 'Font'
        OnClick = CopyPropertiesClick
      end
      object Size1: TMenuItem
        Tag = 4
        Caption = 'Size'
        OnClick = CopyPropertiesClick
      end
      object Position3: TMenuItem
        Tag = 256
        Caption = 'Position'
        OnClick = CopyPropertiesClick
      end
      object SizeandPosition1: TMenuItem
        Tag = 260
        Caption = 'Size and Position'
        OnClick = CopyPropertiesClick
      end
      object Shape1: TMenuItem
        Tag = 8
        Caption = 'Shape'
        OnClick = CopyPropertiesClick
      end
      object Angle1: TMenuItem
        Tag = 16
        Caption = 'Angle'
        OnClick = CopyPropertiesClick
      end
      object Colour1: TMenuItem
        Tag = 32
        Caption = 'Colours'
        OnClick = CopyPropertiesClick
      end
      object OffColour1: TMenuItem
        Tag = 64
        Caption = 'Off Colour'
        OnClick = CopyPropertiesClick
      end
      object OnColour1: TMenuItem
        Tag = 128
        Caption = 'On Colour'
        OnClick = CopyPropertiesClick
      end
      object BackgroundColour1: TMenuItem
        Tag = 256
        Caption = 'Background Colour'
        OnClick = CopyPropertiesClick
      end
      object Bitmap2: TMenuItem
        Caption = 'Bitmap'
        object OffImage1: TMenuItem
          Tag = 1
          Caption = 'OffImage'
          OnClick = BitmapCopy
        end
        object OnImage11: TMenuItem
          Tag = 2
          Caption = 'OnImage 1'
          OnClick = BitmapCopy
        end
        object OnImage22: TMenuItem
          Tag = 3
          Caption = 'OnImage 2'
          OnClick = BitmapCopy
        end
        object OnImage21: TMenuItem
          Tag = 4
          Caption = 'OnImage 3'
          OnClick = BitmapCopy
        end
        object OnImage41: TMenuItem
          Tag = 5
          Caption = 'OnImage 4'
          OnClick = BitmapCopy
        end
        object Mask1: TMenuItem
          Tag = 17
          Caption = 'Mask 1'
          OnClick = BitmapCopy
        end
        object Mask2: TMenuItem
          Tag = 18
          Caption = 'Mask 2'
          OnClick = BitmapCopy
        end
        object Mask3: TMenuItem
          Tag = 19
          Caption = 'Mask 3'
          OnClick = BitmapCopy
        end
        object Mask4: TMenuItem
          Tag = 20
          Caption = 'Mask 4'
          OnClick = BitmapCopy
        end
        object AllMasks: TMenuItem
          Tag = 29
          Caption = 'All Masks'
          OnClick = BitmapCopy
        end
      end
    end
    object SaveToFile2: TMenuItem
      Caption = 'Save To File'
      OnClick = SaveToFile1Click
    end
    object GroupAll2: TMenuItem
      Caption = 'Group All'
      OnClick = GroupAll1Click
    end
    object UnBlock: TMenuItem
      Caption = 'UnBlock'
      OnClick = UnBlockClick
    end
    object N2: TMenuItem
      Caption = '-'
    end
    object SelectionApply: TMenuItem
      Caption = 'Apply'
      OnClick = SelectionApplyClick
    end
    object N3: TMenuItem
      Caption = '-'
    end
    object Visible2: TMenuItem
      Caption = 'Visible'
      OnClick = Visible2Click
    end
    object Position2: TMenuItem
      Caption = 'Position'
      object RestorePosition: TMenuItem
        Caption = 'Restore'
        OnClick = RestorePositionClick
      end
      object SavePosition: TMenuItem
        Caption = 'Save'
        OnClick = SavePositionClick
      end
      object LockUnlock: TMenuItem
        Tag = 1
        Caption = 'Lock/Unlock'
        Visible = False
        OnClick = LockUnlockClick
      end
    end
    object Convert2: TMenuItem
      Caption = 'Convert'
      object LampLED1: TMenuItem
        Caption = 'Lamp <-> LED'
        OnClick = LampLED1Click
      end
      object LampPrismLamp: TMenuItem
        Caption = 'Lamp <-> Prism Lamp'
        OnClick = LampPrismLampClick
      end
      object ButtonCheckbox2: TMenuItem
        Caption = 'Button <-> Checkbox'
        OnClick = Changetocheckbox1Click
      end
      object ButtonLamp1: TMenuItem
        Caption = 'Button <-> Lamp'
        OnClick = ButtonLamp1Click
      end
      object LEDRGBLED1: TMenuItem
        Caption = 'LED -> RGB LED'
        OnClick = LEDRGBLED1Click
      end
      object LEDMuxRGBLED1: TMenuItem
        Caption = 'LED -> Mux RGB LED'
        OnClick = LEDMuxRGBLED1Click
      end
    end
    object UnpackBlendedLamp1: TMenuItem
      Caption = 'Unpack Blended Lamp'
      OnClick = UnpackBlendedLamp1Click
    end
    object CreateDiscoButton1: TMenuItem
      Caption = 'Create Disco Button'
      OnClick = CreateDiscoButton1Click
    end
    object N4: TMenuItem
      Caption = '-'
    end
    object BringToFront1: TMenuItem
      Caption = 'Bring To Front'
      OnClick = BringToFront1Click
    end
    object SendToback1: TMenuItem
      Caption = 'Send To Back'
      OnClick = SendToback1Click
    end
    object N17: TMenuItem
      Caption = '-'
    end
    object CreateOverlay: TMenuItem
      Caption = 'Create Overlay'
      OnClick = CreateOverlayClick
    end
    object DeleteOverlay: TMenuItem
      Caption = 'Delete Overlay'
      OnClick = DeleteOverlayClick
    end
    object N18: TMenuItem
      Caption = '-'
    end
    object Undo1: TMenuItem
      Caption = 'Undo'
      Enabled = False
      OnClick = UndoClick
    end
    object Delete1: TMenuItem
      Caption = 'Delete'
      OnClick = DeleteItemClick
    end
  end
  object NewMenu: TPopupMenu
    AutoPopup = False
    OnPopup = NewMenuPopup
    Left = 571
    Top = 129
    object Properties: TMenuItem
      Caption = 'Properties'
      OnClick = Properties1Click
    end
    object N5: TMenuItem
      Caption = '-'
    end
    object BackgroundVisible1: TMenuItem
      Caption = 'Background Visible'
      Checked = True
      OnClick = BackgroundVisible1Click
    end
    object ResizeLayouttoBackgroundImage1: TMenuItem
      Caption = 'Resize to Background Size'
      OnClick = ResizeLayouttoBackgroundImage1Click
    end
    object AllVisible: TMenuItem
      Caption = 'Set All To Visible'
      OnClick = AllVisibleClick
    end
    object Tidy: TMenuItem
      Caption = 'Tidy'
      object DeleteUnusedBitmaps2: TMenuItem
        Caption = 'Delete Unused Bitmaps'
        OnClick = DeleteUnusedBitmapsClick
      end
      object DeleteOffScreenComponents1: TMenuItem
        Caption = 'Delete Off Screen Components'
        OnClick = DeleteOffScreenCompsClick
      end
      object OptimiseLampsizes: TMenuItem
        Caption = 'Optimise Lamp sizes'
        OnClick = OptimiseLampsizesClick
      end
      object UnpackBlendedLamps3: TMenuItem
        Caption = 'Unpack Blended Lamps'
        OnClick = UnpackBlendedLamps3Click
      end
      object SetReelBounce: TMenuItem
        Caption = 'Set Reel Bounce'
        OnClick = SetReelBounceClick
      end
      object DefaultUnusedFonts: TMenuItem
        Caption = 'Default Unused Fonts'
      end
    end
    object N14: TMenuItem
      Caption = '-'
    end
    object Paste1: TMenuItem
      Caption = 'Paste'
      OnClick = Paste1Click
    end
    object N7: TMenuItem
      Caption = '-'
    end
    object LoadFromFile1: TMenuItem
      Caption = 'Load From File'
      OnClick = LoadGroupClick
    end
    object Lamps1: TMenuItem
      Caption = 'Lamps'
      object NewLamp1: TMenuItem
        Caption = 'Lamp'
        OnClick = NewLamp1Click
      end
      object LampLED3: TMenuItem
        Caption = 'Lamp LED'
        OnClick = LampLED3Click
      end
      object PrismLamp: TMenuItem
        Caption = 'Prism Lamp'
        OnClick = PrismLampClick
      end
      object LightSource: TMenuItem
        Caption = 'Light Source'
        Visible = False
        OnClick = LightSourceClick
      end
      object MPU41: TMenuItem
        Caption = 'MPU4'
        object NewLampMatrixStd1: TMenuItem
          Caption = 'Lamp Matrix'
          OnClick = NewLampMatrixStd1Click
        end
        object NewLampMatrixExt1: TMenuItem
          Caption = 'Matrix Ext 1'
          OnClick = NewLampMatrixExt1Click
        end
        object NewLampMatrixExt2: TMenuItem
          Caption = 'Matrix Ext 2'
          OnClick = NewLampMatrixExt2Click
        end
        object riacLamps1: TMenuItem
          Tag = 256
          Caption = 'Triac Lamps'
          OnClick = SpecialLampClick
        end
        object Aux2Lamps1: TMenuItem
          Tag = 264
          Caption = 'Aux2 Lamps'
          OnClick = SpecialLampClick
        end
      end
      object MPU51: TMenuItem
        Caption = 'MPU5'
        object LampMatrixMPU1: TMenuItem
          Caption = 'Lamp Matrix'
          OnClick = LampMatrixMPU1Click
        end
        object LampMatrixMUX: TMenuItem
          Tag = 64
          Caption = 'Lamp Matrix (MUX5 - 1)'
          OnClick = LampMatrixMUXClick
        end
        object LampMatrixMUX2: TMenuItem
          Tag = 192
          Caption = 'Lamp Matrix (MUX5 - 2)'
          OnClick = LampMatrixMUXClick
        end
        object LampMatrixMUX531: TMenuItem
          Tag = 320
          Caption = 'Lamp Matrix (MUX5 - 3)'
          OnClick = LampMatrixMUXClick
        end
        object LampMatrixMUX5E11: TMenuItem
          Tag = 64
          Caption = 'Lamp Matrix (MUX5E - 1)'
          OnClick = LampMatrixMUX5E11Click
        end
        object ReelLampsREEL511: TMenuItem
          Tag = 480
          Caption = 'Reel Lamps (REEL5 - 1)'
          OnClick = ReelLampsREEL5Click
        end
        object ReelLampsREEL52: TMenuItem
          Tag = 504
          Caption = 'Reel Lamps (REEL5 - 2)'
          OnClick = ReelLampsREEL5Click
        end
        object InhibitLampsMPU51: TMenuItem
          Tag = 552
          Caption = 'Inhibit Lamps'
          OnClick = SpecialLampClick
        end
        object ccTalkInhibits: TMenuItem
          Caption = 'ccTalk Inhibits'
          object CoinMechInhibits: TMenuItem
            Tag = 576
            Caption = 'Coin Mech'
            OnClick = CcTalkInhibitsClick
          end
          object NoteAcceptorInhibits: TMenuItem
            Tag = 528
            Caption = 'Note Acceptor'
            OnClick = CcTalkInhibitsClick
          end
        end
        object LampMatrixLedUnit1: TMenuItem
          Caption = 'Lamp Matrix (LedUnit)'
          OnClick = LampMatrixLedUnit1Click
        end
      end
      object EPOCH1: TMenuItem
        Caption = 'EPOCH'
        object LampMatrixEPOCH1: TMenuItem
          Caption = 'Lamp Matrix'
          OnClick = LampMatrixEPOCH1Click
        end
        object FrontDoorBoard1: TMenuItem
          Tag = 512
          Caption = 'Front Door Board'
          OnClick = SpecialLampClick
        end
        object InhibitLamps1: TMenuItem
          Tag = 520
          Caption = 'Inhibit Lamps'
          OnClick = SpecialLampClick
        end
      end
      object SCORPION451: TMenuItem
        Caption = 'SCORPION 4,  5'
        object CCTalkInhibits1: TMenuItem
          Caption = 'ccTalk Inhibits'
          object CoinMech1: TMenuItem
            Tag = 512
            Caption = 'Coin Mech'
            OnClick = CcTalkInhibitsClick
          end
          object NoteAcceptor1: TMenuItem
            Tag = 528
            Caption = 'Note Acceptor'
            OnClick = CcTalkInhibitsClick
          end
        end
      end
      object LampMatrixJPM1: TMenuItem
        Caption = 'Lamp Matrix (JPM)'
        OnClick = LampMatrixJPM1Click
      end
      object LampMatrixM1A1: TMenuItem
        Caption = 'Lamp Matrix (M1A)'
        OnClick = LampMatrixM1A1Click
      end
      object LampMatrixAll1: TMenuItem
        Caption = 'Lamp Matrix ( All )'
        OnClick = LampMatrixAll1Click
      end
      object LampMatrixUnused1: TMenuItem
        Caption = 'Lamp Matrix ( Unused )'
        OnClick = LampMatrixUnused1Click
      end
    end
    object Buttons1: TMenuItem
      Caption = 'Buttons'
      object BitmapButton1: TMenuItem
        Caption = 'Button'
        OnClick = BitmapButton1Click
      end
      object NewCheckBox1: TMenuItem
        Caption = 'CheckBox'
        OnClick = NewCheckBox1Click
      end
      object NewButtonMatrix1: TMenuItem
        Caption = 'Button Matrix (MPU4)'
        OnClick = NewButtonMatrix1Click
      end
      object MPU52: TMenuItem
        Caption = 'MPU5'
        object ButtonMatrixMPU5: TMenuItem
          Caption = 'Button Matrix (MPU5)'
          OnClick = ButtonMatrixMPU5Click
        end
        object ButtonMatrixMPU5Mux1: TMenuItem
          Caption = 'Button Matrix (MUX5 - 1)'
          OnClick = ButtonMatrixMPU5Mux1Click
        end
        object ButtonMatrixMUX52: TMenuItem
          Tag = 1
          Caption = 'Button Matrix (MUX5 - 2)'
          OnClick = ButtonMatrixMPU5Mux1Click
        end
        object ButtonMatrixMUX531: TMenuItem
          Tag = 2
          Caption = 'Button Matrix (MUX5 - 3)'
          OnClick = ButtonMatrixMPU5Mux1Click
        end
      end
      object ButtonMatrixJPM1: TMenuItem
        Caption = 'Button Matrix (JPM)'
        OnClick = ButtonMatrixJPM1Click
      end
      object ButtonMatrixBFM1: TMenuItem
        Caption = 'Button Matrix (BFM)'
        OnClick = ButtonMatrixBFM1Click
      end
      object ButtonMatrixMPU6LedUnit1: TMenuItem
        Caption = 'Button Matrix (MPU6 LedUnit)'
        Visible = False
        OnClick = ButtonMatrixMPU6LedUnit1Click
      end
      object AllButtons1: TMenuItem
        Caption = 'All Buttons'
        OnClick = AllButtons1Click
      end
    end
    object AlphaDisplays1: TMenuItem
      Caption = 'Alpha Displays'
      object NewDisplay1: TMenuItem
        Caption = 'Alpha Display'
        Visible = False
        OnClick = NewDisplay1Click
      end
      object NewAlphaDisplay1: TMenuItem
        Caption = 'Alpha Display'
        OnClick = NewAlphaDisplay1Click
      end
      object BFMAlphaDisplay1: TMenuItem
        Caption = 'BFM Alpha Display'
        OnClick = BFMAlphaDisplay1Click
      end
      object BFMDotMatrixAlpha: TMenuItem
        Caption = 'BFM Graphic Dot Matrix Display'
        OnClick = BFMDotMatrixAlphaClick
      end
      object DotAlpha1: TMenuItem
        Caption = 'Dot Matrix Display'
        OnClick = DotAlpha1Click
      end
      object ProconnAlpha1: TMenuItem
        Caption = 'Proconn Display'
        OnClick = ProconnAlpha1Click
      end
      object EpochAlphaDisplay1: TMenuItem
        Caption = 'Epoch Dot Matrix Display'
        OnClick = EpochAlphaDisplay1Click
      end
      object IGTVFD1: TMenuItem
        Caption = 'IGT VFD'
        Visible = False
        OnClick = IGTVFD1Click
      end
      object BarcrestPlasmaDisplay1: TMenuItem
        Caption = 'Barcrest Plasma Display'
        OnClick = BarcrestPlasmaDisplay1Click
      end
      object NewLCDClick: TMenuItem
        Caption = '2 Line LCD'
        Visible = False
        OnClick = NewLCDClickClick
      end
    end
    object Reels1: TMenuItem
      Caption = 'Reels'
      object FancyReel1: TMenuItem
        Caption = 'Reel'
        OnClick = FancyReel1Click
      end
      object DiscReel1: TMenuItem
        Caption = 'Disc Reel'
        OnClick = DiscReel1Click
      end
      object BandReel1: TMenuItem
        Caption = 'Band Reel'
        OnClick = BandReel1Click
      end
      object FlipReel1: TMenuItem
        Caption = 'Flip Reel'
        OnClick = FlipReel1Click
      end
      object JPMReelBonusReel1: TMenuItem
        Caption = 'JPM Reel Bonus Reel'
        OnClick = JPMReelBonusReel1Click
      end
    end
    object N7SegDisplays1: TMenuItem
      Caption = 'LED Displays'
      object NewLED1: TMenuItem
        Caption = '7 Seg Display'
        OnClick = NewLED1Click
      end
      object SevenSegBlock1: TMenuItem
        Caption = '7 Seg Block'
        OnClick = SevenSegBlock1Click
      end
      object DotMatrixDisplay1: TMenuItem
        Caption = 'BFM Dot Matrix Display'
        OnClick = DotMatrixDisplay1Click
      end
      object BFMLEDDisplay1: TMenuItem
        Caption = 'BFM LED Display'
        OnClick = BFMLEDDisplay1Click
      end
      object BFMColourLed: TMenuItem
        Caption = 'BFM Colour LED Display'
        OnClick = BFMColourLedClick
      end
      object ACELEDDisplay1: TMenuItem
        Caption = 'ACE LED Display'
        OnClick = ACELEDDisplay1Click
      end
      object M1aLEDDisplay1: TMenuItem
        Caption = 'M1A LED Display'
        OnClick = M1aLEDDisplay1Click
      end
      object EpochLEDDisplay: TMenuItem
        Caption = 'Epoch LED Display'
        OnClick = EpochLEDDisplayClick
      end
      object AstraLEDDisplay1: TMenuItem
        Caption = 'Astra LED Display'
        OnClick = AstraLEDDisplay1Click
      end
      object LED1: TMenuItem
        Caption = 'LED Segment'
        OnClick = LED1Click
      end
      object LEDLamp1: TMenuItem
        Caption = 'LED Lamp'
        OnClick = LEDLamp1Click
      end
      object LED2: TMenuItem
        Caption = 'LED'
        OnClick = LED2Click
      end
      object LEDMatrix1: TMenuItem
        Caption = 'LED Matrix'
        OnClick = LEDMatrix1Click
      end
      object RGBLED: TMenuItem
        Caption = 'RGB LED'
        Visible = False
        OnClick = RGBLEDClick
      end
    end
    object Videos1: TMenuItem
      Caption = 'Video Screens'
      object VideoScreen1: TMenuItem
        Caption = 'Barcrest/BWB Video'
        OnClick = VideoScreen1Click
      end
      object BFMVideo: TMenuItem
        Caption = 'BFM Video'
        Visible = False
        OnClick = BFMVideoClick
      end
      object ACEVideo: TMenuItem
        Caption = 'ACE Video'
        OnClick = ACEVideoClick
      end
      object MAYGAYVideo1: TMenuItem
        Caption = 'MAYGAY Video'
        OnClick = MAYGAYVideo1Click
      end
      object CoinmasterVideo1: TMenuItem
        Caption = 'Coinmaster Video'
        OnClick = CoinmasterVideo1Click
      end
    end
    object Misc1: TMenuItem
      Caption = 'Misc'
      object NewLabel1: TMenuItem
        Caption = 'Label'
        OnClick = NewLabel1Click
      end
      object Bitmap1: TMenuItem
        Caption = 'Bitmap'
        OnClick = Bitmap1Click
      end
      object Frame1: TMenuItem
        Caption = 'Frame'
        OnClick = Frame1Click
      end
      object Screen1: TMenuItem
        Caption = 'Screen'
        OnClick = Screen1Click
      end
    end
    object WindowSize1: TMenuItem
      Caption = 'Window Size'
      object Background1: TMenuItem
        Tag = 13
        Caption = 'Background Bitmap'
        Visible = False
        OnClick = WindowSizeClick
      end
      object MaxSize1: TMenuItem
        Tag = 11
        Caption = 'Max Monitor Res'
        OnClick = WindowSizeClick
      end
      object N800x600: TMenuItem
        Caption = '800 x 600'
        OnClick = WindowSizeClick
      end
      object N1280x800: TMenuItem
        Tag = 1
        Caption = '1280 x 800'
        OnClick = WindowSizeClick
      end
      object N1280x10241: TMenuItem
        Tag = 2
        Caption = '1280 x 1024'
        OnClick = WindowSizeClick
      end
      object N1440x900: TMenuItem
        Tag = 3
        Caption = '1440 x 900'
        OnClick = WindowSizeClick
      end
      object N1680x1050: TMenuItem
        Tag = 4
        Caption = '1680 x 1050'
        OnClick = WindowSizeClick
      end
      object N1920x10801: TMenuItem
        Tag = 5
        Caption = '1920 x 1080'
        OnClick = WindowSizeClick
      end
      object N1920x1200: TMenuItem
        Tag = 6
        Caption = '1920 x 1200'
        OnClick = WindowSizeClick
      end
      object N2560x14401: TMenuItem
        Tag = 7
        Caption = '2560 x 1440'
        OnClick = WindowSizeClick
      end
      object N2560x1600: TMenuItem
        Tag = 8
        Caption = '2560 x 1600'
        OnClick = WindowSizeClick
      end
      object N3840x21601: TMenuItem
        Tag = 9
        Caption = '3840 x 2160'
        OnClick = WindowSizeClick
      end
      object N5120x28801: TMenuItem
        Tag = 10
        Caption = '5120 x 2880'
        OnClick = WindowSizeClick
      end
      object Custom1: TMenuItem
        Tag = 12
        Caption = 'Adjust'
        OnClick = WindowSizeClick
      end
    end
    object EditScreenTitle: TMenuItem
      Caption = 'Edit Screen Title'
      OnClick = EditScreenTitleClick
    end
    object DeleteScreen: TMenuItem
      Caption = 'Delete Screen'
      Visible = False
      OnClick = DeleteScreenClick
    end
    object N15: TMenuItem
      Caption = '-'
    end
    object GroupAll1: TMenuItem
      Caption = 'Group All'
      OnClick = GroupAll1Click
    end
    object N20: TMenuItem
      Caption = '-'
      Visible = False
    end
    object Position4: TMenuItem
      Caption = 'Position'
      Visible = False
      object LockAll: TMenuItem
        Tag = 1
        Caption = 'Lock All'
        OnClick = LockUnlockAllClick
      end
      object UnlockAll: TMenuItem
        Caption = 'Unlock All'
        OnClick = LockUnlockAllClick
      end
    end
    object N24: TMenuItem
      Caption = '-'
    end
    object Undo2: TMenuItem
      Caption = 'Undo'
      Enabled = False
      OnClick = UndoClick
    end
  end
  object GroupMenu: TPopupMenu
    AutoPopup = False
    OnPopup = GroupMenuPopup
    Left = 631
    Top = 84
    object Properties2: TMenuItem
      Caption = 'Properties'
      OnClick = Properties2Click
    end
    object N22: TMenuItem
      Caption = '-'
    end
    object Size: TMenuItem
      Caption = 'Size'
      OnClick = SizeClick
    end
    object Alignment: TMenuItem
      Caption = 'Alignment'
      OnClick = AlignmentClick
    end
    object QuickAlign1: TMenuItem
      Caption = 'Quick Align'
      object AlignTops: TMenuItem
        Caption = 'Top'
        OnClick = QuickAlignClick
      end
      object AlignBottoms: TMenuItem
        Tag = 1
        Caption = 'Bottom'
        OnClick = QuickAlignClick
      end
      object AlignLeft1: TMenuItem
        Tag = 2
        Caption = 'Left'
        OnClick = QuickAlignClick
      end
      object Right1: TMenuItem
        Tag = 3
        Caption = 'Right'
        OnClick = QuickAlignClick
      end
      object SpaceEqually1: TMenuItem
        Tag = 4
        Caption = 'Space Equally Horz'
        OnClick = QuickAlignClick
      end
      object SpaceEquallyV1: TMenuItem
        Tag = 5
        Caption = 'Space Equally Vert'
        OnClick = QuickAlignClick
      end
      object UndoAlign: TMenuItem
        Caption = 'Undo'
        Enabled = False
        OnClick = UndoAlignClick
      end
    end
    object Rotate: TMenuItem
      Caption = 'Rotate'
      object RotateCCW: TMenuItem
        Caption = '-90 Degrees'
        OnClick = RotateClick
      end
      object RotateCW: TMenuItem
        Tag = 1
        Caption = '+90 Degrees'
        OnClick = RotateClick
      end
    end
    object Flip1: TMenuItem
      Caption = 'Mirror'
      object Horizontal1: TMenuItem
        Caption = 'Top to Bottom'
        OnClick = FlipClick
      end
      object Vertical1: TMenuItem
        Tag = 1
        Caption = 'Left to Right'
        OnClick = FlipClick
      end
    end
    object N6: TMenuItem
      Caption = '-'
    end
    object GroupCopy: TMenuItem
      Caption = 'Copy'
      OnClick = CopyComponentClick
    end
    object SaveToFile1: TMenuItem
      Caption = 'Save To File'
      OnClick = SaveToFile1Click
    end
    object CreateBlock: TMenuItem
      Caption = 'Block'
      OnClick = CreateBlockClick
    end
    object N16: TMenuItem
      Caption = '-'
    end
    object GroupApply: TMenuItem
      Caption = 'Apply'
      OnClick = SelectionApplyClick
    end
    object N9: TMenuItem
      Caption = '-'
    end
    object CreateBorder1: TMenuItem
      Caption = 'Create Border'
      object OuterBorder: TMenuItem
        Tag = 1
        Caption = 'Outer'
        OnClick = CreateBorder
      end
      object InnerBorder: TMenuItem
        Tag = 2
        Caption = 'Inner'
        OnClick = CreateBorder
      end
      object Both1: TMenuItem
        Tag = 3
        Caption = 'Both'
        OnClick = CreateBorder
      end
    end
    object Visibility1: TMenuItem
      Caption = 'Visibility'
      object Visible1: TMenuItem
        Tag = 1
        Caption = 'Visible'
        OnClick = Visible1Click
      end
      object SetInvisible1: TMenuItem
        Caption = 'Invisible'
        OnClick = Visible1Click
      end
    end
    object Position1: TMenuItem
      Caption = 'Position'
      object RestoreGroupPosition: TMenuItem
        Caption = 'Restore'
        OnClick = RestorePositionClick
      end
      object SaveGroupPosition: TMenuItem
        Caption = 'Save'
        OnClick = SavePositionClick
      end
      object LockGroup: TMenuItem
        Tag = 1
        Caption = 'Lock'
        Visible = False
        OnClick = LockUnlockGroupClick
      end
      object UnlockGroup: TMenuItem
        Caption = 'Unlock'
        Visible = False
        OnClick = LockUnlockGroupClick
      end
    end
    object ButtonOptions1: TMenuItem
      Caption = 'CheckBoxes'
      object SetChecked1: TMenuItem
        Tag = 1
        Caption = 'Set Checked'
        OnClick = SetChecked1Click
      end
      object ClearChecked1: TMenuItem
        Caption = 'Clear Checked'
        OnClick = SetChecked1Click
      end
    end
    object LampOptions1: TMenuItem
      Caption = 'Lamps'
      object ChangeToGraphic: TMenuItem
        Tag = 1
        Caption = 'Change To Graphic'
        OnClick = ChangeToGraphicClick
      end
      object ChangeToNormal1: TMenuItem
        Caption = 'Change To Normal'
        OnClick = ChangeToGraphicClick
      end
      object Set1: TMenuItem
        Caption = 'Set'
        object SetTransparent: TMenuItem
          Tag = 1
          Caption = 'Transparent'
          OnClick = SetTransparentClick
        end
        object SetOverlap1: TMenuItem
          Tag = 1
          Caption = 'Blend'
          OnClick = SetOverlap1Click
        end
        object SetNoOutline: TMenuItem
          Tag = 1
          Caption = 'No Outline'
          OnClick = SetNoOutlineClick
        end
      end
      object Clear1: TMenuItem
        Caption = 'Clear'
        object ClearTransparent1: TMenuItem
          Caption = 'Transparent'
          OnClick = SetTransparentClick
        end
        object ClearOverlap1: TMenuItem
          Caption = 'Blend'
          OnClick = SetOverlap1Click
        end
        object ClearNoOutline: TMenuItem
          Caption = 'No Outline'
          OnClick = SetNoOutlineClick
        end
      end
      object FixOverlap: TMenuItem
        Caption = 'Fix Overlap'
        Visible = False
        OnClick = FixOverlapClick
      end
      object Renumber1: TMenuItem
        Caption = 'Renumber'
        object Lamp11: TMenuItem
          Caption = 'Lamp 1'
          OnClick = RenumberClick
        end
        object Lamp21: TMenuItem
          Tag = 1
          Caption = 'Lamp 2'
          OnClick = RenumberClick
        end
      end
      object CreateDefaultMasks1: TMenuItem
        Caption = 'Set Default Mask 1'
        OnClick = CreateDefaultMasks1Click
      end
      object AddDefaultMask21: TMenuItem
        Tag = 1
        Caption = 'Set Default Mask 2'
        OnClick = CreateDefaultMasks1Click
      end
      object RemoveAllMasks1: TMenuItem
        Caption = 'Delete All Masks'
        OnClick = RemoveAllMasks1Click
      end
      object Mask5: TMenuItem
        Caption = 'Mask'
        object MaskOn1ImagewithOffImage1: TMenuItem
          Caption = 'On1 Image from Off Image'
          OnClick = MaskFromClick
        end
        object MaskOn2ImagefromOffImage1: TMenuItem
          Tag = 1
          Caption = 'On2 Image from Off Image'
          OnClick = MaskFromClick
        end
        object OffImagefromOn1Image1: TMenuItem
          Tag = 2
          Caption = 'Off Image from On1 Image'
          OnClick = MaskFromClick
        end
        object OffImagefromOn2Image1: TMenuItem
          Tag = 3
          Caption = 'Off Image from On2 Image'
          OnClick = MaskFromClick
        end
      end
    end
    object LEDs1: TMenuItem
      Caption = 'LEDs'
      object Set2: TMenuItem
        Caption = 'Set'
        object SetNoOutline1: TMenuItem
          Tag = 1
          Caption = 'No Outline'
          OnClick = SetNoOutline1Click
        end
        object NoShadow1: TMenuItem
          Tag = 1
          Caption = 'No Shadow'
          OnClick = NoShadow1Click
        end
      end
      object Clear2: TMenuItem
        Caption = 'Clear'
        object ClearNoOutline1: TMenuItem
          Caption = 'No Outline'
          OnClick = SetNoOutline1Click
        end
        object NoShadow2: TMenuItem
          Caption = 'No Shadow'
          OnClick = NoShadow1Click
        end
      end
    end
    object ButtonOptions: TMenuItem
      Caption = 'Buttons'
      object SetInverted1: TMenuItem
        Tag = 1
        Caption = 'Set Inverted'
        OnClick = SetInvertedClick
      end
      object ClearInverted1: TMenuItem
        Caption = 'Clear Inverted'
        OnClick = SetInvertedClick
      end
    end
    object Swap2: TMenuItem
      Caption = 'Swap'
      object Swap1: TMenuItem
        Caption = 'Positions'
        OnClick = Swap1Click
      end
      object SwapNumbers1: TMenuItem
        Caption = 'Lamp Numbers'
        OnClick = SwapNumbers1Click
      end
      object SwapButtons: TMenuItem
        Caption = 'Button Numbers'
        OnClick = SwapButtonsClick
      end
      object SwapText: TMenuItem
        Caption = 'Text'
        OnClick = SwapTextClick
      end
    end
    object Convert1: TMenuItem
      Caption = 'Convert'
      object LampLED2: TMenuItem
        Caption = 'Lamp <-> LED'
        OnClick = LampLED1Click
      end
      object LampPrismLamp1: TMenuItem
        Caption = 'Lamp <-> Prism Lamp'
        OnClick = LampPrismLampClick
      end
      object ButtonCheckBox1: TMenuItem
        Caption = 'Button <-> CheckBox'
        OnClick = Changetocheckbox1Click
      end
      object ButtonLamp2: TMenuItem
        Caption = 'Button <-> Lamp'
        OnClick = ButtonLamp1Click
      end
      object LEDRGBLED2: TMenuItem
        Caption = 'LED ->RGB LED'
        OnClick = LEDRGBLED1Click
      end
      object LEDMuxRGBLED2: TMenuItem
        Caption = 'LED -> Mux RGB LED'
        OnClick = LEDMuxRGBLED1Click
      end
    end
    object CreateLamp1: TMenuItem
      Tag = 1
      Caption = 'Create Blended Lamp'
      OnClick = CreateBlendedLampClick
    end
    object UnpackBlendedLamp2: TMenuItem
      Caption = 'Unpack Blended Lamps'
      OnClick = UnpackBlendedLamp1Click
    end
    object N23: TMenuItem
      Caption = '-'
    end
    object BringToFront2: TMenuItem
      Caption = 'Bring To Front'
      OnClick = BringToFront2Click
    end
    object SendToBack2: TMenuItem
      Caption = 'Send To Back'
      OnClick = SendToBack2Click
    end
    object N11: TMenuItem
      Caption = '-'
    end
    object DeleteBlock1: TMenuItem
      Caption = 'Delete'
      OnClick = DeleteItemClick
    end
  end
  object SaveDialog: TSaveDialog
    Options = [ofOverwritePrompt, ofHideReadOnly, ofPathMustExist, ofEnableSizing]
    Left = 680
    Top = 90
  end
  object ApplicationEvents1: TApplicationEvents
    OnDeactivate = ApplicationEvents1Deactivate
    OnModalBegin = ApplicationEvents1ModalBegin
    OnModalEnd = ApplicationEvents1ModalEnd
    Left = 510
    Top = 170
  end
  object HideCursorTimer: TTimer
    Enabled = False
    Interval = 5000
    OnTimer = HideCursorTimeout
    Left = 696
    Top = 276
  end
  object Timer1: TTimer
    Enabled = False
    Interval = 100
    OnTimer = Timer1Timeout
    Left = 622
    Top = 208
  end
  object Timer2: TTimer
    Enabled = False
    Interval = 50
    OnTimer = Timer2Timer
    Left = 692
    Top = 332
  end
  object OpenPictureDialog1: TOpenPictureDialog
    Filter = 'Images |*.bmp; *.jpg; *.png'
    Left = 518
    Top = 236
  end
  object SavePictureDialog1: TSavePictureDialog
    DefaultExt = 'bmp'
    Filter = 'Bitmaps (*.bmp)|*.bmp'
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 532
    Top = 284
  end
  object HintTimer: TTimer
    Enabled = False
    OnTimer = HintTimerTimer
    Left = 684
    Top = 394
  end
  object ImageList1: TImageList
    ColorDepth = cd32Bit
    BkColor = clBlack
    Height = 49
    Width = 121
    Left = 700
    Top = 461
    Bitmap = {
      494C01010100C0003C0C79003100000000002110FFFFFFFFFFFFFFFF424D3600
      0000000000003600000028000000E40100003100000001002000000000009072
      0100000000000000000000000000000000000000000000000000000000005834
      0200583402005834020058340200583402005834020058340200583402005834
      0200583402005A3502005C3702005E390200613B0200643D0200674002006A42
      03006D45030071480300754B0300794E03007D52030081550300855903008A5C
      04008E60040093640400986704009C6B0400A16F0400A6730400AB770400AF7B
      0500B47E0500B9820500BD860500C28A0500C78D0500CB910500D0950600D498
      0600D89B0600DC9F0600E0A20600E4A50600E7A80600EAAA0600EEAD0600F0AF
      0700F3B10700F6B30700F8B50700FAB70700FBB80700FDB90700FEBA0700FFBB
      0700FFBB0700FFBB0700FFBB0700FEBA0700FDBA0700FCB90700FAB70700F9B6
      0700F7B40700F4B20700F2B00700EFAE0700ECAC0700E9A90600E5A60600E2A4
      0600DEA10600DA9D0600D69A0600D2970600CE940600CA900600C58D0500C189
      0500BC850500B8820500B37E0500AE7A0500AA760500A5730500A06F04009C6B
      040097680400936404008E6104008A5D0400865A0400825604007E5303007A50
      0300764D0300734A03006F4803006C4503006943030066400300643E0300623C
      0300603B03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A030000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000058340200583402005834020058340200583402005834
      020058340200583402005834020058340200583402005A3502005C3702005E39
      0200613B0200643D0200674002006A4203006D45030071480300754B0300794E
      03007D52030081550300855903008A5C04008E60040093640400986704009C6B
      0400A16F0400A6730400AB770400AF7B0500B47E0500B9820500BD860500C28A
      0500C78D0500CB910500D0950600D4980600D89B0600DC9F0600E0A20600E4A5
      0600E7A80600EAAA0600EEAD0600F0AF0700F3B10700F6B30700F8B50700FAB7
      0700FBB80700FDB90700FEBA0700FFBB0700FFBB0700FFBB0700FFBB0700FEBA
      0700FDBA0700FCB90700FAB70700F9B60700F7B40700F4B20700F2B00700EFAE
      0700ECAC0700E9A90600E5A60600E2A40600DEA10600DA9D0600D69A0600D297
      0600CE940600CA900600C58D0500C1890500BC850500B8820500B37E0500AE7A
      0500AA760500A5730500A06F04009C6B040097680400936404008E6104008A5D
      0400865A0400825604007E5303007A500300764D0300734A03006F4803006C45
      03006943030066400300643E0300623C0300603B03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000058340200583402005834
      0200583402005834020058340200583402005834020058340200583402005834
      0200583402005A3502005C3702005E390200613B0200643D0200674002006A42
      03006D45030071480300754B0300794E03007D52030081550300855903008A5C
      04008E60040093640400986704009C6B0400A16F0400A6730400AB770400AF7B
      0500B47E0500B9820500BD860500C28A0500C78D0500CB910500D0950600D498
      0600D89B0600DC9F0600E0A20600E4A50600E7A80600EAAA0600EEAD0600F0AF
      0700F3B10700F6B30700F8B50700FAB70700FBB80700FDB90700FEBA0700FFBB
      0700FFBB0700FFBB0700FFBB0700FEBA0700FDBA0700FCB90700FAB70700F9B6
      0700F7B40700F4B20700F2B00700EFAE0700ECAC0700E9A90600E5A60600E2A4
      0600DEA10600DA9D0600D69A0600D2970600CE940600CA900600C58D0500C189
      0500BC850500B8820500B37E0500AE7A0500AA760500A5730500A06F04009C6B
      040097680400936404008E6104008A5D0400865A0400825604007E5303007A50
      0300764D0300734A03006F4803006C4503006943030066400300643E0300623C
      0300603B03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402005834020058340200583402005834
      020058340200583402005834020058340200583402005A3502005C3702005E39
      0200613B0200643D0200674002006A4203006D45030071480300754B0300794E
      03007D52030081550300855903008A5C04008E60040093640400986704009C6B
      0400A16F0400A6730400AB770400AF7B0500B47E0500B9820500BD860500C28A
      0500C78D0500CB910500D0950600D4980600D89B0600DC9F0600E0A20600E4A5
      0600E7A80600EAAA0600EEAD0600F0AF0700F3B10700F6B30700F8B50700FAB7
      0700FBB80700FDB90700FEBA0700FFBB0700FFBB0700FFBB0700FFBB0700FEBA
      0700FDBA0700FCB90700FAB70700F9B60700F7B40700F4B20700F2B00700EFAE
      0700ECAC0700E9A90600E5A60600E2A40600DEA10600DA9D0600D69A0600D297
      0600CE940600CA900600C58D0500C1890500BC850500B8820500B37E0500AE7A
      0500AA760500A5730500A06F04009C6B040097680400936404008E6104008A5D
      0400865A0400825604007E5303007A500300764D0300734A03006F4803006C45
      03006943030066400300643E0300623C0300603B03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200583402005834020058340200583402005834020058340200583402005834
      0200583402005A3502005C3702005E390200613B0200643D0200674002006A42
      03006D45030071480300754B0300794E03007D52030081550300855903008A5C
      04008E60040093640400986704009C6B0400A16F0400A6730400AB770400AF7B
      0500B47E0500B9820500BD860500C28A0500C78D0500CB910500D0950600D498
      0600D89B0600DC9F0600E0A20600E4A50600E7A80600EAAA0600EEAD0600F0AF
      0700F3B10700F6B30700F8B50700FAB70700FBB80700FDB90700FEBA0700FFBB
      0700FFBB0700FFBB0700FFBB0700FEBA0700FDBA0700FCB90700FAB70700F9B6
      0700F7B40700F4B20700F2B00700EFAE0700ECAC0700E9A90600E5A60600E2A4
      0600DEA10600DA9D0600D69A0600D2970600CE940600CA900600C58D0500C189
      0500BC850500B8820500B37E0500AE7A0500AA760500A5730500A06F04009C6B
      040097680400936404008E6104008A5D0400865A0400825604007E5303007A50
      0300764D0300734A03006F4803006C4503006943030066400300643E0300623C
      0300603B03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402005834020058340200070841001110
      55000A094F000B0A53000A0B54000E156E0010157A00100F6A000C0E5F001215
      7400242BB9003235CC003936CC002128B2000A167D001A1C8C0016169000181A
      9300191B99001B1E9C001D1FA1001C1EA5001C20AB001921AF001D23B3001C23
      B5001E25B9001E25B9001F25BA002025BD002025C1002027C5002027C9002028
      CB002329CB00252ACE00262BD100262BD000252BD100252BD300262CD500262C
      D600262CD700262CD800272CDA00282DDA00282DDA00282CDA00282CDC002A2D
      E1002B2DE0002C2ADB00292DD5003F45E600484DE700474AD1004D54F1002528
      E400292CE9002A2EE8002A2FE6002A2FE4002B30E7002E32EA002E32EA002E32
      E9002E32E8002F32EC002E32ED002D33EC002E33ED002E33EE002F33F2002E33
      F6002E33F4003134F0003035F6003236FE003238FF003139FD00313AFD00333D
      FC00353EFC003B3FFE003D41FF003E42FF003D44FF003D49FE003F4AFE00444D
      FF004852FE004A54FD00505AFC005A63FB006067FC006B72FE00696EF9005A59
      FB005153FE004A4EFC004843F600433BE5003735D3003233CA002B2DBE002725
      B3002B23A9002924A1002821A1005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02005834020006073D00080A3E00110F520009084B0009094F00080A52000C13
      6E000F1579000F116800090C5700262CAA002024AE0000002C001D1D5C003439
      CF001821A2001719840018178E00191B94001B1B99001D1E9D001E1FA2001F1F
      A5001C20AB001A22AE002023B3001F22B5002126BA001F25BD001E26BB002328
      BC002327C3002527C6002729CB00282BCC00282BCD00252CD000282CD300292C
      D200282CD300262CD500282ED700292FD900292FD900292FDA002A2FDC002B30
      DC002B30DD002B30DD002C30DF002F30E3003031E3002F2DDF003235DF005557
      F7000C036B000E0144005658DE00363CEA003030EB003332EB003433EA003232
      E8003434EC003634EE003634EE003635EE003636ED003836EF003636F0003536
      F1003638F1003638F2003837F6003838FA003838F7003A39F0003E3BF600423C
      FF00403EFE003D3FFC003D40FD003F43FB004144FC004744FE004944FF004947
      FD004A4BFE004C4EFF004E52FF005454FE005957FC00585CFC005E63FB00696A
      FC007674FF008685FD008685F900726CFA006964FC005C57FD004F42F800483B
      E5004138D4003F37CA003833BB00342CB000392CAA003C2CA3003D2AA2003526
      91005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402000406380008083F00090B4200120E
      53000A0A4D000B0951000B0A520012156E00141679000D1068000A0D5800262D
      B7001B1E9100010018000603230026279D003135CA0012168300151891001A1D
      96001B1D9D001C1DA0001C1EA3001F21A7002021AC001D22AF001C23B3001D22
      B6001F25BA001E26BE001F26BD00212ABD002029C4002329C900262BCD00282C
      CD002B2CCD00292CD000292DD3002A2DD3002A2ED4002A2FD6002B30D7002E30
      D9002F2FD9002F2FDA003030DC003031DC003132DD003132DD003131DF003132
      E2003131E3002E31E000373CE2004C49ED000F01430016083F002C299C005351
      F5003836F0003835EF003836EE003735EB003937EA003936EE003A37F0003A37
      F0003A37EF003B38F0003A39F2003939F2003E39F300423BF500433DF700453E
      FA00453DF700453EF0004840F6004C41FF004C42FE004C44FC004D47FD004F49
      FC00514AFC00594BFD005C4DFE005A4EFD005F54FD006257FF00665AFE006D5F
      FD007364FD00796AFB007E6EFD00887BFD009386FE00BAB0FC00D1CBF800AC9C
      FB008E77FC008067FC007155FB00674DED006248DF006146D3005A41C1005539
      B7005337AE005334A7005332A3004B2D9400482C90005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200060B46000A0D4C000B0F4F0012115F000D0E56000F0F5A000F0E59001517
      740014187D000C136D00091163002229B2001C1B8C0007032E00010124001E24
      86003139CD0010178E00151B9900181D9B001A1FA0001A1DA1001A1DA5001C21
      AA001F22AA001E23AF001C23B4001D23B6001D24B9001E26BA001F26BC001F2A
      BD001F29C1002128C500232AC800242CC800262CC900272CCC00272CCE00272C
      CE00282DD0002A2DD2002A2ED2002D2ED2002E2ED2002F2FD4003231D6003231
      D6003231D6003231D6003331D7003531D9003331D9002F30DA00373DDE00433C
      DF0012074C001A1051001F1B7D005A55F4003935E7003734E5003735E4003635
      E2003836E2003937E4003937E7003A38E7003A38E7003B39E7003C39E9003C3A
      EA003F3AEB00413AEE00413CF200443DF500463EF300463FF0004740F5004C43
      FE004E45FE005047FD00524AFF00554FFC005850FD006153FD006452FE006754
      FE006C5CFF00685FFE007562FE007566FA007B6AFC007E6EFE008674FE00917F
      FE00978BFD00C1B9FC00DFDBFB00B2A5F7008E76FA008166FE007257FE006A51
      F700644BE9006047DA005B44CE00573DC400533AB9004F37B2005134AD004A32
      A00048309F005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402001012630012126700141465001716
      720015146F001715730013137200171B8100181A890016178300161980002127
      B400191D9400100D56000E085000201E8F002D31C5001A1E9D001C1F9E001D1E
      A0001E20A4001E21A5001D22A8001F24AB002127AD001F25B0002227B5002126
      B7002327BA002227BA002228BB00252BBD00252ABE002429C300252BC400242B
      C400242CC700262DC900262CCA00262BCA00262CCC00262CCE00272DD000292D
      D0002A2DCF002C2DD0002D2ED2002D2ED2002D2ED3002D2ED3002E2ED400312F
      D8002F2ED8002B2DDB003138DC003430CD001C146A00221773001C177D00504D
      E8003335DF003132DD003232DD003332DE003533DF003534E0003535E3003635
      E3003535E3003736E4003937E6003938E8003A38E8003938EA003A39F0003D39
      F3003E3BF2003E3CF200403DF600423EFC00423FFD004142FE004343FE004444
      FD004445FD004848FD004A48FE004B4AFD004E4DFD004D4FFD005453FD005354
      FD005A59FA005B5DFD005F62FE006E6DFE007876FC008D8EFB00989AFB00807E
      FB006D69FD006059FE00534BFA004F49F4004D45EC004A41E400463EDE00433A
      D7004136D2003F32CC004031C8003B30BA003A2EB9005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02000503370007033A0006043D000B0B53000A084E000908500005084D000D14
      68000D127700090D67000C1068001923AC0014187B0006022500000014001A17
      62002E30BC00121A990016178F00191A9500171A9900181D9D001820A200171F
      A5001921A8001A21AE001C23B1001B22B4001F24BA001F24BA002025BA002127
      BB002026C0002026C6002027C8002128C9002229CA00222BCD002329CF00252A
      D000242CD000242CD100242CD600252AD900252AD700262CD700272CD900272B
      DA00282CDC00292DDC00292EDC00282EE000282DE0002731DC002C38DD002E2B
      B7000A0043000C054E000A0456005051DF003137EC00292FE700282FE8002A30
      E7002D31E8002D33EB002D33EE002D32EF002C31EC002D32EF002F34F2003034
      F2003034F2003034F3003034F6003235F8003136F4003036EF003337F5003338
      FD003139FC003139FD00333BFE00353EFD00353FFF003940FF003B41FE003C42
      FF003E45FD00414AFD00454EFE00464FFD004B54FE004F58FD00525BFC005C65
      FE006166FD00797EFC007B82F8005B5BFB005151FF00554FFB00493EEF003C36
      DB003732CB00352FC0002C29B5002725AE002824A6002920A0002B209C00261D
      8E00231A8A005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402000402370008043B0007053F000C0C
      53000507480006074E0003094D000C126E000C137600080F62000E126C001A21
      A90013157400070122000300170016135100262DAB00141FA800141591001619
      9800141A9D00171D9F00171EA400141DA600131CA800141CAD00121EB1001520
      B500161FBC00171FBF001820BE001924BA001921C4001B23CA001B24CA001C24
      CB001E24CF001E25D1001B23D3001A24D5001B26D6001B26D6001C26DA001E28
      DC001F2ADA00212BD900222ADC001F28DD002028DF00222BE000222BDE00232C
      E200212BE4002030DF002C38DF002322AA000A0048000A044B000A054C004648
      CA002F36EF00242EED00222FEB00222EEA00232FED002331F0002230F1001F2D
      F1001D2BEF00202DF200222FF500232FF500232FF500232FF600242FF9002631
      FC002531F8002431F3002533F6002834FD002834FB002934FB002B36FD002C38
      FC002D3AFD00303AFD00333DFE00343FFE003743FE003B48FD003F4AFE003F4C
      FF004451FE004853FC004C57FC004F5AFE00535DFE006774FC00656DF900504B
      FD004947FF004544F300403AE8003A36DB00302FC7002C2CB8002426AF001D1E
      A8001F1DA300211C9A001C1A920017168800141286005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02000504380008053C0005043D00090A50000B1168000609570006054F000A0F
      6E0009117700040C64000A1171001A20A40015156F0004022600000020000D0D
      43001E279D001622B90012158A001117960010179A000E1A9C000E1BA4001523
      B8002432D000303BD9002E3ADC00333FE100373FE4003A40E500373EE2002B37
      DE00333FE8003B42EB003F43EC003D42EC003F44EE003F46F0003B45F2003743
      F3003842F3003A44F2002834EA001825E0001B27DB001D2ADA001D28DD00252F
      E8002835E8001525DC001B29DE001B29E2001B28E3001B2CE1002335DE00151A
      9500030144000202490002024A003839B4003038E9001F2DED00202EE9001E2D
      EA001D2AE9001929EF002333F6003040FB003948FE003D4EFE003E4FFD003D4E
      FD003D4EFD004051FE004252FF004353FF004150FF003C49FD004450FD004C57
      FF004B56FF004A54FF004854FF004958FF004655FF004450FF002D3AFE002C3B
      FE003641FF003744FD003849FB004155FC003D4AFD00424FFF004753FD004553
      FE004855FF005B6DFC00505DF2003E3DF100403FF8003D3DEA003130D5002F2D
      D1002F2ECA00262CB9001A23AA00151C9E001A199A001D1995001A1891001414
      84000F1184005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200090C6D0007093F00040644000A0E
      64002B35D400161FB40007095E000C126D000B147C00060D69000F137B00191D
      A200111470000506340001022E0003053A001E2691002632CA00010D89000815
      90000A179D001828C0002C3BDA00333CD7003134BC00252CA600262B9C00262A
      9B0029299C002A299C002B29A0002426AC00232A9B00282C9C002C2C9E002D2D
      9E00292D9D00292C9C00262B9F00232BA200242BA1002C33AC00464DDA003641
      EB001924D9001626D700182EDE003B48EE004B54F1002632DE001224D9001828
      E0001826E1001C28E1002132DB000E16870006044E000506530004055A001C21
      9100515AED001B2AE7001725E5001C29E9002A37F0003D4AFD004753F1004249
      D500323ABF002B33B3002A32AF002A30AD002A33B0002B39B4002C3AB6002B36
      B5002C33B8003035C1003138C1003239BE003339C0003338C200343BC400323F
      C6003743CA004A55E1005664FE003240FA00323CFF00313DFE004959FA006074
      FA004452F800404DFD003F4EFC003E4FFE004250FF005767FF00434EED003435
      DD00373BEB003038DF002D31CA002C2CC9002928C4002A2CC000252AB8002022
      AC00211DA200211C9B001C1C960013178B0013178B005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02002732D500030655000000300018209600151B89002637E600080E7200080C
      66000D127800070C66000F158800181C9B000E1063000102320000002D000000
      2600110F56003337C4002C3ADC002330CA00303DDC002D30C4001A1A81000003
      42000000270000002B000404370000002C0000002C0000002D0005053D000708
      5B00010135000000310000003100040338000101360000003400000034000101
      390002023C000000350007074F004046BE00404BF4000818D7002135E700303A
      CA00242AAF004556FA000C1EDC001828E2001926E2001A27E2002731D6000C0D
      770002024B00030350000303570003045C004346C5004959FA003D4BFC004451
      FC003E49E600262CA8000A0D74000000580005055B0005035A00040056000200
      540006035C0006055D000304590005045B000B0B690012147F00080A75000105
      660005086E00060C75000D117C00050D76000B10790014128D003C39CC00636E
      F7002E37FD003037FF005361F4003F46E6005D6BF800424FFE003B48FE00404D
      FE003C48FF005465FF003947E200252BC8002D34DD002A32D5002227BC002326
      BA002426B7002322B4002422B1002320A9001E1B9D001A1A930015198F000B12
      8300090E81005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402001A2283001A23AC0000043D002832
      D300060742002E3ADC000C128100070B68000C127600050A5B000F188E00171B
      97000C0D5700010330000000280000002A0000002C000A0E54001E2899002027
      A0000B106300000030000605390000002900000031000000330005053F000000
      3500000035000000360005054600060B65000102430001013C0001013A000503
      420001013D0000003D0000013B0001024100030346000201440000002D00191B
      72003C47E000263AF2002738EA00272CA200181A7E004D5DFF000C1EDD001627
      E3001627E300192AE5002532D40008086F000202490003024D00030450000606
      590000005A00272D9F003739B7001E229A000405630000004F0003014F000403
      5400060862000507600005045C0003035900070764000609650000055C000306
      6000090F71000F1688000B0C790007096A00090B7200070E7700111581000A0D
      78000F107B0014127F0015159700575FE4003F49FD004850FF00434FE4001F28
      C9006170F7003F4BFE003542FF00414CFE003842FE005161FF003543D8002328
      B9002B32D000242DC7001E25AF002223AF002523AD002221AC001D1CA3001C1B
      9A001C1A97001A1A9200171B8D000C128100090E7B005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200000019002530C5002734D100121AA30000000D002D35C40010138C00080D
      6E000C117500030A560015209500191D95000C0A510004033000000027000000
      2900020234000404350000001F00000021000000240002023000080743000000
      2F0000003200010133000706400001003500000035000100360006054500080B
      63000302410001013A0001013B000504420002023F0001013F0001023C000202
      4100040344000301420001003E0000003A00272A9C005F68FF003741D2000000
      56001D2070004F5BFF000E20DA001728E2001627E2001B29E3002B34CF000506
      640002024A0003024C0003044D0006075A000503510001004A00000048000905
      58000704540006045500040456000403560006085F0003075B00030459000303
      5900070764000709650001055C00040660000A0F7100101688000C0B78000709
      6A00070A6F00060C730010147F000A0E71000C1076000F12790014188D001A24
      AA006875FD006570FF001C22BB00161CB400606DF6003B47FD00323DFD003744
      FD00323FFD004D5DFF00333CD0002223AF002B2FCB002529C0001E1EA600201C
      A600221DA400211EA5001D199B0018158F0017168F00191993001B1B91000E13
      80000B0F7B005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020002022000060937000D105C000607
      3F0000000600242BB200151697000B1075000A117400030755001924A500161E
      940009094A000505370000012F000102300004043A0005064000010135000202
      38000101370003033B00080749000201380003023C0003023D00080749000302
      3D0002023F0003033E0008084B00080B6C000303470002034300030343000505
      4A000404470003034500030246000403480007054B0006034800030246000101
      43000809570013137A000A0A660000003300191D74004453FB001325DD001728
      DD001727DC001C27DF002D37CD0004085C0002034F0002035000060554000A09
      5F000605570006055900060559000A08670005055C0004045A0004045B000404
      5C00070967000309650003055F0004055D00080A6A00090B6C00040763000506
      6600090C760010138B000D0D7D0009096E00090C73000910760010147C00090C
      72000A0E75000F0F7B0015168E000E148900242FAD001926AF001A1B99001E18
      9E005967F4003B47FB00333DFC00333DFF002E3BFE004856FE003034C8001F1C
      A7002526C3002221B700201A9D00201C9F00201DA2002120A5001F1E9C001C19
      900019198B0015188C001A1994001214850010137E005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      020003032900020226000000200009093D004E2F0A005A3B31005A3937005638
      2C00432C2B0003065A002029B000192094000708460006063A00010132000202
      330005043C000706400002033600030339000303380003053B00070848000202
      3700623B17006E42170071451C00724518006C4119003E26190007094C00090C
      6B0005044B00040446000404460041291E005B381C0088531C008E561C009257
      1D00965A1F008D551E0070441E0003044B0003044D0003034B0002034B000000
      420013156E003945EA001C2EE4001426D8001526DA001C28E1002F38CB003E2D
      2500875D2200AC772200AD772300AD792500A3712400714E2400604325000709
      670005085C0005065A0005065B0004055A00070A6B0007086C00060660000705
      5B000B096900090B6F0006086700070868006C442C00935B3200935A2F008E58
      28008C56290069412B0049312E000A0B78000B0D7A00110F8400161593001317
      8D0012168B00513534005C3B34005E3A33006F5251006B4C55006C4B56006C4B
      56006B4A57007150540067434000603C3600603E40005F3D3D005D3A35004F33
      37001B1C9F001C1EA2001D1C9D001C18960017158F0013138B00111490000E13
      87000F1083005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000001D0000001D0000001D005132
      140050300800583825005B3A370056392E0056372800000256001E2BBA00151E
      8D00030439000405350000002A003F2711004A2C1400422916003D2612000000
      2D0000002D0002033400492E1A00693F13006B4013006D411400714318007144
      1500704215005432160004064600070964000101410000003A00402718005232
      1B0087511A008C541A008F55190093571A00965A1B00995C1B00613B1B000001
      40000202450003034A0000034500000037000F0F5E00343BD7002536EA001324
      DB001726DF001E27E500353DC50089602100AC771E00AC781F00AC792100AD7A
      2300AC7821009F6E2100463121000706600004045500030353004B3222005F3E
      220080522500835225006C4323006B412300513226000608650000045A008350
      23009A5E29009A5F3000945A2C008E5724008C552600794A2700623E2C00030A
      6A00060B70000B0F7700121687004F332F006B432E00784A2F0073482E007244
      2D0079554D0076535500724E56006E4C56006B4B57007050520066433B005E3A
      3100613F3D00603D39005B3931005A383200161792001418930012158D001214
      880012148600121284000F1187000C0D79000B0D7A005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      020000001D0000001E0000001E005131140050300C0054351B005B3B3900573A
      30005637280000025600232EC000171D87000201310042291500573411005D38
      10005F381300613A1500613A11004E30130000002E0002033700432A1B00693F
      13006B4014006E4214007245190072441500744515006F421700050648000608
      64000101410000003C0000013C00603B1B0088511A008C541A0090551A009458
      1A00975B1C009A5C1B00683F1B0056351B000202460004034B00010346000000
      3C00090A5A002A31C200293CEE000F22D8001324DC001D27E2003640C4008B63
      2000AC791F00AC7A1F00AB7B2000AD7C2300AC7A20009E7021004D3720004D36
      2600050456005A3D21008D5E2200AB702200AE702600AD6D2400AD6A2200AD68
      2300694026005D3925003E282200875323009B5F28009B5F3000955A2B008F56
      24008C5526008954270069432B00030A6A00090B70000C0D7900101387004B31
      2E00643F2D00774A2D0075492C0073462D007C5448007C565500744F56006F4B
      54006E4B5600704E5000644139005F3C2F0062403B00613F36005B392E005A38
      310015158E0012138E000E128800101283001112820011138300101384000B0D
      7400090A75005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000011F0000011E0000001F004129
      150050300E00523212005C3C3A00583A32005637270050322200242FC600181B
      810001002E00573515005C3711005D3711005F391400613B1600613A1200603A
      1200462B14000204370008074800553315006C4015006E42160072451A007245
      16007545160070421700482E1C00492F26000001410001003D0001013D004128
      1C0088511B008D551A0091561A0095591B00995C1C009C5D1B00965A1C00643D
      1C000203460004044A000103460000003F00050652002029AF002B3CF6001020
      D3001422D800202CE1003036C300684C1F009D712000AC7C2000AC7D2100AD7E
      2400AC7C2100AA7A22008D6422004B36260002045500865D2200AC742300AC72
      2100AD702600AD6E2400AC6B2300AD6923009E6026005C3A2500492E22005F3A
      2300905828009B602E00965A2A00915625008D5526008B542800653F2C00422B
      2A00110D76000F117C00121687000B127C0055382C00774B2B0075482C007246
      2F007D534300825A540078515500724C5400694956005C424E00523636005F3C
      2D00624138006340350055352F001212880012148B0014158E00101286001112
      7F0012127E0012138200111387000B0E7B00090D75005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02005834020004042800020329000909400050301200523210005B3C3A005A3A
      320058372800563827001F2DC6001316800003023900573519005D3814005E38
      1500613A1900633C1A00633B1500653C160056351600050541000A0951004C2E
      18006D4119006F431A0073461D00744619007647190075471A005F3B1F00462D
      280003044B00030346000303460006064F0054341E008B541D0093591E00965A
      1F009B5D1F009E5F1F00A1611E0078491F00503221000706530004064D000303
      4800080751001D24A0002C3AF9000F20CE001524D4002633E000292CBD000002
      530079582300AC7E2400AD7F2300AD802600AD7E2500AD7E2600A27524004F3A
      280057402500845D2400AD762400AC732300AE722700AE6F2600AD6D2500AE6B
      2500AE69280076482800513325004E3126008D5529009C602E00975C2A009258
      27008E5628008B552A007A4C2E00613C2E00130F7C0010147D00121886000F11
      810049302D00613D2D0076492D00754830007A513F00815A5300775054006C48
      52003944F9002E38D9001719960013148300181EA4001C1B9B001B1587001516
      890015188B001818900013138B00121185001312830014138600171487001011
      7C005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200583402005834020000001B000707
      3400010122004F2F09005B3C38005B3A320056352500573929005F4242000D12
      6B0001012A004D2F16005B3710005D3711005F391400613B1600623A1100633B
      1200653C1200583515000607470042291400543415006F431500724519007344
      1600754615007847160075471B004B30270001013F0000003A0000003A000303
      440041281C00804D1A0091571A00965A1A009A5C1D009D5F1C00A1601B00995C
      1B007F4C1D0003034B00000344000001410001034300191F8B003141F8000D1E
      CC001627D5003341E7001D23B00000004C0042311F008C682000AC7F2100AD81
      2300AC7F2100AC7E2100AC7C2000996F2600513B21006D4C2000A16F2100AB73
      2000AD722400AD6F2300AC6C2200AC6A2200AD692500AA662500714422005F3A
      2300633D28008E572C00955A2700915823008D5624008B5427008A542B00643F
      2A0008097100070A6F000E0F7B00060A7100060A6F0050332900744729007447
      2E00774E390080595200775053006E494D00674A56002730CD000B0F85000B0E
      7600131A990012158E00110D7700120E7D00101081000F1284000B0F7F000B0D
      7A000B0D79000D0D7B00100D7D005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200583402005834020058340200583402005834020043280900593B36005B3B
      3300563524005A3C2E005E3F4000513221000302290004043800533210005D37
      10005F391300623B1600623A1100633B1200653C1200673E1400603B1A003D26
      1400000032005D3815007245190073451500754615007847160079481C005C39
      260001013E0000003A0000003A000404440041281B005D381A008E541A00965A
      1A009A5D1C009E5E1B00A1611A00A5631B0093591D007F4E1E00905A1D008C5A
      1C0068451B006B4D30007057570058454A0074594D00816755000A18A6000100
      4B000302490059431E009B742100AD812400AC802000AC7F2000AC7D2000AA7B
      2500845F2200533B200077522100AB742100AD722400AC6F2300AB6D2100AC6A
      2100AD692500AA672500A46322007C4B24004E322800643F2D008D5529009158
      23008F5626008C5528008B562B00754927005D3A2800060969000B0D7500040A
      6A0008086A00070A6B006940290075472D00744B330080585100764F50006F48
      4B00785456006342430053342C004C312900593C3500432D3200513329005C3A
      2A005C3A2B005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402005834020058340200583402005834
      020058340200583402005F3E33005B3B3200553524005C3D33005E3E3D005936
      1C005232100004043700472B10005D3710005F391300623B1500623A1100633B
      1200653C1200673E14006B411A00693E13004E30140040281500724519007345
      150075461500784816007C4B1C007B4B260001013D0000003800000039000404
      430040271B008A52190093581900975A1A009B5D1C009E5E1B00A2611A00A664
      1B00AB671D00AC6A1E00AB6B1C00AB6D1C00AB6F1C00B37C3100BD8C5600AF80
      4A00B3864C00A07D540058463B0001014B0002024800010248006C522000A37A
      2400AB802000AB7F2000AB7E1F00AC7E2600AA7A2100855E210049332000AB74
      2000AD722400AC6F2300AB6C2100AB6B2100AE6A2500AB672500A5632200A160
      2300955B270055372D007B4B2900925823008E5626008B5528008A562A008551
      2500643D270005066800090C7500040B670007086A00050A6A00734728007448
      2C0070472F0080585000754F4E006E4847007A5556006E484000643E2800643E
      270065413200633E2F005F3A27005D3A28005E3B2A005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200583402005834020058340200583402005834020058340200583402005A3B
      3300553525005E3F38005D3C3A0059351B005B3814005D3818005D3814005E38
      1400603A1700633C1900633B1500643C1600663D1600683E18006C411D006B41
      17006E4218007044180073461C00744619007647190079491A007D4C1E007E4D
      27005D391D003F281B000404430007064B0042291D0058361C00613B1C008851
      1D009B5D20009F5F1F00A3621E00A6641E00AB672000AD6B2100AC6D1F00AD6E
      1F00AC701F00B37B3100BE8C5200AF804900B3874B009C7A55004B3B37000303
      530002045000030450000504530080622500A97E2300AC802300AC7F2200AD7E
      2800AD7C2400AD7A2400AD772400AC752300AE732700AE702500AD6D2400AD6B
      2300AE6A2700AB682700A6642300A26124009E6128009D612F00985D2C009359
      2700905729008D5629008C562C008652260076472800583728000F107A00070D
      6D00070D6E00080E6F00070D730052352F0068422C007F564D00744E4B006E48
      45007A5557006E473C00653E2800653E290064413300633E3000603B2A005E3A
      2C005F3C2D005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200583402005834020000011F000707
      370003022B0000001C00131D89000E1A95005134230060403D005C3B36005834
      15005B3713005C3816005C3712005E381200603A1500633C1700623B13005B36
      140054331500663D16006B411C006B4016006D4216006F43170072461A007346
      170076461800794818007D4B1C007F4E26007D4A1A003F271A0042291A000605
      490003034500020242000201440040271D0085501F009E5F1E00A1611D00A563
      1D00AB661F00AD6A2000AC6B1F00A3681E00A66C1D00B37A3000C08C5200AF80
      49009F774B006B565600010984000403510003034D0003034D00050350000607
      58006A4F2100AA7E2100AC7E2000AD7E2600AC7B2200AC782200AC762200AB74
      2100AE732600AE702500AD6D2300AC6A230085502600985C2500A3632200A161
      23009E6129009C603000975C2C00925A27008F5727008C5427008B552B008551
      2400824E2500633C26000D0D7600070B6800070C6900060C6D00060E6C000D12
      7B00412B2800724F4A00734D49006E4743007A5657006C453800643C2400643E
      2700513532004B302F00412A2700090C70000B0C76000A0E7A00080D7400090C
      7200090D73000A0E76000C0F7B005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02005834020000001B0000001600070635000101230000001400141B7600111D
      9900000762005C3F41005D3C310058340E005B3713005C3815005C3710005D37
      10005F391300613B1600623A12005633130042281300442A15005C381A006B40
      13006C4114006F421400724519007345150075461500784716007C4A1B007F4D
      25007F4C180078491800492D1800040445000201400001003D0001003E000101
      43003F281D008E551B00A1601A00A5631A00AA661C00AC691E00AB6A1C00794D
      1C00603F1B004B362C003E46DD000F1DCB001C2AD1003F49EF0000046E000102
      4C00010146000101470001014B000506550002014B0085621F00AC7C1E00AD7C
      2500AC792100AB772000AB752100AB732000AD722400AD6F2300AC6C2100AC6A
      20007F4D23005E3A24006F442100975C22009D6027009C602E00965A2A009157
      24008E5624008B5424008953270084502200824F23007F4C2300653E28000709
      65000609640004096600050A6A000C0C750000066300533D4700714C47006F49
      4300795556006B443400633B2100623D26000C148A000A108100050867000608
      690008096D00080B710005096D0004096900040A6A00090C6E000F0E77000808
      6C005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000001A0000001C00000018000706
      3300010122000000160014165D00121FA60000096C00212BC30059392B005734
      0A005B3714005C3815005C3710005D3710005F391300613B1500623A1100633B
      11004E3013003F271500432A1A005A3613006C4013006E421400724519007344
      140075461400774715007C4A1A007F4D25007F4C1800804D1700492D18004E30
      1B0001013D0001003B0001003E00020141000302460041291B008D551A00A462
      1B00A9651C00AC681E00AB6A1B00AB6C1B007B501A00583E2700363ECC001A2A
      D3001D2ACE00353DE70001045A0002034C000101450001014500000147000505
      51000101480001014700815E1C00AD7B2400AC792000AC762000AC742000AB71
      1F00AE712400AD6E2200AC6B2000AC692000AD672300603B2400523322006B41
      2100945925009B5F2D00965A2800905621008D5521008A53210088532500854E
      2100814D22007F4C2300663F2600422A26000407620005066200070667000A09
      700001025C00373CC000463347006D494400785253006A423000633B2000633D
      2500633F2F0009107C000508630005066500060A6700080D6C00050969000309
      6300040A66000B0D71000F0D760005056500020660005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200020430000204330003042F00070943000305380001033200040741001C28
      B2001C27B8001C24C1000B0D6C004E2F12005A371B005C381B005D3818005E38
      1800603A1A00623C1C00623B1800643C180050311A0003054900070B55000103
      470052321C006D421C0072461F0073461C0075471C0078481D007B4B21007E4E
      29007F4D1D00824F1D0085511D00452C2100472D20000405500004044E000404
      4F000607550006075300633D20009A5D2100A9662200AD692300AD6B2200AD6D
      2200AD6F21008E5F250077563D006651590053425000533F4000080E65000606
      5F0005065600594222004E3A24000809620006075B0006075B0006075900815C
      2800A6742500AD772500AD752600AC732500AE712900AE6F2800AD6C2600AC6A
      2600AC682800623D290052342700070A63004B312A0085543000965B2B009258
      26008E5627008B54280089552A0085512700824F28007F4E28007E4E2A00623C
      2A00080D7000080D7000070B70000B0F7700050A6900151D9A003340E1004D3B
      5300704B4A0067412F00643E2500633F290064413100623E2F0050322900432B
      29000B0D76000A0F7D00060D7600060D72000A0F7B000D1186000E118000070C
      7600080C6F005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200050A5400050A5700040B5200090E
      6100080D5700070D540005094D000A167200191F9A000E127300060A5600070B
      5700513423005D3A23005E3B2100603D2100613C2200633E2400643E2300653F
      2100674022005134240009116700060B5F00050B6000432C2400603D26007449
      250076492500794A25007C4D27007E4F2D00814F27008350260086522600794C
      270052352800070D6B00070C6A00080C6B000A0F6C000A0F6A00090D69008B56
      2900A8672B00AD6B2B00AF6D2C00AF6F2B00AE702B00AE722A00AF762C00B37D
      3500AA7936008C632B00805F3100825E2C0085602B00986F2B00966D2E004F3C
      2D000D0F75000E1176000D1076000F127D00805B2D00A6732E00AE762D00AF74
      2E00AF732F00AF712F00AE6E2F00AD6C2E00AB6A2F00A7663000664130001015
      80000E178500121B910065403300885530008F582F008B582F008A5731008654
      2F0084532F0081502F0080503100794B31005E3D30000E1487000D1485001018
      88000F15850008107F001D239D0046313F006240350068432F0067422F006641
      30006542360064413500623E3000613D30005F3D30005E3C30005C3B30005B3B
      31005A3B3100583931005839310010148D000F1684005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02000000190000001F0000001B00070733000101240000002100000019000709
      42000406490000012A000000220000002400040536004E3015005B3610005D38
      10005F381300613A1500613A1100633A1200643C130052321500060642000000
      2F000000330000003300050541005131150071441500764615007A491A007E4C
      25007E4B19007F4C1800834E170087511A0058361A005232190000003E000201
      410003034500020142006A401A00985C1B00A4631C00A9651D00AC671D00AC69
      1C00AB6B1C00AC6E1E00AC711E00AB711B00AB721B00AC751F00AF7A2B00AB77
      2000AB771E00AB781D00966A1F004230210002024A0002024900010149000706
      590002034D00704B1F00A16A1F00AB6E1E00AD6D2400AD6B2300AC682100AA66
      1F00A8652300A46423005E39200002035700050868000D0F760006066300442B
      2100734621008852220087522600814F20007F4E20007D4B22007C4C25007748
      2200663D2000432A210001025C00060764000104570001035600030154000605
      6200673E2300653D2200643D2200623D2300643F2E00613D2B005E3922005D38
      22005B3823005A37250059362500583626005535230055342300553425000405
      5B0003045E005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000001A0000001E0000001B000707
      34000101220000001D0000001A000709440005074E0000012F00000023000000
      250004053A0004043800442911005B3611005F391400613A1500613A11005D38
      120052321300462B16000606430000002D000000330000003400050440000000
      3600000036005E38160074451C007C4C26007C4B18007F4C1700824E17007647
      1B0056351A0040271A0000003E0001014000030245000201420057351A00693F
      1B007B4A1C009E5F1E00AA661C00AC681C00AB6A1C00AC6C1E00AC6F1F00AB70
      1C00AB711C00AB731E00AE782B00AC752000AB751E00A4711E007B561E000506
      510001014800010147000100450004055A0002024D0002024A0056391E00955F
      1E00AD6B2400AD6A2300AB672000A8652000955A24007F4D2400633C21000102
      5600030764000B0F760006076500020252000303540053332100754825007F4D
      1F007F4D20007D4B22007B4B2500744522005C38220040282100050457000908
      64000704580005045800070459000808650003066200392423004B2E2200492D
      230050342D00603C29005D3822005B3823005B3724005A3826005A3726005835
      25005434220055342300492D250003045C0005055B005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      020000001A0000001C0000001500070734000101220000001E0000001A00070A
      430005074D0000002F0000002300000023000305380003043700000026000000
      2900412814005433160040271200291913002014140002023500060642000000
      2C00000031000000320005044100000037000000350000003600040547004F32
      26005D3918005D3818003F2718003A241B00110D1B0000003E0000003E000101
      3F00020245000101430000003F0000003F00311F1C00311F1D002D1C1B00462C
      1B0051331B0065401D007E501F0081521C00794F1C0078501E00845A2A007B52
      1F0079521D0077511D003D2B1E00060552000101460001014500010042000306
      580001014C0001014700010248000002460052342300885323008B5320005735
      20003F28230005055B0000014F000001510004065F000B0D7300070664000201
      5100030253000303540007086200452A200058362100613B2100503224003823
      2200251722000404570004045400080961000603570003035600040457000507
      630003055F0002045A001F1522001F15230020182E001F162B001D1323002619
      23002D1D25002D1D280040292600422923004228220004066200050867000004
      5A00030457005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200070631000706300006052B000C0C
      4500090836000807320007052F000C104F000A0D590008084100070738000706
      36000A0A4700090A47000707390007073D00090844000A09480006063F000707
      3F0007073E00080845000A0B520007063E0007074300070744000B0951000608
      480007064900070649000A0A54000A0E6E0008074E0007054D0007054D000906
      550007084F0008074E0008074E00090851000908530009074F0007074C000807
      4E000A0955000A0957000A09530009085200090853000808580009085B000706
      530007065300080758000E10770009085C00090857000A0857000A0858000A0A
      5F00080756000807550008075300090B62000909590009095600090956000909
      55000B0C6500090B6300080A6000090A60000B0B69000B0A680009095E000A08
      5E000C0C67000E1078000C0A6E0009085E000A085F000C0A5F000C0D6B000608
      5F0007096100090A66000E106C00080763000A0960000A095F000A095F000E0F
      6B000E0C62000B0C63000C0C63000A0E6D00090C6A00090B68000A0B6800090D
      6A000E1482000F117B000B0C6800090D6B000D0F73000F127B000B0E6F000B0B
      67000A0A68000C0C6D000D0F7200070C6800080B68005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200010120000101220000001F0008083800020225000101230000001E00060A
      480005075000010230000101280000002700040438000404390001002C000101
      2F000303360004053C0000003300010133000100310002023500050646000000
      320001013600010137000606450001023A0001013B0001013C0006074900070B
      67000202440001013D0001013C00040346000202420001014200010141000202
      4400030346000202410001014100010142000303480004044D00010248000102
      4700020347000404490004054C00010245000102450002034E000C0E6E000102
      530001024A0001024B0002034A000407530001024A0001024900010147000506
      590003044D0001024B0002024D0002024B000705570005045400030351000203
      500007055C0007055D000203520002024E00040758000B0E7000060660000102
      4D00020251000505550007085F00030453000404560002035700070862000202
      590004045500040453000504530008085F000605560004055700050557000708
      600004075D000505590006035B0005055C000B0F78000C0C6F00060558000407
      5C00080A6900080B70000306600003055A0004045A0007065F00090966000506
      5C0005055B005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000001C0000001F0000001D000707
      3700010123000000200000001B000609470004074F0000012B00000022000000
      240003043700030437000000290000002C00020233000404390000002F000000
      310000002F00010234000506440000002F000000340000003500040541000001
      3600000037000000380005064500060A67000101410000003B0000003C000303
      4600020241000100400001003F00020142000302460002014100000040000000
      41000103460003044B000203460001024500010245000303470003044A000001
      43000001440002034D000B0D6D00000150000002480000024900010248000406
      520000014A0000014900000048000405590001034B0001014A0002014D000101
      4900060455000403500002024C0002024C00060556000504560000014A000001
      4A00040656000B0D6E0006055E0000014A0001014F000404540007075F000202
      5200040353000102520005065F00020252000202510002025100030350000707
      5D0005035300020353000303540008065D0006055B0005045600050357000404
      59000A0E74000A0B69000404510005075D0008096A0007076700050459000404
      55000304540006055A000808620002045800030458005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      02000000190000001B0000001900070735000101220000001F00000017000609
      430003064F0000012C0000002300000023000304360003043500000026000000
      29000202320004043A0000002F000000300000002E0001023300050643000000
      2D0000003100000033000204420000003600000034000000340003054300050A
      660001013D0000003A0000003D000404460001013E0000013E0001013D000201
      3F00030345000201410000003F00000041000201460003034900000245000001
      4500000145000203490003044A00000144000000440002024B000B0F6C000002
      4C000001440001014700010248000606510002024A0002014900020047000306
      580001014A000001490000014B00000047000505530004034D00010149000001
      4A0005055400050553000000490000014B00050657000C0C6B0006055F000000
      4D0002025100040456000708620000004D0002014F000202520005065F000302
      5100020251000202510000014B0004065B000203520002025100020151000906
      5F0008065C00050456000302540004035700090E74000709690001014F000706
      640008086B000204570004045300040352000002520003035700070761000404
      5800060555005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402000302240003022600020223000A09
      3B0004022D000302290002012100080C4800050953000304360003032C000302
      2C0006063E0005063D0003032F00030332000505390006064000010137000202
      37000202360004043A0007084B000301370003023A0003023B00050746000303
      3D0003033B0003033B0005074900070B6A000405430003024000030243000604
      4C000404460003034600030345000403470005064B0004044700030346000303
      480004044C0005054E00030549000304480004044B0006054E00050652000304
      4E0003044C0004064F000D116F000404540003034C0004034F0004034D000809
      560006054F0006054E0006054C0005085C000405510004054F00040550000405
      4E0007075A0006065500040451000304500008065A0008065B00040451000404
      520007085B000D0E7000080865000404540006055700070659000A0A66000504
      550006055800060557000A086300070556000505550005055500020453000609
      630004065A000505590005045900090A6300090A610007065C0005045B000606
      5C000A0E7500070A6B0005045A0008086B000808690006075D0006065C000505
      58000405580006065C000A09650006065C0008085B005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200020122000201220001011E0009083A00020127000201250001001F00070A
      48000508520002033100020227000100280005053B0005053A0002002C000201
      2F000403360005043B0000013200010133000101320003033800070747000100
      340002013800020138000506460002023A0001013A0001013C0004074B00060B
      66000202430001013B0001013D00040347000303450002024500020144000302
      460003034A000202470001014500010145000202490004034C00020347000202
      45000302470004034C0005044E00020147000201470004044F000D0F70000203
      4F00020149000202490004024B000606560003034D0003034C0003034A000607
      5C000304500003044B0004044C0003044A00070656000504510003034C000303
      4D00070557000705560003034D0003024E00060658000C0D6B0006075C000302
      4B0004035300060559000709630003035200040455000303530009075D000403
      530002035200030352000203500005075D000304520004045200050454000708
      62000507600004045A0004045700060659000A0D760007096B0005055C000607
      630005065F000706620004045F0004045800030454000305590007075F000404
      5600050457005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00005834020058340200583402005834020000001C0000001C00000019000707
      36000101200000001C00000017000609450004074E0000012B00000021000000
      230004053800040437000000260000002900020231000404370000002C000000
      2C0000002B00020233000606420000002D000000300000003100030542000001
      3600000036000000330003054400040964000001410000003500000034000403
      420001024000000041000000400000014300030246000101410000003F000000
      410002014600030248000001410000004000010042000202480003034A000000
      42000000420001034B00090F6C00000249000001430000014300020148000405
      54000101490001014600010143000406590002034D0001024800010147000001
      44000604520004034E0001024700010245000505500004035100000048000001
      4A00050655000B0C6800050558000100470002024F000404540005065E000001
      4A0001024D0001024A000607530001024D0001024B0002024B00010248000406
      560002034B0002024C0001024E0007055D0005065B0003035200030250000405
      5300090D730007096A0004045B0003065D000304560004055A00030455000403
      520001025000020354000505590002024F0003024F005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      020000001C0000001D0000001900070735000101210000001D00000018000609
      450004074E0000012B0000002200000024000305370003043500000026000000
      2900020231000404370000002D0000002E0000002D0002023400060642000000
      2C0000002F00000030000305400000013500000035000000340003054300050A
      6300010140000000380000003A00040344000102400000003F0000003E000000
      4100020346000302430001004000000040000101450003034700030340000201
      4000020142000203490003024B00000042000000430002024C000B0E6F000001
      4B00000143000001430002014700040552000100490001004800010046000306
      5500020248000001460000014700000143000604510005034F00010146000000
      430004034E0004044F000000470000014A00050655000B0C6800050559000000
      470001024D000303510005065C000001480001024B0001024C00060755000102
      4B000202480002024800010248000506560004034C0003024E0002024E000805
      5B0006055A00050353000302510004055500090D740007096A0004045F000305
      5F000304540004065A0004035500050353000303530004045600050559000202
      5000030251005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      000058340200583402005834020058340200583402000101210000011E000807
      3700010223000101200000001D00070A4800050852000101330001012A000100
      270003053800030538000100290001012C000303340005053A00000031000101
      310000003000020236000807440000002E000101320001013300030643000101
      3900010138000101390003054700050A650001013E0001013B0001013C000404
      46000203410001013F0001013E00020141000304480003034600010143000101
      4200020345000304480001014300010141000202430003044A0004054C000102
      45000102450002034E000C0F6F00010350000102440002024500020348000407
      51000102490001014900010148000407590003034B000102490001024B000001
      4800050658000405530001024C0000024B000404540005055200000148000000
      4900040655000B0D680006055A000000470002024E0005045400070860000202
      4D00030350000403500007075A0002034A0002034A0002034A0003034A000607
      5A000404500002034E0002034F00060658000406550004045300030454000405
      5700090E740006096A0004035F0005065F000405540005065B00040457000403
      5300010354000304550007065700030252005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000005834020058340200583402005834
      0200583402005834020006062B000D0C4200090835000807310007062F000C10
      4F00090D580007063F000706350006053300080A4400090A4400070736000707
      3800090840000A09460007073D0007073D0006073D00060843000B0A4E000606
      3C00070740000707410007094C00080643000707430006074500090A5200090E
      6A0007074500070745000707460009094F0008084A000706470006064A000606
      4C0007094F0007084E0006074C0006074C0007084F0008085300060650000707
      4E0009085000080854000808570005064F0005064F00080955000D1174000808
      5A000708520009085300090753000B0B5D000807540008075300080752000A0A
      620008095700090856000808560007085400090A5F000A095B00080754000607
      54000A095D000A095B0006075100070652000A0A5C000E0E6F000B0963000807
      5100090756000C0A5B000D0D66000A0956000A0959000A095A000C0D63000909
      59000908570009085600070856000B0B660009095A000707550007075400090B
      6100090B600009095D0009095D000B0B60000E107B000C0C70000C0964000B0B
      6600090A5E000A0B63000B0A5F000A095B0008095C00090A60000B0B63005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A030000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000583402005834020058340200583402005834020058340200583402005834
      020058340200583402005834020058340200583402005A3502005C3702005E39
      0200613B0200643D0200674002006A4203006D45030071480300754B0300794E
      03007D52030081550300855903008A5C04008E60040093640400986704009C6B
      0400A16F0400A6730400AB770400AF7B0500B47E0500B9820500BD860500C28A
      0500C78D0500CB910500D0950600D4980600D89B0600DC9F0600E0A20600E4A5
      0600E7A80600EAAA0600EEAD0600F0AF0700F3B10700F6B30700F8B50700FAB7
      0700FBB80700FDB90700FEBA0700FFBB0700FFBB0700FFBB0700FFBB0700FEBA
      0700FDBA0700FCB90700FAB70700F9B60700F7B40700F4B20700F2B00700EFAE
      0700ECAC0700E9A90600E5A60600E2A40600DEA10600DA9D0600D69A0600D297
      0600CE940600CA900600C58D0500C1890500BC850500B8820500B37E0500AE7A
      0500AA760500A5730500A06F04009C6B040097680400936404008E6104008A5D
      0400865A0400825604007E5303007A500300764D0300734A03006F4803006C45
      03006943030066400300643E0300623C0300603B03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000058340200583402005834
      0200583402005834020058340200583402005834020058340200583402005834
      0200583402005A3502005C3702005E390200613B0200643D0200674002006A42
      03006D45030071480300754B0300794E03007D52030081550300855903008A5C
      04008E60040093640400986704009C6B0400A16F0400A6730400AB770400AF7B
      0500B47E0500B9820500BD860500C28A0500C78D0500CB910500D0950600D498
      0600D89B0600DC9F0600E0A20600E4A50600E7A80600EAAA0600EEAD0600F0AF
      0700F3B10700F6B30700F8B50700FAB70700FBB80700FDB90700FEBA0700FFBB
      0700FFBB0700FFBB0700FFBB0700FEBA0700FDBA0700FCB90700FAB70700F9B6
      0700F7B40700F4B20700F2B00700EFAE0700ECAC0700E9A90600E5A60600E2A4
      0600DEA10600DA9D0600D69A0600D2970600CE940600CA900600C58D0500C189
      0500BC850500B8820500B37E0500AE7A0500AA760500A5730500A06F04009C6B
      040097680400936404008E6104008A5D0400865A0400825604007E5303007A50
      0300764D0300734A03006F4803006C4503006943030066400300643E0300623C
      0300603B03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000058340200583402005834020058340200583402005834
      020058340200583402005834020058340200583402005A3502005C3702005E39
      0200613B0200643D0200674002006A4203006D45030071480300754B0300794E
      03007D52030081550300855903008A5C04008E60040093640400986704009C6B
      0400A16F0400A6730400AB770400AF7B0500B47E0500B9820500BD860500C28A
      0500C78D0500CB910500D0950600D4980600D89B0600DC9F0600E0A20600E4A5
      0600E7A80600EAAA0600EEAD0600F0AF0700F3B10700F6B30700F8B50700FAB7
      0700FBB80700FDB90700FEBA0700FFBB0700FFBB0700FFBB0700FFBB0700FEBA
      0700FDBA0700FCB90700FAB70700F9B60700F7B40700F4B20700F2B00700EFAE
      0700ECAC0700E9A90600E5A60600E2A40600DEA10600DA9D0600D69A0600D297
      0600CE940600CA900600C58D0500C1890500BC850500B8820500B37E0500AE7A
      0500AA760500A5730500A06F04009C6B040097680400936404008E6104008A5D
      0400865A0400825604007E5303007A500300764D0300734A03006F4803006C45
      03006943030066400300643E0300623C0300603B03005E3A03005E3A03005E3A
      03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000005834
      0200583402005834020058340200583402005834020058340200583402005834
      0200583402005A3502005C3702005E390200613B0200643D0200674002006A42
      03006D45030071480300754B0300794E03007D52030081550300855903008A5C
      04008E60040093640400986704009C6B0400A16F0400A6730400AB770400AF7B
      0500B47E0500B9820500BD860500C28A0500C78D0500CB910500D0950600D498
      0600D89B0600DC9F0600E0A20600E4A50600E7A80600EAAA0600EEAD0600F0AF
      0700F3B10700F6B30700F8B50700FAB70700FBB80700FDB90700FEBA0700FFBB
      0700FFBB0700FFBB0700FFBB0700FEBA0700FDBA0700FCB90700FAB70700F9B6
      0700F7B40700F4B20700F2B00700EFAE0700ECAC0700E9A90600E5A60600E2A4
      0600DEA10600DA9D0600D69A0600D2970600CE940600CA900600C58D0500C189
      0500BC850500B8820500B37E0500AE7A0500AA760500A5730500A06F04009C6B
      040097680400936404008E6104008A5D0400865A0400825604007E5303007A50
      0300764D0300734A03006F4803006C4503006943030066400300643E0300623C
      0300603B03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A03005E3A
      03005E3A03005E3A030000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000424D3E000000000000003E00000028000000E40100003100000001000100
      00000000400C00000000000000000000000000000000000000000000FFFFFF00
      E000000000000000000000000000038000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      C000000000000000000000000000018000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      8000000000000000000000000000008000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      8000000000000000000000000000008000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      C000000000000000000000000000018000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      E000000000000000000000000000038000000000000000000000000000000000
      0000000000000000000000000000000000000000000000000000000000000000
      00000000000000000000000000000000000000000000}
  end
  object NetHTTPClient1: TNetHTTPClient
    Asynchronous = True
    ConnectionTimeout = 10000
    ResponseTimeout = 60000
    AllowCookies = True
    HandleRedirects = True
    UserAgent = 'Embarcadero URI Client/1.0'
    OnNeedClientCertificate = NetHTTPClient1NeedClientCertificate
    OnValidateServerCertificate = NetHTTPClient1ValidateServerCertificate
    OnAuthEvent = NetHTTPClient1AuthEvent
    OnRequestCompleted = NetHTTPClient1RequestCompleted
    OnRequestError = NetHTTPClient1RequestError
    Left = 524
    Top = 372
  end
  object NetHTTPRequest2: TNetHTTPRequest
    Asynchronous = False
    ConnectionTimeout = 10000
    ResponseTimeout = 60000
    MethodString = 'GET'
    Client = NetHTTPClient1
    OnNeedClientCertificate = NetHTTPRequest2NeedClientCertificate
    OnRequestCompleted = NetHTTPRequest2RequestCompleted
    OnRequestError = NetHTTPRequest2RequestError
    OnReceiveData = NetHTTPRequest2ReceiveData
    Left = 538
    Top = 502
  end
  object UpdateCheckTimer: TTimer
    Enabled = False
    Interval = 500
    OnTimer = UpdateCheckTimeout
    Left = 622
    Top = 266
  end
  object SnapShotTimer: TTimer
    Enabled = False
    Interval = 5000
    OnTimer = SnapShotTimerTimeout
    Left = 628
    Top = 332
  end
  object NetHTTPRequest1: TNetHTTPRequest
    Asynchronous = False
    ConnectionTimeout = 10000
    ResponseTimeout = 60000
    MethodString = 'GET'
    Client = NetHTTPClient1
    Left = 552
    Top = 560
  end
end
