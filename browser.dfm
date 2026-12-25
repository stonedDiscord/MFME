object GroupBrowser: TGroupBrowser
  Left = 808
  Top = 568
  BorderStyle = bsSizeToolWin
  Caption = 'Group Browser'
  ClientHeight = 408
  ClientWidth = 547
  Color = clBtnFace
  Constraints.MinHeight = 431
  Constraints.MinWidth = 528
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  Scaled = False
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 547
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
  object Panel2: TPanel
    Left = 0
    Top = 37
    Width = 265
    Height = 371
    Align = alClient
    DoubleBuffered = False
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 1
    object Panel3: TPanel
      Left = 1
      Top = 177
      Width = 263
      Height = 193
      Align = alBottom
      BorderWidth = 3
      DoubleBuffered = False
      ParentDoubleBuffered = False
      TabOrder = 0
      object DirectoryListBox1: TDirectoryListBox
        Left = 4
        Top = 4
        Width = 255
        Height = 185
        Align = alClient
        DoubleBuffered = True
        FileList = FileListBox1
        ParentColor = True
        ParentDoubleBuffered = False
        TabOrder = 0
        OnChange = DirectoryListBox1Change
      end
    end
    object Panel4: TPanel
      Left = 1
      Top = 1
      Width = 263
      Height = 176
      Align = alClient
      TabOrder = 1
      object Viewer: TImage32
        Left = 1
        Top = 21
        Width = 261
        Height = 154
        Align = alClient
        Bitmap.StretchFilter = sfLanczos
        BitmapAlign = baCenter
        CheckerBoard = False
        CheckerSize = 10
        CheckerColourOn = clSilver
        CheckerColourOff = clWhite
        Scale = 1.000000000000000000
        ScaleMode = smResize
        TabOrder = 0
        OnDragOver = ViewerDragOver
        OnEndDrag = ViewerEndDrag
        OnMouseDown = ViewerMouseDown
        OnResize = ViewerResize
      end
      object Panel6: TPanel
        Left = 1
        Top = 1
        Width = 261
        Height = 20
        Align = alTop
        DoubleBuffered = False
        ParentDoubleBuffered = False
        TabOrder = 1
        object Label1: TLabel
          Left = 1
          Top = 1
          Width = 117
          Height = 13
          Align = alClient
          Alignment = taCenter
          Caption = 'Drag and Drop to Layout'
        end
      end
    end
  end
  object Panel5: TPanel
    Left = 265
    Top = 37
    Width = 282
    Height = 371
    Align = alRight
    BorderWidth = 3
    DoubleBuffered = False
    FullRepaint = False
    ParentDoubleBuffered = False
    TabOrder = 2
    object FileListBox1: TFileListBox
      Left = 4
      Top = 4
      Width = 274
      Height = 363
      Align = alClient
      Color = clBtnFace
      DoubleBuffered = False
      Mask = '*.grp'
      ParentDoubleBuffered = False
      PopupMenu = PopupMenu1
      ShowGlyphs = True
      TabOrder = 0
      OnClick = FileListBox1Click
    end
  end
  object PopupMenu1: TPopupMenu
    Left = 468
    Top = 4
    object LoadtoClip1: TMenuItem
      Caption = 'Copy'
      OnClick = LoadtoClip1Click
    end
    object Delete1: TMenuItem
      Caption = 'Delete'
      OnClick = Delete1Click
    end
  end
  object SaveDialog1: TSaveDialog
    Left = 465
    Top = 54
  end
end
