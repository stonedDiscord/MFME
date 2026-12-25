object LayoutNotes: TLayoutNotes
  Left = 365
  Top = 296
  BorderIcons = [biSystemMenu]
  Caption = 'Layout Notes'
  ClientHeight = 231
  ClientWidth = 567
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  KeyPreview = True
  OldCreateOrder = False
  Position = poMainFormCenter
  OnCanResize = FormCanResize
  OnClose = FormClose
  OnKeyDown = FormKeyDown
  OnKeyPress = FormKeyPress
  OnResize = FormResize
  PixelsPerInch = 96
  TextHeight = 13
  object Image: TImage32
    Left = 0
    Top = 0
    Width = 567
    Height = 231
    Align = alClient
    AutoSize = True
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    PopupMenu = NotesMenu
    Scale = 1.000000000000000000
    ScaleMode = smNormal
    TabOrder = 1
  end
  object Notes: TRichEdit
    Left = 0
    Top = 0
    Width = 567
    Height = 231
    Align = alClient
    Font.Charset = ANSI_CHARSET
    Font.Color = clBlack
    Font.Height = -12
    Font.Name = 'Fixedsys'
    Font.Style = []
    ParentFont = False
    PopupMenu = NotesMenu
    ReadOnly = True
    ScrollBars = ssVertical
    TabOrder = 0
    Zoom = 100
    OnChange = NotesChange
  end
  object NotesMenu: TPopupMenu
    Left = 505
    Top = 189
    object LoadNotes1: TMenuItem
      Caption = 'Load Notes'
      OnClick = LoadNotes1Click
    end
    object LoadImage1: TMenuItem
      Caption = 'Load Image'
      OnClick = LoadImage1Click
    end
    object Toggle: TMenuItem
      Caption = 'Toggle View'
      OnClick = ToggleClick
    end
    object ClearNotes: TMenuItem
      Caption = 'Clear Notes'
      OnClick = ClearNotesClick
    end
    object ClearImage: TMenuItem
      Caption = 'Clear Image'
      OnClick = ClearImageClick
    end
    object N1: TMenuItem
      Caption = '-'
    end
    object Exit1: TMenuItem
      Caption = 'Close'
      OnClick = Exit1Click
    end
  end
  object OpenDialog1: TOpenDialog
    Filter = '*.txt *.rtf|*.txt; *.rtf'
    Left = 434
    Top = 167
  end
end
