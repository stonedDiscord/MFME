object ResizeBitmapForm: TResizeBitmapForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMaximize]
  BorderStyle = bsToolWindow
  Caption = 'Resize Bitmap'
  ClientHeight = 114
  ClientWidth = 160
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  PixelsPerInch = 96
  TextHeight = 13
  object Label31: TLabel
    Left = 50
    Top = 9
    Width = 28
    Height = 13
    Caption = 'Width'
  end
  object Label32: TLabel
    Left = 50
    Top = 34
    Width = 31
    Height = 13
    Caption = 'Height'
  end
  object ResizeWidth: TEdit
    Left = 5
    Top = 5
    Width = 41
    Height = 21
    NumbersOnly = True
    TabOrder = 0
    Text = '0'
  end
  object ResizeHeight: TEdit
    Left = 5
    Top = 30
    Width = 41
    Height = 21
    NumbersOnly = True
    TabOrder = 1
    Text = '0'
  end
  object Apply: TButton
    Left = 44
    Top = 81
    Width = 71
    Height = 25
    Caption = 'Apply'
    Default = True
    DoubleBuffered = False
    ParentDoubleBuffered = False
    TabOrder = 2
    OnClick = ApplyClick
  end
end
