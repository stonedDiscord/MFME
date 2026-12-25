object DiscReelEditorForm: TDiscReelEditorForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Disc Reel Editor'
  ClientHeight = 376
  ClientWidth = 579
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnDestroy = FormDestroy
  OnShow = FormShow
  DesignSize = (
    579
    376)
  PixelsPerInch = 96
  TextHeight = 13
  object ApplyDisc: TSpeedButton
    Left = 235
    Top = 341
    Width = 76
    Height = 27
    Anchors = [akLeft, akBottom]
    Caption = 'Apply Disc'
    OnClick = ApplyDiscClick
  end
  object SelectButton: TSpeedButton
    Left = 8
    Top = 97
    Width = 71
    Height = 27
    Caption = 'Select'
    OnClick = SelectButtonClick
  end
  object RotateC: TSpeedButton
    Tag = 1
    Left = 8
    Top = 126
    Width = 71
    Height = 27
    Caption = 'Rotate C'
    OnClick = RotateCClick
  end
  object RotateCCW: TSpeedButton
    Tag = -1
    Left = 8
    Top = 155
    Width = 71
    Height = 27
    Caption = 'Rotate CCW'
    OnClick = RotateCCWClick
  end
  object SpeedButton1: TSpeedButton
    Tag = 1
    Left = 92
    Top = 126
    Width = 71
    Height = 27
    Caption = 'Rotate C'
    OnClick = SpeedButton1Click
  end
  object SpeedButton2: TSpeedButton
    Tag = -1
    Left = 92
    Top = 155
    Width = 71
    Height = 27
    Caption = 'Rotate CCW'
    OnClick = SpeedButton2Click
  end
  object LoadReelBand: TSpeedButton
    Left = 249
    Top = 230
    Width = 71
    Height = 27
    Caption = 'Load Band'
    OnClick = LoadReelBandClick
  end
  object DrawBand: TSpeedButton
    Left = 249
    Top = 263
    Width = 71
    Height = 27
    Caption = 'Draw Band'
    OnClick = DrawBandClick
  end
  object Label30: TLabel
    Left = 143
    Top = 46
    Width = 62
    Height = 13
    Caption = 'Outer Colour'
  end
  object DrawCircle: TSpeedButton
    Left = 112
    Top = 94
    Width = 47
    Height = 22
    Caption = 'Circle'
    OnClick = DrawCircleClick
  end
  object Label1: TLabel
    Left = 143
    Top = 70
    Width = 60
    Height = 13
    Caption = 'Inner Colour'
  end
  object ApplyOverlay: TSpeedButton
    Left = 315
    Top = 341
    Width = 76
    Height = 27
    Anchors = [akLeft, akBottom]
    Caption = 'Apply Overlay'
    OnClick = ApplyOverlayClick
  end
  object Label2: TLabel
    Left = 325
    Top = 134
    Width = 52
    Height = 13
    Caption = 'Disc Image'
  end
  object Label3: TLabel
    Left = 449
    Top = 134
    Width = 71
    Height = 13
    Caption = 'Overlay Image'
  end
  object Label4: TLabel
    Left = 482
    Top = 297
    Width = 72
    Height = 13
    Caption = 'Overlay Colour'
  end
  object Image: TImage32
    Left = 288
    Top = 8
    Width = 125
    Height = 125
    Bitmap.DrawMode = dmBlend
    BitmapAlign = baTopLeft
    CheckerBoard = True
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 0
  end
  object Stops: TLabeledEdit
    Left = 8
    Top = 16
    Width = 25
    Height = 21
    EditLabel.Width = 27
    EditLabel.Height = 13
    EditLabel.Caption = 'Stops'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 1
    Text = '16'
    OnChange = StopsChange
  end
  object LampOffset: TLabeledEdit
    Left = 8
    Top = 43
    Width = 25
    Height = 21
    EditLabel.Width = 59
    EditLabel.Height = 13
    EditLabel.Caption = 'Lamp Offset'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 2
    Text = '0'
  end
  object LampNumber: TLabeledEdit
    Left = 8
    Top = 70
    Width = 25
    Height = 21
    EditLabel.Width = 65
    EditLabel.Height = 13
    EditLabel.Caption = 'Lamp Number'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 3
    Text = '1'
  end
  object ReelBand: TImage32
    Left = 210
    Top = 6
    Width = 33
    Height = 285
    BitmapAlign = baTopLeft
    CheckerBoard = True
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smStretch
    TabOrder = 4
  end
  object DrawWidth: TLabeledEdit
    Left = 8
    Top = 238
    Width = 25
    Height = 21
    EditLabel.Width = 28
    EditLabel.Height = 13
    EditLabel.Caption = 'Width'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 5
    Text = '0'
    OnChange = DrawChange
  end
  object DrawHeight: TLabeledEdit
    Left = 8
    Top = 213
    Width = 25
    Height = 21
    EditLabel.Width = 31
    EditLabel.Height = 13
    EditLabel.Caption = 'Height'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 6
    Text = '0'
    OnChange = HeightChange
  end
  object DrawOffset: TLabeledEdit
    Left = 8
    Top = 188
    Width = 25
    Height = 21
    EditLabel.Width = 58
    EditLabel.Height = 13
    EditLabel.Caption = 'Edge Offset'
    EditLabel.Transparent = True
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 7
    Text = '0'
    OnChange = DrawChange
  end
  object Radius: TLabeledEdit
    Left = 112
    Top = 16
    Width = 25
    Height = 21
    EditLabel.Width = 32
    EditLabel.Height = 13
    EditLabel.Caption = 'Radius'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 3
    TabOrder = 8
    Text = '1'
  end
  object OuterColour: TPanel
    Left = 116
    Top = 43
    Width = 21
    Height = 21
    Color = clFuchsia
    ParentBackground = False
    PopupMenu = ColourMenu
    TabOrder = 9
    OnMouseDown = ColourMouseDown
  end
  object InnerColour: TPanel
    Tag = 1
    Left = 116
    Top = 67
    Width = 21
    Height = 21
    Color = clWhite
    ParentBackground = False
    PopupMenu = ColourMenu
    TabOrder = 10
    OnMouseDown = ColourMouseDown
  end
  object UpDown1: TUpDown
    Left = 33
    Top = 188
    Width = 16
    Height = 21
    Associate = DrawOffset
    Min = -100
    TabOrder = 11
  end
  object UpDown2: TUpDown
    Left = 33
    Top = 213
    Width = 16
    Height = 21
    Associate = DrawHeight
    TabOrder = 12
  end
  object UpDown3: TUpDown
    Left = 33
    Top = 238
    Width = 16
    Height = 21
    Associate = DrawWidth
    TabOrder = 13
  end
  object BandStartPosition: TLabeledEdit
    Left = 8
    Top = 288
    Width = 25
    Height = 21
    EditLabel.Width = 91
    EditLabel.Height = 13
    EditLabel.Caption = 'Band Start Position'
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 14
    Text = '1'
    OnChange = DrawChange
  end
  object UpDown4: TUpDown
    Left = 33
    Top = 288
    Width = 16
    Height = 21
    Associate = BandStartPosition
    Min = 1
    Position = 1
    TabOrder = 15
  end
  object Direction: TCheckBox
    Left = 8
    Top = 338
    Width = 95
    Height = 13
    Caption = '           Clockwise'
    Checked = True
    State = cbChecked
    TabOrder = 16
    OnClick = DirectionClick
  end
  object FromTop: TCheckBox
    Left = 8
    Top = 319
    Width = 115
    Height = 13
    Caption = '           Start At Top'
    TabOrder = 17
    OnClick = DirectionClick
  end
  object OverlayImage: TImage32
    Left = 424
    Top = 8
    Width = 125
    Height = 125
    Bitmap.DrawMode = dmBlend
    BitmapAlign = baTopLeft
    CheckerBoard = True
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 18
  end
  object OverlayOuter: TLabeledEdit
    Left = 433
    Top = 170
    Width = 25
    Height = 21
    EditLabel.Width = 63
    EditLabel.Height = 13
    EditLabel.Caption = 'Outer Radius'
    EditLabel.Transparent = True
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 19
    Text = '0'
    OnChange = RadiusClick
  end
  object OverlayInner: TLabeledEdit
    Left = 433
    Top = 197
    Width = 25
    Height = 21
    EditLabel.Width = 61
    EditLabel.Height = 13
    EditLabel.Caption = 'Inner Radius'
    EditLabel.Transparent = True
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 20
    Text = '0'
    OnChange = RadiusClick
  end
  object UpDown5: TUpDown
    Left = 458
    Top = 170
    Width = 16
    Height = 21
    Associate = OverlayOuter
    Max = 300
    TabOrder = 21
  end
  object UpDown6: TUpDown
    Left = 458
    Top = 197
    Width = 16
    Height = 21
    Associate = OverlayInner
    Max = 300
    TabOrder = 22
  end
  object PieWidth: TLabeledEdit
    Left = 433
    Top = 224
    Width = 25
    Height = 21
    EditLabel.Width = 36
    EditLabel.Height = 13
    EditLabel.Caption = 'Pie Size'
    EditLabel.Transparent = True
    LabelPosition = lpRight
    LabelSpacing = 8
    MaxLength = 2
    TabOrder = 23
    Text = '0'
    OnChange = RadiusClick
  end
  object UpDown7: TUpDown
    Left = 458
    Top = 224
    Width = 16
    Height = 21
    Associate = PieWidth
    TabOrder = 24
  end
  object Vertical: TCheckBox
    Left = 8
    Top = 357
    Width = 95
    Height = 13
    Caption = '           Vertical'
    TabOrder = 25
    OnClick = DirectionClick
  end
  object Taper: TLabeledEdit
    Left = 8
    Top = 263
    Width = 25
    Height = 21
    EditLabel.Width = 60
    EditLabel.Height = 13
    EditLabel.Caption = '      Taper %'
    EditLabel.Layout = tlCenter
    LabelPosition = lpRight
    LabelSpacing = 8
    TabOrder = 26
    Text = '0'
    OnChange = DrawChange
  end
  object UpDown8: TUpDown
    Left = 33
    Top = 263
    Width = 16
    Height = 21
    Associate = Taper
    TabOrder = 27
  end
  object Pie: TCheckBox
    Left = 431
    Top = 251
    Width = 67
    Height = 13
    Caption = '            Pie'
    TabOrder = 28
    OnClick = RadiusClick
  end
  object IncludeInner: TCheckBox
    Left = 431
    Top = 270
    Width = 123
    Height = 13
    Caption = '            Include Inner'
    TabOrder = 29
    OnClick = RadiusClick
  end
  object OverlayColour: TPanel
    Tag = 2
    Left = 431
    Top = 293
    Width = 21
    Height = 21
    Color = clWhite
    ParentBackground = False
    PopupMenu = ColourMenu
    TabOrder = 30
    OnMouseDown = ColourMouseDown
  end
  object ColourMenu: TPopupMenu
    Left = 363
    Top = 178
    object Default: TMenuItem
      Caption = 'Default'
      OnClick = DefaultClick
    end
    object Copy: TMenuItem
      Caption = 'Copy'
      OnClick = CopyClick
    end
    object Paste: TMenuItem
      Caption = 'Paste'
      OnClick = PasteClick
    end
  end
end
