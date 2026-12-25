object ReelGradientForm: TReelGradientForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Create Reel Gradient'
  ClientHeight = 228
  ClientWidth = 362
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poOwnerFormCenter
  PixelsPerInch = 96
  TextHeight = 13
  object Label16: TLabel
    Left = 178
    Top = 7
    Width = 31
    Height = 13
    Caption = 'Height'
  end
  object Label17: TLabel
    Left = 178
    Top = 31
    Width = 24
    Height = 13
    Caption = 'Fade'
  end
  object Label15: TLabel
    Left = 68
    Top = 7
    Width = 37
    Height = 13
    Caption = 'Origin Y'
  end
  object Label18: TLabel
    Left = 38
    Top = 186
    Width = 31
    Height = 13
    Caption = 'Colour'
  end
  object Apply: TSpeedButton
    Left = 148
    Top = 186
    Width = 58
    Height = 27
    Caption = 'Apply'
    OnClick = ApplyClick
  end
  object Mirror: TSpeedButton
    Left = 3
    Top = 30
    Width = 43
    Height = 27
    Caption = 'Mirror'
    OnClick = MirrorClick
  end
  object Label1: TLabel
    Left = 181
    Top = 106
    Width = 39
    Height = 13
    Caption = 'Level Lo'
  end
  object Label2: TLabel
    Left = 181
    Top = 82
    Width = 37
    Height = 13
    Caption = 'Level Hi'
  end
  object Label3: TLabel
    Left = 71
    Top = 83
    Width = 37
    Height = 13
    Caption = 'Origin X'
  end
  object Height: TEdit
    Left = 115
    Top = 3
    Width = 41
    Height = 21
    TabOrder = 0
    Text = '0'
    OnChange = DrawClick
  end
  object HeightUpDown: TUpDown
    Left = 156
    Top = 3
    Width = 17
    Height = 21
    Associate = Height
    TabOrder = 1
    Thousands = False
  end
  object FadeUpDown: TUpDown
    Left = 156
    Top = 28
    Width = 17
    Height = 21
    Associate = HeightFade
    TabOrder = 2
    Thousands = False
  end
  object HeightFade: TEdit
    Left = 115
    Top = 28
    Width = 41
    Height = 21
    TabOrder = 3
    Text = '0'
    OnChange = DrawClick
  end
  object OriginUpDown: TUpDown
    Left = 46
    Top = 4
    Width = 17
    Height = 21
    Associate = Offsety
    TabOrder = 4
    Thousands = False
  end
  object Offsety: TEdit
    Left = 5
    Top = 4
    Width = 41
    Height = 21
    TabOrder = 5
    Text = '0'
    OnChange = DrawClick
  end
  object MaskColour: TPanel
    Left = 8
    Top = 182
    Width = 21
    Height = 21
    Color = clWhite
    ParentBackground = False
    TabOrder = 6
    OnMouseDown = MaskColourMouseDown
  end
  object Preview: TImage32
    Left = 242
    Top = 24
    Width = 97
    Height = 191
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 7
  end
  object UpDown1: TUpDown
    Left = 159
    Top = 103
    Width = 16
    Height = 21
    Associate = LevelLo
    Max = 255
    TabOrder = 8
    Thousands = False
  end
  object LevelLo: TEdit
    Left = 118
    Top = 103
    Width = 41
    Height = 21
    TabOrder = 9
    Text = '0'
    OnChange = DrawClick
  end
  object UpDown2: TUpDown
    Left = 159
    Top = 78
    Width = 16
    Height = 21
    Associate = LevelHi
    Max = 255
    TabOrder = 10
    Thousands = False
  end
  object LevelHi: TEdit
    Left = 118
    Top = 78
    Width = 41
    Height = 21
    TabOrder = 11
    Text = '0'
    OnChange = DrawClick
  end
  object UpDown3: TUpDown
    Left = 49
    Top = 79
    Width = 16
    Height = 21
    Associate = Offsetx
    TabOrder = 12
    Thousands = False
  end
  object Offsetx: TEdit
    Left = 8
    Top = 79
    Width = 41
    Height = 21
    TabOrder = 13
    Text = '0'
    OnChange = DrawClick
  end
  object LeftToRight: TRadioButton
    Left = 8
    Top = 106
    Width = 86
    Height = 23
    Caption = 'Left To Right'
    Checked = True
    TabOrder = 14
    TabStop = True
    OnClick = DrawClick
  end
  object RightToLeft: TRadioButton
    Left = 8
    Top = 130
    Width = 86
    Height = 23
    Caption = 'Right To Left'
    TabOrder = 15
    OnClick = DrawClick
  end
  object Vertical: TCheckBox
    Left = 7
    Top = 58
    Width = 62
    Height = 17
    Caption = 'Vertical'
    TabOrder = 16
    OnClick = VerticalClick
  end
  object ColorDialog: TColorDialog
    Left = 276
    Top = 22
  end
end
