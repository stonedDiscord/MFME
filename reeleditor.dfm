object ReelEditorForm: TReelEditorForm
  Left = 1029
  Top = 488
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSizeToolWin
  Caption = 'Reel Editor'
  ClientHeight = 591
  ClientWidth = 718
  Color = clBtnFace
  Constraints.MinHeight = 650
  Constraints.MinWidth = 340
  DoubleBuffered = True
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -13
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  KeyPreview = True
  Menu = MainMenu1
  OldCreateOrder = True
  Position = poScreenCenter
  Scaled = False
  OnClose = FormClose
  OnCloseQuery = FormCloseQuery
  OnMouseWheel = FormMouseWheel
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 16
  object Panel1: TScrollBox
    Left = 0
    Top = 0
    Width = 378
    Height = 591
    VertScrollBar.Smooth = True
    VertScrollBar.Tracking = True
    Align = alClient
    BevelInner = bvNone
    BevelOuter = bvRaised
    BorderStyle = bsNone
    DoubleBuffered = False
    ParentDoubleBuffered = False
    TabOrder = 0
  end
  object Panel3: TPanel
    Left = 378
    Top = 0
    Width = 340
    Height = 591
    Align = alRight
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 1
    object Apply: TSpeedButton
      Left = 256
      Top = 450
      Width = 57
      Height = 33
      Caption = 'Apply'
      Enabled = False
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
      OnClick = ApplyClick
    end
    object Undo: TSpeedButton
      Left = 256
      Top = 490
      Width = 57
      Height = 33
      Caption = 'Undo'
      Enabled = False
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
      OnClick = UndoClick
    end
    object Label1: TLabel
      Left = 8
      Top = 4
      Width = 59
      Height = 13
      Caption = 'SCRATCH'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = [fsBold]
      ParentFont = False
    end
    object Label2: TLabel
      Left = 266
      Top = 410
      Width = 53
      Height = 13
      Caption = 'Def BG Col'
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
    end
    object GroupBox1: TGroupBox
      Left = 74
      Top = 4
      Width = 257
      Height = 154
      Caption = ' Preview Image '
      DoubleBuffered = True
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      TabOrder = 0
      object PreviewSize: TLabel
        Left = 166
        Top = 22
        Width = 23
        Height = 13
        Caption = '0 x 0'
      end
      object RollUp: TSpeedButton
        Left = 195
        Top = 45
        Width = 16
        Height = 21
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333000333
          3333333333777F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333FF7F7FFFF333333000090000
          3333333777737777F333333099999990333333373F3333373333333309999903
          333333337F33337F33333333099999033333333373F333733333333330999033
          3333333337F337F3333333333099903333333333373F37333333333333090333
          33333333337F7F33333333333309033333333333337373333333333333303333
          333333333337F333333333333330333333333333333733333333}
        NumGlyphs = 2
        OnClick = RollClick
      end
      object RollDown: TSpeedButton
        Tag = 1
        Left = 195
        Top = 82
        Width = 16
        Height = 21
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333303333
          333333333337F33333333333333033333333333333373F333333333333090333
          33333333337F7F33333333333309033333333333337373F33333333330999033
          3333333337F337F33333333330999033333333333733373F3333333309999903
          333333337F33337F33333333099999033333333373333373F333333099999990
          33333337FFFF3FF7F33333300009000033333337777F77773333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333300033333333333337773333333}
        NumGlyphs = 2
        OnClick = RollClick
      end
      object ScrollLeft: TSpeedButton
        Tag = 2
        Left = 172
        Top = 66
        Width = 21
        Height = 16
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
          3333333333333333333333333333333333333333333333333333333333333333
          333333333333333333333333333333333333333333333FF33333333333330033
          33333333333F77F33333333333009033333333333F7737F33333333300999033
          3333333F773337FFFFFF33009999900000003F77333337777777009999999999
          9990773FF33333FFFFF7330099999000000033773FF337777777333300999033
          33333333773FF7F3333333333300903333333333337737F33333333333330033
          3333333333337733333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333333333333}
        Layout = blGlyphRight
        NumGlyphs = 2
        OnClick = RollClick
      end
      object ScrollRight: TSpeedButton
        Tag = 3
        Left = 213
        Top = 66
        Width = 21
        Height = 16
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
          3333333333333333333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333FF3333333333333003333
          3333333333773FF3333333333309003333333333337F773FF333333333099900
          33333FFFFF7F33773FF30000000999990033777777733333773F099999999999
          99007FFFFFFF33333F7700000009999900337777777F333F7733333333099900
          33333333337F3F77333333333309003333333333337F77333333333333003333
          3333333333773333333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333333333333}
        NumGlyphs = 2
        OnClick = RollClick
      end
      object Label5: TLabel
        Left = 194
        Top = 109
        Width = 18
        Height = 13
        Caption = 'Roll'
      end
      object BigReel: TImage32
        Left = 14
        Top = 19
        Width = 140
        Height = 132
        Bitmap.StretchFilter = sfLinear
        BitmapAlign = baCenter
        CheckerBoard = True
        CheckerSize = 7
        CheckerColourOn = clSilver
        CheckerColourOff = clWhite
        Color = clBtnFace
        ParentColor = False
        PopupMenu = BigReelMenu
        Scale = 1.000000000000000000
        ScaleMode = smResize
        TabOrder = 0
        OnChange = BigReelChange
        OnDragDrop = ImageDrop
        OnDragOver = ReelDragOver
        OnMouseDown = BigReelMouseDown
      end
    end
    object GroupBox2: TGroupBox
      Left = 74
      Top = 160
      Width = 257
      Height = 154
      Caption = ' Overlay Image ( Transparent ) '
      DoubleBuffered = True
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      TabOrder = 1
      object OverlaySize: TLabel
        Left = 166
        Top = 22
        Width = 23
        Height = 13
        Caption = '0 x 0'
      end
      object SpeedButton1: TSpeedButton
        Left = 195
        Top = 45
        Width = 16
        Height = 21
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333000333
          3333333333777F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333FF7F7FFFF333333000090000
          3333333777737777F333333099999990333333373F3333373333333309999903
          333333337F33337F33333333099999033333333373F333733333333330999033
          3333333337F337F3333333333099903333333333373F37333333333333090333
          33333333337F7F33333333333309033333333333337373333333333333303333
          333333333337F333333333333330333333333333333733333333}
        NumGlyphs = 2
        OnClick = RollClickOverlay
      end
      object SpeedButton2: TSpeedButton
        Tag = 2
        Left = 172
        Top = 66
        Width = 21
        Height = 16
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
          3333333333333333333333333333333333333333333333333333333333333333
          333333333333333333333333333333333333333333333FF33333333333330033
          33333333333F77F33333333333009033333333333F7737F33333333300999033
          3333333F773337FFFFFF33009999900000003F77333337777777009999999999
          9990773FF33333FFFFF7330099999000000033773FF337777777333300999033
          33333333773FF7F3333333333300903333333333337737F33333333333330033
          3333333333337733333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333333333333}
        Layout = blGlyphRight
        NumGlyphs = 2
        OnClick = RollClickOverlay
      end
      object SpeedButton3: TSpeedButton
        Tag = 3
        Left = 213
        Top = 66
        Width = 21
        Height = 16
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
          3333333333333333333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333FF3333333333333003333
          3333333333773FF3333333333309003333333333337F773FF333333333099900
          33333FFFFF7F33773FF30000000999990033777777733333773F099999999999
          99007FFFFFFF33333F7700000009999900337777777F333F7733333333099900
          33333333337F3F77333333333309003333333333337F77333333333333003333
          3333333333773333333333333333333333333333333333333333333333333333
          3333333333333333333333333333333333333333333333333333}
        NumGlyphs = 2
        OnClick = RollClickOverlay
      end
      object SpeedButton4: TSpeedButton
        Tag = 1
        Left = 195
        Top = 82
        Width = 16
        Height = 21
        Glyph.Data = {
          76010000424D7601000000000000760000002800000020000000100000000100
          04000000000000010000120B0000120B00001000000000000000000000000000
          800000800000008080008000000080008000808000007F7F7F00BFBFBF000000
          FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333303333
          333333333337F33333333333333033333333333333373F333333333333090333
          33333333337F7F33333333333309033333333333337373F33333333330999033
          3333333337F337F33333333330999033333333333733373F3333333309999903
          333333337F33337F33333333099999033333333373333373F333333099999990
          33333337FFFF3FF7F33333300009000033333337777F77773333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333309033333333333337F7F333333333333090333
          33333333337F7F33333333333300033333333333337773333333}
        NumGlyphs = 2
        OnClick = RollClickOverlay
      end
      object Label6: TLabel
        Left = 194
        Top = 109
        Width = 18
        Height = 13
        Caption = 'Roll'
      end
      object Overlay: TImage32
        Tag = 1
        Left = 14
        Top = 17
        Width = 140
        Height = 132
        Bitmap.StretchFilter = sfLinear
        BitmapAlign = baCenter
        CheckerBoard = True
        CheckerSize = 7
        CheckerColourOn = clSilver
        CheckerColourOff = clWhite
        Color = clBtnFace
        ParentColor = False
        PopupMenu = BigReelMenu
        Scale = 1.000000000000000000
        ScaleMode = smResize
        TabOrder = 0
        OnChange = OverlayChange
        OnDragDrop = ImageDrop
        OnDragOver = ReelDragOver
        OnMouseDown = OverlayMouseDown
      end
    end
    object GroupBox3: TGroupBox
      Left = 74
      Top = 316
      Width = 257
      Height = 49
      Caption = ' Box '
      DoubleBuffered = True
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      TabOrder = 2
      object Label7: TLabel
        Left = 25
        Top = 21
        Width = 49
        Height = 13
        Caption = 'Thickness'
      end
      object Label9: TLabel
        Left = 119
        Top = 21
        Width = 28
        Height = 13
        Caption = 'Offset'
      end
      object AddBox: TSpeedButton
        Left = 184
        Top = 18
        Width = 65
        Height = 21
        Caption = 'Add Box'
        OnClick = AddBoxClick
      end
      object Thickness: TEdit
        Left = 84
        Top = 18
        Width = 25
        Height = 21
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 0
        Text = '8'
      end
      object Offset: TEdit
        Left = 154
        Top = 18
        Width = 25
        Height = 21
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 1
        Text = '10'
      end
    end
    object GroupBox4: TGroupBox
      Left = 74
      Top = 369
      Width = 183
      Height = 65
      Caption = ' Add Symbol '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
      TabOrder = 3
      object AddNumber: TSpeedButton
        Left = 48
        Top = 24
        Width = 35
        Height = 25
        Caption = 'Add'
        OnClick = AddNumberClick
      end
      object SymbolFont: TSpeedButton
        Left = 89
        Top = 24
        Width = 36
        Height = 25
        Caption = 'Font'
        OnClick = SymbolFontClick
      end
      object Symbol: TEdit
        Left = 16
        Top = 26
        Width = 25
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 0
      end
      object SymFont: TPanel
        Left = 131
        Top = 16
        Width = 41
        Height = 41
        Caption = 'A'
        Color = clBlack
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWhite
        Font.Height = -24
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 1
        OnClick = FontBGClick
      end
    end
    object GroupBox5: TGroupBox
      Left = 74
      Top = 442
      Width = 169
      Height = 95
      Caption = ' Add Text '
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentFont = False
      TabOrder = 4
      object TxtFont: TSpeedButton
        Left = 108
        Top = 64
        Width = 49
        Height = 25
        Caption = 'Font'
        OnClick = TxtFontClick
      end
      object AddText: TSpeedButton
        Left = 8
        Top = 56
        Width = 57
        Height = 25
        Caption = 'Add'
        OnClick = AddTextClick
      end
      object Word: TEdit
        Left = 8
        Top = 26
        Width = 89
        Height = 23
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -13
        Font.Name = 'Fixedsys'
        Font.Style = []
        MaxLength = 10
        ParentFont = False
        TabOrder = 0
      end
      object TextFont: TPanel
        Left = 112
        Top = 16
        Width = 41
        Height = 41
        Caption = 'A'
        Color = clBlack
        Font.Charset = DEFAULT_CHARSET
        Font.Color = clWhite
        Font.Height = -24
        Font.Name = 'MS Sans Serif'
        Font.Style = [fsBold]
        ParentFont = False
        TabOrder = 1
        OnClick = FontBGClick
      end
    end
    object Scratch: TImage32
      Left = 8
      Top = 22
      Width = 60
      Height = 525
      Bitmap.StretchFilter = sfSpline
      BitmapAlign = baTopLeft
      CheckerBoard = False
      CheckerSize = 10
      CheckerColourOn = clSilver
      CheckerColourOff = clWhite
      Color = clWhite
      ParentColor = False
      PopupMenu = ScratchPadMenu
      Scale = 1.000000000000000000
      ScaleMode = smStretch
      TabOrder = 5
      OnDragDrop = ScratchDrop
      OnDragOver = ScratchDrag
      OnMouseDown = ScratchMouseDown
    end
    object DefaultBGColour: TPanel
      Left = 268
      Top = 378
      Width = 49
      Height = 25
      Color = clWhite
      ParentBackground = False
      PopupMenu = ColourMenu
      TabOrder = 6
      OnClick = DefaultBGColourClick
    end
    object GroupBox6: TGroupBox
      Left = 74
      Top = 537
      Width = 257
      Height = 49
      Caption = 'Border'
      DoubleBuffered = True
      Font.Charset = DEFAULT_CHARSET
      Font.Color = clWindowText
      Font.Height = -11
      Font.Name = 'MS Sans Serif'
      Font.Style = []
      ParentDoubleBuffered = False
      ParentFont = False
      TabOrder = 7
      object Label3: TLabel
        Left = 9
        Top = 20
        Width = 48
        Height = 13
        Caption = 'Left/Right'
      end
      object Label4: TLabel
        Left = 94
        Top = 19
        Width = 57
        Height = 13
        Caption = 'Top/Bottom'
      end
      object BorderX: TEdit
        Left = 63
        Top = 16
        Width = 25
        Height = 21
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 0
        Text = '0'
        OnChange = BorderXChange
      end
      object BorderY: TEdit
        Left = 157
        Top = 16
        Width = 25
        Height = 21
        Font.Charset = ANSI_CHARSET
        Font.Color = clWindowText
        Font.Height = -11
        Font.Name = 'MS Sans Serif'
        Font.Style = []
        MaxLength = 2
        ParentFont = False
        TabOrder = 1
        Text = '0'
        OnChange = BorderYChange
      end
    end
  end
  object MainMenu1: TMainMenu
    Left = 181
    Top = 76
    object File1: TMenuItem
      Caption = 'File'
      object LoadImages1: TMenuItem
        Caption = 'Load Images'
        OnClick = LoadImagesClick
      end
      object SaveImages1: TMenuItem
        Caption = 'Save Images'
        OnClick = SaveImagesClick
      end
      object SaveBands1: TMenuItem
        Caption = 'Save Bands'
        OnClick = SaveBands1Click
      end
    end
    object Edit1: TMenuItem
      Caption = 'Edit'
      object Clear: TMenuItem
        Caption = 'Clear All'
        OnClick = ClearClick
      end
      object Default: TMenuItem
        Caption = 'Default All'
        OnClick = DefaultClick
      end
    end
  end
  object OpenPictureDialog1: TOpenPictureDialog
    Filter = 'Images |*.bmp; *.jpg'
    Options = [ofHideReadOnly, ofAllowMultiSelect, ofFileMustExist]
    Left = 263
    Top = 136
  end
  object SaveDialog1: TSaveDialog
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 108
    Top = 8
  end
  object FontDialog1: TFontDialog
    Font.Charset = ANSI_CHARSET
    Font.Color = clWhite
    Font.Height = -64
    Font.Name = 'Times New Roman'
    Font.Style = [fsBold]
    Left = 184
    Top = 6
  end
  object FontDialog2: TFontDialog
    Font.Charset = ANSI_CHARSET
    Font.Color = clWhite
    Font.Height = -35
    Font.Name = 'Times New Roman'
    Font.Style = [fsBold]
    Left = 223
    Top = 10
  end
  object ColorDialog: TColorDialog
    Left = 144
    Top = 6
  end
  object ImageMenu: TPopupMenu
    OnPopup = ImageMenuPopup
    Left = 107
    Top = 63
    object GraphicEditor1: TMenuItem
      Caption = 'Graphic Editor'
      OnClick = GraphicEditor1Click
    end
    object LoadImages2: TMenuItem
      Caption = 'Load Images'
      OnClick = LoadImages2Click
    end
    object LoadBand2: TMenuItem
      Caption = 'Load Band'
      OnClick = LoadBand2Click
    end
    object SaveBand1: TMenuItem
      Caption = 'Save Band'
      OnClick = SaveBand1Click
    end
    object ResizeBand1: TMenuItem
      Caption = 'Shrink Band'
      OnClick = ResizeBand1Click
    end
    object Copy: TMenuItem
      Caption = 'Copy'
      OnClick = CopyClick
    end
    object Paste: TMenuItem
      Caption = 'Paste'
      Enabled = False
      OnClick = PasteClick
    end
    object ScrollUp: TMenuItem
      Caption = 'Rotate Symbol CCW'
      Visible = False
      OnClick = ScrollClick
    end
    object ScrollDown: TMenuItem
      Tag = 1
      Caption = 'Rotate Symbol CW'
      Visible = False
      OnClick = ScrollClick
    end
    object RollUp1: TMenuItem
      Caption = 'Rotate Pixel CCW'
      Visible = False
      OnClick = RollUpClick
    end
    object RollDown1: TMenuItem
      Tag = 1
      Caption = 'Rotate Pixel CW'
      Visible = False
      OnClick = RollUpClick
    end
    object Rotate1801: TMenuItem
      Caption = 'Rotate 180'
      OnClick = Rotate1801Click
    end
    object Flip1: TMenuItem
      Caption = 'Mirror'
      OnClick = Flip1Click
    end
    object Reverse: TMenuItem
      Caption = 'Reverse'
      OnClick = ReverseClick
    end
    object Split2: TMenuItem
      Caption = 'Split Symbols'
      object woSymbols1: TMenuItem
        Caption = 'Two Symbols'
        object Split1: TMenuItem
          Tag = -1
          Caption = 'Split Left'
          OnClick = SplitTwoClick
        end
        object SplitRight1: TMenuItem
          Tag = 1
          Caption = 'Split Right'
          OnClick = SplitTwoClick
        end
      end
      object hreeSymbols1: TMenuItem
        Caption = 'Three Symbols'
        object SplitLeft1: TMenuItem
          Tag = -1
          Caption = 'Split Left'
          OnClick = SplitThreeClick
        end
        object SplitMiddle1: TMenuItem
          Caption = 'Split Middle'
          OnClick = SplitThreeClick
        end
        object SplitRight2: TMenuItem
          Tag = 1
          Caption = 'Split Right'
          OnClick = SplitThreeClick
        end
      end
    end
    object CopyToScratch: TMenuItem
      Caption = 'Copy To Scratch'
      OnClick = CopyToScratchClick
    end
    object Undo1: TMenuItem
      Caption = 'Undo'
      OnClick = Undo1Click
    end
    object Preview: TMenuItem
      Caption = 'Preview'
      OnClick = PreviewClick
    end
    object Default1: TMenuItem
      Caption = 'Default Vertical'
      OnClick = DefaultVertClick
    end
    object DefaultVert1: TMenuItem
      Tag = 1
      Caption = 'Default Horizontal'
      OnClick = DefaultHorzClick
    end
    object ConvertToHorizontal1: TMenuItem
      Caption = 'Convert to Horizontal'
      object N75Width1: TMenuItem
        Tag = 75
        Caption = '75% Width'
        OnClick = ConvertToHorizontal1Click
      end
      object N80Width1: TMenuItem
        Tag = 80
        Caption = '80% Width'
        OnClick = ConvertToHorizontal1Click
      end
      object N85Width1: TMenuItem
        Tag = 85
        Caption = '85% Width'
        OnClick = ConvertToHorizontal1Click
      end
      object N90Width1: TMenuItem
        Tag = 90
        Caption = '90% Width'
        OnClick = ConvertToHorizontal1Click
      end
      object N95Width1: TMenuItem
        Tag = 95
        Caption = '95% Width'
        OnClick = ConvertToHorizontal1Click
      end
      object N100Width1: TMenuItem
        Tag = 100
        Caption = '100% Width'
        OnClick = ConvertToHorizontal1Click
      end
    end
    object Clear1: TMenuItem
      Caption = 'Clear'
      OnClick = Clear1Click
    end
  end
  object BigReelMenu: TPopupMenu
    OnPopup = BigReelMenuPopup
    Left = 266
    Top = 9
    object GraphicEditor2: TMenuItem
      Caption = 'Graphic Editor'
      OnClick = GraphicEditor2Click
    end
    object MenuItem1: TMenuItem
      Caption = 'Load Image'
      OnClick = MenuItem1Click
    end
    object AddOverlay1: TMenuItem
      Caption = 'Add Overlay'
      OnClick = AddOverlay1Click
    end
    object Copy2: TMenuItem
      Caption = 'Copy'
      OnClick = Copy2Click
    end
    object Paste2: TMenuItem
      Caption = 'Paste'
      OnClick = Paste2Click
    end
    object Preview1: TMenuItem
      Caption = 'Preview'
      OnClick = Preview1Click
    end
    object Clear2: TMenuItem
      Caption = 'Clear'
      OnClick = Clear2Click
    end
  end
  object ScratchPadMenu: TPopupMenu
    Left = 100
    Top = 122
    object LoadScratcthpad1: TMenuItem
      Caption = 'Load Scratchpad'
      OnClick = LoadScratcthpad1Click
    end
    object SaveScratchpad1: TMenuItem
      Caption = 'Save Scratchpad'
      OnClick = SaveScratchpad1Click
    end
    object LoadBitmaps1: TMenuItem
      Caption = 'Load Symbols'
      OnClick = LoadBitmaps1Click
    end
    object Browser: TMenuItem
      Caption = 'Scratchpad Browser'
      OnClick = BrowserClick
    end
    object Clear3: TMenuItem
      Caption = 'Clear'
      OnClick = Clear3Click
    end
  end
  object OpenDialog1: TOpenDialog
    DefaultExt = 'scr'
    Options = [ofHideReadOnly, ofFileMustExist, ofEnableSizing]
    Left = 267
    Top = 61
  end
  object ColourMenu: TPopupMenu
    Left = 176
    Top = 140
    object SetColour1: TMenuItem
      Caption = 'Set Colour'
      OnClick = SetColour1Click
    end
    object Copy1: TMenuItem
      Caption = 'Copy'
      OnClick = Copy1Click
    end
    object Paste1: TMenuItem
      Caption = 'Paste'
      OnClick = Paste1Click
    end
  end
end
