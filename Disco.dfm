object DiscoForm: TDiscoForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSingle
  Caption = 'Disco LED Setup'
  ClientHeight = 326
  ClientWidth = 229
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 6
    Top = 21
    Width = 67
    Height = 13
    Caption = 'Base Number:'
  end
  object Label2: TLabel
    Left = 6
    Top = 93
    Width = 61
    Height = 13
    Caption = 'LED Colours:'
  end
  object Label3: TLabel
    Left = 6
    Top = 45
    Width = 77
    Height = 13
    Caption = 'Row Increment:'
  end
  object Label4: TLabel
    Left = 6
    Top = 117
    Width = 44
    Height = 13
    Caption = 'LED Size:'
  end
  object Label5: TLabel
    Left = 6
    Top = 69
    Width = 67
    Height = 13
    Caption = 'LEDs per row:'
  end
  object Label6: TLabel
    Left = 6
    Top = 261
    Width = 54
    Height = 13
    Caption = 'Off Colour:'
  end
  object CreateButton: TSpeedButton
    Left = 85
    Top = 294
    Width = 65
    Height = 23
    Caption = 'Create'
    Enabled = False
    OnClick = CreateButtonClick
  end
  object DeleteButton: TSpeedButton
    Left = 156
    Top = 294
    Width = 65
    Height = 23
    Caption = 'Delete'
    Enabled = False
    OnClick = DeleteButtonClick
  end
  object Label7: TLabel
    Left = 6
    Top = 141
    Width = 52
    Height = 13
    Caption = 'Size Diff X:'
  end
  object Label8: TLabel
    Left = 6
    Top = 237
    Width = 48
    Height = 13
    Caption = 'Start Pos:'
  end
  object Label9: TLabel
    Left = 6
    Top = 189
    Width = 44
    Height = 13
    Caption = 'Offset X:'
  end
  object Label10: TLabel
    Left = 6
    Top = 213
    Width = 44
    Height = 13
    Caption = 'Offset Y:'
  end
  object DefaultButton: TSpeedButton
    Left = 156
    Top = 8
    Width = 65
    Height = 23
    Caption = 'Default'
    OnClick = DefaultButtonClick
  end
  object Label11: TLabel
    Left = 6
    Top = 165
    Width = 52
    Height = 13
    Caption = 'Size Diff Y:'
  end
  object Base: TEdit
    Left = 85
    Top = 17
    Width = 45
    Height = 21
    TabOrder = 0
    OnChange = EditChange
  end
  object Type: TComboBox
    Left = 85
    Top = 89
    Width = 95
    Height = 21
    TabOrder = 1
    OnChange = TypeChange
    Items.Strings = (
      'Red and Green'
      'Red and Blue'
      'Green and Red'
      'Blue and Red'
      'Red and White'
      'White and Red')
  end
  object Spacing: TEdit
    Tag = 1
    Left = 85
    Top = 41
    Width = 45
    Height = 21
    TabOrder = 2
    OnChange = EditChange
  end
  object LEDSize: TEdit
    Tag = 3
    Left = 85
    Top = 113
    Width = 45
    Height = 21
    TabOrder = 3
    Text = '12'
    OnChange = EditChange
  end
  object RowSize: TEdit
    Tag = 2
    Left = 85
    Top = 65
    Width = 45
    Height = 21
    TabOrder = 4
    OnChange = EditChange
  end
  object OffColour: TPanel
    Left = 86
    Top = 258
    Width = 21
    Height = 21
    DoubleBuffered = True
    ParentBackground = False
    ParentDoubleBuffered = False
    PopupMenu = ColourMenu
    TabOrder = 5
    OnMouseDown = OffColourMouseDown
  end
  object DiffX: TEdit
    Tag = 4
    Left = 85
    Top = 137
    Width = 45
    Height = 21
    TabOrder = 6
    Text = '0'
    OnChange = EditChange
  end
  object UpDown1: TUpDown
    Left = 130
    Top = 113
    Width = 16
    Height = 21
    Associate = LEDSize
    Min = 3
    Max = 50
    Position = 12
    TabOrder = 7
  end
  object UpDown2: TUpDown
    Left = 130
    Top = 137
    Width = 16
    Height = 21
    Associate = DiffX
    Min = -100
    TabOrder = 8
  end
  object StartPos: TEdit
    Tag = 8
    Left = 85
    Top = 233
    Width = 45
    Height = 21
    TabOrder = 9
    Text = '0'
    OnChange = EditChange
  end
  object UpDown5: TUpDown
    Left = 130
    Top = 233
    Width = 16
    Height = 21
    Associate = StartPos
    Max = 11
    TabOrder = 10
  end
  object CentreX: TEdit
    Tag = 6
    Left = 85
    Top = 185
    Width = 45
    Height = 21
    TabOrder = 11
    Text = '0'
    OnChange = EditChange
  end
  object UpDown3: TUpDown
    Left = 130
    Top = 185
    Width = 16
    Height = 21
    Associate = CentreX
    Min = -100
    TabOrder = 12
  end
  object CentreY: TEdit
    Tag = 7
    Left = 85
    Top = 209
    Width = 45
    Height = 21
    TabOrder = 13
    Text = '0'
    OnChange = EditChange
  end
  object UpDown4: TUpDown
    Left = 130
    Top = 209
    Width = 16
    Height = 21
    Associate = CentreY
    Min = -100
    TabOrder = 14
  end
  object DiffY: TEdit
    Tag = 5
    Left = 85
    Top = 161
    Width = 45
    Height = 21
    TabOrder = 15
    Text = '0'
    OnChange = EditChange
  end
  object UpDown6: TUpDown
    Left = 130
    Top = 161
    Width = 16
    Height = 21
    Associate = DiffY
    Min = -100
    TabOrder = 16
  end
  object Circular: TCheckBox
    Left = 154
    Top = 140
    Width = 61
    Height = 17
    Caption = 'Circular'
    Checked = True
    State = cbChecked
    TabOrder = 17
  end
  object ColourMenu: TPopupMenu
    OnPopup = ColourMenuPopup
    Left = 173
    Top = 38
    object SetColour: TMenuItem
      Caption = 'Set Colour'
      OnClick = SetColourClick
    end
    object DefaultColour: TMenuItem
      Caption = 'Default'
      OnClick = DefaultColourClick
    end
    object CopyColour: TMenuItem
      Caption = 'Copy'
      OnClick = CopyColourClick
    end
    object PasteColour: TMenuItem
      Caption = 'Paste'
      OnClick = PasteColourClick
    end
    object ModifyColour: TMenuItem
      Caption = 'Modify Colour'
      OnClick = ModifyColourClick
    end
  end
end
