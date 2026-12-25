object LampMaskForm: TLampMaskForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Create Lamp Mask'
  ClientHeight = 179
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
  object ApplyButton: TSpeedButton
    Left = 267
    Top = 151
    Width = 49
    Height = 27
    Caption = 'Apply'
    OnClick = ApplyButtonClick
  end
  object Label18: TLabel
    Left = 33
    Top = 106
    Width = 31
    Height = 13
    Caption = 'Colour'
  end
  object Label15: TLabel
    Left = 68
    Top = 32
    Width = 37
    Height = 13
    Caption = 'Origin Y'
  end
  object Label14: TLabel
    Left = 68
    Top = 9
    Width = 37
    Height = 13
    Caption = 'Origin X'
  end
  object Label16: TLabel
    Left = 178
    Top = 9
    Width = 43
    Height = 13
    Caption = 'Diameter'
  end
  object Label17: TLabel
    Left = 178
    Top = 34
    Width = 24
    Height = 13
    Caption = 'Fade'
  end
  object Label1: TLabel
    Left = 33
    Top = 133
    Width = 90
    Height = 13
    Caption = 'Background Colour'
  end
  object Label2: TLabel
    Left = 178
    Top = 61
    Width = 49
    Height = 13
    Caption = 'Edge level'
  end
  object Label3: TLabel
    Left = 178
    Top = 84
    Width = 50
    Height = 13
    Caption = 'Dark Level'
  end
  object ResetButton: TSpeedButton
    Left = 86
    Top = 151
    Width = 49
    Height = 27
    Caption = 'Reset'
    OnClick = ResetButtonClick
  end
  object Label4: TLabel
    Left = 237
    Top = 7
    Width = 111
    Height = 13
    Caption = 'Click/Drag to Set Origin'
  end
  object UndoButton: TSpeedButton
    Left = 168
    Top = 151
    Width = 49
    Height = 27
    Caption = 'Undo'
    OnClick = UndoButtonClick
  end
  object Offsetx: TEdit
    Left = 5
    Top = 5
    Width = 41
    Height = 21
    TabOrder = 0
    Text = '0'
    OnChange = DrawClick
  end
  object Offsety: TEdit
    Left = 5
    Top = 30
    Width = 41
    Height = 21
    TabOrder = 1
    Text = '0'
    OnChange = DrawClick
  end
  object Diameter: TEdit
    Left = 115
    Top = 5
    Width = 41
    Height = 21
    TabOrder = 2
    Text = '0'
    OnChange = DrawClick
  end
  object DiameterFade: TEdit
    Left = 115
    Top = 30
    Width = 41
    Height = 21
    TabOrder = 3
    Text = '0'
    OnChange = DrawClick
  end
  object Preview: TImage32
    Left = 230
    Top = 26
    Width = 125
    Height = 125
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 4
    OnMouseDown = PreviewMouseDown
    OnMouseMove = PreviewMouseMove
    OnMouseUp = PreviewMouseUp
  end
  object DiameterUpDown: TUpDown
    Left = 156
    Top = 5
    Width = 17
    Height = 21
    Associate = Diameter
    TabOrder = 5
    Thousands = False
  end
  object FadeUpDown: TUpDown
    Left = 156
    Top = 30
    Width = 17
    Height = 21
    Associate = DiameterFade
    TabOrder = 6
    Thousands = False
  end
  object OriginX: TUpDown
    Left = 46
    Top = 5
    Width = 21
    Height = 21
    Associate = Offsetx
    TabOrder = 7
    Thousands = False
  end
  object OriginY: TUpDown
    Left = 46
    Top = 30
    Width = 17
    Height = 21
    Associate = Offsety
    TabOrder = 8
    Thousands = False
  end
  object MaskColour: TPanel
    Left = 2
    Top = 102
    Width = 21
    Height = 21
    Color = clWhite
    ParentBackground = False
    PopupMenu = ColourMenu
    TabOrder = 9
    OnMouseDown = MaskColourMouseDown
  end
  object BackgroundColour: TPanel
    Tag = 1
    Left = 2
    Top = 129
    Width = 21
    Height = 21
    Color = clBlack
    ParentBackground = False
    PopupMenu = ColourMenu
    TabOrder = 10
    OnMouseDown = MaskColourMouseDown
  end
  object BGLevel: TEdit
    Left = 115
    Top = 55
    Width = 41
    Height = 21
    TabOrder = 11
    Text = '0'
    OnChange = DrawClick
  end
  object UpDown1: TUpDown
    Left = 156
    Top = 55
    Width = 16
    Height = 21
    Associate = BGLevel
    Max = 255
    TabOrder = 12
    Thousands = False
  end
  object DarkLevel: TEdit
    Left = 115
    Top = 80
    Width = 41
    Height = 21
    TabOrder = 13
    Text = '255'
    OnChange = DrawClick
  end
  object UpDown2: TUpDown
    Left = 156
    Top = 55
    Width = 17
    Height = 21
    Max = 255
    TabOrder = 14
    Thousands = False
  end
  object UpDown3: TUpDown
    Left = 156
    Top = 80
    Width = 17
    Height = 21
    Associate = DarkLevel
    Max = 255
    Position = 255
    TabOrder = 15
  end
  object LockX: TCheckBox
    Left = 5
    Top = 60
    Width = 53
    Height = 17
    Caption = 'Lock X'
    TabOrder = 16
  end
  object LockY: TCheckBox
    Left = 5
    Top = 79
    Width = 53
    Height = 17
    Caption = 'Lock Y'
    Checked = True
    State = cbChecked
    TabOrder = 17
  end
  object ColorDialog: TColorDialog
    Left = 274
    Top = 32
  end
  object ColourMenu: TPopupMenu
    Left = 270
    Top = 79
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
    object ModifyColour1: TMenuItem
      Caption = 'Modify Colour'
      OnClick = ModifyColour1Click
    end
  end
end
