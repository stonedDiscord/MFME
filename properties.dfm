object PropertiesForm: TPropertiesForm
  Left = 1108
  Top = 597
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsSizeToolWin
  Caption = 'Properties'
  ClientHeight = 601
  ClientWidth = 842
  Color = clBtnFace
  Constraints.MinHeight = 640
  Constraints.MinWidth = 858
  DoubleBuffered = True
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  Scaled = False
  ScreenSnap = True
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnDestroy = FormDestroy
  OnMouseWheel = FormMouseWheel
  PixelsPerInch = 96
  TextHeight = 13
  object Label63: TLabel
    Left = 46
    Top = 264
    Width = 75
    Height = 13
    Caption = 'Segment Colour'
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 576
    Width = 842
    Height = 25
    DoubleBuffered = False
    Panels = <
      item
        Text = 'X = 0, Y = 0'
        Width = 110
      end
      item
        Text = 'Background  Size 0, 0'
        Width = 170
      end
      item
        Text = 'Window Size 0, 0'
        Width = 145
      end
      item
        Text = 'Components 0'
        Width = 104
      end
      item
        Text = 'Z-Order 0'
        Width = 50
      end>
    ParentDoubleBuffered = False
  end
  object Panel3: TPanel
    Left = 0
    Top = 0
    Width = 467
    Height = 576
    Align = alLeft
    BevelOuter = bvNone
    Caption = 'Panel3'
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 1
    DesignSize = (
      467
      576)
    object Pages: TPageControl1
      Left = 3
      Top = 0
      Width = 464
      Height = 578
      ActivePage = BandReel
      Anchors = [akLeft, akTop, akBottom]
      DoubleBuffered = True
      Font.Charset = ANSI_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      TabOrder = 0
      OnMouseDown = ColourMouseDown
      object Lamp: TTabSheet1
        Caption = 'Lamp'
        DoubleBuffered = False
        ParentDoubleBuffered = False
        Color = clBtnFace
        DesignSize = (
          456
          550)
        object Page1: TSpeedButton
          Left = 7
          Top = 529
          Width = 40
          Height = 18
          Anchors = [akLeft, akBottom]
          GroupIndex = 1
          Down = True
          Caption = '1 - 4'
          OnClick = PageClick
          ExplicitTop = 444
        end
        object Page2: TSpeedButton
          Tag = 1
          Left = 49
          Top = 529
          Width = 40
          Height = 18
          Anchors = [akLeft, akBottom]
          GroupIndex = 1
          Caption = '5 - 8'
          OnClick = PageClick
          ExplicitTop = 444
        end
        object Page3: TSpeedButton
          Tag = 1
          Left = 90
          Top = 529
          Width = 40
          Height = 18
          Anchors = [akLeft, akBottom]
          GroupIndex = 1
          Caption = '9 - 12'
          OnClick = PageClick
          ExplicitTop = 444
        end
        object LampOff: TGroupBox
          Left = 306
          Top = 4
          Width = 146
          Height = 157
          Caption = 'Off Image/Bright Mask'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object Label333: TLabel
            Left = 78
            Top = 137
            Width = 56
            Height = 13
            Caption = 'Bright Mask'
          end
          object Label11: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object OffImage: TImage32
            Tag = 1
            Left = 75
            Top = 14
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object LampColourOff: TPanel
            Tag = 1
            Left = 9
            Top = 52
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BrightMask: TImage32
            Tag = 31
            Left = 75
            Top = 84
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 2
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
        end
        object Lamp4: TGroupBox
          Left = 155
          Top = 202
          Width = 146
          Height = 190
          Caption = 'Lamp 4'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label10: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label14: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object Test4: TSpeedButton
            Tag = 3
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label58: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Flash4: TSpeedButton
            Tag = 35
            Left = 5
            Top = 110
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label331: TLabel
            Left = 30
            Top = 112
            Width = 27
            Height = 13
            Caption = 'Bright'
          end
          object OnImage4: TImage32
            Tag = 5
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Mask4: TImage32
            Tag = 20
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Number4: TEdit
            Tag = 3
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
          object LampColour4: TPanel
            Tag = 5
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object Brightness4: TScrollBar
            Tag = 3
            Left = 6
            Top = 163
            Width = 132
            Height = 15
            DoubleBuffered = False
            Max = 255
            PageSize = 0
            ParentDoubleBuffered = False
            ParentShowHint = False
            Position = 255
            ShowHint = False
            TabOrder = 4
            OnChange = BrightnessChange
          end
        end
        object Lamp3: TGroupBox
          Left = 2
          Top = 202
          Width = 146
          Height = 190
          Caption = 'Lamp 3'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label9: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label13: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object Test3: TSpeedButton
            Tag = 2
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label57: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Flash3: TSpeedButton
            Tag = 34
            Left = 5
            Top = 110
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label330: TLabel
            Left = 30
            Top = 112
            Width = 27
            Height = 13
            Caption = 'Bright'
          end
          object OnImage3: TImage32
            Tag = 4
            Left = 75
            Top = 14
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Mask3: TImage32
            Tag = 19
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Number3: TEdit
            Tag = 2
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
          object LampColour3: TPanel
            Tag = 4
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object Brightness3: TScrollBar
            Tag = 2
            Left = 6
            Top = 163
            Width = 132
            Height = 15
            DoubleBuffered = False
            Max = 255
            PageSize = 0
            ParentDoubleBuffered = False
            ParentShowHint = False
            Position = 255
            ShowHint = False
            TabOrder = 4
            OnChange = BrightnessChange
          end
        end
        object Lamp2: TGroupBox
          Left = 155
          Top = 6
          Width = 146
          Height = 190
          Caption = 'Lamp 2'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label8: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label12: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object Test2: TSpeedButton
            Tag = 1
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label56: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Flash2: TSpeedButton
            Tag = 33
            Left = 5
            Top = 110
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label329: TLabel
            Left = 30
            Top = 112
            Width = 27
            Height = 13
            Caption = 'Bright'
          end
          object OnImage2: TImage32
            Tag = 3
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Mask2: TImage32
            Tag = 18
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Number2: TEdit
            Tag = 1
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
          object LampColour2: TPanel
            Tag = 3
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object Brightness2: TScrollBar
            Tag = 1
            Left = 6
            Top = 163
            Width = 132
            Height = 15
            DoubleBuffered = False
            Max = 255
            PageSize = 0
            ParentDoubleBuffered = False
            ParentShowHint = False
            Position = 255
            ShowHint = False
            TabOrder = 4
            OnChange = BrightnessChange
          end
        end
        object Lamp1: TGroupBox
          Left = 3
          Top = 6
          Width = 146
          Height = 190
          Caption = 'Lamp 1'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label6: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label7: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object Test1: TSpeedButton
            Left = 5
            Top = 131
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label55: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Flash1: TSpeedButton
            Tag = 32
            Left = 5
            Top = 110
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label328: TLabel
            Left = 30
            Top = 112
            Width = 27
            Height = 13
            Caption = 'Bright'
          end
          object OnImage1: TImage32
            Tag = 2
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Mask1: TImage32
            Tag = 17
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnChange = ImageChange
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object Number1: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
          object LampColour1: TPanel
            Tag = 2
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object Brightness1: TScrollBar
            Left = 6
            Top = 163
            Width = 132
            Height = 15
            DoubleBuffered = False
            Max = 255
            PageSize = 0
            ParentDoubleBuffered = False
            ParentShowHint = False
            Position = 255
            ShowHint = False
            TabOrder = 4
            OnChange = BrightnessChange
          end
        end
        object GroupBox44: TGroupBox
          Left = 308
          Top = 160
          Width = 148
          Height = 387
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 5
          object Label95: TLabel
            Left = 37
            Top = 119
            Width = 71
            Height = 13
            Caption = 'Button Number'
          end
          object Label97: TLabel
            Left = 120
            Top = 140
            Width = 21
            Height = 13
            Caption = 'Coin'
          end
          object Label60: TLabel
            Left = 35
            Top = 246
            Width = 54
            Height = 13
            Caption = 'Text Colour'
          end
          object Label90: TLabel
            Left = 116
            Top = 316
            Width = 31
            Height = 13
            Caption = 'Shape'
          end
          object LampPropType1: TLabel
            Left = 53
            Top = 343
            Width = 31
            Height = 13
            Caption = 'Shape'
          end
          object LampPropType2: TLabel
            Left = 53
            Top = 366
            Width = 31
            Height = 13
            Caption = 'Shape'
          end
          object Label96: TLabel
            Left = 98
            Top = 221
            Width = 45
            Height = 13
            Caption = 'Shortcuts'
          end
          object Label245: TLabel
            Left = 120
            Top = 152
            Width = 23
            Height = 13
            Caption = 'Note'
          end
          object Label275: TLabel
            Left = 54
            Top = 291
            Width = 21
            Height = 13
            Caption = 'XOff'
          end
          object Label280: TLabel
            Left = 125
            Top = 291
            Width = 21
            Height = 13
            Caption = 'YOff'
          end
          object Label319: TLabel
            Left = 35
            Top = 268
            Width = 66
            Height = 13
            Caption = 'Outline Colour'
          end
          object Label353: TLabel
            Left = 120
            Top = 171
            Width = 28
            Height = 13
            Caption = 'Effect'
          end
          object Label356: TLabel
            Left = 37
            Top = 197
            Width = 57
            Height = 13
            Caption = 'Inhibit Lamp'
          end
          object LampShape: TComboBox
            Left = 6
            Top = 312
            Width = 105
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 10
            OnChange = LampShapeChange
            Items.Strings = (
              'Rectangle'
              'Square'
              'Rect Round'
              'Square Round'
              'Ellipse'
              'Circle'
              'Diamond'
              'Star'
              'Polygon'
              'Triangle Left'
              'Triangle Right'
              'Triangle Up'
              'Triangle Down'
              'Semicircle Left'
              'Semicircle Right'
              'Semicircle Up'
              'Semicircle Down'
              'Pie')
          end
          object LampBlend: TCheckBox
            Tag = 3
            Left = 86
            Top = 34
            Width = 54
            Height = 14
            Caption = 'Blend'
            TabOrder = 0
            OnClick = LampCheckBoxClick
          end
          object Graphic: TCheckBox
            Left = 86
            Top = 18
            Width = 57
            Height = 14
            Caption = 'Graphic'
            TabOrder = 1
            OnClick = LampCheckBoxClick
          end
          object Transparent: TCheckBox
            Tag = 1
            Left = 6
            Top = 34
            Width = 74
            Height = 14
            Caption = 'Transparent'
            TabOrder = 2
            OnClick = LampCheckBoxClick
          end
          object NoOutline: TCheckBox
            Tag = 2
            Left = 6
            Top = 18
            Width = 71
            Height = 14
            Caption = 'No Outline'
            TabOrder = 3
            OnClick = LampCheckBoxClick
          end
          object LampLock: TCheckBox
            Tag = 4
            Left = 86
            Top = 66
            Width = 58
            Height = 14
            Caption = 'LockOut'
            TabOrder = 4
            OnClick = LampCheckBoxClick
          end
          object LampButton: TEdit
            Left = 6
            Top = 114
            Width = 27
            Height = 21
            MaxLength = 3
            TabOrder = 5
            OnChange = LampEditChange
          end
          object LampCoin: TComboBox
            Left = 6
            Top = 141
            Width = 106
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 6
            OnChange = CoinChange
          end
          object LampShortcut2: TEdit
            Tag = 1
            Left = 53
            Top = 216
            Width = 42
            Height = 21
            ParentShowHint = False
            PopupMenu = ShortcutPopup
            ShowHint = False
            TabOrder = 7
            OnChange = ShortcutChange
            OnKeyDown = ShortcutKeyDown
            OnKeyPress = ShortcutKeyPress
          end
          object LampShortcut: TEdit
            Left = 6
            Top = 216
            Width = 42
            Height = 21
            ParentShowHint = False
            PopupMenu = ShortcutPopup
            ShowHint = False
            TabOrder = 8
            OnChange = ShortcutChange
            OnKeyDown = ShortcutKeyDown
            OnKeyPress = ShortcutKeyPress
          end
          object LampTextColour: TPanel
            Tag = 14
            Left = 6
            Top = 241
            Width = 21
            Height = 21
            Color = clYellow
            DoubleBuffered = True
            ParentBackground = False
            ParentDoubleBuffered = False
            PopupMenu = ColourMenu
            TabOrder = 9
            OnMouseDown = ColourMouseDown
          end
          object LampProp1: TEdit
            Tag = 1
            Left = 6
            Top = 339
            Width = 42
            Height = 21
            MaxLength = 6
            TabOrder = 11
            OnChange = LampEditChange
          end
          object LampProp2: TEdit
            Tag = 2
            Left = 6
            Top = 362
            Width = 42
            Height = 21
            MaxLength = 6
            TabOrder = 12
            OnChange = LampEditChange
          end
          object LampInverted: TCheckBox
            Tag = 5
            Left = 6
            Top = 50
            Width = 55
            Height = 14
            Caption = 'Inverted'
            TabOrder = 13
            OnClick = LampCheckBoxClick
          end
          object XOff: TEdit
            Tag = 1
            Left = 6
            Top = 287
            Width = 28
            Height = 21
            MaxLength = 4
            TabOrder = 14
            Text = '0'
            OnChange = OffChange
          end
          object YOff: TEdit
            Tag = 1
            Left = 79
            Top = 287
            Width = 28
            Height = 21
            MaxLength = 4
            TabOrder = 15
            Text = '0'
            OnChange = OffChange
          end
          object XOffUpDown: TUpDown
            Left = 34
            Top = 287
            Width = 17
            Height = 21
            Associate = XOff
            ArrowKeys = False
            Min = -100
            TabOrder = 16
          end
          object YOffUpDown: TUpDown
            Left = 107
            Top = 287
            Width = 17
            Height = 21
            Associate = YOff
            ArrowKeys = False
            Min = -100
            TabOrder = 17
          end
          object ClickAll: TCheckBox
            Tag = 6
            Left = 86
            Top = 50
            Width = 59
            Height = 14
            Caption = 'Click All'
            TabOrder = 18
            OnClick = LampCheckBoxClick
          end
          object LEDLamp: TCheckBox
            Tag = 7
            Left = 6
            Top = 66
            Width = 39
            Height = 14
            Caption = 'LED'
            TabOrder = 19
            OnClick = LampCheckBoxClick
          end
          object LampOutlineColour: TPanel
            Tag = 26
            Left = 6
            Top = 263
            Width = 21
            Height = 21
            Color = clYellow
            DoubleBuffered = True
            ParentBackground = False
            ParentDoubleBuffered = False
            PopupMenu = ColourMenu
            TabOrder = 20
            OnMouseDown = ColourMouseDown
          end
          object LampEffect: TComboBox
            Left = 6
            Top = 166
            Width = 106
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 21
            OnChange = EffectChange
          end
          object LampInhibit: TEdit
            Tag = 3
            Left = 6
            Top = 192
            Width = 27
            Height = 21
            MaxLength = 3
            TabOrder = 22
            OnChange = LampEditChange
          end
          object RGBLamp: TCheckBox
            Tag = 8
            Left = 6
            Top = 82
            Width = 39
            Height = 14
            Caption = 'RGB'
            TabOrder = 23
            OnClick = LampCheckBoxClick
          end
          object NoStretch: TCheckBox
            Tag = 9
            Left = 6
            Top = 98
            Width = 125
            Height = 14
            Caption = 'Preserve Aspect Ratio'
            TabOrder = 24
            OnClick = LampCheckBoxClick
          end
        end
      end
      object Button: TTabSheet1
        Caption = 'Button'
        DoubleBuffered = False
        ImageIndex = 1
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox1: TGroupBox
          Left = 2
          Top = 6
          Width = 147
          Height = 153
          Caption = 'Lamp1'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label15: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label16: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object SpeedButton5: TSpeedButton
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 2
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label88: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object ButtonOnImage1: TImage32
            Tag = 2
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ButtonMask1: TImage32
            Tag = 17
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ButtonNumber1: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = ButtonEditChange
          end
          object ButtonColour1: TPanel
            Tag = 2
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox2: TGroupBox
          Left = 155
          Top = 6
          Width = 146
          Height = 153
          Caption = 'Lamp2'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label17: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label18: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object SpeedButton6: TSpeedButton
            Tag = 1
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 2
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label89: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object ButtonOnImage2: TImage32
            Tag = 3
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ButtonMask2: TImage32
            Tag = 18
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ButtonNumber2: TEdit
            Tag = 1
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = ButtonEditChange
          end
          object ButtonColour2: TPanel
            Tag = 3
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox3: TGroupBox
          Left = 307
          Top = 6
          Width = 147
          Height = 153
          Caption = 'Off Image'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label19: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object ButtonOffImage: TImage32
            Tag = 1
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ButtonColourOff: TPanel
            Tag = 1
            Left = 10
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox18: TGroupBox
          Left = 3
          Top = 160
          Width = 215
          Height = 287
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label52: TLabel
            Left = 111
            Top = 259
            Width = 31
            Height = 13
            Caption = 'Shape'
          end
          object Label59: TLabel
            Left = 38
            Top = 231
            Width = 54
            Height = 13
            Caption = 'Text Colour'
          end
          object Label87: TLabel
            Left = 46
            Top = 20
            Width = 71
            Height = 13
            Caption = 'Button Number'
          end
          object Label98: TLabel
            Left = 121
            Top = 42
            Width = 21
            Height = 13
            Caption = 'Coin'
          end
          object Label86: TLabel
            Left = 104
            Top = 138
            Width = 45
            Height = 13
            Caption = 'Shortcuts'
          end
          object Label172: TLabel
            Left = 121
            Top = 54
            Width = 23
            Height = 13
            Caption = 'Note'
          end
          object Label234: TLabel
            Left = 190
            Top = 167
            Width = 21
            Height = 13
            Caption = 'XOff'
          end
          object Label323: TLabel
            Left = 189
            Top = 194
            Width = 21
            Height = 13
            Caption = 'YOff'
          end
          object Label354: TLabel
            Left = 121
            Top = 72
            Width = 28
            Height = 13
            Caption = 'Effect'
          end
          object Label355: TLabel
            Left = 49
            Top = 97
            Width = 57
            Height = 13
            Caption = 'Inhibit Lamp'
          end
          object ButtonGraphic: TCheckBox
            Left = 9
            Top = 162
            Width = 59
            Height = 20
            Caption = 'Graphic'
            TabOrder = 0
            OnClick = ButtonCheckboxClick
          end
          object ButtonSplit: TCheckBox
            Tag = 1
            Left = 9
            Top = 182
            Width = 49
            Height = 20
            Caption = 'Split'
            TabOrder = 1
            OnClick = ButtonCheckboxClick
          end
          object ButtonShape: TComboBox
            Left = 9
            Top = 256
            Width = 96
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 2
            OnChange = ButtonShapeChange
            Items.Strings = (
              'Rectangle'
              'Triangle Up'
              'Triangle Down'
              'Triangle Left'
              'Triangle Right'
              'Ellipse')
          end
          object ButtonTextColour: TPanel
            Tag = 14
            Left = 9
            Top = 228
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object ButtonNumber: TEdit
            Tag = 3
            Left = 7
            Top = 16
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 4
            OnChange = ButtonEditChange
          end
          object ButtonShortcut: TEdit
            Left = 7
            Top = 135
            Width = 42
            Height = 21
            ParentShowHint = False
            PopupMenu = ShortcutPopup
            ShowHint = False
            TabOrder = 5
            OnChange = ShortcutChange
            OnKeyDown = ShortcutKeyDown
            OnKeyPress = ShortcutKeyPress
          end
          object ButtonCoin: TComboBox
            Left = 7
            Top = 43
            Width = 106
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 6
            OnChange = CoinChange
          end
          object ButtonInverted: TCheckBox
            Tag = 2
            Left = 74
            Top = 162
            Width = 64
            Height = 20
            Caption = 'Inverted'
            TabOrder = 7
            OnClick = ButtonCheckboxClick
          end
          object ButtonLock: TCheckBox
            Tag = 3
            Left = 74
            Top = 182
            Width = 63
            Height = 20
            Caption = 'LockOut'
            TabOrder = 8
            OnClick = ButtonCheckboxClick
          end
          object ButtonShortcut2: TEdit
            Tag = 1
            Left = 54
            Top = 135
            Width = 42
            Height = 21
            ParentShowHint = False
            PopupMenu = ShortcutPopup
            ShowHint = False
            TabOrder = 9
            OnChange = ShortcutChange
            OnKeyDown = ShortcutKeyDown
            OnKeyPress = ShortcutKeyPress
          end
          object OffX: TEdit
            Tag = 1
            Left = 143
            Top = 162
            Width = 28
            Height = 21
            MaxLength = 4
            TabOrder = 10
            Text = '0'
            OnChange = ButtonOffChange
          end
          object UpDown43: TUpDown
            Left = 171
            Top = 162
            Width = 17
            Height = 21
            Associate = OffX
            ArrowKeys = False
            Min = -100
            TabOrder = 11
          end
          object OffY: TEdit
            Tag = 1
            Left = 143
            Top = 189
            Width = 28
            Height = 21
            MaxLength = 4
            TabOrder = 12
            Text = '0'
            OnChange = ButtonOffChange
          end
          object UpDown44: TUpDown
            Left = 171
            Top = 189
            Width = 17
            Height = 21
            Associate = OffY
            ArrowKeys = False
            Min = -100
            TabOrder = 13
          end
          object ButtonEffect: TComboBox
            Left = 7
            Top = 67
            Width = 106
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 14
            OnChange = EffectChange
          end
          object ButtonInhibit: TEdit
            Tag = 4
            Left = 7
            Top = 94
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 15
            OnChange = ButtonEditChange
          end
          object ButtonLED: TCheckBox
            Tag = 4
            Left = 9
            Top = 205
            Width = 39
            Height = 14
            Caption = 'LED'
            TabOrder = 16
            OnClick = ButtonCheckboxClick
          end
        end
      end
      object Background: TTabSheet1
        Caption = 'Background'
        DoubleBuffered = False
        ImageIndex = 2
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox10: TGroupBox
          Left = 0
          Top = 0
          Width = 444
          Height = 451
          Caption = 'Background Image'
          ParentBackground = False
          TabOrder = 0
          object Label143: TLabel
            Left = 40
            Top = 292
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object Label191: TLabel
            Left = 40
            Top = 319
            Width = 158
            Height = 13
            Caption = 'Border Colour ( Borderless Mode )'
          end
          object Label260: TLabel
            Left = 40
            Top = 348
            Width = 90
            Height = 13
            Caption = 'Transparent Colour'
          end
          object Label292: TLabel
            Left = 51
            Top = 395
            Width = 38
            Height = 13
            Caption = 'Offset X'
          end
          object Label293: TLabel
            Left = 51
            Top = 424
            Width = 38
            Height = 13
            Caption = 'Offset Y'
          end
          object Label374: TLabel
            Left = 241
            Top = 283
            Width = 100
            Height = 13
            Caption = 'Backdrop/Tile Image'
          end
          object Label350: TLabel
            Left = 133
            Top = 373
            Width = 92
            Height = 13
            Caption = 'Transparency Type'
          end
          object BackgroundImage: TImage32
            Left = 10
            Top = 41
            Width = 426
            Height = 235
            Bitmap.DrawMode = dmBlend
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clBtnFace
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
          end
          object BackgroundColour: TPanel
            Left = 10
            Top = 288
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BorderColour: TPanel
            Tag = 23
            Left = 10
            Top = 315
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object TransparentColour: TPanel
            Tag = 25
            Left = 10
            Top = 344
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object OffsetX: TEdit
            Tag = 14
            Left = 9
            Top = 393
            Width = 36
            Height = 21
            ReadOnly = True
            TabOrder = 4
            OnChange = BackgroundEditChange
          end
          object OffsetY: TEdit
            Tag = 14
            Left = 9
            Top = 420
            Width = 36
            Height = 21
            ReadOnly = True
            TabOrder = 5
            OnChange = BackgroundEditChange
          end
          object BorderImage: TImage32
            Tag = 30
            Left = 241
            Top = 302
            Width = 64
            Height = 56
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 6
          end
          object Tiled: TCheckBox
            Left = 311
            Top = 302
            Width = 50
            Height = 17
            Caption = 'Tiled'
            TabOrder = 7
            OnClick = BGTransparentClick
          end
          object RandomTiled: TCheckBox
            Tag = 1
            Left = 311
            Top = 322
            Width = 79
            Height = 17
            Caption = 'Random Tile'
            TabOrder = 8
            OnClick = BGTransparentClick
          end
          object TransparencyType: TComboBox
            Left = 9
            Top = 368
            Width = 116
            Height = 21
            ItemIndex = 0
            TabOrder = 9
            Text = 'None'
            OnChange = TransparencyTypeChange
            Items.Strings = (
              'None'
              'Use Colour'
              'Use Alpha Channel')
          end
          object ShowAlpha: TCheckBox
            Left = 10
            Top = 18
            Width = 79
            Height = 17
            Caption = 'Show Alpha'
            TabOrder = 10
            OnClick = ShowAlphaClick
          end
          object NoOverlay: TCheckBox
            Tag = 2
            Left = 241
            Top = 370
            Width = 170
            Height = 17
            Caption = 'No Overlay In Fullscreen modes'
            TabOrder = 11
            OnClick = BGTransparentClick
          end
        end
      end
      object Reel: TTabSheet1
        Caption = 'Reel'
        DoubleBuffered = False
        ImageIndex = 3
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox4: TGroupBox
          Left = 2
          Top = 409
          Width = 150
          Height = 123
          Caption = 'Win Lines'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label25: TLabel
            Left = 41
            Top = 75
            Width = 49
            Height = 13
            Caption = 'Thickness'
          end
          object Label26: TLabel
            Left = 41
            Top = 50
            Width = 25
            Height = 13
            Caption = 'Lines'
          end
          object Label233: TLabel
            Left = 41
            Top = 100
            Width = 73
            Height = 13
            Caption = 'Reel Nbr Offset'
          end
          object Label318: TLabel
            Left = 118
            Top = 50
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object Label351: TLabel
            Left = 41
            Top = 23
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object ReelWinLineWidth: TEdit
            Tag = 8
            Left = 10
            Top = 71
            Width = 27
            Height = 21
            MaxLength = 3
            TabOrder = 0
            Text = '1'
            OnChange = ReelEditChange
          end
          object ReelWinLines: TEdit
            Tag = 7
            Left = 10
            Top = 46
            Width = 27
            Height = 21
            MaxLength = 1
            TabOrder = 1
            Text = '1'
            OnChange = ReelEditChange
          end
          object ReelNumberOffset: TEdit
            Tag = 22
            Left = 10
            Top = 96
            Width = 27
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = ReelEditChange
          end
          object ReelWinLineOffset: TEdit
            Tag = 23
            Left = 72
            Top = 46
            Width = 27
            Height = 21
            MaxLength = 3
            TabOrder = 3
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown4: TUpDown
            Left = 99
            Top = 46
            Width = 17
            Height = 21
            Associate = ReelWinLineOffset
            ArrowKeys = False
            Min = -20
            Max = 20
            TabOrder = 4
            Thousands = False
          end
          object WinlineColour: TPanel
            Tag = 27
            Left = 10
            Top = 19
            Width = 21
            Height = 21
            Color = clBlack
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
        end
        object ReelOffColour: TGroupBox
          Left = 307
          Top = 152
          Width = 147
          Height = 295
          Caption = 'Lamps'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label27: TLabel
            Left = 40
            Top = 108
            Width = 6
            Height = 13
            Caption = '1'
          end
          object Label28: TLabel
            Left = 40
            Top = 133
            Width = 6
            Height = 13
            Caption = '2'
          end
          object Label29: TLabel
            Left = 40
            Top = 158
            Width = 6
            Height = 13
            Caption = '3'
          end
          object Label30: TLabel
            Left = 40
            Top = 183
            Width = 6
            Height = 13
            Caption = '4'
          end
          object Label31: TLabel
            Left = 40
            Top = 208
            Width = 6
            Height = 13
            Caption = '5'
          end
          object Label177: TLabel
            Left = 82
            Top = 108
            Width = 6
            Height = 13
            Caption = '6'
          end
          object Label178: TLabel
            Left = 82
            Top = 133
            Width = 6
            Height = 13
            Caption = '7'
          end
          object Label179: TLabel
            Left = 82
            Top = 158
            Width = 6
            Height = 13
            Caption = '8'
          end
          object Label180: TLabel
            Left = 82
            Top = 183
            Width = 6
            Height = 13
            Caption = '9'
          end
          object Label181: TLabel
            Left = 82
            Top = 208
            Width = 12
            Height = 13
            Caption = '10'
          end
          object TestReelLamp1: TSpeedButton
            Left = 10
            Top = 235
            Width = 27
            Height = 16
            AllowAllUp = True
            GroupIndex = 2
            OnClick = TestReelLamp1Click
          end
          object TestReelLamp2: TSpeedButton
            Tag = 1
            Left = 53
            Top = 235
            Width = 27
            Height = 16
            AllowAllUp = True
            GroupIndex = 3
            OnClick = TestReelLamp1Click
          end
          object Label301: TLabel
            Left = 11
            Top = 255
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Label302: TLabel
            Left = 56
            Top = 255
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object LampReverse: TSpeedButton
            Left = 10
            Top = 274
            Width = 27
            Height = 16
            AllowAllUp = True
            GroupIndex = 2
            OnClick = LampReverseClick
          end
          object Label352: TLabel
            Left = 43
            Top = 275
            Width = 40
            Height = 13
            Caption = 'Reverse'
          end
          object Label361: TLabel
            Left = 116
            Top = 65
            Width = 26
            Height = 13
            Caption = 'Level'
          end
          object TestReelLamp3: TSpeedButton
            Tag = 2
            Left = 97
            Top = 235
            Width = 27
            Height = 16
            AllowAllUp = True
            GroupIndex = 4
            OnClick = TestReelLamp1Click
          end
          object Label393: TLabel
            Left = 100
            Top = 255
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Label394: TLabel
            Left = 128
            Top = 108
            Width = 12
            Height = 13
            Caption = '11'
          end
          object Label395: TLabel
            Left = 128
            Top = 133
            Width = 12
            Height = 13
            Caption = '12'
          end
          object Label396: TLabel
            Left = 128
            Top = 158
            Width = 12
            Height = 13
            Caption = '13'
          end
          object Label397: TLabel
            Left = 128
            Top = 183
            Width = 12
            Height = 13
            Caption = '14'
          end
          object Label398: TLabel
            Left = 128
            Top = 208
            Width = 12
            Height = 13
            Caption = '15'
          end
          object ReelCustomLamps: TCheckBox
            Tag = 2
            Left = 10
            Top = 47
            Width = 61
            Height = 14
            Caption = 'Custom'
            TabOrder = 0
            OnClick = ReelCheckBoxClick
          end
          object ReelLamp1: TEdit
            Tag = 9
            Left = 10
            Top = 104
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = ReelEditChange
          end
          object ReelLamp2: TEdit
            Tag = 10
            Left = 10
            Top = 129
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = ReelEditChange
          end
          object ReelLamp3: TEdit
            Tag = 11
            Left = 10
            Top = 154
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 3
            OnChange = ReelEditChange
          end
          object ReelLamp4: TEdit
            Tag = 12
            Left = 10
            Top = 179
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 4
            OnChange = ReelEditChange
          end
          object ReelLamp5: TEdit
            Tag = 13
            Left = 10
            Top = 204
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 5
            OnChange = ReelEditChange
          end
          object ReelLamps: TCheckBox
            Tag = 3
            Left = 10
            Top = 16
            Width = 51
            Height = 14
            Caption = 'Lamps'
            TabOrder = 6
            OnClick = ReelCheckBoxClick
          end
          object ReelLamp6: TEdit
            Tag = 17
            Left = 52
            Top = 104
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 7
            OnChange = ReelEditChange
          end
          object ReelLamp7: TEdit
            Tag = 18
            Left = 52
            Top = 129
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 8
            OnChange = ReelEditChange
          end
          object ReelLamp8: TEdit
            Tag = 19
            Left = 52
            Top = 154
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 9
            OnChange = ReelEditChange
          end
          object ReelLamp9: TEdit
            Tag = 20
            Left = 52
            Top = 179
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 10
            OnChange = ReelEditChange
          end
          object ReelLamp10: TEdit
            Tag = 21
            Left = 52
            Top = 204
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 11
            OnChange = ReelEditChange
          end
          object ReelLeds: TCheckBox
            Tag = 7
            Left = 10
            Top = 32
            Width = 47
            Height = 14
            Caption = 'Leds'
            TabOrder = 12
            OnClick = ReelCheckBoxClick
          end
          object Mirrored: TCheckBox
            Tag = 10
            Left = 10
            Top = 64
            Width = 66
            Height = 14
            Caption = 'Mirrored'
            TabOrder = 13
            OnClick = ReelCheckBoxClick
          end
          object MirrorBrightness: TEdit
            Tag = 25
            Left = 72
            Top = 62
            Width = 25
            Height = 21
            MaxLength = 3
            TabOrder = 14
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown47: TUpDown
            Left = 97
            Top = 62
            Width = 16
            Height = 21
            Associate = MirrorBrightness
            ArrowKeys = False
            Max = 255
            TabOrder = 15
            Thousands = False
          end
          object ReelLamp11: TEdit
            Tag = 26
            Left = 98
            Top = 104
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 16
            OnChange = ReelEditChange
          end
          object ReelLamp12: TEdit
            Tag = 27
            Left = 98
            Top = 129
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 17
            OnChange = ReelEditChange
          end
          object ReelLamp13: TEdit
            Tag = 28
            Left = 98
            Top = 154
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 18
            OnChange = ReelEditChange
          end
          object ReelLamp14: TEdit
            Tag = 29
            Left = 98
            Top = 179
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 19
            OnChange = ReelEditChange
          end
          object ReelLamp15: TEdit
            Tag = 30
            Left = 98
            Top = 204
            Width = 26
            Height = 21
            MaxLength = 3
            TabOrder = 20
            OnChange = ReelEditChange
          end
        end
        object GroupBox6: TGroupBox
          Left = 154
          Top = 409
          Width = 106
          Height = 77
          Caption = 'Border'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label32: TLabel
            Left = 51
            Top = 51
            Width = 49
            Height = 13
            Caption = 'Thickness'
          end
          object Label43: TLabel
            Left = 51
            Top = 24
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object ReelBorderWidth: TEdit
            Tag = 6
            Left = 10
            Top = 47
            Width = 27
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = ReelEditChange
          end
          object ReelBorderColour: TPanel
            Tag = 23
            Left = 10
            Top = 20
            Width = 21
            Height = 21
            Color = clBlack
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox7: TGroupBox
          Left = 2
          Top = 155
          Width = 252
          Height = 255
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label20: TLabel
            Left = 51
            Top = 45
            Width = 27
            Height = 13
            Caption = 'Stops'
          end
          object Label21: TLabel
            Left = 51
            Top = 72
            Width = 49
            Height = 13
            Caption = 'Half Steps'
          end
          object Label22: TLabel
            Left = 66
            Top = 126
            Width = 56
            Height = 13
            Caption = 'Band Offset'
          end
          object Label23: TLabel
            Left = 51
            Top = 153
            Width = 45
            Height = 13
            Caption = 'Opto Tab'
          end
          object Label33: TLabel
            Left = 51
            Top = 99
            Width = 50
            Height = 13
            Caption = 'Resolution'
          end
          object Label24: TLabel
            Left = 66
            Top = 180
            Width = 31
            Height = 13
            Caption = 'Height'
          end
          object Label146: TLabel
            Left = 51
            Top = 18
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label167: TLabel
            Left = 186
            Top = 154
            Width = 37
            Height = 13
            Caption = 'Bounce'
          end
          object Label170: TLabel
            Left = 187
            Top = 130
            Width = 22
            Height = 13
            Caption = 'Filter'
          end
          object Label357: TLabel
            Left = 66
            Top = 207
            Width = 47
            Height = 13
            Caption = 'Width Diff'
          end
          object Label358: TLabel
            Left = 51
            Top = 230
            Width = 106
            Height = 13
            Caption = 'Background Fill Colour'
          end
          object Label401: TLabel
            Left = 198
            Top = 178
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label402: TLabel
            Left = 198
            Top = 202
            Width = 43
            Height = 13
            Caption = 'Off Level'
          end
          object ReelSteps: TEdit
            Tag = 1
            Left = 10
            Top = 67
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = ReelEditChange
          end
          object ReelStops: TEdit
            Left = 10
            Top = 40
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 1
            OnChange = ReelEditChange
          end
          object ReelOffset: TEdit
            Tag = 3
            Left = 10
            Top = 121
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = ReelEditChange
          end
          object ReelOptoFlag: TEdit
            Tag = 4
            Left = 10
            Top = 148
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 3
            OnChange = ReelEditChange
          end
          object ReelReversed: TCheckBox
            Left = 130
            Top = 10
            Width = 66
            Height = 14
            Caption = 'Reversed'
            TabOrder = 4
            OnClick = ReelCheckBoxClick
          end
          object ReelToggle: TCheckBox
            Tag = 1
            Left = 130
            Top = 26
            Width = 79
            Height = 14
            Caption = 'Toggle View'
            TabOrder = 5
            OnClick = ReelCheckBoxClick
          end
          object ReelStepsPerStop: TEdit
            Tag = 2
            Left = 10
            Top = 94
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 6
            OnChange = ReelEditChange
          end
          object ReelHeight: TEdit
            Tag = 5
            Left = 10
            Top = 175
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 7
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown7: TUpDown
            Left = 46
            Top = 175
            Width = 17
            Height = 21
            Associate = ReelHeight
            ArrowKeys = False
            Max = 252
            TabOrder = 8
            Thousands = False
          end
          object UpDown12: TUpDown
            Left = 46
            Top = 121
            Width = 17
            Height = 21
            Associate = ReelOffset
            ArrowKeys = False
            Min = -400
            Max = 400
            TabOrder = 9
            Thousands = False
          end
          object ReelInverted: TCheckBox
            Tag = 4
            Left = 130
            Top = 58
            Width = 86
            Height = 14
            Caption = 'Inverted Opto'
            TabOrder = 10
            OnClick = ReelCheckBoxClick
          end
          object ReelHorizontal: TCheckBox
            Tag = 5
            Left = 130
            Top = 42
            Width = 69
            Height = 14
            Caption = 'Horizontal'
            TabOrder = 11
            OnClick = ReelCheckBoxClick
          end
          object ReelNumber: TEdit
            Tag = 14
            Left = 10
            Top = 13
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 12
            OnChange = ReelEditChange
          end
          object ReelBounce: TEdit
            Tag = 15
            Left = 130
            Top = 149
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 14
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown29: TUpDown
            Left = 166
            Top = 149
            Width = 17
            Height = 21
            Associate = ReelBounce
            ArrowKeys = False
            Max = 10
            TabOrder = 13
          end
          object ReelOpaque: TCheckBox
            Tag = 6
            Left = 130
            Top = 74
            Width = 86
            Height = 14
            Caption = 'Opaque Band'
            TabOrder = 15
            OnClick = ReelCheckBoxClick
          end
          object ReelFilter: TEdit
            Tag = 16
            Left = 130
            Top = 126
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 16
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown30: TUpDown
            Left = 166
            Top = 126
            Width = 17
            Height = 21
            Associate = ReelFilter
            ArrowKeys = False
            Max = 6
            TabOrder = 17
          end
          object ReelDouble: TCheckBox
            Tag = 8
            Left = 130
            Top = 90
            Width = 84
            Height = 14
            Caption = 'Dbl Symbols'
            TabOrder = 18
            OnClick = ReelCheckBoxClick
          end
          object ReelIGT: TCheckBox
            Tag = 9
            Left = 130
            Top = 107
            Width = 66
            Height = 14
            Caption = 'IGT Reel'
            TabOrder = 19
            OnClick = ReelCheckBoxClick
          end
          object ReelWidth: TEdit
            Tag = 24
            Left = 10
            Top = 202
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 20
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown45: TUpDown
            Left = 46
            Top = 202
            Width = 16
            Height = 21
            Associate = ReelWidth
            ArrowKeys = False
            Min = -252
            Max = 252
            Increment = 2
            TabOrder = 21
            Thousands = False
          end
          object ReelBackgroundColour: TPanel
            Left = 10
            Top = 226
            Width = 21
            Height = 21
            Color = clBlack
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 22
            OnMouseDown = ColourMouseDown
          end
          object ReelOffColour2: TComboBox
            Left = 130
            Top = 173
            Width = 60
            Height = 21
            ItemIndex = 0
            TabOrder = 23
            Text = 'Mask 1'
            OnChange = ReelOffColour2Change
            Items.Strings = (
              'Mask 1'
              'Mask 2'
              'Mask 3'
              'White')
          end
          object Edit11: TEdit
            Tag = 31
            Left = 130
            Top = 196
            Width = 25
            Height = 21
            MaxLength = 3
            TabOrder = 24
            Text = '0'
            OnChange = ReelEditChange
          end
          object UpDown49: TUpDown
            Left = 155
            Top = 196
            Width = 16
            Height = 21
            Associate = Edit11
            ArrowKeys = False
            Max = 255
            TabOrder = 25
            Thousands = False
          end
        end
        object GroupBox8: TGroupBox
          Left = 2
          Top = 1
          Width = 229
          Height = 154
          Caption = 'Lamp Masks'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object Label182: TLabel
            Left = 78
            Top = 40
            Width = 21
            Height = 13
            Caption = '1 - 5'
          end
          object Label183: TLabel
            Left = 79
            Top = 103
            Width = 27
            Height = 13
            Caption = '6 - 10'
          end
          object Label321: TLabel
            Left = 73
            Top = 52
            Width = 39
            Height = 13
            Caption = 'Colour 1'
          end
          object Label322: TLabel
            Left = 72
            Top = 115
            Width = 39
            Height = 13
            Caption = 'Colour 2'
          end
          object Label391: TLabel
            Left = 185
            Top = 40
            Width = 33
            Height = 13
            Caption = '11 - 15'
          end
          object Label392: TLabel
            Left = 182
            Top = 52
            Width = 39
            Height = 13
            Caption = 'Colour 3'
          end
          object ReelLampMask: TImage32
            Tag = 17
            Left = 8
            Top = 21
            Width = 61
            Height = 61
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ReelLampMask2: TImage32
            Tag = 18
            Left = 8
            Top = 85
            Width = 61
            Height = 61
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object ReelLampMask3: TImage32
            Tag = 19
            Left = 118
            Top = 21
            Width = 61
            Height = 61
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 2
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
        end
        object GroupBox9: TGroupBox
          Left = 233
          Top = 1
          Width = 72
          Height = 154
          Caption = 'Gradient'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 5
          object ReelGradient: TImage32
            Tag = 16
            Left = 9
            Top = 22
            Width = 54
            Height = 116
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
          end
        end
        object GroupBox16: TGroupBox
          Left = 307
          Top = 1
          Width = 147
          Height = 154
          Caption = 'Band'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 6
          object ReelBand: TImgView32
            Tag = 14
            Left = 15
            Top = 20
            Width = 116
            Height = 125
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
        end
      end
      object DiscReel: TTabSheet1
        Caption = 'Disc Reel'
        DoubleBuffered = False
        ImageIndex = 4
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox11: TGroupBox
          Left = 2
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Disc'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Disc: TImage32
            Left = 15
            Top = 20
            Width = 116
            Height = 116
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 0
          end
        end
        object GroupBox12: TGroupBox
          Left = 157
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Disc Overlay'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Overlay: TImage32
            Tag = 1
            Left = 15
            Top = 20
            Width = 116
            Height = 116
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 0
          end
        end
        object GroupBox13: TGroupBox
          Left = 161
          Top = 158
          Width = 297
          Height = 240
          Caption = 'Lamp Positions'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label34: TLabel
            Left = 66
            Top = 19
            Width = 34
            Height = 13
            Caption = 'OuterH'
          end
          object Label35: TLabel
            Left = 66
            Top = 45
            Width = 32
            Height = 13
            Caption = 'OuterL'
          end
          object Label36: TLabel
            Left = 66
            Top = 111
            Width = 32
            Height = 13
            Caption = 'InnerH'
          end
          object Label37: TLabel
            Left = 66
            Top = 135
            Width = 30
            Height = 13
            Caption = 'InnerL'
          end
          object Label38: TLabel
            Left = 252
            Top = 97
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object Label45: TLabel
            Left = 113
            Top = 60
            Width = 32
            Height = 13
            Caption = 'Mask1'
          end
          object Label39: TLabel
            Left = 51
            Top = 161
            Width = 49
            Height = 13
            Caption = 'Lamp Size'
          end
          object Label46: TLabel
            Left = 252
            Top = 47
            Width = 26
            Height = 13
            Caption = 'Lamp'
          end
          object Label47: TLabel
            Left = 252
            Top = 72
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label51: TLabel
            Left = 51
            Top = 70
            Width = 49
            Height = 13
            Caption = 'Lamp Size'
          end
          object DiscReelTest: TSpeedButton
            Left = 118
            Top = 77
            Width = 21
            Height = 16
            OnMouseDown = DiscReelTestMouseDown
            OnMouseUp = DiscReelTestMouseUp
          end
          object DiscReelTest2: TSpeedButton
            Tag = 1
            Left = 118
            Top = 165
            Width = 21
            Height = 16
            OnMouseDown = DiscReelTestMouseDown
            OnMouseUp = DiscReelTestMouseUp
          end
          object TestButton: TSpeedButton
            Tag = 1
            Left = 209
            Top = 139
            Width = 21
            Height = 16
            OnMouseDown = SpeedButton8MouseDown
            OnMouseUp = SpeedButton8MouseUp
          end
          object Label150: TLabel
            Left = 252
            Top = 141
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Label151: TLabel
            Left = 113
            Top = 148
            Width = 32
            Height = 13
            Caption = 'Mask1'
          end
          object Label153: TLabel
            Left = 153
            Top = 60
            Width = 32
            Height = 13
            Caption = 'Mask2'
          end
          object Label154: TLabel
            Left = 153
            Top = 148
            Width = 32
            Height = 13
            Caption = 'Mask2'
          end
          object DiscReelTest1: TSpeedButton
            Tag = 2
            Left = 158
            Top = 77
            Width = 21
            Height = 16
            OnMouseDown = DiscReelTestMouseDown
            OnMouseUp = DiscReelTestMouseUp
          end
          object DiscReelTest3: TSpeedButton
            Tag = 3
            Left = 158
            Top = 165
            Width = 21
            Height = 16
            OnMouseDown = DiscReelTestMouseDown
            OnMouseUp = DiscReelTestMouseUp
          end
          object ClearAllButton: TSpeedButton
            Tag = 1
            Left = 209
            Top = 161
            Width = 21
            Height = 16
            OnClick = ClearAllButtonClick
          end
          object Label281: TLabel
            Left = 252
            Top = 163
            Width = 38
            Height = 13
            Caption = 'Clear All'
          end
          object Label317: TLabel
            Left = 251
            Top = 19
            Width = 31
            Height = 13
            Caption = 'Lamps'
          end
          object RotateLeft: TSpeedButton
            Tag = -1
            Left = 12
            Top = 189
            Width = 21
            Height = 16
            OnClick = RotateClick
          end
          object Label399: TLabel
            Left = 51
            Top = 191
            Width = 94
            Height = 13
            Caption = 'Rotate Lamps CCW'
          end
          object RotateRight: TSpeedButton
            Tag = 1
            Left = 12
            Top = 211
            Width = 21
            Height = 16
            OnClick = RotateClick
          end
          object Label400: TLabel
            Left = 51
            Top = 213
            Width = 87
            Height = 13
            Caption = 'Rotate Lamps CW'
          end
          object DiscOuterH: TEdit
            Tag = 5
            Left = 10
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            Text = '0'
            OnChange = DiscEditChange
          end
          object DiscOuterL: TEdit
            Tag = 6
            Left = 10
            Top = 40
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            Text = '0'
            OnChange = DiscEditChange
          end
          object DiscInnerH: TEdit
            Tag = 7
            Left = 10
            Top = 106
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = DiscEditChange
          end
          object DiscInnerL: TEdit
            Tag = 8
            Left = 10
            Top = 131
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 3
            Text = '0'
            OnChange = DiscEditChange
          end
          object DiscLampOffset: TEdit
            Tag = 9
            Left = 209
            Top = 92
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 4
            OnChange = DiscEditChange
          end
          object DiscLampMask: TImage32
            Tag = 17
            Left = 110
            Top = 17
            Width = 36
            Height = 36
            BitmapAlign = baTopLeft
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 5
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object DiscLampSizeInner: TEdit
            Tag = 11
            Left = 10
            Top = 156
            Width = 36
            Height = 21
            TabOrder = 6
            OnChange = DiscEditChange
          end
          object LampNum: TEdit
            Left = 209
            Top = 42
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 7
            Text = '1'
            OnChange = LampNumChange
          end
          object LampNumber: TEdit
            Left = 209
            Top = 67
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 8
            OnChange = LampValueChanged
          end
          object DiscReelLampNumber: TUpDown
            Left = 193
            Top = 42
            Width = 17
            Height = 21
            AlignButton = udLeft
            Associate = LampNum
            ArrowKeys = False
            Min = 1
            Max = 64
            Position = 1
            TabOrder = 9
          end
          object DiscLampSizeOuter: TEdit
            Tag = 10
            Left = 10
            Top = 65
            Width = 36
            Height = 21
            TabOrder = 10
            OnChange = DiscEditChange
          end
          object UpDown8: TUpDown
            Left = 46
            Top = 15
            Width = 17
            Height = 21
            Associate = DiscOuterH
            ArrowKeys = False
            Max = 500
            TabOrder = 11
          end
          object UpDown9: TUpDown
            Left = 46
            Top = 40
            Width = 17
            Height = 21
            Associate = DiscOuterL
            ArrowKeys = False
            Max = 500
            TabOrder = 12
          end
          object UpDown10: TUpDown
            Left = 46
            Top = 106
            Width = 17
            Height = 21
            Associate = DiscInnerH
            ArrowKeys = False
            Max = 500
            TabOrder = 13
          end
          object UpDown11: TUpDown
            Left = 46
            Top = 131
            Width = 17
            Height = 21
            Associate = DiscInnerL
            ArrowKeys = False
            Max = 500
            TabOrder = 14
          end
          object DiscLampMask2: TImage32
            Tag = 18
            Left = 110
            Top = 106
            Width = 36
            Height = 36
            BitmapAlign = baTopLeft
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 15
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object DiscLampMask1: TImage32
            Tag = 19
            Left = 150
            Top = 17
            Width = 36
            Height = 36
            BitmapAlign = baTopLeft
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 16
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object DiscLampMask3: TImage32
            Tag = 20
            Left = 151
            Top = 106
            Width = 36
            Height = 36
            BitmapAlign = baTopLeft
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 17
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object DiscLampStops: TEdit
            Tag = 14
            Left = 209
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 18
            OnChange = DiscEditChange
          end
          object LampGap: TCheckBox
            Tag = 4
            Left = 209
            Top = 116
            Width = 72
            Height = 21
            Caption = '         Gap'
            TabOrder = 19
            OnClick = DiscReelCheckBoxClick
          end
        end
        object GroupBox14: TGroupBox
          Left = 307
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Lamp Positions'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object LampPositions: TImage32
            Tag = -1
            Left = 15
            Top = 20
            Width = 116
            Height = 116
            Bitmap.DrawMode = dmBlend
            BitmapAlign = baTopLeft
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clBtnFace
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 0
          end
        end
        object GroupBox15: TGroupBox
          Left = 2
          Top = 158
          Width = 153
          Height = 240
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object Label40: TLabel
            Left = 51
            Top = 44
            Width = 27
            Height = 13
            Caption = 'Stops'
          end
          object Label41: TLabel
            Left = 51
            Top = 68
            Width = 49
            Height = 13
            Caption = 'Half Steps'
          end
          object Label42: TLabel
            Left = 66
            Top = 119
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object Label44: TLabel
            Left = 51
            Top = 95
            Width = 86
            Height = 13
            Caption = 'Resolution (Steps)'
          end
          object Label147: TLabel
            Left = 51
            Top = 19
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label231: TLabel
            Left = 51
            Top = 143
            Width = 45
            Height = 13
            Caption = 'Opto Tab'
          end
          object Label300: TLabel
            Left = 51
            Top = 168
            Width = 37
            Height = 13
            Caption = 'Bounce'
          end
          object DiscSteps: TEdit
            Tag = 1
            Left = 10
            Top = 65
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = DiscEditChange
          end
          object DiscStops: TEdit
            Left = 10
            Top = 40
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 1
            OnChange = DiscEditChange
          end
          object DiscOffset: TEdit
            Tag = 3
            Left = 10
            Top = 115
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = DiscEditChange
          end
          object DiscReversed: TCheckBox
            Tag = 1
            Left = 71
            Top = 192
            Width = 66
            Height = 21
            Caption = 'Reversed'
            TabOrder = 3
            OnClick = DiscReelCheckBoxClick
          end
          object DiscStepsPerStop: TEdit
            Tag = 2
            Left = 10
            Top = 90
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 4
            OnChange = DiscEditChange
          end
          object DiscInverted: TCheckBox
            Tag = 2
            Left = 12
            Top = 209
            Width = 58
            Height = 21
            Caption = 'Inverted'
            TabOrder = 5
            OnClick = DiscReelCheckBoxClick
          end
          object UpDown13: TUpDown
            Left = 46
            Top = 115
            Width = 17
            Height = 21
            Associate = DiscOffset
            ArrowKeys = False
            Min = -180
            Max = 180
            TabOrder = 6
          end
          object DiscReelNumber: TEdit
            Tag = 12
            Left = 10
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 7
            OnChange = DiscEditChange
          end
          object DiscOptoFlag: TEdit
            Tag = 13
            Left = 10
            Top = 140
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 8
            OnChange = DiscEditChange
          end
          object DiscLamps: TCheckBox
            Tag = 3
            Left = 12
            Top = 192
            Width = 53
            Height = 21
            Caption = 'Lamps'
            TabOrder = 9
            OnClick = DiscReelCheckBoxClick
          end
          object ImageTransparent: TCheckBox
            Tag = 5
            Left = 71
            Top = 209
            Width = 79
            Height = 21
            Caption = 'Transparent'
            TabOrder = 10
            OnClick = DiscReelCheckBoxClick
          end
          object DiscBounce: TEdit
            Tag = 15
            Left = 10
            Top = 165
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 11
            OnChange = DiscEditChange
          end
        end
      end
      object BandReel: TTabSheet1
        Caption = 'Band Reel'
        DoubleBuffered = False
        ImageIndex = 5
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox24: TGroupBox
          Left = 2
          Top = 158
          Width = 147
          Height = 311
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label91: TLabel
            Left = 51
            Top = 44
            Width = 27
            Height = 13
            Caption = 'Stops'
          end
          object Label92: TLabel
            Left = 51
            Top = 69
            Width = 49
            Height = 13
            Caption = 'Half Steps'
          end
          object Label93: TLabel
            Left = 66
            Top = 119
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object Label148: TLabel
            Left = 51
            Top = 19
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label232: TLabel
            Left = 51
            Top = 170
            Width = 45
            Height = 13
            Caption = 'Opto Tab'
          end
          object Label294: TLabel
            Left = 51
            Top = 94
            Width = 23
            Height = 13
            Caption = 'View'
          end
          object Label403: TLabel
            Left = 79
            Top = 254
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label404: TLabel
            Left = 79
            Top = 283
            Width = 43
            Height = 13
            Caption = 'Off Level'
          end
          object Label101: TLabel
            Left = 66
            Top = 144
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object BandReelSteps: TEdit
            Tag = 2
            Left = 10
            Top = 65
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = BandReelEditChange
          end
          object BandReelStops: TEdit
            Tag = 1
            Left = 10
            Top = 40
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 1
            OnChange = BandReelEditChange
          end
          object BandReelOffset: TEdit
            Tag = 3
            Left = 10
            Top = 115
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = BandReelEditChange
          end
          object BandReelReversed: TCheckBox
            Left = 10
            Top = 189
            Width = 71
            Height = 21
            Caption = 'Reversed'
            TabOrder = 3
            OnClick = BandReelCheckBoxClick
          end
          object BandReelVertical: TCheckBox
            Tag = 1
            Left = 10
            Top = 209
            Width = 63
            Height = 21
            Caption = 'Vertical'
            TabOrder = 4
            OnClick = BandReelCheckBoxClick
          end
          object UpDown14: TUpDown
            Left = 46
            Top = 115
            Width = 17
            Height = 21
            Associate = BandReelOffset
            ArrowKeys = False
            Min = -100
            TabOrder = 5
          end
          object BandReelNumber: TEdit
            Tag = 7
            Left = 10
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 6
            OnChange = BandReelEditChange
          end
          object BandOpaque: TCheckBox
            Tag = 3
            Left = 10
            Top = 229
            Width = 63
            Height = 21
            Caption = 'Opaque'
            TabOrder = 7
            OnClick = BandReelCheckBoxClick
          end
          object BandOptoTab: TEdit
            Tag = 5
            Left = 10
            Top = 165
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 8
            OnChange = BandReelEditChange
          end
          object BandReelInverted: TCheckBox
            Tag = 4
            Left = 83
            Top = 189
            Width = 61
            Height = 21
            Caption = 'Inverted'
            TabOrder = 9
            OnClick = BandReelCheckBoxClick
          end
          object BandReelMirrored: TCheckBox
            Tag = 6
            Left = 83
            Top = 209
            Width = 64
            Height = 21
            Caption = 'Mirrored'
            TabOrder = 10
            Visible = False
            OnClick = BandReelCheckBoxClick
          end
          object BandReelView: TEdit
            Tag = 6
            Left = 10
            Top = 90
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 11
            OnChange = BandReelEditChange
          end
          object BandReelMaskType: TComboBox
            Left = 10
            Top = 252
            Width = 60
            Height = 21
            ItemIndex = 0
            TabOrder = 12
            Text = 'Mask 1'
            OnChange = BandReelMaskTypeChange
            Items.Strings = (
              'Mask 1'
              'Mask 2'
              'Mask 3'
              'White')
          end
          object Edit12: TEdit
            Tag = 8
            Left = 10
            Top = 279
            Width = 25
            Height = 21
            MaxLength = 3
            TabOrder = 13
            Text = '0'
            OnChange = BandReelEditChange
          end
          object UpDown50: TUpDown
            Left = 35
            Top = 279
            Width = 16
            Height = 21
            Associate = Edit12
            ArrowKeys = False
            Max = 255
            TabOrder = 14
            Thousands = False
          end
          object BandSpacing: TEdit
            Tag = 9
            Left = 10
            Top = 140
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 15
            Text = '0'
            OnChange = BandReelEditChange
          end
          object UpDown46: TUpDown
            Left = 46
            Top = 140
            Width = 16
            Height = 21
            Associate = BandSpacing
            ArrowKeys = False
            Max = 300
            TabOrder = 16
          end
        end
        object GroupBox25: TGroupBox
          Left = 3
          Top = -1
          Width = 260
          Height = 153
          Caption = 'Lamp Mask'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label189: TLabel
            Left = 96
            Top = 45
            Width = 27
            Height = 13
            Caption = '1 - 20'
          end
          object Label190: TLabel
            Left = 96
            Top = 107
            Width = 33
            Height = 13
            Caption = '21 - 40'
          end
          object Label425: TLabel
            Left = 215
            Top = 43
            Width = 33
            Height = 13
            Caption = '41 - 60'
          end
          object BandReelMask: TImage32
            Tag = 17
            Left = 15
            Top = 20
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object BandReelMask2: TImage32
            Tag = 18
            Left = 15
            Top = 84
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object BandReelMask3: TImage32
            Tag = 19
            Left = 134
            Top = 20
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 2
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
        end
        object GroupBox27: TGroupBox
          Left = 307
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Band'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object BandReelBand: TImgView32
            Tag = 14
            Left = 15
            Top = 20
            Width = 116
            Height = 127
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
        end
        object GroupBox22: TGroupBox
          Left = 155
          Top = 158
          Width = 88
          Height = 77
          Caption = 'Border'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label94: TLabel
            Left = 51
            Top = 49
            Width = 28
            Height = 13
            Caption = 'Width'
          end
          object Label99: TLabel
            Left = 51
            Top = 24
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object BandReelBorderWidth: TEdit
            Tag = 4
            Left = 10
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = BandReelEditChange
          end
          object BandReelBorderColour: TPanel
            Tag = 23
            Left = 10
            Top = 20
            Width = 21
            Height = 21
            Color = clBlack
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox28: TGroupBox
          Left = 290
          Top = 160
          Width = 168
          Height = 383
          Caption = 'Lamps'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object BandReelTest1: TSpeedButton
            Left = 24
            Top = 342
            Width = 27
            Height = 16
            OnMouseDown = BandReelTestMouseDown
            OnMouseUp = BandReelTestMouseUp
          end
          object Label339: TLabel
            Left = 27
            Top = 362
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object BandReelTest2: TSpeedButton
            Tag = 1
            Left = 70
            Top = 342
            Width = 27
            Height = 16
            OnMouseDown = BandReelTestMouseDown
            OnMouseUp = BandReelTestMouseUp
          end
          object Label221: TLabel
            Left = 73
            Top = 362
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object BandReelTest3: TSpeedButton
            Tag = 2
            Left = 116
            Top = 342
            Width = 27
            Height = 16
            OnMouseDown = BandReelTestMouseDown
            OnMouseUp = BandReelTestMouseUp
          end
          object Label222: TLabel
            Left = 119
            Top = 362
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object BandReelLamps: TCheckBox
            Tag = 2
            Left = 10
            Top = 16
            Width = 51
            Height = 21
            Caption = 'Lamps'
            TabOrder = 0
            OnClick = BandReelCheckBoxClick
          end
          object BandReelCustom: TCheckBox
            Tag = 5
            Left = 67
            Top = 20
            Width = 61
            Height = 14
            Caption = 'Custom'
            TabOrder = 1
            OnClick = BandReelCheckBoxClick
          end
          object BandReelLampMask: TTabControl
            Left = 10
            Top = 39
            Width = 148
            Height = 297
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 2
            Tabs.Strings = (
              'Mask1'
              'Mask2'
              'Mask3')
            TabIndex = 0
            OnChange = BandReelLampMaskChange
            object Panel5: TPanel
              Left = 4
              Top = 24
              Width = 140
              Height = 269
              Align = alClient
              BevelOuter = bvNone
              DoubleBuffered = True
              FullRepaint = False
              ParentBackground = False
              ParentDoubleBuffered = False
              TabOrder = 0
              object MaskLabel1: TLabel
                Left = 38
                Top = 11
                Width = 12
                Height = 13
                Caption = '1a'
              end
              object MaskLabel2: TLabel
                Left = 38
                Top = 36
                Width = 12
                Height = 13
                Caption = '2a'
              end
              object MaskLabel3: TLabel
                Left = 38
                Top = 61
                Width = 12
                Height = 13
                Caption = '3a'
              end
              object MaskLabel4: TLabel
                Left = 38
                Top = 86
                Width = 12
                Height = 13
                Caption = '4a'
              end
              object MaskLabel5: TLabel
                Left = 38
                Top = 111
                Width = 12
                Height = 13
                Caption = '5a'
              end
              object MaskLabel6: TLabel
                Left = 38
                Top = 136
                Width = 12
                Height = 13
                Caption = '6a'
              end
              object MaskLabel7: TLabel
                Left = 38
                Top = 161
                Width = 12
                Height = 13
                Caption = '7a'
              end
              object MaskLabel8: TLabel
                Left = 38
                Top = 186
                Width = 12
                Height = 13
                Caption = '8a'
              end
              object MaskLabel9: TLabel
                Left = 38
                Top = 211
                Width = 12
                Height = 13
                Caption = '9a'
              end
              object MaskLabel10: TLabel
                Left = 38
                Top = 236
                Width = 18
                Height = 13
                Caption = '10a'
              end
              object MaskLabel11: TLabel
                Left = 90
                Top = 11
                Width = 12
                Height = 13
                Caption = '1b'
              end
              object MaskLabel12: TLabel
                Left = 90
                Top = 36
                Width = 12
                Height = 13
                Caption = '2b'
              end
              object MaskLabel13: TLabel
                Left = 90
                Top = 61
                Width = 12
                Height = 13
                Caption = '3b'
              end
              object MaskLabel14: TLabel
                Left = 90
                Top = 86
                Width = 12
                Height = 13
                Caption = '4b'
              end
              object MaskLabel15: TLabel
                Left = 90
                Top = 111
                Width = 12
                Height = 13
                Caption = '5b'
              end
              object MaskLabel16: TLabel
                Left = 90
                Top = 136
                Width = 12
                Height = 13
                Caption = '6b'
              end
              object MaskLabel17: TLabel
                Left = 90
                Top = 161
                Width = 12
                Height = 13
                Caption = '7b'
              end
              object MaskLabel18: TLabel
                Left = 90
                Top = 186
                Width = 12
                Height = 13
                Caption = '8b'
              end
              object MaskLabel19: TLabel
                Left = 90
                Top = 211
                Width = 12
                Height = 13
                Caption = '9b'
              end
              object MaskLabel20: TLabel
                Left = 90
                Top = 236
                Width = 18
                Height = 13
                Caption = '10b'
              end
              object BandReelLamp1: TEdit
                Left = 8
                Top = 8
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 0
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp2: TEdit
                Tag = 1
                Left = 8
                Top = 33
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 1
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp3: TEdit
                Tag = 2
                Left = 8
                Top = 58
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 2
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp4: TEdit
                Tag = 3
                Left = 8
                Top = 83
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 3
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp5: TEdit
                Tag = 4
                Left = 8
                Top = 108
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 4
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp6: TEdit
                Tag = 5
                Left = 8
                Top = 133
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 5
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp7: TEdit
                Tag = 6
                Left = 8
                Top = 158
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 6
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp8: TEdit
                Tag = 7
                Left = 8
                Top = 183
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 7
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp9: TEdit
                Tag = 8
                Left = 8
                Top = 208
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 8
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp10: TEdit
                Tag = 9
                Left = 8
                Top = 233
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 9
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp11: TEdit
                Tag = 10
                Left = 60
                Top = 8
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 10
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp12: TEdit
                Tag = 11
                Left = 60
                Top = 33
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 11
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp13: TEdit
                Tag = 12
                Left = 60
                Top = 58
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 12
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp14: TEdit
                Tag = 13
                Left = 60
                Top = 83
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 13
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp15: TEdit
                Tag = 14
                Left = 60
                Top = 108
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 14
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp16: TEdit
                Tag = 15
                Left = 60
                Top = 133
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 15
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp17: TEdit
                Tag = 16
                Left = 60
                Top = 158
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 16
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp18: TEdit
                Tag = 17
                Left = 60
                Top = 183
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 17
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp19: TEdit
                Tag = 18
                Left = 60
                Top = 208
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 18
                OnChange = BandReelLamp1Change
              end
              object BandReelLamp20: TEdit
                Tag = 19
                Left = 60
                Top = 233
                Width = 28
                Height = 21
                MaxLength = 3
                TabOrder = 19
                OnChange = BandReelLamp1Change
              end
            end
          end
        end
      end
      object Alpha: TTabSheet1
        Caption = 'Alpha'
        DoubleBuffered = False
        ImageIndex = 6
        ParentDoubleBuffered = False
        Color = clBtnFace
        object AlphaGroupBox: TGroupBox
          Left = 2
          Top = 6
          Width = 449
          Height = 153
          Caption = 'Bitmap'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object AlphaImage: TImgView32
            Left = 15
            Top = 15
            Width = 421
            Height = 56
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
          object SizedImage: TImgView32
            Left = 15
            Top = 85
            Width = 421
            Height = 56
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 1
          end
        end
        object GroupBox19: TGroupBox
          Left = 2
          Top = 165
          Width = 141
          Height = 150
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label50: TLabel
            Left = 51
            Top = 75
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object Label48: TLabel
            Left = 51
            Top = 100
            Width = 52
            Height = 13
            Caption = 'Digit Width'
          end
          object Label49: TLabel
            Left = 51
            Top = 125
            Width = 40
            Height = 13
            Caption = 'Columns'
          end
          object Label145: TLabel
            Left = 51
            Top = 25
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object AlphaReversed: TCheckBox
            Left = 10
            Top = 47
            Width = 71
            Height = 21
            Caption = 'Reversed'
            TabOrder = 0
            OnClick = AlphaReversedClick
          end
          object AlphaColour: TPanel
            Tag = 1
            Left = 10
            Top = 70
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object AlphaColumns: TEdit
            Tag = 1
            Left = 10
            Top = 120
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 2
            OnChange = AlphaEditChange
          end
          object AlphaDigitWidth: TEdit
            Left = 10
            Top = 95
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 3
            OnChange = AlphaEditChange
          end
          object AlphaNumber: TEdit
            Tag = 2
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 4
            OnChange = AlphaEditChange
          end
        end
      end
      object SevenSegment: TTabSheet1
        Caption = 'Seven Segment'
        DoubleBuffered = False
        ImageIndex = 7
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox20: TGroupBox
          Left = 2
          Top = 8
          Width = 239
          Height = 350
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label61: TLabel
            Left = 36
            Top = 154
            Width = 92
            Height = 13
            Caption = 'Segment On Colour'
          end
          object Label62: TLabel
            Left = 36
            Top = 179
            Width = 92
            Height = 13
            Caption = 'Segment Off Colour'
          end
          object Label64: TLabel
            Left = 36
            Top = 204
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label65: TLabel
            Left = 67
            Top = 252
            Width = 49
            Height = 13
            Caption = 'Thickness'
          end
          object Label66: TLabel
            Left = 67
            Top = 277
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object Label67: TLabel
            Left = 67
            Top = 302
            Width = 64
            Height = 13
            Caption = 'Horz Spacing'
          end
          object Label68: TLabel
            Left = 67
            Top = 327
            Width = 61
            Height = 13
            Caption = 'Vert Spacing'
          end
          object Label69: TLabel
            Left = 51
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label116: TLabel
            Left = 203
            Top = 279
            Width = 24
            Height = 13
            Caption = 'Slant'
          end
          object Label152: TLabel
            Left = 203
            Top = 303
            Width = 25
            Height = 13
            Caption = 'Chop'
          end
          object Label166: TLabel
            Left = 203
            Top = 327
            Width = 31
            Height = 13
            Caption = 'Centre'
          end
          object Label171: TLabel
            Left = 203
            Top = 255
            Width = 27
            Height = 13
            Caption = 'Angle'
          end
          object Label238: TLabel
            Left = 71
            Top = 117
            Width = 24
            Height = 13
            Caption = 'Type'
          end
          object Label242: TLabel
            Left = 203
            Top = 230
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object SegmentDPRight: TCheckBox
            Left = 7
            Top = 48
            Width = 69
            Height = 17
            Caption = 'DP Right'
            TabOrder = 0
            OnClick = SegmentClick
          end
          object SegmentDPOn: TCheckBox
            Tag = 1
            Left = 7
            Top = 68
            Width = 58
            Height = 17
            Caption = 'DP On'
            TabOrder = 1
            OnClick = SegmentClick
          end
          object Segment16: TCheckBox
            Tag = 2
            Left = 7
            Top = 88
            Width = 86
            Height = 17
            Caption = '16 Segment'
            TabOrder = 2
            OnClick = SegmentClick
          end
          object SegmentBackgroundColour: TPanel
            Left = 7
            Top = 200
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object SegmentOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 175
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object SegmentOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 150
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
          object SegmentThickness: TEdit
            Left = 7
            Top = 248
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 6
            Text = '1'
            OnChange = SegmentEditChange
          end
          object SegmentSpacing: TEdit
            Tag = 1
            Left = 7
            Top = 273
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 7
            Text = '0'
            OnChange = SegmentEditChange
          end
          object SegmentHorzSpacing: TEdit
            Tag = 2
            Left = 7
            Top = 298
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 8
            Text = '0'
            OnChange = SegmentEditChange
          end
          object SegmentVertSpacing: TEdit
            Tag = 3
            Left = 7
            Top = 323
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 9
            Text = '0'
            OnChange = SegmentEditChange
          end
          object SegmentNumber: TEdit
            Tag = 4
            Left = 7
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 10
            OnChange = SegmentEditChange
          end
          object SegmentSlope: TEdit
            Tag = 21
            Left = 143
            Top = 275
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 11
            Text = '0'
            OnChange = SegmentEditChange
          end
          object UpDown15: TUpDown
            Left = 43
            Top = 248
            Width = 17
            Height = 21
            Associate = SegmentThickness
            ArrowKeys = False
            Min = 1
            Position = 1
            TabOrder = 12
          end
          object UpDown16: TUpDown
            Left = 43
            Top = 273
            Width = 17
            Height = 21
            Associate = SegmentSpacing
            ArrowKeys = False
            TabOrder = 13
          end
          object UpDown17: TUpDown
            Left = 43
            Top = 298
            Width = 17
            Height = 21
            Associate = SegmentHorzSpacing
            ArrowKeys = False
            Max = 1000
            TabOrder = 14
          end
          object UpDown18: TUpDown
            Left = 43
            Top = 323
            Width = 17
            Height = 21
            Associate = SegmentVertSpacing
            ArrowKeys = False
            Max = 1000
            TabOrder = 15
          end
          object UpDown19: TUpDown
            Left = 179
            Top = 275
            Width = 17
            Height = 21
            Associate = SegmentSlope
            ArrowKeys = False
            Min = -20
            Max = 20
            TabOrder = 16
          end
          object SegmentZeroOn: TCheckBox
            Tag = 4
            Left = 87
            Top = 88
            Width = 66
            Height = 17
            Caption = 'Zero On'
            TabOrder = 17
            OnClick = SegmentClick
          end
          object Chop: TEdit
            Tag = 22
            Left = 143
            Top = 299
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 18
            Text = '0'
            OnChange = SegmentEditChange
          end
          object UpDown20: TUpDown
            Left = 179
            Top = 299
            Width = 17
            Height = 21
            Associate = Chop
            ArrowKeys = False
            TabOrder = 19
          end
          object Edit1: TEdit
            Tag = 23
            Left = 143
            Top = 323
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 20
            Text = '0'
            OnChange = SegmentEditChange
          end
          object UpDown21: TUpDown
            Left = 179
            Top = 323
            Width = 17
            Height = 21
            Associate = Edit1
            ArrowKeys = False
            TabOrder = 21
          end
          object SegmentAutoDP: TCheckBox
            Tag = 6
            Left = 87
            Top = 68
            Width = 66
            Height = 17
            Caption = 'Auto DP'
            TabOrder = 22
            OnClick = SegmentClick
          end
          object Edit6: TEdit
            Tag = 24
            Left = 143
            Top = 251
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 23
            Text = '0'
            OnChange = SegmentEditChange
          end
          object UpDown31: TUpDown
            Left = 179
            Top = 251
            Width = 17
            Height = 21
            Associate = Edit6
            ArrowKeys = False
            Min = -90
            Max = 90
            TabOrder = 24
          end
          object SegmentStyle: TComboBox
            Left = 7
            Top = 114
            Width = 58
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ItemIndex = 0
            ParentDoubleBuffered = False
            TabOrder = 25
            Text = 'Style 1'
            OnChange = SegmentStyleChange
            Items.Strings = (
              'Style 1'
              'Style 2'
              'Style 3')
          end
          object Edit10: TEdit
            Tag = 25
            Left = 143
            Top = 226
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 26
            Text = '0'
            OnChange = SegmentEditChange
          end
          object UpDown40: TUpDown
            Left = 179
            Top = 226
            Width = 17
            Height = 21
            Associate = Edit10
            ArrowKeys = False
            Min = -90
            Max = 90
            TabOrder = 27
          end
          object DigitAlpha: TCheckBox
            Tag = 8
            Left = 87
            Top = 48
            Width = 54
            Height = 17
            Caption = 'Alpha'
            TabOrder = 28
            OnClick = SegmentClick
          end
          object SegmentDPOff: TCheckBox
            Tag = 9
            Left = 153
            Top = 48
            Width = 53
            Height = 17
            Caption = 'DP Off'
            TabOrder = 29
            OnClick = SegmentClick
          end
        end
        object GroupBox21: TGroupBox
          Left = 247
          Top = 6
          Width = 189
          Height = 350
          Caption = 'Lamps'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label70: TLabel
            Left = 51
            Top = 54
            Width = 6
            Height = 13
            Caption = '1'
          end
          object Label71: TLabel
            Left = 51
            Top = 79
            Width = 6
            Height = 13
            Caption = '2'
          end
          object Label72: TLabel
            Left = 51
            Top = 104
            Width = 6
            Height = 13
            Caption = '3'
          end
          object Label73: TLabel
            Left = 51
            Top = 129
            Width = 6
            Height = 13
            Caption = '4'
          end
          object Label74: TLabel
            Left = 51
            Top = 154
            Width = 6
            Height = 13
            Caption = '5'
          end
          object Label75: TLabel
            Left = 51
            Top = 179
            Width = 6
            Height = 13
            Caption = '6'
          end
          object Label76: TLabel
            Left = 51
            Top = 204
            Width = 6
            Height = 13
            Caption = '7'
          end
          object Label77: TLabel
            Left = 51
            Top = 229
            Width = 6
            Height = 13
            Caption = '8'
          end
          object Label78: TLabel
            Left = 111
            Top = 54
            Width = 6
            Height = 13
            Caption = '9'
          end
          object Label79: TLabel
            Left = 111
            Top = 79
            Width = 12
            Height = 13
            Caption = '10'
          end
          object Label80: TLabel
            Left = 111
            Top = 104
            Width = 12
            Height = 13
            Caption = '11'
          end
          object Label81: TLabel
            Left = 111
            Top = 129
            Width = 12
            Height = 13
            Caption = '12'
          end
          object Label82: TLabel
            Left = 111
            Top = 154
            Width = 12
            Height = 13
            Caption = '13'
          end
          object Label83: TLabel
            Left = 111
            Top = 179
            Width = 12
            Height = 13
            Caption = '14'
          end
          object Label84: TLabel
            Left = 111
            Top = 204
            Width = 12
            Height = 13
            Caption = '15'
          end
          object Label85: TLabel
            Left = 111
            Top = 229
            Width = 12
            Height = 13
            Caption = '16'
          end
          object SevenSegmentTest: TSpeedButton
            Left = 16
            Top = 317
            Width = 29
            Height = 20
            AllowAllUp = True
            GroupIndex = 1
            Caption = 'Test'
            OnClick = SevenSegmentTestClick
          end
          object Fill8: TSpeedButton
            Tag = 8
            Left = 16
            Top = 252
            Width = 25
            Height = 20
            AllowAllUp = True
            Caption = 'Fill'
            OnClick = FillClick
          end
          object Fill16: TSpeedButton
            Tag = 16
            Left = 74
            Top = 252
            Width = 25
            Height = 20
            AllowAllUp = True
            Caption = 'Fill'
            OnClick = FillClick
          end
          object Clear: TSpeedButton
            Tag = 16
            Left = 140
            Top = 252
            Width = 33
            Height = 20
            AllowAllUp = True
            Caption = 'Clear'
            OnClick = ClearClick
          end
          object Label262: TLabel
            Left = 45
            Top = 281
            Width = 47
            Height = 13
            Caption = 'Increment'
          end
          object SegmentProgrammable: TCheckBox
            Tag = 3
            Left = 7
            Top = 20
            Width = 94
            Height = 26
            Caption = 'Programmable'
            TabOrder = 0
            OnClick = SegmentClick
          end
          object SegmentLamp1: TEdit
            Tag = 5
            Left = 10
            Top = 50
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = SegmentEditChange
          end
          object SegmentLamp2: TEdit
            Tag = 6
            Left = 10
            Top = 75
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = SegmentEditChange
          end
          object SegmentLamp3: TEdit
            Tag = 7
            Left = 10
            Top = 100
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 3
            OnChange = SegmentEditChange
          end
          object SegmentLamp4: TEdit
            Tag = 8
            Left = 10
            Top = 125
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 4
            OnChange = SegmentEditChange
          end
          object SegmentLamp5: TEdit
            Tag = 9
            Left = 10
            Top = 150
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 5
            OnChange = SegmentEditChange
          end
          object SegmentLamp6: TEdit
            Tag = 10
            Left = 10
            Top = 175
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 6
            OnChange = SegmentEditChange
          end
          object SegmentLamp7: TEdit
            Tag = 11
            Left = 10
            Top = 200
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 7
            OnChange = SegmentEditChange
          end
          object SegmentLamp8: TEdit
            Tag = 12
            Left = 10
            Top = 225
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 8
            OnChange = SegmentEditChange
          end
          object SegmentLamp9: TEdit
            Tag = 13
            Left = 70
            Top = 50
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 9
            OnChange = SegmentEditChange
          end
          object SegmentLamp10: TEdit
            Tag = 14
            Left = 70
            Top = 75
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 10
            OnChange = SegmentEditChange
          end
          object SegmentLamp11: TEdit
            Tag = 15
            Left = 70
            Top = 100
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 11
            OnChange = SegmentEditChange
          end
          object SegmentLamp12: TEdit
            Tag = 16
            Left = 70
            Top = 125
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 12
            OnChange = SegmentEditChange
          end
          object SegmentLamp13: TEdit
            Tag = 17
            Left = 70
            Top = 150
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 13
            OnChange = SegmentEditChange
          end
          object SegmentLamp14: TEdit
            Tag = 18
            Left = 70
            Top = 175
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 14
            OnChange = SegmentEditChange
          end
          object SegmentLamp15: TEdit
            Tag = 19
            Left = 70
            Top = 200
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 15
            OnChange = SegmentEditChange
          end
          object SegmentLamp16: TEdit
            Tag = 20
            Left = 70
            Top = 225
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 16
            OnChange = SegmentEditChange
          end
          object Increment: TEdit
            Left = 16
            Top = 278
            Width = 23
            Height = 21
            MaxLength = 2
            TabOrder = 17
            Text = '1'
          end
        end
      end
      object None: TTabSheet1
        Caption = 'None'
        DoubleBuffered = False
        ImageIndex = 8
        ParentDoubleBuffered = False
        Color = clBtnFace
        object Label107: TLabel
          Left = 170
          Top = 160
          Width = 99
          Height = 13
          Caption = 'No Properties to edit '
        end
      end
      object Bitmap: TTabSheet1
        Caption = 'Bitmap'
        DoubleBuffered = False
        ImageIndex = 9
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox17: TGroupBox
          Left = 2
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Image'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object BitmapImage: TImage32
            Left = 10
            Top = 15
            Width = 126
            Height = 126
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
          end
        end
        object StretchFilter: TRadioGroup
          Left = 3
          Top = 215
          Width = 89
          Height = 121
          Caption = 'Stretch Filter'
          DoubleBuffered = True
          ItemIndex = 2
          Items.Strings = (
            'Nearest'
            'Draft'
            'Linear'
            'Cosine'
            'Spline'
            'Lanczos'
            'Mitchell')
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          OnClick = StretchFilterClick
        end
        object GroupBox48: TGroupBox
          Left = 3
          Top = 158
          Width = 146
          Height = 51
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object BitmapTransparent: TCheckBox
            Left = 8
            Top = 15
            Width = 81
            Height = 17
            Caption = 'Transparent'
            Color = clBtnFace
            ParentColor = False
            TabOrder = 0
            OnClick = BitmapCheckBoxClick
          end
          object BitmapCustomTransparentColour: TCheckBox
            Tag = 1
            Left = 8
            Top = 34
            Width = 0
            Height = 0
            Caption = 'Custom Trans Colour'
            Color = clBtnFace
            ParentColor = False
            TabOrder = 1
            OnClick = BitmapCheckBoxClick
          end
        end
      end
      object Label: TTabSheet1
        Caption = 'Label'
        DoubleBuffered = False
        ImageIndex = 10
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox23: TGroupBox
          Left = 2
          Top = 195
          Width = 156
          Height = 152
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object LabelLamp: TLabel
            Left = 46
            Top = 22
            Width = 26
            Height = 13
            Caption = 'Lamp'
          end
          object Label53: TLabel
            Left = 46
            Top = 69
            Width = 54
            Height = 13
            Caption = 'Text Colour'
          end
          object Label54: TLabel
            Left = 46
            Top = 94
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object LabelTest: TSpeedButton
            Left = 5
            Top = 125
            Width = 21
            Height = 16
            AllowAllUp = True
            OnMouseDown = LabelTestMouseDown
            OnMouseUp = LabelTestMouseUp
          end
          object Label201: TLabel
            Left = 46
            Top = 128
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object LabLamp: TEdit
            Left = 5
            Top = 20
            Width = 36
            Height = 21
            TabOrder = 0
            OnChange = LampNumberChange
          end
          object LabelTransparent: TCheckBox
            Left = 5
            Top = 38
            Width = 101
            Height = 25
            Caption = '        Transparent'
            TabOrder = 1
            OnClick = LabelTransparentClick
          end
          object LabelTextColour: TPanel
            Tag = 14
            Left = 5
            Top = 63
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object LabelBackgroundColour: TPanel
            Left = 5
            Top = 90
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object Frame: TTabSheet1
        Caption = 'Frame'
        DoubleBuffered = False
        ImageIndex = 11
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox29: TGroupBox
          Left = 2
          Top = 195
          Width = 156
          Height = 78
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label106: TLabel
            Left = 96
            Top = 24
            Width = 31
            Height = 13
            Caption = 'Shape'
          end
          object Label109: TLabel
            Left = 96
            Top = 49
            Width = 27
            Height = 13
            Caption = 'Bevel'
          end
          object FrameShape: TComboBox
            Left = 10
            Top = 20
            Width = 81
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 0
            OnChange = FrameChange
            Items.Strings = (
              'Box'
              'Frame'
              'Top Line'
              'Bottom Line'
              'Left Line'
              'Right Line')
          end
          object FrameStyle: TComboBox
            Tag = 1
            Left = 10
            Top = 45
            Width = 81
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 1
            OnChange = FrameChange
            Items.Strings = (
              'Lowered'
              'Raised')
          end
        end
      end
      object AceMatrix: TTabSheet1
        Caption = 'Ace Matrix'
        DoubleBuffered = False
        ImageIndex = 12
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox40: TGroupBox
          Left = 2
          Top = 170
          Width = 149
          Height = 176
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label135: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label136: TLabel
            Left = 49
            Top = 98
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label139: TLabel
            Left = 49
            Top = 125
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label282: TLabel
            Left = 49
            Top = 152
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object AceSize: TEdit
            Left = 5
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = ACEEditChange
          end
          object AceOnColour: TPanel
            Tag = 2
            Left = 5
            Top = 94
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object AceFlip180: TCheckBox
            Left = 5
            Top = 47
            Width = 91
            Height = 21
            Caption = '         Flip 180'
            TabOrder = 2
            OnClick = AceFlipClick
          end
          object AceOffColour: TPanel
            Tag = 1
            Left = 5
            Top = 121
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object AceVertical: TCheckBox
            Tag = 1
            Left = 5
            Top = 69
            Width = 98
            Height = 21
            Caption = '         Vertical'
            TabOrder = 4
            OnClick = AceFlipClick
          end
          object AceBGColour: TPanel
            Left = 5
            Top = 148
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object CheckBox: TTabSheet1
        Caption = 'CheckBox'
        DoubleBuffered = False
        ImageIndex = 13
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox30: TGroupBox
          Left = 2
          Top = 272
          Width = 146
          Height = 76
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label110: TLabel
            Left = 51
            Top = 49
            Width = 54
            Height = 13
            Caption = 'Text Colour'
          end
          object Label111: TLabel
            Left = 51
            Top = 18
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object CheckboxTextColour: TPanel
            Tag = 14
            Left = 7
            Top = 45
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 0
            OnMouseDown = ColourMouseDown
          end
          object CheckboxNumber: TEdit
            Left = 7
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = CheckboxEditChange
          end
        end
      end
      object LED: TTabSheet1
        Caption = 'LED'
        DoubleBuffered = False
        ImageIndex = 14
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox31: TGroupBox
          Left = 2
          Top = 230
          Width = 149
          Height = 143
          Caption = 'Colour / Style'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label112: TLabel
            Left = 31
            Top = 24
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label113: TLabel
            Left = 31
            Top = 49
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label118: TLabel
            Left = 88
            Top = 115
            Width = 23
            Height = 13
            Caption = 'Style'
          end
          object LEDOnColour: TPanel
            Tag = 2
            Left = 5
            Top = 20
            Width = 21
            Height = 21
            Color = clRed
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 0
            OnMouseDown = ColourMouseDown
          end
          object LEDOffColour: TPanel
            Tag = 1
            Left = 5
            Top = 45
            Width = 21
            Height = 21
            Color = clMaroon
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object LEDStyle: TComboBox
            Tag = 1
            Left = 6
            Top = 109
            Width = 76
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 2
            OnChange = LEDComboChange
            Items.Strings = (
              'Round'
              'Square')
          end
          object LEDNoOutline: TCheckBox
            Tag = 1
            Left = 6
            Top = 68
            Width = 103
            Height = 17
            Caption = '   No Outline'
            TabOrder = 3
            OnClick = LEDLedClick
          end
          object LEDNoShadow: TCheckBox
            Tag = 2
            Left = 6
            Top = 86
            Width = 103
            Height = 17
            Caption = '   No Shadow'
            TabOrder = 4
            OnClick = LEDLedClick
          end
        end
        object GroupBox32: TGroupBox
          Left = 2
          Top = 77
          Width = 149
          Height = 147
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label115: TLabel
            Left = 46
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label108: TLabel
            Left = 47
            Top = 82
            Width = 21
            Height = 13
            Caption = 'Digit'
          end
          object Label114: TLabel
            Left = 100
            Top = 109
            Width = 42
            Height = 13
            Caption = 'Segment'
          end
          object LEDNumber: TEdit
            Left = 5
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = LEDEditChange
          end
          object LEDLed: TCheckBox
            Left = 6
            Top = 47
            Width = 78
            Height = 17
            Caption = '        Led'
            TabOrder = 1
            OnClick = LEDLedClick
          end
          object LEDDigit: TEdit
            Tag = 1
            Left = 6
            Top = 78
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 2
            OnChange = LEDEditChange
          end
          object LEDSegment: TComboBox
            Left = 3
            Top = 103
            Width = 91
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 3
            OnChange = LEDComboChange
            Items.Strings = (
              'Top'
              'Top Right'
              'Bottom Right'
              'Bottom'
              'Bottom Left'
              'Top Left'
              'Centre'
              'DP')
          end
        end
      end
      object BFMAlpha: TTabSheet1
        Caption = 'BFM Alpha'
        DoubleBuffered = False
        ImageIndex = 15
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox34: TGroupBox
          Left = 2
          Top = 6
          Width = 449
          Height = 153
          Caption = 'Bitmap'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object BFMImage: TImgView32
            Left = 15
            Top = 15
            Width = 421
            Height = 56
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
        end
        object GroupBox36: TGroupBox
          Left = 2
          Top = 200
          Width = 141
          Height = 150
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label121: TLabel
            Left = 51
            Top = 50
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object Label122: TLabel
            Left = 51
            Top = 100
            Width = 52
            Height = 13
            Caption = 'Digit Width'
          end
          object Label123: TLabel
            Left = 51
            Top = 125
            Width = 40
            Height = 13
            Caption = 'Columns'
          end
          object Label124: TLabel
            Left = 71
            Top = 75
            Width = 43
            Height = 13
            Caption = 'Off Level'
          end
          object BFMReversed: TCheckBox
            Left = 10
            Top = 22
            Width = 91
            Height = 21
            Caption = '        Reversed'
            TabOrder = 0
            OnClick = BFMReversedClick
          end
          object BFMColour: TPanel
            Tag = 2
            Left = 10
            Top = 45
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BFMColumns: TEdit
            Tag = 1
            Left = 10
            Top = 120
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 2
            OnChange = BFMDigitEditChange
          end
          object BFMDigitWidth: TEdit
            Left = 10
            Top = 95
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 3
            OnChange = BFMDigitEditChange
          end
          object BFMOff: TEdit
            Tag = 2
            Left = 10
            Top = 70
            Width = 36
            Height = 21
            TabOrder = 4
            Text = '0'
            OnChange = BFMDigitEditChange
          end
          object BFMOffLevel: TUpDown
            Left = 46
            Top = 70
            Width = 16
            Height = 21
            Associate = BFMOff
            Max = 255
            TabOrder = 5
          end
        end
      end
      object DotMatrix: TTabSheet1
        Caption = 'Dot Matrix'
        DoubleBuffered = False
        ImageIndex = 16
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox35: TGroupBox
          Left = 3
          Top = 216
          Width = 139
          Height = 130
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label100: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label117: TLabel
            Left = 34
            Top = 54
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label119: TLabel
            Left = 34
            Top = 80
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label120: TLabel
            Left = 34
            Top = 104
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object DotMatrixSize: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = DotMatrixSizeChange
          end
          object DotOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object DotOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 75
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object DotBackColour: TPanel
            Left = 7
            Top = 100
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object DotAlpha: TTabSheet1
        Caption = 'Dot Alpha'
        DoubleBuffered = False
        ImageIndex = 17
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox38: TGroupBox
          Left = 3
          Top = 118
          Width = 151
          Height = 228
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label129: TLabel
            Left = 50
            Top = 49
            Width = 30
            Height = 13
            Caption = 'X Size'
          end
          object Label130: TLabel
            Left = 50
            Top = 154
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label138: TLabel
            Left = 50
            Top = 74
            Width = 30
            Height = 13
            Caption = 'Y Size'
          end
          object Label128: TLabel
            Left = 50
            Top = 99
            Width = 59
            Height = 13
            Caption = 'Dot Spacing'
          end
          object Label131: TLabel
            Left = 50
            Top = 124
            Width = 63
            Height = 13
            Caption = 'Digit Spacing'
          end
          object Label173: TLabel
            Left = 50
            Top = 178
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label174: TLabel
            Left = 50
            Top = 202
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label236: TLabel
            Left = 50
            Top = 22
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object DotAlphaXSize: TEdit
            Left = 9
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = DotAlphaSizeChange
          end
          object DotAlphaOnColour: TPanel
            Tag = 2
            Left = 6
            Top = 150
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object DotAlphaYSize: TEdit
            Tag = 1
            Left = 9
            Top = 70
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = DotAlphaSizeChange
          end
          object DotAlphaDotSpacing: TEdit
            Tag = 2
            Left = 9
            Top = 95
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 3
            Text = '1'
            OnChange = DotAlphaSizeChange
          end
          object DotAlphaDigitSpacing: TEdit
            Tag = 3
            Left = 9
            Top = 120
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 4
            Text = '1'
            OnChange = DotAlphaSizeChange
          end
          object DotAlphaOffColour: TPanel
            Tag = 1
            Left = 6
            Top = 174
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
          object DotAlphaBackColour: TPanel
            Left = 6
            Top = 198
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 6
            OnMouseDown = ColourMouseDown
          end
          object DotAlphaNumber: TEdit
            Tag = 4
            Left = 9
            Top = 18
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 7
            Text = '1'
            OnChange = DotAlphaSizeChange
          end
        end
      end
      object ProconnMatrix: TTabSheet1
        Caption = 'Proconn Matrix'
        DoubleBuffered = False
        ImageIndex = 18
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox37: TGroupBox
          Left = 2
          Top = 214
          Width = 153
          Height = 132
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label125: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label126: TLabel
            Left = 51
            Top = 53
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label290: TLabel
            Left = 51
            Top = 80
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label291: TLabel
            Left = 51
            Top = 107
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object ProconnSize: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = ProconnSizeChange
          end
          object ProconnOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 50
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object ProconnOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 77
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object ProconnBGColour: TPanel
            Left = 7
            Top = 104
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object EpochAlpha: TTabSheet1
        Caption = 'Epoch Alpha'
        DoubleBuffered = False
        ImageIndex = 19
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox39: TGroupBox
          Left = 0
          Top = 144
          Width = 155
          Height = 202
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label133: TLabel
            Left = 51
            Top = 24
            Width = 30
            Height = 13
            Caption = 'X Size'
          end
          object Label134: TLabel
            Left = 51
            Top = 125
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label137: TLabel
            Left = 51
            Top = 49
            Width = 30
            Height = 13
            Caption = 'Y Size'
          end
          object Label127: TLabel
            Left = 51
            Top = 74
            Width = 59
            Height = 13
            Caption = 'Dot Spacing'
          end
          object Label132: TLabel
            Left = 51
            Top = 99
            Width = 63
            Height = 13
            Caption = 'Digit Spacing'
          end
          object Label175: TLabel
            Left = 51
            Top = 149
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label176: TLabel
            Left = 51
            Top = 173
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object EpochAlphaXSize: TEdit
            Left = 5
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = EpochAlphaSizeChange
          end
          object EpochAlphaOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 121
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object EpochAlphaYSize: TEdit
            Tag = 1
            Left = 5
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = EpochAlphaSizeChange
          end
          object EpochAlphaDotSpacing: TEdit
            Tag = 2
            Left = 5
            Top = 70
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 3
            Text = '1'
            OnChange = EpochAlphaSizeChange
          end
          object EpochAlphaDigitSpacing: TEdit
            Tag = 3
            Left = 5
            Top = 95
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 4
            Text = '1'
            OnChange = EpochAlphaSizeChange
          end
          object EpochAlphaOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 145
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
          object EpochAlphaBackColour: TPanel
            Left = 7
            Top = 169
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 6
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object BFMLed: TTabSheet1
        Caption = 'BFM Led'
        DoubleBuffered = False
        ImageIndex = 20
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox41: TGroupBox
          Left = 2
          Top = 152
          Width = 139
          Height = 194
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label140: TLabel
            Left = 51
            Top = 24
            Width = 30
            Height = 13
            Caption = 'X Size'
          end
          object Label141: TLabel
            Left = 51
            Top = 123
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label142: TLabel
            Left = 51
            Top = 49
            Width = 30
            Height = 13
            Caption = 'Y Size'
          end
          object Label144: TLabel
            Left = 51
            Top = 74
            Width = 63
            Height = 13
            Caption = 'Digit Spacing'
          end
          object Label168: TLabel
            Left = 51
            Top = 147
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label169: TLabel
            Left = 51
            Top = 171
            Width = 58
            Height = 13
            Caption = 'Back Colour'
          end
          object Label149: TLabel
            Left = 51
            Top = 97
            Width = 44
            Height = 13
            Caption = 'LED Size'
          end
          object BFMSizeX: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = BFMEditChange
          end
          object BFMOnColour: TPanel
            Tag = 2
            Left = 10
            Top = 119
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BFMSizeY: TEdit
            Tag = 1
            Left = 10
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = BFMEditChange
          end
          object BFMDigitSpacing: TEdit
            Tag = 2
            Left = 10
            Top = 70
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 3
            Text = '1'
            OnChange = BFMEditChange
          end
          object BFMOffColour: TPanel
            Tag = 1
            Left = 10
            Top = 143
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object BFMBackColour: TPanel
            Left = 10
            Top = 167
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
          object BFMLEDSize: TEdit
            Tag = 3
            Left = 10
            Top = 93
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 6
            Text = '1'
            OnChange = BFMEditChange
          end
        end
      end
      object Video: TTabSheet1
        Caption = 'Video'
        DoubleBuffered = False
        ImageIndex = 21
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox50: TGroupBox
          Left = 13
          Top = 219
          Width = 136
          Height = 100
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label240: TLabel
            Left = 51
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label269: TLabel
            Left = 65
            Top = 49
            Width = 48
            Height = 13
            Caption = 'Left Skew'
          end
          object Label272: TLabel
            Left = 65
            Top = 73
            Width = 55
            Height = 13
            Caption = 'Right Skew'
          end
          object VideoNumber: TEdit
            Left = 5
            Top = 21
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 1
            ParentDoubleBuffered = False
            TabOrder = 0
            Text = '1'
            OnChange = VideoEditChange
          end
          object LeftSkew: TEdit
            Tag = 1
            Left = 5
            Top = 46
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 3
            ParentDoubleBuffered = False
            TabOrder = 1
            Text = '0'
            OnChange = VideoEditChange
          end
          object RightSkew: TEdit
            Tag = 2
            Left = 5
            Top = 70
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 3
            ParentDoubleBuffered = False
            TabOrder = 2
            Text = '0'
            OnChange = VideoEditChange
          end
          object UpDown5: TUpDown
            Left = 41
            Top = 46
            Width = 16
            Height = 21
            Associate = LeftSkew
            TabOrder = 3
          end
          object UpDown42: TUpDown
            Left = 41
            Top = 70
            Width = 16
            Height = 21
            Associate = RightSkew
            Min = -100
            Max = 0
            TabOrder = 4
          end
        end
      end
      object AlphaNew: TTabSheet1
        Caption = 'Alpha New'
        DoubleBuffered = False
        ImageIndex = 22
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox42: TGroupBox
          Left = 2
          Top = 94
          Width = 318
          Height = 253
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label155: TLabel
            Left = 172
            Top = 35
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label156: TLabel
            Left = 172
            Top = 57
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label157: TLabel
            Left = 172
            Top = 81
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label158: TLabel
            Left = 67
            Top = 149
            Width = 49
            Height = 13
            Caption = 'Thickness'
          end
          object Label159: TLabel
            Left = 67
            Top = 174
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object Label160: TLabel
            Left = 67
            Top = 199
            Width = 64
            Height = 13
            Caption = 'Horz Spacing'
          end
          object Label161: TLabel
            Left = 67
            Top = 224
            Width = 61
            Height = 13
            Caption = 'Vert Spacing'
          end
          object Label162: TLabel
            Left = 51
            Top = 28
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label163: TLabel
            Left = 203
            Top = 176
            Width = 24
            Height = 13
            Caption = 'Slant'
          end
          object Label165: TLabel
            Left = 203
            Top = 200
            Width = 25
            Height = 13
            Caption = 'Chop'
          end
          object Label164: TLabel
            Left = 203
            Top = 224
            Width = 31
            Height = 13
            Caption = 'Centre'
          end
          object AlphaNewBackground: TPanel
            Left = 143
            Top = 77
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 0
            OnMouseDown = ColourMouseDown
          end
          object AlphaNewOff: TPanel
            Tag = 1
            Left = 143
            Top = 53
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object AlphaNewOn: TPanel
            Tag = 2
            Left = 143
            Top = 29
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object Edit2: TEdit
            Left = 7
            Top = 145
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 3
            Text = '1'
            OnChange = AlphaNewChange
          end
          object Edit3: TEdit
            Tag = 1
            Left = 7
            Top = 170
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 4
            Text = '0'
            OnChange = AlphaNewChange
          end
          object Edit4: TEdit
            Tag = 2
            Left = 7
            Top = 195
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 5
            Text = '0'
            OnChange = AlphaNewChange
          end
          object Edit5: TEdit
            Tag = 3
            Left = 7
            Top = 220
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 6
            Text = '0'
            OnChange = AlphaNewChange
          end
          object AlphaNewNumber: TEdit
            Tag = 7
            Left = 7
            Top = 24
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 7
            OnChange = AlphaNewChange
          end
          object Edit7: TEdit
            Tag = 4
            Left = 143
            Top = 172
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 8
            Text = '0'
            OnChange = AlphaNewChange
          end
          object UpDown22: TUpDown
            Left = 43
            Top = 145
            Width = 16
            Height = 21
            Associate = Edit2
            Min = 1
            Position = 1
            TabOrder = 9
          end
          object UpDown23: TUpDown
            Left = 43
            Top = 170
            Width = 16
            Height = 21
            Associate = Edit3
            TabOrder = 10
          end
          object UpDown24: TUpDown
            Left = 43
            Top = 195
            Width = 16
            Height = 21
            Associate = Edit4
            Max = 1000
            TabOrder = 11
          end
          object UpDown25: TUpDown
            Left = 43
            Top = 220
            Width = 16
            Height = 21
            Associate = Edit5
            Max = 1000
            TabOrder = 12
          end
          object UpDown26: TUpDown
            Left = 179
            Top = 172
            Width = 16
            Height = 21
            Associate = Edit7
            Max = 20
            TabOrder = 13
          end
          object Edit8: TEdit
            Tag = 5
            Left = 143
            Top = 196
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 14
            Text = '0'
            OnChange = AlphaNewChange
          end
          object UpDown27: TUpDown
            Left = 179
            Top = 196
            Width = 16
            Height = 21
            Associate = Edit8
            TabOrder = 15
          end
          object Edit9: TEdit
            Tag = 6
            Left = 143
            Top = 220
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 16
            Text = '0'
            OnChange = AlphaNewChange
          end
          object UpDown28: TUpDown
            Left = 179
            Top = 220
            Width = 16
            Height = 21
            Associate = Edit9
            TabOrder = 17
          end
          object Reversed: TCheckBox
            Left = 8
            Top = 120
            Width = 97
            Height = 17
            Caption = '        Reversed'
            TabOrder = 18
            OnClick = AlphaNewCheckboxClick
          end
          object seg16: TCheckBox
            Tag = 1
            Left = 8
            Top = 102
            Width = 81
            Height = 17
            Caption = '        16 seg'
            TabOrder = 19
            OnClick = AlphaNewCheckboxClick
          end
          object OldCharset: TRadioButton
            Left = 8
            Top = 48
            Width = 109
            Height = 17
            Caption = '        Old Charset'
            Checked = True
            TabOrder = 20
            TabStop = True
            OnClick = CharsetClick
          end
          object NewCharset: TRadioButton
            Tag = 1
            Left = 8
            Top = 64
            Width = 109
            Height = 17
            Caption = '        OKI 1937'
            TabOrder = 21
            OnClick = CharsetClick
          end
          object BFMCharset: TRadioButton
            Tag = 2
            Left = 8
            Top = 80
            Width = 113
            Height = 17
            Caption = '        BFM Charset'
            TabOrder = 22
            OnClick = CharsetClick
          end
        end
        object GroupBox43: TGroupBox
          Left = 2
          Top = 2
          Width = 449
          Height = 83
          Caption = 'Character Set'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object AlphaNewCharset: TImgView32
            Tag = -1
            Left = 17
            Top = 17
            Width = 421
            Height = 56
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
        end
      end
      object MatrixAlpha: TTabSheet1
        Caption = 'Matrix Alpha'
        DoubleBuffered = False
        ImageIndex = 23
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox45: TGroupBox
          Left = 2
          Top = 143
          Width = 155
          Height = 202
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label192: TLabel
            Left = 51
            Top = 49
            Width = 30
            Height = 13
            Caption = 'X Size'
          end
          object Label193: TLabel
            Left = 51
            Top = 129
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label194: TLabel
            Left = 51
            Top = 74
            Width = 30
            Height = 13
            Caption = 'Y Size'
          end
          object Label195: TLabel
            Left = 51
            Top = 99
            Width = 59
            Height = 13
            Caption = 'Dot Spacing'
          end
          object Label197: TLabel
            Left = 51
            Top = 153
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label198: TLabel
            Left = 51
            Top = 177
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label235: TLabel
            Left = 51
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object MatrixAlphaXSize: TEdit
            Left = 5
            Top = 45
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 1
            ParentDoubleBuffered = False
            TabOrder = 0
            Text = '1'
            OnChange = MatrixAlphaSizeChange
          end
          object MatrixAlphaOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 125
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object MatrixAlphaYSize: TEdit
            Tag = 1
            Left = 5
            Top = 70
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = MatrixAlphaSizeChange
          end
          object MatrixAlphaDotSpacing: TEdit
            Tag = 2
            Left = 5
            Top = 95
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 3
            Text = '1'
            OnChange = MatrixAlphaSizeChange
          end
          object MatrixAlphaOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 149
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object MatrixAlphaBackgroundColour: TPanel
            Left = 7
            Top = 173
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
          object MatrixAlphaNumber: TEdit
            Tag = 3
            Left = 5
            Top = 21
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 1
            ParentDoubleBuffered = False
            TabOrder = 6
            Text = '1'
            OnChange = MatrixAlphaSizeChange
          end
        end
      end
      object Border: TTabSheet1
        Caption = 'Border'
        DoubleBuffered = False
        ImageIndex = 24
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox46: TGroupBox
          Left = 2
          Top = 157
          Width = 156
          Height = 179
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label196: TLabel
            Left = 51
            Top = 28
            Width = 62
            Height = 13
            Caption = 'Border Width'
          end
          object Label199: TLabel
            Left = 51
            Top = 81
            Width = 59
            Height = 13
            Caption = 'Outer Colour'
          end
          object Label200: TLabel
            Left = 51
            Top = 54
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object Label220: TLabel
            Left = 51
            Top = 107
            Width = 57
            Height = 13
            Caption = 'Inner Colour'
          end
          object BorderBorderWidth: TEdit
            Left = 5
            Top = 24
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = BorderBorderEditChange
          end
          object BorderOuterColour: TPanel
            Tag = 23
            Left = 5
            Top = 77
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BorderBorderSpacing: TEdit
            Tag = 1
            Left = 5
            Top = 50
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = BorderBorderEditChange
          end
          object BorderInnerColour: TPanel
            Tag = 24
            Left = 5
            Top = 103
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object BorderOuter: TCheckBox
            Tag = 1
            Left = 5
            Top = 130
            Width = 81
            Height = 17
            Caption = '          Outer'
            TabOrder = 4
            OnClick = BorderClick
          end
          object BorderInner: TCheckBox
            Tag = 2
            Left = 5
            Top = 150
            Width = 97
            Height = 17
            Caption = '          Inner'
            TabOrder = 5
            OnClick = BorderClick
          end
        end
      end
      object SevenSegBlock: TTabSheet1
        Caption = 'Seven Segment Block'
        DoubleBuffered = False
        ImageIndex = 25
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox47: TGroupBox
          Left = -1
          Top = 3
          Width = 239
          Height = 361
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label202: TLabel
            Left = 36
            Top = 154
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label203: TLabel
            Left = 36
            Top = 179
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label204: TLabel
            Left = 36
            Top = 204
            Width = 58
            Height = 13
            Caption = 'Back Colour'
          end
          object Label205: TLabel
            Left = 67
            Top = 237
            Width = 49
            Height = 13
            Caption = 'Thickness'
          end
          object Label206: TLabel
            Left = 67
            Top = 262
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object Label207: TLabel
            Left = 67
            Top = 287
            Width = 56
            Height = 13
            Caption = 'Horz Size %'
          end
          object Label208: TLabel
            Left = 67
            Top = 312
            Width = 53
            Height = 13
            Caption = 'Vert Size %'
          end
          object Label210: TLabel
            Left = 200
            Top = 287
            Width = 24
            Height = 13
            Caption = 'Slant'
          end
          object Label211: TLabel
            Left = 200
            Top = 311
            Width = 25
            Height = 13
            Caption = 'Chop'
          end
          object Label212: TLabel
            Left = 200
            Top = 336
            Width = 31
            Height = 13
            Caption = 'Centre'
          end
          object Label213: TLabel
            Left = 200
            Top = 262
            Width = 27
            Height = 13
            Caption = 'Angle'
          end
          object Label214: TLabel
            Left = 51
            Top = 21
            Width = 28
            Height = 13
            Caption = 'Width'
          end
          object Label215: TLabel
            Left = 51
            Top = 46
            Width = 31
            Height = 13
            Caption = 'Height'
          end
          object Label209: TLabel
            Left = 153
            Top = 70
            Width = 64
            Height = 13
            Caption = 'Row Spacing'
          end
          object Label216: TLabel
            Left = 153
            Top = 95
            Width = 77
            Height = 13
            Caption = 'Column Spacing'
          end
          object Label217: TLabel
            Left = 153
            Top = 44
            Width = 27
            Height = 13
            Caption = 'Rows'
          end
          object Label218: TLabel
            Left = 153
            Top = 21
            Width = 40
            Height = 13
            Caption = 'Columns'
          end
          object Label239: TLabel
            Left = 206
            Top = 161
            Width = 24
            Height = 13
            Caption = 'Type'
          end
          object Label335: TLabel
            Left = 200
            Top = 237
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object SSDPRight: TCheckBox
            Left = 142
            Top = 185
            Width = 69
            Height = 17
            Caption = 'DP Right'
            TabOrder = 0
            OnClick = SSCheckboxClick
          end
          object SS14Seg: TCheckBox
            Tag = 3
            Left = 142
            Top = 203
            Width = 86
            Height = 17
            Caption = '14 Segment'
            TabOrder = 1
            OnClick = SSCheckboxClick
          end
          object SSBackColour: TPanel
            Left = 7
            Top = 200
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object SSOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 175
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object SSOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 150
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object SSThickness: TEdit
            Tag = 6
            Left = 7
            Top = 233
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 5
            Text = '1'
            OnChange = BlockEditChange
          end
          object SSSpacing: TEdit
            Tag = 7
            Left = 7
            Top = 258
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 6
            Text = '0'
            OnChange = BlockEditChange
          end
          object SSHorzSpacing: TEdit
            Tag = 8
            Left = 7
            Top = 283
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 7
            Text = '0'
            OnChange = BlockEditChange
          end
          object SSVertSpacing: TEdit
            Tag = 9
            Left = 7
            Top = 308
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 8
            Text = '0'
            OnChange = BlockEditChange
          end
          object SSSlant: TEdit
            Tag = 11
            Left = 142
            Top = 285
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 9
            Text = '0'
            OnChange = BlockEditChange
          end
          object UpDown32: TUpDown
            Left = 43
            Top = 233
            Width = 17
            Height = 21
            Associate = SSThickness
            ArrowKeys = False
            Min = 1
            Position = 1
            TabOrder = 10
          end
          object UpDown33: TUpDown
            Left = 43
            Top = 258
            Width = 17
            Height = 21
            Associate = SSSpacing
            ArrowKeys = False
            TabOrder = 11
          end
          object UpDown34: TUpDown
            Left = 43
            Top = 283
            Width = 17
            Height = 21
            Associate = SSHorzSpacing
            ArrowKeys = False
            Max = 1000
            TabOrder = 12
          end
          object UpDown35: TUpDown
            Left = 43
            Top = 308
            Width = 17
            Height = 21
            Associate = SSVertSpacing
            ArrowKeys = False
            Max = 1000
            TabOrder = 13
          end
          object UpDown36: TUpDown
            Left = 178
            Top = 285
            Width = 17
            Height = 21
            Associate = SSSlant
            ArrowKeys = False
            Min = -20
            Max = 20
            TabOrder = 14
          end
          object SSChop: TEdit
            Tag = 12
            Left = 142
            Top = 308
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 15
            Text = '0'
            OnChange = BlockEditChange
          end
          object UpDown37: TUpDown
            Left = 178
            Top = 308
            Width = 17
            Height = 21
            Associate = SSChop
            ArrowKeys = False
            TabOrder = 16
          end
          object SSCentre: TEdit
            Tag = 13
            Left = 142
            Top = 333
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 17
            Text = '0'
            OnChange = BlockEditChange
          end
          object UpDown38: TUpDown
            Left = 178
            Top = 333
            Width = 17
            Height = 21
            Associate = SSCentre
            ArrowKeys = False
            TabOrder = 18
          end
          object SSAngle: TEdit
            Tag = 10
            Left = 142
            Top = 258
            Width = 36
            Height = 21
            MaxLength = 4
            TabOrder = 19
            Text = '0'
            OnChange = BlockEditChange
          end
          object UpDown39: TUpDown
            Left = 178
            Top = 258
            Width = 17
            Height = 21
            Associate = SSAngle
            ArrowKeys = False
            Min = -900
            Max = 900
            TabOrder = 20
          end
          object SSWidth: TEdit
            Left = 7
            Top = 17
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 21
            OnChange = BlockEditChange
          end
          object SSHeight: TEdit
            Tag = 1
            Left = 7
            Top = 42
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 22
            OnChange = BlockEditChange
          end
          object SSRowSpacing: TEdit
            Tag = 4
            Left = 109
            Top = 67
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 23
            OnChange = BlockEditChange
          end
          object SSColumnSpacing: TEdit
            Tag = 5
            Left = 109
            Top = 92
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 24
            OnChange = BlockEditChange
          end
          object SSRows: TEdit
            Tag = 2
            Left = 109
            Top = 41
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 25
            OnChange = BlockEditChange
          end
          object SSColumns: TEdit
            Tag = 3
            Left = 109
            Top = 17
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 26
            OnChange = BlockEditChange
          end
          object SegmentBlockStyle: TComboBox
            Left = 142
            Top = 158
            Width = 58
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ItemIndex = 0
            ParentDoubleBuffered = False
            TabOrder = 27
            Text = 'Style 1'
            OnChange = SegmentBlockStyleChange
            Items.Strings = (
              'Style 1'
              'Style 2'
              'Style 3')
          end
          object SSOffset: TEdit
            Tag = 23
            Left = 142
            Top = 233
            Width = 36
            Height = 21
            MaxLength = 4
            TabOrder = 28
            Text = '0'
            OnChange = BlockEditChange
          end
          object UpDown6: TUpDown
            Left = 178
            Top = 233
            Width = 16
            Height = 21
            Associate = SSOffset
            ArrowKeys = False
            Min = -900
            Max = 900
            TabOrder = 29
          end
        end
        object Digits: TTabControl
          Left = 244
          Top = 10
          Width = 209
          Height = 354
          DoubleBuffered = False
          ParentDoubleBuffered = False
          TabOrder = 1
          Tabs.Strings = (
            'Digit 1'
            'Digit 2')
          TabIndex = 0
          OnChange = DigitsChange
          object Panel2: TPanel
            Left = 4
            Top = 24
            Width = 201
            Height = 326
            Align = alClient
            ParentBackground = False
            TabOrder = 0
            object Label219: TLabel
              Left = 52
              Top = 39
              Width = 37
              Height = 13
              Caption = 'Number'
            end
            object Label5: TLabel
              Left = 163
              Top = 40
              Width = 6
              Height = 13
              Caption = '1'
            end
            object Label308: TLabel
              Left = 163
              Top = 64
              Width = 6
              Height = 13
              Caption = '2'
            end
            object Label309: TLabel
              Left = 163
              Top = 88
              Width = 6
              Height = 13
              Caption = '3'
            end
            object Label311: TLabel
              Left = 163
              Top = 111
              Width = 6
              Height = 13
              Caption = '4'
            end
            object Label312: TLabel
              Left = 163
              Top = 134
              Width = 6
              Height = 13
              Caption = '5'
            end
            object Label313: TLabel
              Left = 163
              Top = 157
              Width = 6
              Height = 13
              Caption = '6'
            end
            object Label314: TLabel
              Left = 163
              Top = 180
              Width = 6
              Height = 13
              Caption = '7'
            end
            object Label315: TLabel
              Left = 163
              Top = 203
              Width = 6
              Height = 13
              Caption = '8'
            end
            object SSBFill: TSpeedButton
              Tag = 8
              Left = 70
              Top = 212
              Width = 25
              Height = 20
              AllowAllUp = True
              Caption = 'Fill'
              OnClick = SSBFillClick
            end
            object Label316: TLabel
              Left = 99
              Top = 241
              Width = 47
              Height = 13
              Caption = 'Increment'
            end
            object SSBClear: TSpeedButton
              Tag = 16
              Left = 70
              Top = 265
              Width = 33
              Height = 20
              AllowAllUp = True
              Caption = 'Clear'
              OnClick = SSBClearClick
            end
            object SSBNumber: TEdit
              Tag = 14
              Left = 10
              Top = 35
              Width = 36
              Height = 21
              MaxLength = 2
              TabOrder = 0
              OnChange = BlockEditChange
            end
            object SSProgrammable: TCheckBox
              Tag = 6
              Left = 8
              Top = 58
              Width = 87
              Height = 17
              Caption = 'Programmable'
              TabOrder = 1
              OnClick = SSCheckboxClick
            end
            object SSVisible: TCheckBox
              Tag = 7
              Left = 8
              Top = 75
              Width = 52
              Height = 17
              Caption = 'Visible'
              TabOrder = 2
              OnClick = SSCheckboxClick
            end
            object SSDPOn: TCheckBox
              Tag = 1
              Left = 8
              Top = 93
              Width = 58
              Height = 17
              Caption = 'DP On'
              TabOrder = 3
              OnClick = SSCheckboxClick
            end
            object SSAutoDP: TCheckBox
              Tag = 2
              Left = 8
              Top = 129
              Width = 66
              Height = 17
              Caption = 'Auto DP'
              TabOrder = 4
              OnClick = SSCheckboxClick
            end
            object SSZeroOn: TCheckBox
              Tag = 5
              Left = 8
              Top = 147
              Width = 66
              Height = 17
              Caption = 'Zero On'
              TabOrder = 5
              OnClick = SSCheckboxClick
            end
            object SSBDigit1: TEdit
              Tag = 15
              Left = 122
              Top = 37
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 6
              OnChange = BlockEditChange
            end
            object SSBDigit2: TEdit
              Tag = 16
              Left = 122
              Top = 60
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 7
              OnChange = BlockEditChange
            end
            object SSBDigit3: TEdit
              Tag = 17
              Left = 122
              Top = 83
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 8
              OnChange = BlockEditChange
            end
            object SSBDigit4: TEdit
              Tag = 18
              Left = 122
              Top = 106
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 9
              OnChange = BlockEditChange
            end
            object SSBDigit5: TEdit
              Tag = 19
              Left = 122
              Top = 129
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 10
              OnChange = BlockEditChange
            end
            object SSBDigit6: TEdit
              Tag = 20
              Left = 122
              Top = 152
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 11
              OnChange = BlockEditChange
            end
            object SSBDigit7: TEdit
              Tag = 21
              Left = 122
              Top = 175
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 12
              OnChange = BlockEditChange
            end
            object SSBDigit8: TEdit
              Tag = 22
              Left = 122
              Top = 198
              Width = 36
              Height = 21
              MaxLength = 3
              TabOrder = 13
              OnChange = BlockEditChange
            end
            object SSBIncrement: TEdit
              Left = 70
              Top = 238
              Width = 23
              Height = 21
              MaxLength = 2
              TabOrder = 14
              Text = '1'
            end
            object SSDPOff: TCheckBox
              Tag = 8
              Left = 8
              Top = 111
              Width = 58
              Height = 17
              Caption = 'DP Off'
              TabOrder = 15
              OnClick = SSCheckboxClick
            end
          end
        end
      end
      object BFMVideo: TTabSheet1
        Caption = 'BFM Video'
        DoubleBuffered = False
        ImageIndex = 26
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox49: TGroupBox
          Left = 9
          Top = 219
          Width = 142
          Height = 175
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label237: TLabel
            Left = 51
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label332: TLabel
            Left = 73
            Top = 150
            Width = 55
            Height = 13
            Caption = 'Draw Mode'
            Visible = False
          end
          object BFMVideoNumber: TEdit
            Left = 5
            Top = 21
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 1
            ParentDoubleBuffered = False
            TabOrder = 0
            Text = '1'
            OnChange = BFMVideoEditChange
          end
          object Video600800V: TRadioButton
            Left = 5
            Top = 43
            Width = 83
            Height = 22
            Caption = '600 x 800 V'
            TabOrder = 1
            OnClick = BFMVideoSizeClick
          end
          object Video480640V: TRadioButton
            Tag = 1
            Left = 5
            Top = 63
            Width = 83
            Height = 22
            Caption = '480 x 640 V'
            TabOrder = 2
            OnClick = BFMVideoSizeClick
          end
          object Video800600H: TRadioButton
            Tag = 2
            Left = 5
            Top = 82
            Width = 83
            Height = 22
            Caption = '800 x 600 H'
            TabOrder = 3
            OnClick = BFMVideoSizeClick
          end
          object Video640480H: TRadioButton
            Tag = 3
            Left = 5
            Top = 101
            Width = 83
            Height = 22
            Caption = '640 x 480 H'
            TabOrder = 4
            OnClick = BFMVideoSizeClick
          end
          object StretchMode: TComboBox
            Left = 7
            Top = 146
            Width = 60
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 5
            Visible = False
            Items.Strings = (
              'Nearest'
              'Linear')
          end
        end
      end
      object IGTvfd: TTabSheet1
        Caption = 'IGT VFD'
        DoubleBuffered = False
        ImageIndex = 27
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox33: TGroupBox
          Left = 3
          Top = 162
          Width = 151
          Height = 184
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label243: TLabel
            Left = 50
            Top = 49
            Width = 40
            Height = 13
            Caption = 'Dot Size'
          end
          object Label244: TLabel
            Left = 54
            Top = 105
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object Label246: TLabel
            Left = 50
            Top = 76
            Width = 59
            Height = 13
            Caption = 'Dot Spacing'
          end
          object Label248: TLabel
            Left = 54
            Top = 129
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label249: TLabel
            Left = 54
            Top = 153
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label250: TLabel
            Left = 50
            Top = 22
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object IGTVFDDotSize: TEdit
            Tag = 1
            Left = 9
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = IGTVFDChange
          end
          object IGTVFDOnColour: TPanel
            Tag = 2
            Left = 10
            Top = 101
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object IGTVFDDotSpacing: TEdit
            Tag = 2
            Left = 9
            Top = 72
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 2
            Text = '1'
            OnChange = IGTVFDChange
          end
          object IGTVFDOffColour: TPanel
            Tag = 1
            Left = 10
            Top = 125
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object IGTVFDBackgroundColour: TPanel
            Left = 10
            Top = 149
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object IGTVFDNumber: TEdit
            Left = 9
            Top = 18
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 5
            Text = '1'
            OnChange = IGTVFDChange
          end
        end
      end
      object ACEVideo: TTabSheet1
        Caption = 'ACE Video'
        DoubleBuffered = False
        ImageIndex = 28
        ParentDoubleBuffered = False
        Color = clBtnFace
      end
      object EpochMatrix: TTabSheet1
        Caption = 'Epoch Matrix'
        DoubleBuffered = False
        ImageIndex = 29
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox51: TGroupBox
          Left = 3
          Top = 170
          Width = 139
          Height = 176
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label247: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label251: TLabel
            Left = 34
            Top = 81
            Width = 62
            Height = 13
            Caption = 'On Colour Lo'
          end
          object Label252: TLabel
            Left = 34
            Top = 59
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label253: TLabel
            Left = 34
            Top = 150
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label254: TLabel
            Left = 34
            Top = 104
            Width = 71
            Height = 13
            Caption = 'On Colour Med'
          end
          object Label255: TLabel
            Left = 34
            Top = 127
            Width = 60
            Height = 13
            Caption = 'On Colour Hi'
          end
          object EpochMatrixSize: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = EpochMatrixSizeChange
          end
          object EpochMatrixOnColour: TPanel
            Tag = 3
            Left = 7
            Top = 77
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object EpochMatrixOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 54
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object EpochMatrixBackColour: TPanel
            Left = 7
            Top = 146
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
          object EpochMatrixOn2Colour: TPanel
            Tag = 4
            Left = 7
            Top = 100
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 4
            OnMouseDown = ColourMouseDown
          end
          object EpochMatrixOn3Colour: TPanel
            Tag = 2
            Left = 7
            Top = 123
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 5
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object Plasma: TTabSheet1
        Caption = 'Plasma'
        DoubleBuffered = False
        ImageIndex = 30
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox52: TGroupBox
          Left = 3
          Top = 214
          Width = 139
          Height = 132
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label256: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label258: TLabel
            Left = 34
            Top = 59
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label259: TLabel
            Left = 34
            Top = 104
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label261: TLabel
            Left = 34
            Top = 81
            Width = 47
            Height = 13
            Caption = 'On Colour'
          end
          object PlasmaSize: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = PlasmaSizeChange
          end
          object PlasmaOffColour: TPanel
            Tag = 1
            Left = 7
            Top = 54
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object PlasmaBackColour: TPanel
            Left = 7
            Top = 100
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object PlasmaOnColour: TPanel
            Tag = 2
            Left = 7
            Top = 77
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 3
            OnMouseDown = ColourMouseDown
          end
        end
      end
      object BFMColourLed: TTabSheet1
        Caption = 'BFMColourLed'
        DoubleBuffered = False
        ImageIndex = 31
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox53: TGroupBox
          Left = 3
          Top = 214
          Width = 139
          Height = 132
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label257: TLabel
            Left = 51
            Top = 24
            Width = 20
            Height = 13
            Caption = 'Size'
          end
          object Label263: TLabel
            Left = 34
            Top = 80
            Width = 47
            Height = 13
            Caption = 'Off Colour'
          end
          object Label264: TLabel
            Left = 34
            Top = 104
            Width = 91
            Height = 13
            Caption = 'Background Colour'
          end
          object Label326: TLabel
            Left = 51
            Top = 49
            Width = 39
            Height = 13
            Caption = 'Spacing'
          end
          object BFMColourLedSize: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 0
            Text = '1'
            OnChange = BFMColourLedSizeChange
          end
          object BFMColourLedOff: TPanel
            Tag = 1
            Left = 7
            Top = 75
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
          object BFMColourLedBack: TPanel
            Left = 7
            Top = 100
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 2
            OnMouseDown = ColourMouseDown
          end
          object BFMColourLedSpacing: TEdit
            Tag = 1
            Left = 10
            Top = 45
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 3
            Text = '1'
            OnChange = BFMColourLedSizeChange
          end
        end
      end
      object ReelBonusReel: TTabSheet1
        Caption = 'Reel Bonus Reel'
        DoubleBuffered = False
        ImageIndex = 32
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox26: TGroupBox
          Left = 2
          Top = 6
          Width = 147
          Height = 165
          Caption = 'Lamp1'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label265: TLabel
            Left = 83
            Top = 63
            Width = 46
            Height = 13
            Caption = 'On Image'
          end
          object SpeedButton9: TSpeedButton
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label267: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object RBOnImage1: TImage32
            Tag = 2
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBLamp1: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = LampNumberChange
          end
        end
        object GroupBox54: TGroupBox
          Left = 155
          Top = 6
          Width = 146
          Height = 165
          Caption = 'Lamp2'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label268: TLabel
            Left = 85
            Top = 63
            Width = 46
            Height = 13
            Caption = 'On Image'
          end
          object SpeedButton10: TSpeedButton
            Tag = 1
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label270: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object RBOnImage2: TImage32
            Tag = 3
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBLamp2: TEdit
            Tag = 1
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = LampNumberChange
          end
        end
        object GroupBox55: TGroupBox
          Left = 2
          Top = 191
          Width = 147
          Height = 165
          Caption = 'Lamp3'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label271: TLabel
            Left = 83
            Top = 65
            Width = 46
            Height = 13
            Caption = 'On Image'
          end
          object SpeedButton11: TSpeedButton
            Tag = 2
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label273: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object RBOnImage3: TImage32
            Tag = 4
            Left = 75
            Top = 14
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBLamp3: TEdit
            Tag = 2
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = LampNumberChange
          end
        end
        object GroupBox56: TGroupBox
          Left = 155
          Top = 191
          Width = 146
          Height = 165
          Caption = 'Lamp4'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label274: TLabel
            Left = 85
            Top = 65
            Width = 46
            Height = 13
            Caption = 'On Image'
          end
          object SpeedButton12: TSpeedButton
            Tag = 3
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label276: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object RBOnImage4: TImage32
            Tag = 5
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBLamp4: TEdit
            Tag = 3
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = LampNumberChange
          end
        end
        object GroupBox58: TGroupBox
          Left = 307
          Top = 6
          Width = 146
          Height = 350
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object Label278: TLabel
            Left = 95
            Top = 63
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object Label279: TLabel
            Left = 79
            Top = 135
            Width = 58
            Height = 13
            Caption = 'Background'
          end
          object Label277: TLabel
            Left = 66
            Top = 192
            Width = 55
            Height = 13
            Caption = 'Symbol Pos'
          end
          object Label266: TLabel
            Left = 51
            Top = 165
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object RBMask: TImage32
            Tag = 11
            Left = 77
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBBackground: TImage32
            Left = 77
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object RBSymbolPos: TEdit
            Left = 10
            Top = 188
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = RBChange
          end
          object UpDown41: TUpDown
            Left = 46
            Top = 188
            Width = 16
            Height = 21
            Associate = RBSymbolPos
            Max = 252
            TabOrder = 3
          end
          object RBNumber: TEdit
            Tag = 1
            Left = 10
            Top = 161
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 4
            OnChange = RBChange
          end
        end
      end
      object PrismLamp: TTabSheet1
        Caption = 'Prism Lamp'
        DoubleBuffered = False
        ImageIndex = 33
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox59: TGroupBox
          Left = 155
          Top = 6
          Width = 146
          Height = 174
          Caption = 'Lamp2'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label286: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label287: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object PrismTest2: TSpeedButton
            Tag = 1
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label288: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object PrismImage2: TImage32
            Tag = 3
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object PrismMask2: TImage32
            Tag = 18
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object PrismLamp2: TEdit
            Tag = 1
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
        end
        object GroupBox60: TGroupBox
          Left = 310
          Top = 88
          Width = 148
          Height = 165
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label289: TLabel
            Left = 66
            Top = 25
            Width = 64
            Height = 13
            Caption = 'Horz Spacing'
          end
          object Label327: TLabel
            Left = 66
            Top = 69
            Width = 14
            Height = 13
            Caption = 'Tilt'
          end
          object Label372: TLabel
            Left = 66
            Top = 47
            Width = 61
            Height = 13
            Caption = 'Vert Spacing'
          end
          object PrismSpacingH: TEdit
            Left = 8
            Top = 22
            Width = 35
            Height = 21
            TabOrder = 0
            Text = '0'
            OnChange = PrismSpacingChange
          end
          object PrismStyle: TCheckBox
            Left = 8
            Top = 99
            Width = 43
            Height = 15
            Caption = 'Style'
            TabOrder = 1
            OnClick = PrismStyleClick
          end
          object PrismHorizontal: TCheckBox
            Tag = 1
            Left = 8
            Top = 117
            Width = 67
            Height = 15
            Caption = 'Horizontal'
            TabOrder = 2
            OnClick = PrismStyleClick
          end
          object PrismAngle: TEdit
            Tag = 1
            Left = 8
            Top = 66
            Width = 35
            Height = 21
            TabOrder = 3
            Text = '0'
            OnChange = PrismSpacingChange
          end
          object UpDown2: TUpDown
            Left = 43
            Top = 22
            Width = 16
            Height = 21
            Associate = PrismSpacingH
            Max = 40
            TabOrder = 4
          end
          object UpDown3: TUpDown
            Left = 43
            Top = 66
            Width = 16
            Height = 21
            Associate = PrismAngle
            TabOrder = 5
          end
          object PrismLine: TCheckBox
            Tag = 2
            Left = 8
            Top = 135
            Width = 73
            Height = 15
            Caption = 'Centre Line'
            TabOrder = 6
            OnClick = PrismStyleClick
          end
          object PrismSpacingV: TEdit
            Tag = 2
            Left = 8
            Top = 44
            Width = 35
            Height = 21
            TabOrder = 7
            Text = '0'
            OnChange = PrismSpacingChange
          end
          object UpDown48: TUpDown
            Left = 43
            Top = 44
            Width = 16
            Height = 21
            Associate = PrismSpacingV
            Max = 40
            TabOrder = 8
          end
        end
        object GroupBox57: TGroupBox
          Left = 2
          Top = 6
          Width = 147
          Height = 174
          Caption = 'Lamp1'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label283: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object Label284: TLabel
            Left = 93
            Top = 135
            Width = 26
            Height = 13
            Caption = 'Mask'
          end
          object PrismTest1: TSpeedButton
            Left = 5
            Top = 130
            Width = 21
            Height = 16
            AllowAllUp = True
            GroupIndex = 1
            OnMouseDown = TestMouseDown
            OnMouseUp = TestMouseUp
          end
          object Label285: TLabel
            Left = 30
            Top = 132
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object PrismImage1: TImage32
            Tag = 2
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object PrismMask1: TImage32
            Tag = 17
            Left = 75
            Top = 82
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object PrismLamp1: TEdit
            Left = 10
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = LampNumberChange
          end
        end
        object GroupBox61: TGroupBox
          Left = 306
          Top = 4
          Width = 147
          Height = 85
          Caption = 'Off Image'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label299: TLabel
            Left = 91
            Top = 65
            Width = 29
            Height = 13
            Caption = 'Image'
          end
          object PrismOffImage: TImage32
            Tag = 1
            Left = 75
            Top = 12
            Width = 63
            Height = 51
            BitmapAlign = baCenter
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
        end
      end
      object RGBLED: TTabSheet1
        Caption = 'RGB Led'
        DoubleBuffered = False
        ImageIndex = 35
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox64: TGroupBox
          Left = 15
          Top = 72
          Width = 334
          Height = 253
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label310: TLabel
            Left = 88
            Top = 228
            Width = 23
            Height = 13
            Caption = 'Style'
          end
          object Label306: TLabel
            Left = 47
            Top = 59
            Width = 20
            Height = 13
            Caption = 'Red'
          end
          object Label307: TLabel
            Left = 47
            Top = 86
            Width = 29
            Height = 13
            Caption = 'Green'
          end
          object Label324: TLabel
            Left = 47
            Top = 113
            Width = 21
            Height = 13
            Caption = 'Blue'
          end
          object Label325: TLabel
            Left = 47
            Top = 24
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label362: TLabel
            Left = 136
            Top = 13
            Width = 34
            Height = 13
            Caption = 'Default'
          end
          object Label363: TLabel
            Left = 192
            Top = 13
            Width = 41
            Height = 13
            Caption = 'Adjusted'
          end
          object Label364: TLabel
            Left = 232
            Top = 36
            Width = 14
            Height = 13
            Caption = 'Off'
          end
          object Label365: TLabel
            Left = 232
            Top = 63
            Width = 20
            Height = 13
            Caption = 'Red'
          end
          object Label366: TLabel
            Left = 232
            Top = 90
            Width = 29
            Height = 13
            Caption = 'Green'
          end
          object Label367: TLabel
            Left = 232
            Top = 117
            Width = 61
            Height = 13
            Caption = 'Red + Green'
          end
          object Label368: TLabel
            Left = 232
            Top = 144
            Width = 21
            Height = 13
            Caption = 'Blue'
          end
          object Label369: TLabel
            Left = 232
            Top = 171
            Width = 53
            Height = 13
            Caption = 'Red + Blue'
          end
          object Label370: TLabel
            Left = 232
            Top = 199
            Width = 61
            Height = 13
            Caption = 'Red + Green'
          end
          object Label371: TLabel
            Left = 232
            Top = 225
            Width = 94
            Height = 13
            Caption = 'Red + Green + Blue'
          end
          object Label305: TLabel
            Left = 47
            Top = 139
            Width = 28
            Height = 13
            Caption = 'White'
          end
          object RGBLedShape: TComboBox
            Left = 6
            Top = 223
            Width = 76
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ParentDoubleBuffered = False
            TabOrder = 0
            OnChange = RGBComboBoxChange
            Items.Strings = (
              'Round'
              'Square'
              'Flat')
          end
          object RedNumber: TEdit
            Tag = 1
            Left = 6
            Top = 55
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 1
            OnChange = RGBLedNbrChange
          end
          object GreenNumber: TEdit
            Tag = 2
            Left = 6
            Top = 82
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = RGBLedNbrChange
          end
          object BlueNumber: TEdit
            Tag = 3
            Left = 6
            Top = 109
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 3
            OnChange = RGBLedNbrChange
          end
          object RGBLedNumber: TEdit
            Left = 6
            Top = 20
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 4
            Text = '1'
            OnChange = RGBLedNbrChange
          end
          object RGBMuxLed: TCheckBox
            Left = 6
            Top = 163
            Width = 95
            Height = 14
            Caption = '        Mux LED'
            TabOrder = 5
            OnClick = RGBMuxLedClick
          end
          object RGBNoOutline: TCheckBox
            Tag = 1
            Left = 6
            Top = 180
            Width = 103
            Height = 17
            Caption = '        No Outline'
            TabOrder = 6
            OnClick = RGBMuxLedClick
          end
          object RGBNoShadow: TCheckBox
            Tag = 2
            Left = 6
            Top = 199
            Width = 103
            Height = 17
            Caption = '        No Shadow'
            TabOrder = 7
            OnClick = RGBMuxLedClick
          end
          object RGBDefault0: TPanel
            Tag = 1
            Left = 144
            Top = 32
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 8
          end
          object RGBDefault1: TPanel
            Tag = 1
            Left = 144
            Top = 59
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 9
          end
          object RGBDefault2: TPanel
            Tag = 1
            Left = 144
            Top = 86
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 10
          end
          object RGBDefault3: TPanel
            Tag = 1
            Left = 144
            Top = 113
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 11
          end
          object RGBDefault4: TPanel
            Tag = 1
            Left = 144
            Top = 140
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 12
          end
          object RGBDefault5: TPanel
            Tag = 1
            Left = 144
            Top = 167
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 13
          end
          object RGBDefault6: TPanel
            Tag = 1
            Left = 144
            Top = 194
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 14
          end
          object RGBDefault7: TPanel
            Tag = 1
            Left = 144
            Top = 221
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            TabOrder = 15
          end
          object RGBColour0: TPanel
            Tag = 1
            Left = 200
            Top = 32
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 16
            OnMouseDown = ColourMouseDown
          end
          object RGBColour1: TPanel
            Tag = 2
            Left = 200
            Top = 59
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 17
            OnMouseDown = ColourMouseDown
          end
          object RGBColour2: TPanel
            Tag = 3
            Left = 200
            Top = 86
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 18
            OnMouseDown = ColourMouseDown
          end
          object RGBColour3: TPanel
            Tag = 4
            Left = 200
            Top = 113
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 19
            OnMouseDown = ColourMouseDown
          end
          object RGBColour4: TPanel
            Tag = 5
            Left = 200
            Top = 140
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 20
            OnMouseDown = ColourMouseDown
          end
          object RGBColour5: TPanel
            Tag = 6
            Left = 200
            Top = 167
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 21
            OnMouseDown = ColourMouseDown
          end
          object RGBColour6: TPanel
            Tag = 7
            Left = 200
            Top = 194
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 22
            OnMouseDown = ColourMouseDown
          end
          object RGBColour7: TPanel
            Tag = 8
            Left = 200
            Top = 221
            Width = 21
            Height = 21
            Color = clYellow
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 23
            OnMouseDown = ColourMouseDown
          end
          object WhiteNumber: TEdit
            Tag = 4
            Left = 6
            Top = 136
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 24
            OnChange = RGBLedNbrChange
          end
        end
      end
      object LightSource: TTabSheet1
        Caption = 'Light Source'
        DoubleBuffered = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ImageIndex = 36
        ParentDoubleBuffered = False
        ParentFont = False
        Color = clBtnFace
        object GroupBox69: TGroupBox
          Left = 4
          Top = 3
          Width = 147
          Height = 153
          Caption = 'Image'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object LightSourceImage: TImage32
            Tag = 2
            Left = 10
            Top = 15
            Width = 126
            Height = 126
            BitmapAlign = baCenter
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smResize
            TabOrder = 0
          end
        end
        object GroupBox70: TGroupBox
          Left = 4
          Top = 162
          Width = 151
          Height = 51
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object Label359: TLabel
            Left = 50
            Top = 22
            Width = 39
            Height = 13
            Caption = 'Intensity'
          end
          object LightSourceIntensity: TEdit
            Tag = 1
            Left = 9
            Top = 18
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            Text = '1'
            OnChange = LightSourceIntensityChange
          end
        end
      end
      object MaygayVideo: TTabSheet1
        Caption = 'Maygay Video'
        DoubleBuffered = False
        ImageIndex = 37
        ParentDoubleBuffered = False
        Color = clBtnFace
        object GroupBox65: TGroupBox
          Left = 17
          Top = 248
          Width = 136
          Height = 120
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label241: TLabel
            Left = 55
            Top = 28
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object Label320: TLabel
            Left = 81
            Top = 90
            Width = 32
            Height = 13
            Caption = 'Quality'
          end
          object MAYGAYVideoNumber: TEdit
            Left = 9
            Top = 25
            Width = 36
            Height = 21
            DoubleBuffered = True
            MaxLength = 1
            ParentDoubleBuffered = False
            TabOrder = 0
            Text = '1'
            OnChange = VideoEditChange
          end
          object MaygayVideoQuality: TComboBox
            Left = 9
            Top = 86
            Width = 66
            Height = 21
            Style = csDropDownList
            DoubleBuffered = False
            ItemIndex = 0
            ParentDoubleBuffered = False
            TabOrder = 1
            Text = 'Normal'
            OnChange = MaygayVideoQualityChange
            Items.Strings = (
              'Normal'
              'Better'
              'Best')
          end
          object MaygayVideoVertical: TCheckBox
            Left = 10
            Top = 55
            Width = 65
            Height = 21
            Caption = 'Vertical'
            TabOrder = 2
            OnClick = MaygayVideoVerticalClick
          end
        end
      end
      object FlipReel: TTabSheet1
        Caption = 'FlipReel'
        DoubleBuffered = False
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ImageIndex = 37
        ParentDoubleBuffered = False
        ParentFont = False
        ParentShowHint = False
        ShowHint = False
        Color = clBtnFace
        object GroupBox62: TGroupBox
          Left = 2
          Top = 1
          Width = 213
          Height = 153
          Caption = 'Lamp Masks'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 0
          object Label303: TLabel
            Left = 96
            Top = 45
            Width = 6
            Height = 13
            Caption = '1'
          end
          object Label304: TLabel
            Left = 96
            Top = 107
            Width = 6
            Height = 13
            Caption = '2'
          end
          object Label336: TLabel
            Left = 197
            Top = 45
            Width = 6
            Height = 13
            Caption = '3'
          end
          object FlipReelMask1: TImage32
            Tag = 17
            Left = 15
            Top = 20
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 0
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object FlipReelMask2: TImage32
            Tag = 18
            Left = 15
            Top = 84
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 1
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
          object FlipReelMask3: TImage32
            Tag = 19
            Left = 118
            Top = 20
            Width = 61
            Height = 61
            BitmapAlign = baTopLeft
            CheckerBoard = True
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            Color = clYellow
            DragMode = dmAutomatic
            ParentColor = False
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smStretch
            TabOrder = 2
            OnDragDrop = ImageDragDrop
            OnDragOver = ImageDragOver
          end
        end
        object GroupBox63: TGroupBox
          Left = 307
          Top = 1
          Width = 147
          Height = 153
          Caption = 'Band'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 1
          object FlipReelBand: TImgView32
            Tag = 14
            Left = 15
            Top = 20
            Width = 116
            Height = 127
            CheckerBoard = False
            CheckerSize = 10
            CheckerColourOn = clSilver
            CheckerColourOff = clWhite
            PopupMenu = ImageMenu
            Scale = 1.000000000000000000
            ScaleMode = smScale
            ScrollBars.ShowHandleGrip = True
            ScrollBars.Style = rbsDefault
            OverSize = 0
            TabOrder = 0
          end
        end
        object GroupBox66: TGroupBox
          Left = 2
          Top = 158
          Width = 147
          Height = 197
          Caption = 'Properties'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 2
          object Label341: TLabel
            Left = 51
            Top = 44
            Width = 27
            Height = 13
            Caption = 'Stops'
          end
          object Label342: TLabel
            Left = 51
            Top = 68
            Width = 49
            Height = 13
            Caption = 'Half Steps'
          end
          object Label343: TLabel
            Left = 66
            Top = 124
            Width = 28
            Height = 13
            Caption = 'Offset'
          end
          object Label344: TLabel
            Left = 51
            Top = 19
            Width = 37
            Height = 13
            Caption = 'Number'
          end
          object FlipReelSteps: TEdit
            Tag = 2
            Left = 10
            Top = 65
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = FlipReelEditChange
          end
          object FlipReelStops: TEdit
            Tag = 1
            Left = 10
            Top = 40
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 1
            OnChange = FlipReelEditChange
          end
          object FlipReelOffset: TEdit
            Tag = 3
            Left = 10
            Top = 119
            Width = 36
            Height = 21
            MaxLength = 3
            TabOrder = 2
            Text = '0'
            OnChange = FlipReelEditChange
          end
          object FlipReelReversed: TCheckBox
            Left = 10
            Top = 163
            Width = 71
            Height = 21
            Caption = 'Reversed'
            TabOrder = 3
            OnClick = FlipReelCheckboxClick
          end
          object UpDown1: TUpDown
            Left = 46
            Top = 119
            Width = 16
            Height = 21
            Associate = FlipReelOffset
            ArrowKeys = False
            Min = -100
            TabOrder = 4
          end
          object FlipReelNumber: TEdit
            Left = 10
            Top = 15
            Width = 36
            Height = 21
            MaxLength = 2
            TabOrder = 5
            OnChange = FlipReelEditChange
          end
          object CheckBox4: TCheckBox
            Tag = 4
            Left = 83
            Top = 163
            Width = 61
            Height = 21
            Caption = 'Inverted'
            TabOrder = 6
            OnClick = FlipReelCheckboxClick
          end
        end
        object GroupBox67: TGroupBox
          Left = 155
          Top = 158
          Width = 88
          Height = 86
          Caption = 'Border'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 3
          object Label347: TLabel
            Left = 51
            Top = 59
            Width = 28
            Height = 13
            Caption = 'Width'
          end
          object Label348: TLabel
            Left = 51
            Top = 24
            Width = 30
            Height = 13
            Caption = 'Colour'
          end
          object FlipReelBorderWidth: TEdit
            Tag = 4
            Left = 10
            Top = 55
            Width = 36
            Height = 21
            MaxLength = 1
            TabOrder = 0
            Text = '1'
            OnChange = FlipReelEditChange
          end
          object FlipReelBorderColour: TPanel
            Tag = 23
            Left = 10
            Top = 20
            Width = 21
            Height = 21
            Color = clBlack
            ParentBackground = False
            PopupMenu = ColourMenu
            TabOrder = 1
            OnMouseDown = ColourMouseDown
          end
        end
        object GroupBox68: TGroupBox
          Left = 251
          Top = 160
          Width = 205
          Height = 138
          Caption = 'Lamps'
          DoubleBuffered = True
          ParentBackground = False
          ParentDoubleBuffered = False
          TabOrder = 4
          object Label349: TLabel
            Left = 42
            Top = 43
            Width = 6
            Height = 13
            Caption = '1'
          end
          object FlipReelTest1: TSpeedButton
            Left = 69
            Top = 43
            Width = 27
            Height = 16
            OnMouseDown = FlipReelTestMouseDown
            OnMouseUp = FlipReelTestMouseUp
          end
          object Label373: TLabel
            Left = 106
            Top = 45
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object Label337: TLabel
            Left = 42
            Top = 70
            Width = 6
            Height = 13
            Caption = '2'
          end
          object Label338: TLabel
            Left = 42
            Top = 97
            Width = 6
            Height = 13
            Caption = '3'
          end
          object FlipReelTest2: TSpeedButton
            Tag = 1
            Left = 69
            Top = 70
            Width = 27
            Height = 16
            OnMouseDown = FlipReelTestMouseDown
            OnMouseUp = FlipReelTestMouseUp
          end
          object Label345: TLabel
            Left = 106
            Top = 72
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object FlipReelTest3: TSpeedButton
            Tag = 2
            Left = 69
            Top = 97
            Width = 27
            Height = 16
            OnMouseDown = FlipReelTestMouseDown
            OnMouseUp = FlipReelTestMouseUp
          end
          object Label346: TLabel
            Left = 106
            Top = 99
            Width = 21
            Height = 13
            Caption = 'Test'
          end
          object FlipReelLamp1: TEdit
            Tag = 5
            Left = 10
            Top = 40
            Width = 28
            Height = 21
            MaxLength = 3
            TabOrder = 0
            OnChange = FlipReelEditChange
          end
          object FlipReelLamps: TCheckBox
            Tag = 2
            Left = 10
            Top = 16
            Width = 51
            Height = 21
            Caption = 'Lamps'
            TabOrder = 1
            OnClick = FlipReelCheckboxClick
          end
          object FlipReelLamp2: TEdit
            Tag = 6
            Left = 10
            Top = 67
            Width = 28
            Height = 21
            MaxLength = 3
            TabOrder = 2
            OnChange = FlipReelEditChange
          end
          object FlipReelLamp3: TEdit
            Tag = 7
            Left = 10
            Top = 94
            Width = 28
            Height = 21
            MaxLength = 3
            TabOrder = 3
            OnChange = FlipReelEditChange
          end
        end
      end
    end
  end
  object Panel4: TPanel
    Left = 467
    Top = 0
    Width = 375
    Height = 576
    Align = alClient
    BevelOuter = bvNone
    Caption = 'Panel4'
    ParentBackground = False
    TabOrder = 2
    object Splitter1: TSplitter
      Left = 0
      Top = 395
      Width = 375
      Height = 3
      Cursor = crVSplit
      Align = alBottom
      AutoSnap = False
      MinSize = 178
      ExplicitLeft = 1
      ExplicitTop = 213
      ExplicitWidth = 188
    end
    object Result: TPageControl1
      Left = 0
      Top = 0
      Width = 375
      Height = 395
      ActivePage = ResultTab
      Align = alClient
      TabOrder = 0
      object ResultTab: TTabSheet1
        Caption = 'Result'
        Color = clBtnFace
        object Combined: TImgView32
          Tag = -1
          Left = 0
          Top = 0
          Width = 367
          Height = 367
          Align = alClient
          CheckerBoard = False
          CheckerSize = 10
          CheckerColourOn = clSilver
          CheckerColourOff = clWhite
          PopupMenu = ImageMenu
          Scale = 1.000000000000000000
          ScaleMode = smScale
          ScrollBars.ShowHandleGrip = True
          ScrollBars.Style = rbsDefault
          SizeGrip = sgNone
          OverSize = 0
          TabOrder = 0
        end
      end
      object OverlayTab: TTabSheet1
        Caption = 'Overlay'
        ImageIndex = 1
        Color = clBtnFace
        object CombinedOverlay: TImgView32
          Tag = 99
          Left = 0
          Top = 0
          Width = 367
          Height = 367
          Align = alClient
          CheckerBoard = True
          CheckerSize = 10
          CheckerColourOn = clSilver
          CheckerColourOff = clWhite
          PopupMenu = ImageMenu
          Scale = 1.000000000000000000
          ScaleMode = smScale
          ScrollBars.ShowHandleGrip = True
          ScrollBars.Style = rbsDefault
          SizeGrip = sgNone
          OverSize = 0
          TabOrder = 0
        end
      end
    end
    object Panel1: TPanel
      Left = 0
      Top = 398
      Width = 375
      Height = 178
      Align = alBottom
      DoubleBuffered = True
      ParentBackground = False
      ParentDoubleBuffered = False
      TabOrder = 1
      DesignSize = (
        375
        178)
      object Label1: TLabel
        Left = 11
        Top = 10
        Width = 7
        Height = 13
        Caption = 'X'
      end
      object Label2: TLabel
        Left = 11
        Top = 37
        Width = 7
        Height = 13
        Caption = 'Y'
      end
      object Label3: TLabel
        Left = 82
        Top = 10
        Width = 28
        Height = 13
        Caption = 'Width'
      end
      object Label4: TLabel
        Left = 80
        Top = 37
        Width = 31
        Height = 13
        Caption = 'Height'
      end
      object Font: TSpeedButton
        Left = 2
        Top = 153
        Width = 46
        Height = 21
        Anchors = [akLeft, akBottom]
        Caption = 'Font'
        OnClick = FontClick
      end
      object Apply: TSpeedButton
        Left = 287
        Top = 153
        Width = 46
        Height = 21
        Anchors = [akRight, akBottom]
        Caption = 'Apply'
        Enabled = False
        OnClick = ApplyClick
        ExplicitLeft = 269
      end
      object Undo: TSpeedButton
        Left = 238
        Top = 153
        Width = 46
        Height = 21
        Anchors = [akRight, akBottom]
        Caption = 'Undo'
        Enabled = False
        OnClick = UndoClick
        ExplicitLeft = 220
      end
      object Previous: TSpeedButton
        Tag = -1
        Left = 336
        Top = 154
        Width = 16
        Height = 21
        Anchors = [akRight, akBottom]
        Glyph.Data = {
          36030000424D3603000000000000360000002800000010000000100000000100
          1800000000000003000000000000000000000000000000000000FFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF202020FFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF60606040
          4040000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFF606060606060000000000000FFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF60606060606000000000
          0000202020404040404040404040404040000000FFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFF6060606060600000000000000000000000000000000000000000000000
          00000000FFFFFFFFFFFFFFFFFFFFFFFF60606060606000000000000000000000
          0000000000000000000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFF
          2020205050503030300000000000000000000000000000000000000000000000
          00000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF20202050505030303000000000
          0000000000000000000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFF2020205050503030300000003030306060606060606060606060
          60303030FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF20202050505030
          3030000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFF202020505050000000FFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFF000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF}
        OnClick = PreviousNextClick
        ExplicitLeft = 151
      end
      object Next: TSpeedButton
        Tag = 1
        Left = 351
        Top = 154
        Width = 16
        Height = 21
        Anchors = [akRight, akBottom]
        Glyph.Data = {
          36030000424D3603000000000000360000002800000010000000100000000100
          1800000000000003000000000000000000000000000000000000FFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF202020FFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF40
          4040404040000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF404040404040000000000000FFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF80808040404040404040404040404040
          4040202020000000000000000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          8080800000000000000000000000000000000000000000000000000000000000
          00FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF80808000000000000000000000000000
          0000000000000000000000000000000000000000FFFFFFFFFFFFFFFFFFFFFFFF
          8080800000000000000000000000000000000000000000000000000000003030
          30303030FFFFFFFFFFFFFFFFFFFFFFFF80808000000000000000000000000000
          0000000000000000000000303030303030FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          404040303030606060606060606060606060303030000000303030303030FFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF40
          4040404040303030303030FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFF404040202020303030FFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFF000000FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF
          FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF}
        OnClick = PreviousNextClick
        ExplicitLeft = 166
      end
      object Label334: TLabel
        Left = 178
        Top = 37
        Width = 27
        Height = 13
        Caption = 'Angle'
      end
      object FontName: TLabel
        Left = 52
        Top = 156
        Width = 165
        Height = 13
        AutoSize = False
        Caption = 'FontName'
      end
      object PosX: TEdit
        Left = 21
        Top = 6
        Width = 34
        Height = 21
        TabOrder = 0
        Text = '0'
        OnChange = BoundsChange1
      end
      object PosY: TEdit
        Left = 21
        Top = 33
        Width = 34
        Height = 21
        TabOrder = 1
        Text = '0'
        OnChange = BoundsChange1
      end
      object PosWidth: TEdit
        Left = 117
        Top = 6
        Width = 34
        Height = 21
        MaxLength = 4
        TabOrder = 2
        Text = '5'
        OnChange = BoundsChange1
      end
      object PosHeight: TEdit
        Tag = 1
        Left = 117
        Top = 33
        Width = 34
        Height = 21
        MaxLength = 4
        TabOrder = 3
        Text = '5'
        OnChange = BoundsChange1
      end
      object UpDownX: TUpDown
        Left = 55
        Top = 6
        Width = 17
        Height = 21
        Associate = PosX
        ArrowKeys = False
        Min = -32767
        Max = 32767
        TabOrder = 4
        Thousands = False
      end
      object UpDownY: TUpDown
        Left = 55
        Top = 33
        Width = 17
        Height = 21
        Associate = PosY
        ArrowKeys = False
        Min = -32767
        Max = 32767
        TabOrder = 5
        Thousands = False
      end
      object UpDownWidth: TUpDown
        Left = 151
        Top = 6
        Width = 17
        Height = 21
        Associate = PosWidth
        ArrowKeys = False
        Min = 5
        Max = 3000
        Position = 5
        TabOrder = 6
        Thousands = False
      end
      object UpDownHeight: TUpDown
        Left = 151
        Top = 33
        Width = 17
        Height = 21
        Associate = PosHeight
        ArrowKeys = False
        Min = 5
        Max = 3000
        Position = 5
        TabOrder = 7
        Thousands = False
      end
      object TextTab: TTabSet
        Left = 4
        Top = 135
        Width = 347
        Height = 18
        Anchors = [akLeft, akBottom]
        DitherBackground = False
        DoubleBuffered = True
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'Tahoma'
        Font.Style = []
        ParentDoubleBuffered = False
        ParentShowHint = False
        ShowHint = False
        SelectedColor = clBtnHighlight
        SoftTop = True
        Style = tsSoftTabs
        Tabs.Strings = (
          'Off'
          'On1'
          'On2'
          'On3'
          'On4')
        TabIndex = 0
        UnselectedColor = clBtnFace
        OnChange = TextTabChange
      end
      object ComponentText: TMemo
        Left = 2
        Top = 60
        Width = 367
        Height = 79
        Anchors = [akLeft, akTop, akRight, akBottom]
        Ctl3D = True
        DoubleBuffered = True
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        ParentCtl3D = False
        ParentDoubleBuffered = False
        ParentFont = False
        ScrollBars = ssVertical
        TabOrder = 8
        OnChange = ComponentTextChange
      end
      object Angle: TEdit
        Tag = 1
        Left = 212
        Top = 33
        Width = 34
        Height = 21
        MaxLength = 4
        TabOrder = 10
        Text = '0'
        OnChange = BoundsChange1
      end
      object UpDownAngle: TUpDown
        Left = 246
        Top = 33
        Width = 17
        Height = 21
        ArrowKeys = False
        Min = -719
        Max = 719
        TabOrder = 11
        Thousands = False
        OnClick = UpDownAngleClick
      end
    end
  end
  object FontDialog: TFontDialog
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'MS Sans Serif'
    Font.Style = []
    Options = [fdEffects, fdForceFontExist]
    Left = 490
    Top = 144
  end
  object ColorDialog: TColorDialog
    Options = [cdFullOpen]
    Left = 491
    Top = 38
  end
  object ImageMenu: TPopupMenu
    OnPopup = ImageMenuPopup
    Left = 489
    Top = 80
    object GraphicEditor1: TMenuItem
      Caption = 'Open in Graphic Editor'
      OnClick = GraphicEditor1Click
    end
    object LoadBitmap1: TMenuItem
      Caption = 'Load Image'
      OnClick = LoadBitmap1Click
    end
    object LoadImageandResize1: TMenuItem
      Tag = 1
      Caption = 'Load Image and Resize'
      OnClick = LoadBitmap1Click
    end
    object LoadImageandMask1: TMenuItem
      Tag = 2
      Caption = 'Load Image and Mask'
      OnClick = LoadBitmap1Click
    end
    object LoadOverlay1: TMenuItem
      Caption = 'Load Overlay Image'
      OnClick = LoadOverlay1Click
    end
    object Split1: TMenuItem
      Caption = 'Double Up'
      OnClick = Split1Click
    end
    object SaveBitmap1: TMenuItem
      Caption = 'Save Bitmap'
      OnClick = SaveBitmap1Click
    end
    object ResizeComponent: TMenuItem
      Caption = 'Resize Comp to Bitmap Size'
      OnClick = ResizeComponentClick
    end
    object ResizeBitmap: TMenuItem
      Caption = 'Resize Bitmap to Comp Size'
      OnClick = ResizeBitmapClick
    end
    object Copy1: TMenuItem
      Caption = 'Copy'
      OnClick = Copy1Click
    end
    object Paste1: TMenuItem
      Caption = 'Paste'
      OnClick = Paste1Click
    end
    object PasteColour: TMenuItem
      Caption = 'Paste Colour'
      OnClick = PasteColourClick
    end
    object FillWithColour: TMenuItem
      Caption = 'Fill With Colour'
      OnClick = FillWithColourClick
    end
    object Preview1: TMenuItem
      Caption = 'Preview'
      OnClick = Preview1Click
    end
    object MaskWith: TMenuItem
      Caption = 'Mask from'
      object Off1: TMenuItem
        Tag = 1
        Caption = 'Off Image'
        OnClick = MaskImage
      end
      object On11: TMenuItem
        Tag = 2
        Caption = 'On 1 Image'
        OnClick = MaskImage
      end
      object On21: TMenuItem
        Tag = 4
        Caption = 'On 2 Image'
        OnClick = MaskImage
      end
      object AllOnImages1: TMenuItem
        Tag = 30
        Caption = 'All On Images'
        OnClick = MaskImage
      end
    end
    object RemoveTransparency: TMenuItem
      Caption = 'Remove Transparency'
      OnClick = RemoveTransparencyClick
    end
    object Transparency1: TMenuItem
      Caption = 'Transparency'
      object SetTransBL: TMenuItem
        Caption = 'Set from Bottom Left'
        OnClick = SetTransClick
      end
      object SetTransC: TMenuItem
        Tag = 1
        Caption = 'Set from Centre'
        OnClick = SetTransClick
      end
      object SetFromCursor1: TMenuItem
        Tag = 2
        Caption = 'Set from Cursor Pos'
        OnClick = SetTransClick
      end
      object ClearTrans: TMenuItem
        Tag = 3
        Caption = 'Clear'
        OnClick = SetTransClick
      end
    end
    object CreateOverlay: TMenuItem
      Caption = 'Create Overlay'
      OnClick = CreateOverlayClick
    end
    object ExtractBackground: TMenuItem
      Caption = 'Extract Background'
      OnClick = ExtractBackgroundClick
    end
    object ExtractFromLampCreator1: TMenuItem
      Caption = 'Extract From Lamp Creator'
      OnClick = ExtractFromLampCreator1Click
    end
    object CaptureAll: TMenuItem
      Caption = 'Capture All'
      OnClick = CaptureAllClick
    end
    object DefaultBitmap: TMenuItem
      Caption = 'Default'
      OnClick = DefaultBitmapClick
    end
    object CreateLampMask1: TMenuItem
      Caption = 'Create/Update Lamp Mask'
      OnClick = CreateLampMask1Click
    end
    object DiscReelEditor: TMenuItem
      Caption = 'Disc Reel Editor'
      OnClick = DiscReelEditorClick
    end
    object CreateGradientMask1: TMenuItem
      Caption = 'Create Gradient Mask'
      OnClick = CreateGradientMask1Click
    end
    object Clear1: TMenuItem
      Caption = 'Clear'
      OnClick = Clear1Click
    end
  end
  object ColourMenu: TPopupMenu
    OnPopup = ColourMenuPopup
    Left = 577
    Top = 46
    object SetColour: TMenuItem
      Caption = 'Set Colour'
      OnClick = SetColourClick
    end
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
    object ModifyColour: TMenuItem
      Caption = 'Modify Colour'
      OnClick = ModifyColourClick
    end
  end
  object TestTimer: TTimer
    Enabled = False
    Interval = 200
    OnTimer = TestTimerTimer
    Left = 604
    Top = 38
  end
  object ShortcutPopup: TPopupMenu
    Left = 569
    Top = 107
    object Clear2: TMenuItem
      Caption = 'Clear'
      OnClick = Clear2Click
    end
  end
end
