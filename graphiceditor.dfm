object GraphicEditorForm: TGraphicEditorForm
  Left = 950
  Top = 434
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSizeToolWin
  Caption = 'Graphic Editor'
  ClientHeight = 641
  ClientWidth = 632
  Color = clBtnFace
  Constraints.MinHeight = 700
  Constraints.MinWidth = 647
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  Menu = MainMenu1
  OldCreateOrder = False
  Position = poMainFormCenter
  ScreenSnap = True
  OnClose = FormClose
  OnMouseWheel = FormMouseWheel
  PixelsPerInch = 96
  TextHeight = 13
  object Bevel3: TBevel
    Left = 13
    Top = 41
    Width = 611
    Height = 239
    Shape = bsFrame
  end
  object SpeedButton1: TSpeedButton
    Left = 29
    Top = 111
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
    OnClick = ScrollClick
  end
  object SpeedButton2: TSpeedButton
    Tag = 2
    Left = 55
    Top = 94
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
    OnClick = ScrollClick
  end
  object SpeedButton3: TSpeedButton
    Tag = 1
    Left = 74
    Top = 111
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
    OnClick = ScrollClick
  end
  object SpeedButton5: TSpeedButton
    Tag = 3
    Left = 55
    Top = 122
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
    OnClick = ScrollClick
  end
  object Label18: TLabel
    Left = 48
    Top = 144
    Width = 26
    Height = 13
    Caption = 'Scroll'
  end
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 632
    Height = 291
    Align = alClient
    TabOrder = 0
    object LargeView: TImgView32
      Left = 1
      Top = 1
      Width = 630
      Height = 289
      Align = alClient
      Bitmap.DrawMode = dmBlend
      CheckerBoard = True
      CheckerSize = 10
      CheckerColourOn = clSilver
      CheckerColourOff = clWhite
      Color = clYellow
      ParentColor = False
      Scale = 1.000000000000000000
      ScaleMode = smScale
      ScrollBars.ShowHandleGrip = True
      ScrollBars.Style = rbsDefault
      SizeGrip = sgNone
      OverSize = 0
      TabOrder = 0
      OnMouseDown = LargeViewMouseDown
      OnMouseLeave = LargeViewMouseLeave
      OnMouseMove = LargeViewMouseMove
      OnMouseUp = LargeViewMouseUp
    end
  end
  object StatusBar1: TStatusBar
    Left = 0
    Top = 620
    Width = 632
    Height = 21
    DoubleBuffered = False
    Panels = <
      item
        Text = 'X = 0, Y = 0'
        Width = 100
      end
      item
        Text = 'Colour = 00000000'
        Width = 110
      end
      item
        Style = psOwnerDraw
        Width = 30
      end
      item
        Text = 'Trans Colour = 00000000'
        Width = 140
      end
      item
        Text = 'Size 0, 0'
        Width = 100
      end
      item
        Text = 'Component ='
        Width = 50
      end>
    ParentDoubleBuffered = False
    OnDrawPanel = StatusBar1DrawPanel
  end
  object Panel2: TPanel
    Left = 0
    Top = 291
    Width = 632
    Height = 329
    Align = alBottom
    DoubleBuffered = False
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 2
    object Bevel1: TBevel
      Left = 6
      Top = 31
      Width = 617
      Height = 243
      Shape = bsFrame
    end
    object Bevel2: TBevel
      Left = 6
      Top = 277
      Width = 618
      Height = 46
      Shape = bsFrame
    end
    object LoadBitmap: TSpeedButton
      Left = 17
      Top = 288
      Width = 78
      Height = 26
      Caption = 'Load Bitmap'
      OnClick = LoadBitmapClick
    end
    object Label1: TLabel
      Left = 21
      Top = 47
      Width = 27
      Height = 13
      Caption = 'Scale'
    end
    object ScaleValue: TLabel
      Left = 211
      Top = 47
      Width = 18
      Height = 13
      Caption = '100'
    end
    object Label4: TLabel
      Left = 460
      Top = 67
      Width = 49
      Height = 13
      Caption = 'Brightness'
    end
    object BrightnessValue: TLabel
      Left = 590
      Top = 47
      Width = 26
      Height = 13
      Caption = '100%'
    end
    object Label10: TLabel
      Left = 461
      Top = 179
      Width = 48
      Height = 13
      Caption = 'Saturation'
    end
    object Label11: TLabel
      Left = 349
      Top = 123
      Width = 20
      Height = 13
      Caption = 'Red'
    end
    object Label12: TLabel
      Left = 349
      Top = 142
      Width = 29
      Height = 13
      Caption = 'Green'
    end
    object Label13: TLabel
      Left = 349
      Top = 161
      Width = 21
      Height = 13
      Caption = 'Blue'
    end
    object SaveBitmap: TSpeedButton
      Left = 101
      Top = 288
      Width = 78
      Height = 26
      Caption = 'Save Bitmap'
      OnClick = SaveBitmapClick
    end
    object Apply: TSpeedButton
      Left = 548
      Top = 288
      Width = 71
      Height = 26
      Caption = 'Apply'
      Enabled = False
      OnClick = ApplyClick
    end
    object Undo: TSpeedButton
      Left = 407
      Top = 288
      Width = 71
      Height = 26
      Caption = 'Undo'
      Enabled = False
      OnClick = UndoClick
    end
    object RedValue: TLabel
      Left = 592
      Top = 121
      Width = 26
      Height = 13
      Caption = '100%'
    end
    object GreenValue: TLabel
      Left = 591
      Top = 143
      Width = 26
      Height = 13
      Caption = '100%'
    end
    object BlueValue: TLabel
      Left = 591
      Top = 163
      Width = 26
      Height = 13
      Caption = '100%'
    end
    object ContrastValue: TLabel
      Left = 590
      Top = 83
      Width = 26
      Height = 13
      Caption = '100%'
    end
    object Label27: TLabel
      Left = 465
      Top = 102
      Width = 39
      Height = 13
      Caption = 'Contrast'
    end
    object ScrollUp: TSpeedButton
      Tag = 2
      Left = 213
      Top = 77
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
      OnClick = ScrollClick
    end
    object ScrollDown: TSpeedButton
      Tag = 3
      Left = 213
      Top = 104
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
      OnClick = ScrollClick
    end
    object ScrollRight: TSpeedButton
      Tag = 1
      Left = 231
      Top = 93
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
      OnClick = ScrollClick
    end
    object ScrollLeft: TSpeedButton
      Left = 190
      Top = 93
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
      OnClick = ScrollClick
    end
    object Draw: TSpeedButton
      Tag = 1
      Left = 333
      Top = 221
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Draw'
      OnClick = ModeClick
    end
    object Dropper: TSpeedButton
      Tag = 9
      Left = 333
      Top = 246
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Dropper'
      OnClick = ModeClick
    end
    object BlockFill: TSpeedButton
      Tag = 4
      Left = 447
      Top = 221
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Block Fill'
      OnClick = ModeClick
    end
    object Label30: TLabel
      Left = 270
      Top = 227
      Width = 30
      Height = 13
      Caption = 'Colour'
    end
    object FloodFill: TSpeedButton
      Tag = 10
      Left = 504
      Top = 221
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Flood Fill'
      OnClick = ModeClick
    end
    object Label21: TLabel
      Left = 158
      Top = 94
      Width = 26
      Height = 13
      Caption = 'Scroll'
    end
    object Line: TSpeedButton
      Tag = 2
      Left = 390
      Top = 221
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Line'
      OnClick = ModeClick
    end
    object Lasso: TSpeedButton
      Tag = 8
      Left = 390
      Top = 196
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Lasso'
      OnClick = ModeClick
    end
    object Circle: TSpeedButton
      Tag = 5
      Left = 390
      Top = 246
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Circle'
      OnClick = ModeClick
    end
    object Ellipse: TSpeedButton
      Tag = 6
      Left = 447
      Top = 246
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Ellipse'
      OnClick = ModeClick
    end
    object Box: TSpeedButton
      Tag = 3
      Left = 561
      Top = 221
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Box'
      OnClick = ModeClick
    end
    object Label33: TLabel
      Left = 251
      Top = 253
      Width = 49
      Height = 13
      Caption = 'Thickness'
    end
    object Redo: TSpeedButton
      Left = 477
      Top = 288
      Width = 71
      Height = 26
      Caption = 'Redo'
      Enabled = False
      OnClick = RedoClick
    end
    object Select: TSpeedButton
      Tag = 7
      Left = 333
      Top = 196
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Select'
      OnClick = ModeClick
    end
    object GrayScale: TSpeedButton
      Left = 504
      Top = 246
      Width = 57
      Height = 25
      AllowAllUp = True
      Caption = 'GrayScale'
      OnClick = GrayScaleClick
    end
    object AllTransparencyValue: TLabel
      Left = 241
      Top = 157
      Width = 18
      Height = 13
      Caption = '255'
    end
    object Label16: TLabel
      Left = 88
      Top = 140
      Width = 79
      Height = 13
      Caption = 'All Transparency'
    end
    object StretchOutH: TSpeedButton
      Left = 64
      Top = 84
      Width = 21
      Height = 16
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000120B0000120B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
        3333333333333333333333333333333333333333333333333333333333333333
        3333333333333FF3333333333333333333333333333F77F33333333333000033
        333333333F7737F333333333009009003333333F773337FFFFFF330099900999
        00333F773333377777773099999009999903373FF33333FFFFF7099999900999
        999073773FF33777777730999990099999033333773FF7F33333330099900999
        00333333337737F3333333330090090033333333333377333333333333000033
        3333333333333333333333333333333333333333333333333333333333333333
        3333333333333333333333333333333333333333333333333333}
      NumGlyphs = 2
      Spacing = 0
      OnClick = StretchClick
    end
    object StretchOutV: TSpeedButton
      Tag = 2
      Left = 66
      Top = 101
      Width = 16
      Height = 21
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000120B0000120B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333303333
        333333333337F33333333333330903333333333333373F333333333330999033
        33333333337F7F33333333333099903333333333337373F33333333309999903
        3333333337F337F33333333309999903333333333733373F3333333099999990
        333333337F33337F33333330000000003333333373333373F333333000000000
        33333337FFFF3FF7F33333309999999033333337777F77773333333309999903
        33333333337F7F33333333330999990333333333337F7F333333333330999033
        33333333337F7F33333333333099903333333333337F7F333333333333090333
        33333333337F7F33333333333330333333333333337773333333}
      NumGlyphs = 2
      OnClick = StretchClick
    end
    object StretchInH: TSpeedButton
      Tag = 1
      Left = 85
      Top = 84
      Width = 21
      Height = 16
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000120B0000120B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333333333333
        3333333333333333333333333333333333333333333333333333333333333333
        3333333333333333333333333333333333333333333FF3333333003333333333
        3300333333773FF3333309003333333300903333337F773FF333099900333300
        99903FFFFF7F33773FF30999990330999990777777733333773F099999900999
        99907FFFFFFF33333F7709999903309999907777777F333F7733099900333300
        99903333337F3F77333309003333333300903333337F77333333003333333333
        3300333333773333333333333333333333333333333333333333333333333333
        3333333333333333333333333333333333333333333333333333}
      NumGlyphs = 2
      OnClick = StretchClick
    end
    object StretchInV: TSpeedButton
      Tag = 3
      Left = 88
      Top = 101
      Width = 16
      Height = 21
      Glyph.Data = {
        76010000424D7601000000000000760000002800000020000000100000000100
        04000000000000010000120B0000120B00001000000000000000000000000000
        8000008000000080800080000000800080008080000080808000C0C0C0000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00333000000000
        3333333333777F33333333309999999033333333337F7F333333333309999903
        33333333337F7F33333333330999990333333333337F7F333333333330999033
        33333333337F7F33333333333099903333333333FF7F7FFFF333333333090333
        3333333777737777F333333333303333333333373F3333373333333333303333
        333333337F33337F33333333330903333333333373F333733333333330999033
        3333333337F337F3333333333099903333333333373F37333333333309999903
        33333333337F7F33333333330999990333333333337373333333333099999990
        333333333337F333333333300000000033333333333733333333}
      NumGlyphs = 2
      OnClick = StretchClick
    end
    object Label19: TLabel
      Left = 13
      Top = 94
      Width = 34
      Height = 13
      Caption = 'Stretch'
    end
    object SetTransparency: TSpeedButton
      Left = 37
      Top = 213
      Width = 46
      Height = 25
      Caption = 'Set'
      OnClick = SetTransparencyClick
    end
    object ClearTransparency: TSpeedButton
      Left = 85
      Top = 213
      Width = 46
      Height = 25
      Caption = 'Clear'
      OnClick = ClearTransparencyClick
    end
    object ClearTransparent: TSpeedButton
      Left = 133
      Top = 213
      Width = 46
      Height = 25
      Caption = 'Clear All'
      OnClick = ClearTransparentClick
    end
    object FloodFillOutline: TSpeedButton
      Tag = 11
      Left = 561
      Top = 195
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 1
      Caption = 'Fill Outline'
      OnClick = ModeClick
    end
    object Label17: TLabel
      Left = 129
      Top = 253
      Width = 85
      Height = 13
      Caption = 'Flood Fill Pixel Diff'
    end
    object ColourTransparencyValue: TLabel
      Left = 241
      Top = 192
      Width = 18
      Height = 13
      Caption = '255'
    end
    object Label29: TLabel
      Left = 78
      Top = 175
      Width = 98
      Height = 13
      Caption = 'Colour Transparency'
    end
    object SetBrightness: TSpeedButton
      Tag = 255
      Left = 333
      Top = 44
      Width = 46
      Height = 19
      Caption = '255'
      OnClick = SetBrightnessClick
    end
    object SetContrast: TSpeedButton
      Left = 333
      Top = 80
      Width = 46
      Height = 19
      Caption = '255'
      OnClick = SetBrightnessClick
    end
    object SaveSelection: TSpeedButton
      Left = 185
      Top = 288
      Width = 78
      Height = 26
      Caption = 'Save Selection'
      Enabled = False
      OnClick = SaveSelectionClick
    end
    object Erase: TSpeedButton
      Left = 447
      Top = 196
      Width = 57
      Height = 25
      AllowAllUp = True
      GroupIndex = 2
      Caption = 'Erase'
    end
    object Scale: TScrollBar
      Left = 54
      Top = 46
      Width = 151
      Height = 16
      LargeChange = 4
      Min = 1
      PageSize = 0
      Position = 1
      TabOrder = 0
      OnChange = ScaleChange
    end
    object Brightness: TScrollBar
      Left = 390
      Top = 45
      Width = 196
      Height = 16
      Max = 512
      PageSize = 0
      Position = 255
      TabOrder = 1
      OnChange = BrightnessChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object Red: TScrollBar
      Left = 390
      Top = 121
      Width = 196
      Height = 17
      Max = 511
      PageSize = 0
      Position = 255
      TabOrder = 2
      OnChange = SaturationChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object Green: TScrollBar
      Tag = 1
      Left = 390
      Top = 140
      Width = 196
      Height = 17
      Max = 511
      PageSize = 0
      Position = 255
      TabOrder = 3
      OnChange = SaturationChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object Blue: TScrollBar
      Tag = 2
      Left = 390
      Top = 161
      Width = 196
      Height = 17
      Max = 511
      PageSize = 0
      Position = 255
      TabOrder = 4
      OnChange = SaturationChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object Contrast: TScrollBar
      Left = 390
      Top = 82
      Width = 196
      Height = 16
      Max = 511
      PageSize = 0
      Position = 255
      TabOrder = 5
      OnChange = ContrastChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object LayerTab: TTabControl
      Left = 1
      Top = 1
      Width = 630
      Height = 24
      Align = alTop
      TabOrder = 6
      TabPosition = tpBottom
      Tabs.Strings = (
        'BackGround')
      TabIndex = 0
      OnChange = LayerTabChange
    end
    object Thickness: TEdit
      Left = 306
      Top = 250
      Width = 21
      Height = 21
      MaxLength = 2
      TabOrder = 7
      Text = '1'
    end
    object DrawColour: TPanel
      Tag = 7
      Left = 306
      Top = 224
      Width = 21
      Height = 21
      Color = clWhite
      ParentBackground = False
      PopupMenu = ColourMenu
      TabOrder = 8
      OnMouseDown = DrawColourMouseDown
    end
    object Transparency: TScrollBar
      Left = 39
      Top = 155
      Width = 196
      Height = 17
      LargeChange = 10
      Max = 255
      PageSize = 0
      Position = 255
      TabOrder = 9
      OnChange = TransparencyChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
    object ShowCheckerBoard: TCheckBox
      Left = 21
      Top = 252
      Width = 91
      Height = 15
      Caption = 'Checker Board'
      Checked = True
      State = cbChecked
      TabOrder = 10
      OnClick = ShowCheckerBoardClick
    end
    object FloodFillDiff: TEdit
      Left = 220
      Top = 250
      Width = 25
      Height = 21
      MaxLength = 3
      TabOrder = 11
      Text = '0'
      OnChange = FloodFillDiffChange
    end
    object PerColourTransparency: TScrollBar
      Left = 39
      Top = 190
      Width = 196
      Height = 17
      LargeChange = 10
      Max = 255
      PageSize = 0
      Position = 255
      TabOrder = 12
      OnChange = PerColourTransparencyChange
      OnMouseEnter = SliderEnter
      OnMouseLeave = SliderExit
    end
  end
  object ColorDialog: TColorDialog
    Left = 205
    Top = 285
  end
  object ColourMenu: TPopupMenu
    Left = 352
    Top = 270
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
    object UniqueColour1: TMenuItem
      Caption = 'Unique Colour'
      OnClick = UniqueColour1Click
    end
    object MaskColour: TMenuItem
      Caption = 'Mask Colour'
      OnClick = MaskColourClick
    end
    object ModifyColour1: TMenuItem
      Caption = 'Modify Colour'
      OnClick = ModifyColour1Click
    end
  end
  object MainMenu1: TMainMenu
    Left = 287
    Top = 269
    object File1: TMenuItem
      Caption = 'File'
      object LoadBitmap3: TMenuItem
        Caption = 'Load Bitmap'
        OnClick = LoadBitmapClick
      end
      object SaveBitmap1: TMenuItem
        Caption = 'Save Bitmap'
        OnClick = SaveBitmapClick
      end
      object N4: TMenuItem
        Caption = '-'
      end
      object Exit1: TMenuItem
        Caption = 'Exit'
      end
    end
    object Layer1: TMenuItem
      Caption = 'Layer'
      object LayerVisible1: TMenuItem
        Caption = 'Layer Visible'
        OnClick = LayerVisibleClick
      end
      object LayerDrawMode1: TMenuItem
        Caption = 'Layer Draw Mode'
        object Blend1: TMenuItem
          Caption = 'Blend'
          RadioItem = True
          OnClick = DrawModeClick
        end
        object Additive1: TMenuItem
          Tag = 1
          Caption = 'Additive'
          RadioItem = True
          OnClick = DrawModeClick
        end
        object Opaque1: TMenuItem
          Tag = 2
          Caption = 'Opaque'
          RadioItem = True
          OnClick = DrawModeClick
        end
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object LoadBitmap1: TMenuItem
        Caption = 'Load Bitmap'
        OnClick = LoadBitmap1Click
      end
      object LoadNewLayer1: TMenuItem
        Caption = 'Load New Layer'
      end
      object CollapseLayers1: TMenuItem
        Caption = 'Collapse Layers'
        OnClick = CollapseLayers1Click
      end
      object N2: TMenuItem
        Caption = '-'
      end
      object NewLayer1: TMenuItem
        Caption = 'New Layer'
        OnClick = NewLayer1Click
      end
      object DeleteLayer1: TMenuItem
        Caption = 'Delete Layer'
        OnClick = DeleteLayer1Click
      end
      object ClearLayer1: TMenuItem
        Caption = 'Clear Layer'
        OnClick = LayerClear1Click
      end
    end
    object ools1: TMenuItem
      Caption = 'Tools'
      object ResizeBitmap1: TMenuItem
        Caption = 'Resize Bitmap'
        OnClick = ResizeBitmap1Click
      end
      object LampMask1: TMenuItem
        Caption = 'Lamp Mask'
        OnClick = LampMask1Click
      end
      object GradientMask1: TMenuItem
        Caption = 'Gradient Mask'
        OnClick = GradientMask1Click
      end
      object DiscReelEditor: TMenuItem
        Caption = 'Disc Reel Editor'
        OnClick = DiscReelEditorClick
      end
    end
  end
  object ShapeMenu: TPopupMenu
    AutoPopup = False
    OnPopup = ShapeMenuPopup
    Left = 417
    Top = 273
    object Copy2: TMenuItem
      Caption = 'Copy'
      OnClick = Copy2Click
    end
    object Cut1: TMenuItem
      Caption = 'Cut'
      OnClick = Cut1Click
    end
    object MaskBackground1: TMenuItem
      Caption = 'Mask Background'
      OnClick = MaskBackground1Click
    end
    object Fill1: TMenuItem
      Caption = 'Colour Fill'
      OnClick = Fill1Click
    end
    object UndoMove1: TMenuItem
      Caption = 'Undo Move'
      OnClick = UndoMove1Click
    end
    object UndoStretchScroll1: TMenuItem
      Caption = 'Undo Stretch/Scroll'
      OnClick = UndoStretchScroll1Click
    end
    object Delete1: TMenuItem
      Caption = 'Unselect'
      OnClick = Delete1Click
    end
  end
end
