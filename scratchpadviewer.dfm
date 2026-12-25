object ScratchPadForm: TScratchPadForm
  Left = 0
  Top = 0
  BorderStyle = bsSizeToolWin
  Caption = 'Scratchpad Viewer'
  ClientHeight = 483
  ClientWidth = 697
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnDestroy = FormDestroy
  OnMouseWheel = FormMouseWheel
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 697
    Height = 37
    Align = alTop
    DoubleBuffered = True
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 0
    object Reset: TSpeedButton
      Left = 12
      Top = 8
      Width = 49
      Height = 21
      Caption = 'Reset'
      OnClick = ResetClick
    end
    object Browse: TSpeedButton
      Left = 420
      Top = 8
      Width = 21
      Height = 21
      Glyph.Data = {
        F6000000424DF600000000000000760000002800000010000000100000000100
        0400000000008000000000000000000000001000000010000000000000000000
        BF0000BF000000BFBF00BF000000BF00BF00BFBF0000C0C0C000808080000000
        FF0000FF000000FFFF00FF000000FF00FF00FFFF0000FFFFFF00777777777777
        7777777777777777777777788888888888877700000000000088703838383838
        380870F3B3B3B3B3B308703B3B3B3B3B380870F3B3B3B3B3B308703B3B3B3B3B
        380870F3F3F3B3B3B3087700000F3B3B308777777703B3B380877777770F3F3F
        3077777777700000077777777777777777777777777777777777}
      OnClick = BrowseClick
    end
    object Refresh: TSpeedButton
      Left = 447
      Top = 8
      Width = 59
      Height = 21
      Caption = 'Refresh'
      OnClick = RefreshClick
    end
    object Path: TEdit
      Left = 72
      Top = 8
      Width = 341
      Height = 21
      ReadOnly = True
      TabOrder = 0
      Text = 'Path'
    end
  end
  object Strips: TImgView32
    Left = 0
    Top = 37
    Width = 697
    Height = 446
    Align = alClient
    Centered = False
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smScale
    ScrollBars.ShowHandleGrip = True
    ScrollBars.Style = rbsDefault
    SizeGrip = sgNone
    OverSize = 0
    TabOrder = 1
    OnDblClick = StripsDblClick
    OnMouseDown = StripsMouseDown
  end
  object BitmapList: TBitmap32List
    Bitmaps = <>
    Left = 356
    Top = 6
  end
end
