object BandSizeForm: TBandSizeForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Shrink Band'
  ClientHeight = 98
  ClientWidth = 436
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label4: TLabel
    Left = 182
    Top = 8
    Width = 66
    Height = 13
    Caption = 'Current Size :'
  end
  object CurrentDimension: TLabel
    Left = 257
    Top = 8
    Width = 59
    Height = 13
    Caption = 'Current Size'
  end
  object Shrink: TSpeedButton
    Left = 170
    Top = 59
    Width = 87
    Height = 27
    Caption = 'Shrink'
    OnClick = ShrinkClick
  end
  object Label5: TLabel
    Left = 199
    Top = 30
    Width = 49
    Height = 13
    Caption = 'Shrink to :'
  end
  object ShrunkDimension: TLabel
    Left = 257
    Top = 30
    Width = 43
    Height = 13
    Caption = 'New Size'
  end
  object Label7: TLabel
    Left = 6
    Top = 30
    Width = 28
    Height = 13
    Caption = 'Filter:'
  end
  object CurrentSize: TLabel
    Left = 333
    Top = 8
    Width = 59
    Height = 13
    Caption = 'Current Size'
  end
  object ShrunkSize: TLabel
    Left = 333
    Top = 30
    Width = 43
    Height = 13
    Caption = 'New Size'
  end
  object ComboBox1: TComboBox
    Left = 46
    Top = 27
    Width = 87
    Height = 21
    DoubleBuffered = True
    ItemIndex = 2
    ParentDoubleBuffered = False
    TabOrder = 0
    Text = 'Linear'
    OnChange = ComboBox1Change
    Items.Strings = (
      'Nearest'
      'Draft'
      'Linear'
      'Cosine'
      'Spline'
      'Lanczos'
      'Mitchell')
  end
end
