object PreviewForm: TPreviewForm
  Left = 603
  Top = 426
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSizeToolWin
  BorderWidth = 5
  Caption = 'Viewer'
  ClientHeight = 81
  ClientWidth = 116
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poScreenCenter
  OnCanResize = FormCanResize
  OnClose = FormClose
  OnMouseWheel = FormMouseWheel
  PixelsPerInch = 96
  TextHeight = 13
  object Preview: TImage32
    Left = 0
    Top = 0
    Width = 116
    Height = 81
    Align = alClient
    Bitmap.StretchFilter = sfLanczos
    BitmapAlign = baCenter
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    PopupMenu = PopupMenu1
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 0
  end
  object PrintDialog: TPrintDialog
    Left = 79
    Top = 18
  end
  object PopupMenu1: TPopupMenu
    Left = 44
    Top = 31
    object Print1: TMenuItem
      Caption = 'Print'
      OnClick = Print1Click
    end
  end
end
