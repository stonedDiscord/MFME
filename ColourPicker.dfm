object ColourForm: TColourForm
  Left = 1056
  Top = 597
  BorderStyle = bsToolWindow
  Caption = 'Colour Modifier'
  ClientHeight = 155
  ClientWidth = 254
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  Position = poScreenCenter
  OnCloseQuery = FormCloseQuery
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Apply: TSpeedButton
    Left = 200
    Top = 122
    Width = 50
    Height = 23
    Caption = 'Apply'
    OnClick = ApplyClick
  end
  object Label1: TLabel
    Left = 12
    Top = 8
    Width = 8
    Height = 13
    Caption = 'R'
  end
  object Label2: TLabel
    Left = 51
    Top = 8
    Width = 8
    Height = 13
    Caption = 'G'
  end
  object Label3: TLabel
    Left = 88
    Top = 8
    Width = 7
    Height = 13
    Caption = 'B'
  end
  object Label4: TLabel
    Left = 4
    Top = 97
    Width = 35
    Height = 13
    Caption = 'Darken'
  end
  object Label5: TLabel
    Left = 215
    Top = 97
    Width = 35
    Height = 13
    Caption = 'Lighten'
  end
  object Undo: TSpeedButton
    Left = 4
    Top = 122
    Width = 50
    Height = 23
    Caption = 'Undo'
    OnClick = UndoClick
  end
  object Label6: TLabel
    Left = 131
    Top = 10
    Width = 39
    Height = 13
    Caption = 'Intensity'
  end
  object Red: TEdit
    Left = 4
    Top = 24
    Width = 23
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 0
    Text = '0'
    OnChange = EditChange
  end
  object ColourPanel: TPanel
    Left = 183
    Top = 10
    Width = 65
    Height = 41
    ParentBackground = False
    TabOrder = 4
  end
  object Adjust: TTrackBar
    Left = 4
    Top = 66
    Width = 244
    Height = 25
    Max = 255
    Min = -255
    PageSize = 1
    Frequency = 10
    TabOrder = 3
    OnChange = AdjustChange
  end
  object IntensityValue: TEdit
    Left = 138
    Top = 26
    Width = 24
    Height = 23
    Enabled = False
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 5
    Text = '00'
  end
  object Green: TEdit
    Tag = 1
    Left = 43
    Top = 24
    Width = 23
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 1
    Text = '0'
    OnChange = EditChange
  end
  object Blue: TEdit
    Tag = 2
    Left = 81
    Top = 24
    Width = 23
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 2
    Text = '0'
    OnChange = EditChange
  end
  object RedValue: TUpDown
    Left = 27
    Top = 24
    Width = 10
    Height = 23
    Max = 255
    TabOrder = 6
    OnClick = ValueClick
  end
  object GreenValue: TUpDown
    Tag = 1
    Left = 66
    Top = 24
    Width = 10
    Height = 23
    Max = 255
    TabOrder = 7
    OnClick = ValueClick
  end
  object BlueValue: TUpDown
    Tag = 2
    Left = 104
    Top = 24
    Width = 10
    Height = 23
    Max = 255
    TabOrder = 8
    OnClick = ValueClick
  end
  object ColorDialog1: TColorDialog
    Left = 128
    Top = 106
  end
end
