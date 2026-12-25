object EMEditorForm: TEMEditorForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSizeToolWin
  Caption = 'EM Editor'
  ClientHeight = 667
  ClientWidth = 944
  Color = clBtnFace
  Constraints.MinHeight = 726
  Constraints.MinWidth = 960
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  Menu = MainMenu1
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnClose = FormClose
  OnDestroy = FormDestroy
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel2: TPanel
    Left = 0
    Top = 0
    Width = 536
    Height = 667
    Align = alClient
    BevelOuter = bvNone
    TabOrder = 0
    object Splitter1: TSplitter
      Left = 265
      Top = 0
      Width = 4
      Height = 667
      Align = alRight
      ExplicitLeft = 292
      ExplicitTop = 10
      ExplicitHeight = 675
    end
    object Panel3: TPanel
      Left = 0
      Top = 0
      Width = 265
      Height = 667
      Align = alClient
      BevelOuter = bvNone
      TabOrder = 0
      DesignSize = (
        265
        667)
      object Label1: TLabel
        Left = 12
        Top = 6
        Width = 67
        Height = 13
        Caption = 'Components :'
      end
      object TreeView1: TTreeView
        Left = 6
        Top = 29
        Width = 257
        Height = 603
        Anchors = [akLeft, akTop, akRight, akBottom]
        HideSelection = False
        Indent = 19
        PopupMenu = TreeViewMenu
        TabOrder = 0
        OnChange = TreeView1Change
        OnDblClick = TreeView1DblClick
        OnEdited = TreeView1Edited
        OnEditing = TreeView1Editing
        OnMouseDown = TreeView1MouseDown
      end
    end
    object Panel4: TPanel
      Left = 269
      Top = 0
      Width = 267
      Height = 667
      Align = alRight
      BevelOuter = bvNone
      TabOrder = 1
      DesignSize = (
        267
        667)
      object Label2: TLabel
        Left = 4
        Top = 6
        Width = 52
        Height = 13
        Caption = 'Terminals :'
      end
      object Connect: TSpeedButton
        Tag = 1
        Left = 102
        Top = 638
        Width = 55
        Height = 21
        Anchors = [akBottom]
        Caption = 'Connect'
        Enabled = False
        OnClick = ConnectClick
        ExplicitLeft = 93
        ExplicitTop = 657
      end
      object ListBox1: TListBox
        Left = 2
        Top = 29
        Width = 259
        Height = 603
        Anchors = [akLeft, akTop, akRight, akBottom]
        ItemHeight = 13
        PopupMenu = ListBoxMenu
        ScrollWidth = 1
        Sorted = True
        TabOrder = 0
        OnClick = ListBox1Click
        OnDblClick = ListBox1DblClick
      end
    end
  end
  object Panel1: TPanel
    Left = 536
    Top = 0
    Width = 408
    Height = 667
    Align = alRight
    BevelOuter = bvNone
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 1
    DesignSize = (
      408
      667)
    object CamProfileClear: TSpeedButton
      Left = 78
      Top = 359
      Width = 55
      Height = 21
      Caption = 'Clear'
      Enabled = False
      OnClick = CamProfileClearClick
    end
    object CamProfileAdd: TSpeedButton
      Tag = 1
      Left = 12
      Top = 359
      Width = 55
      Height = 21
      Caption = 'Modify'
      Enabled = False
      OnClick = CamProfileClick
    end
    object CamDetails: TLabel
      Left = 13
      Top = 279
      Width = 56
      Height = 13
      Caption = 'Cam Details'
    end
    object SetColour: TSpeedButton
      Tag = 1
      Left = 73
      Top = 623
      Width = 55
      Height = 21
      Anchors = [akLeft, akBottom]
      Caption = 'Set Colour'
      Enabled = False
      OnClick = SetColourClick
      ExplicitTop = 642
    end
    object CamProfileInvert: TSpeedButton
      Left = 144
      Top = 359
      Width = 55
      Height = 21
      Caption = 'Invert'
      Enabled = False
      OnClick = CamProfileInvertClick
    end
    object Label16: TLabel
      Left = 217
      Top = 616
      Width = 93
      Height = 13
      Anchors = [akRight, akBottom]
      Caption = 'Total Connections :'
      ExplicitTop = 660
    end
    object SoundPlayOff: TSpeedButton
      Left = 271
      Top = 216
      Width = 27
      Height = 21
      Enabled = False
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000130B0000130B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00000000000000
        0000000000000000000000000000000000000000000000000000000000000000
        00000000000000000000000AA000000000000002200000000000000AAAA00000
        00000002222000000000000AAAAAAA0000000002222222000000000AAAAAAAAA
        00000002222222220000000AAAAAAAAAA0000002222222222000000AAAAAAAAA
        A0000002222222222000000AAAAAAAAA00000002222222220000000AAAAAAA00
        00000002222222000000000AAAA0000000000002222000000000000AA0000000
        0000000220000000000000000000000000000000000000000000000000000000
        0000000000000000000000000000000000000000000000000000}
      NumGlyphs = 2
      OnClick = SoundPlayClick
    end
    object SoundStopOff: TSpeedButton
      Left = 304
      Top = 216
      Width = 27
      Height = 21
      Enabled = False
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000130B0000130B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00000000000000
        0000000000000000000000000000000000000000000000000000000000000000
        0000000000000000000000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000000000000000000000000000000000000000000000
        0000000000000000000000000000000000000000000000000000}
      NumGlyphs = 2
      OnClick = SoundStopClick
    end
    object SoundStopOn: TSpeedButton
      Tag = 1
      Left = 304
      Top = 162
      Width = 27
      Height = 21
      Enabled = False
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000130B0000130B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00000000000000
        0000000000000000000000000000000000000000000000000000000000000000
        0000000000000000000000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000099999999990000001111111111000000999999999
        9000000111111111100000000000000000000000000000000000000000000000
        0000000000000000000000000000000000000000000000000000}
      NumGlyphs = 2
      OnClick = SoundStopClick
    end
    object SoundPlayOn: TSpeedButton
      Tag = 1
      Left = 271
      Top = 162
      Width = 27
      Height = 21
      Enabled = False
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000130B0000130B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00000000000000
        0000000000000000000000000000000000000000000000000000000000000000
        00000000000000000000000AA000000000000002200000000000000AAAA00000
        00000002222000000000000AAAAAAA0000000002222222000000000AAAAAAAAA
        00000002222222220000000AAAAAAAAAA0000002222222222000000AAAAAAAAA
        A0000002222222222000000AAAAAAAAA00000002222222220000000AAAAAAA00
        00000002222222000000000AAAA0000000000002222000000000000AA0000000
        0000000220000000000000000000000000000000000000000000000000000000
        0000000000000000000000000000000000000000000000000000}
      NumGlyphs = 2
      OnClick = SoundPlayClick
    end
    object DirectionLabel: TLabel
      Left = 73
      Top = 165
      Width = 13
      Height = 13
      Caption = 'Dir'
      Enabled = False
    end
    object SoundOnLabel: TLabel
      Left = 208
      Top = 163
      Width = 47
      Height = 13
      Caption = 'On Sound'
      Enabled = False
    end
    object SoundOffLabel: TLabel
      Left = 208
      Top = 219
      Width = 49
      Height = 13
      Caption = 'Off Sound'
      Enabled = False
    end
    object Label17: TLabel
      Left = 11
      Top = 6
      Width = 56
      Height = 13
      Caption = 'Properties :'
    end
    object PropertiesLabel: TLabel
      Left = 80
      Top = 6
      Width = 296
      Height = 13
      AutoSize = False
    end
    object MainLabel: TLabel
      Left = 41
      Top = 570
      Width = 22
      Height = 13
      Anchors = [akLeft, akBottom]
      Caption = 'Main'
      Enabled = False
      ExplicitTop = 589
    end
    object StripeLabel: TLabel
      Left = 128
      Top = 570
      Width = 28
      Height = 13
      Anchors = [akLeft, akBottom]
      Caption = 'Stripe'
      Enabled = False
      ExplicitTop = 589
    end
    object CamProfileApply: TSpeedButton
      Tag = 1
      Left = 13
      Top = 514
      Width = 55
      Height = 21
      Caption = 'Create'
      Enabled = False
      OnClick = CamProfileApplyClick
    end
    object Label18: TLabel
      Left = 13
      Top = 242
      Width = 61
      Height = 13
      Caption = 'Cam Profile :'
    end
    object Label19: TLabel
      Left = 69
      Top = 552
      Width = 56
      Height = 13
      Anchors = [akLeft, akBottom]
      Caption = 'Wire Colour'
      ExplicitTop = 560
    end
    object Label20: TLabel
      Left = 13
      Top = 317
      Width = 57
      Height = 13
      Caption = 'Cam Entry :'
    end
    object CamDetails2: TLabel
      Left = 13
      Top = 295
      Width = 62
      Height = 13
      Caption = 'Cam Details2'
    end
    object Label21: TLabel
      Left = 108
      Top = 240
      Width = 14
      Height = 13
      Caption = 'On'
    end
    object Label22: TLabel
      Left = 148
      Top = 240
      Width = 16
      Height = 13
      Caption = 'Off'
    end
    object Label23: TLabel
      Left = 13
      Top = 386
      Width = 67
      Height = 13
      Caption = 'Cam Pattern :'
    end
    object Label3: TLabel
      Left = 212
      Top = 592
      Width = 98
      Height = 13
      Anchors = [akRight, akBottom]
      Caption = 'Connection Groups :'
      ExplicitTop = 636
    end
    object RangeType: TLabel
      Left = 178
      Top = 73
      Width = 93
      Height = 13
      AutoSize = False
      Caption = 'Break Before Make'
      Visible = False
    end
    object StudSpacing: TLabel
      Left = 178
      Top = 45
      Width = 93
      Height = 13
      AutoSize = False
      Caption = 'Degree Spacing'
      Visible = False
    end
    object Cam: TImage32
      Left = 12
      Top = 259
      Width = 360
      Height = 16
      BitmapAlign = baTopLeft
      CheckerBoard = False
      CheckerSize = 10
      CheckerColourOn = clSilver
      CheckerColourOff = clWhite
      Color = clWhite
      ParentColor = False
      Scale = 1.000000000000000000
      ScaleMode = smNormal
      TabOrder = 0
    end
    object CamProfile: TEdit
      Left = 12
      Top = 336
      Width = 373
      Height = 21
      Enabled = False
      TabOrder = 1
    end
    object Volts: TLabeledEdit
      Left = 12
      Top = 28
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 23
      EditLabel.Height = 13
      EditLabel.Caption = 'Volts'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 2
      OnChange = VoltsChange
    end
    object Resistance: TLabeledEdit
      Left = 12
      Top = 55
      Width = 39
      Height = 21
      EditLabel.Width = 27
      EditLabel.Height = 13
      EditLabel.Caption = 'Ohms'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      TabOrder = 3
      OnChange = ResistanceChange
    end
    object RevsPerMin: TLabeledEdit
      Left = 12
      Top = 135
      Width = 39
      Height = 21
      EditLabel.Width = 33
      EditLabel.Height = 13
      EditLabel.Caption = 'R.P.M.'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      TabOrder = 4
      OnChange = RevsPerMinChange
    end
    object ReelStops: TLabeledEdit
      Left = 12
      Top = 215
      Width = 39
      Height = 21
      EditLabel.Width = 27
      EditLabel.Height = 13
      EditLabel.Caption = 'Stops'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      TabOrder = 5
      OnChange = ReelStopsChange
    end
    object Current: TLabeledEdit
      Left = 12
      Top = 108
      Width = 39
      Height = 21
      EditLabel.Width = 26
      EditLabel.Height = 13
      EditLabel.Caption = 'Amps'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      TabOrder = 6
      OnChange = CurrentChange
    end
    object ColourMain: TComboBox
      Left = 18
      Top = 589
      Width = 67
      Height = 21
      Style = csDropDownList
      Anchors = [akLeft, akBottom]
      Enabled = False
      TabOrder = 7
    end
    object ColourStripe: TComboBox
      Left = 107
      Top = 589
      Width = 67
      Height = 21
      Style = csDropDownList
      Anchors = [akLeft, akBottom]
      Enabled = False
      TabOrder = 8
    end
    object Studs: TLabeledEdit
      Left = 128
      Top = 28
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 27
      EditLabel.Height = 13
      EditLabel.Caption = 'Studs'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 9
      OnChange = StudsChange
    end
    object Range: TLabeledEdit
      Left = 128
      Top = 55
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 95
      EditLabel.Height = 13
      EditLabel.Caption = 'Stud Size (Degrees)'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 10
      OnChange = RangeChange
    end
    object Inverted: TCheckBox
      Left = 155
      Top = 98
      Width = 77
      Height = 21
      Caption = '  Inverted'
      Enabled = False
      TabOrder = 11
      OnClick = InvertedClick
    end
    object AllConnections: TEdit
      Left = 312
      Top = 613
      Width = 43
      Height = 21
      Anchors = [akRight, akBottom]
      ReadOnly = True
      TabOrder = 12
    end
    object SoundFileOff: TComboBox
      Left = 128
      Top = 189
      Width = 221
      Height = 21
      AutoCloseUp = True
      Style = csDropDownList
      DoubleBuffered = False
      Enabled = False
      ParentDoubleBuffered = False
      TabOrder = 13
      OnSelect = SoundFileSelect
      Items.Strings = (
        '')
    end
    object SoundFileOn: TComboBox
      Tag = 1
      Left = 128
      Top = 135
      Width = 221
      Height = 21
      AutoCloseUp = True
      Style = csDropDownList
      DoubleBuffered = False
      Enabled = False
      ParentDoubleBuffered = False
      TabOrder = 14
      OnSelect = SoundFileSelect
      Items.Strings = (
        '')
    end
    object Direction: TComboBox
      Left = 12
      Top = 162
      Width = 51
      Height = 21
      Style = csDropDownList
      DoubleBuffered = False
      Enabled = False
      ParentDoubleBuffered = False
      TabOrder = 15
      OnSelect = DirectionSelect
      Items.Strings = (
        'CW'
        'CCW')
    end
    object CamSpacing: TLabeledEdit
      Left = 14
      Top = 433
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 37
      EditLabel.Height = 13
      EditLabel.Caption = 'Spacing'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 16
    end
    object CamWidth: TLabeledEdit
      Left = 14
      Top = 460
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 28
      EditLabel.Height = 13
      EditLabel.Caption = 'Width'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 17
    end
    object CamRepeatCount: TLabeledEdit
      Left = 14
      Top = 487
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 67
      EditLabel.Height = 13
      EditLabel.Caption = 'Repeat Count'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 18
    end
    object CamStart: TLabeledEdit
      Left = 14
      Top = 406
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 24
      EditLabel.Height = 13
      EditLabel.Caption = 'Start'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 19
    end
    object InitialAngle: TLabeledEdit
      Left = 12
      Top = 189
      Width = 39
      Height = 21
      EditLabel.Width = 46
      EditLabel.Height = 13
      EditLabel.Caption = 'Initial Pos'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      TabOrder = 20
      OnChange = InitialAngleChange
    end
    object StepperPositions: TLabeledEdit
      Left = 290
      Top = 28
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 42
      EditLabel.Height = 13
      EditLabel.Caption = 'Positions'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 21
      OnChange = StepperPositionsChange
    end
    object StepperLimit: TCheckBox
      Left = 291
      Top = 55
      Width = 77
      Height = 21
      Caption = '  End Stop'
      Enabled = False
      TabOrder = 22
      OnClick = StepperLimitClick
    end
    object Capacitance: TLabeledEdit
      Left = 12
      Top = 81
      Width = 39
      Height = 21
      DoubleBuffered = False
      EditLabel.Width = 39
      EditLabel.Height = 13
      EditLabel.Caption = 'uFarads'
      Enabled = False
      LabelPosition = lpRight
      LabelSpacing = 10
      ParentDoubleBuffered = False
      TabOrder = 23
      OnChange = CapacitanceChange
    end
    object Panel5: TPanel
      Left = 88
      Top = 238
      Width = 17
      Height = 17
      Color = clLime
      ParentBackground = False
      TabOrder = 24
    end
    object Panel6: TPanel
      Left = 128
      Top = 238
      Width = 17
      Height = 17
      Color = clRed
      ParentBackground = False
      TabOrder = 25
    end
    object ConnectionGroups: TEdit
      Left = 312
      Top = 589
      Width = 43
      Height = 21
      Anchors = [akRight, akBottom]
      ReadOnly = True
      TabOrder = 26
    end
  end
  object MainMenu1: TMainMenu
    Left = 390
    Top = 52
    object File1: TMenuItem
      Caption = 'File'
      object Load1: TMenuItem
        Caption = 'Load New'
        OnClick = Load1Click
      end
      object CopyCurrentGame1: TMenuItem
        Caption = 'Copy Current Game'
        OnClick = CopyCurrentGame1Click
      end
      object AttachToCurrentGame: TMenuItem
        Caption = 'Attach To Current Game'
        OnClick = AttachToCurrentGameClick
      end
      object Save1: TMenuItem
        Caption = 'Save'
        OnClick = Save1Click
      end
      object SaveAs1: TMenuItem
        Caption = 'Save As'
        OnClick = SaveAsClick
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object Exit: TMenuItem
        Caption = 'Exit'
        OnClick = ExitClick
      end
    end
    object View1: TMenuItem
      Caption = 'View'
      object ExpandAll1: TMenuItem
        Caption = 'Expand All'
        OnClick = ExpandAll1Click
      end
      object CollapseAll1: TMenuItem
        Caption = 'Collapse All'
        OnClick = CollapseAll1Click
      end
    end
    object Layout1: TMenuItem
      Caption = 'Layout'
      object Check1: TMenuItem
        Caption = 'Check for Errors'
        OnClick = Check1Click
      end
      object Clear1: TMenuItem
        Caption = 'Clear'
        OnClick = Clear1Click
      end
    end
    object Debug1: TMenuItem
      Caption = 'Debug'
      object FixReels1: TMenuItem
        Caption = 'Lock Reels'
        OnClick = FixReels1Click
      end
    end
    object Simulator1: TMenuItem
      Caption = 'Simulator'
      OnClick = Simulator1Click
    end
    object Options1: TMenuItem
      Caption = 'Options'
      object DoubleClicktoConnect: TMenuItem
        Caption = 'Double Click to Connect'
        OnClick = DoubleClicktoConnectClick
      end
    end
  end
  object TreeViewMenu: TPopupMenu
    AutoPopup = False
    OnPopup = TreeViewMenuPopup
    Left = 338
    Top = 106
    object FindNode: TMenuItem
      Caption = 'Find Node'
      OnClick = FindNodeClick
    end
    object FindTerminal: TMenuItem
      Caption = 'Find Terminal'
      OnClick = FindTerminalClick
    end
    object Add: TMenuItem
      Caption = 'Add'
      OnClick = AddClick
    end
    object AddMotor: TMenuItem
      Caption = 'Add Motor'
      OnClick = AddMotorClick
    end
    object AddReelMotor: TMenuItem
      Caption = 'Add Reel Motor'
      OnClick = AddReelMotorClick
    end
    object AddContact: TMenuItem
      Caption = 'Add Contact'
      OnClick = AddContactClick
    end
    object AddCam: TMenuItem
      Caption = 'Add Cam'
      OnClick = AddCamClick
    end
    object AddReel: TMenuItem
      Caption = 'Add Reel'
      OnClick = AddReelClick
    end
    object AddWiper: TMenuItem
      Caption = 'Add Wiper'
      OnClick = AddWiperClick
    end
    object AddReelWiper: TMenuItem
      Caption = 'Add Reel Wiper'
      OnClick = AddReelWiperClick
    end
    object AddCapacitor: TMenuItem
      Caption = 'Add Capacitor'
      OnClick = AddDiscreteClick
    end
    object AddResistor: TMenuItem
      Tag = 1
      Caption = 'Add Resistor'
      OnClick = AddDiscreteClick
    end
    object AddDiode: TMenuItem
      Tag = 2
      Caption = 'Add Diode'
      OnClick = AddDiscreteClick
    end
    object Disconnect: TMenuItem
      Caption = 'Disconnect'
      OnClick = DisconnectClick
    end
    object Delete: TMenuItem
      Caption = 'Delete'
      OnClick = DeleteClick
    end
    object SaveNode: TMenuItem
      Caption = 'Save Component'
      OnClick = SaveNodeClick
    end
    object Expand: TMenuItem
      Caption = 'Expand'
      OnClick = ExpandClick
    end
    object Collapse: TMenuItem
      Caption = 'Collapse'
      OnClick = CollapseClick
    end
  end
  object ListBoxMenu: TPopupMenu
    Left = 340
    Top = 50
    object Find1: TMenuItem
      Caption = 'Find Node'
      OnClick = Find1Click
    end
    object FindRefs1: TMenuItem
      Caption = 'Find Refs'
      OnClick = FindRefs1Click
    end
  end
end
