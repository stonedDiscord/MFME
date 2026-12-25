object AutoPlayForm: TAutoPlayForm
  Left = 0
  Top = 0
  BorderStyle = bsToolWindow
  Caption = 'Auto Play'
  ClientHeight = 576
  ClientWidth = 244
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poMainFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 22
    Top = 9
    Width = 18
    Height = 13
    Caption = 'Key'
  end
  object Label2: TLabel
    Left = 78
    Top = 9
    Width = 75
    Height = 13
    Caption = 'Count / Chance'
  end
  object Label3: TLabel
    Left = 5
    Top = 460
    Width = 27
    Height = 13
    Caption = 'Delay'
  end
  object Label4: TLabel
    Left = 183
    Top = 9
    Width = 37
    Height = 13
    Caption = 'Presses'
  end
  object Label5: TLabel
    Left = 5
    Top = 484
    Width = 31
    Height = 13
    Caption = 'Cycles'
  end
  object Label6: TLabel
    Left = 116
    Top = 484
    Width = 54
    Height = 13
    Caption = 'Until IN >='
  end
  object Label7: TLabel
    Left = 126
    Top = 512
    Width = 43
    Height = 13
    Caption = 'or % >='
  end
  object Label8: TLabel
    Left = 188
    Top = 433
    Width = 31
    Height = 13
    Caption = 'Cycles'
  end
  object Label9: TLabel
    Left = 100
    Top = 460
    Width = 14
    Height = 13
    Caption = 'mS'
  end
  object AutoKey1: TEdit
    Left = 8
    Top = 28
    Width = 48
    Height = 21
    TabOrder = 0
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey2: TEdit
    Tag = 1
    Left = 8
    Top = 55
    Width = 48
    Height = 21
    TabOrder = 1
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey3: TEdit
    Tag = 2
    Left = 8
    Top = 82
    Width = 48
    Height = 21
    TabOrder = 2
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey4: TEdit
    Tag = 3
    Left = 8
    Top = 109
    Width = 48
    Height = 21
    TabOrder = 3
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey5: TEdit
    Tag = 4
    Left = 8
    Top = 135
    Width = 48
    Height = 21
    TabOrder = 4
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey6: TEdit
    Tag = 5
    Left = 8
    Top = 162
    Width = 48
    Height = 21
    TabOrder = 5
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey7: TEdit
    Tag = 6
    Left = 8
    Top = 190
    Width = 48
    Height = 21
    TabOrder = 6
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey8: TEdit
    Tag = 7
    Left = 8
    Top = 217
    Width = 48
    Height = 21
    TabOrder = 7
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey9: TEdit
    Tag = 8
    Left = 8
    Top = 243
    Width = 48
    Height = 21
    TabOrder = 8
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey10: TEdit
    Tag = 9
    Left = 8
    Top = 270
    Width = 48
    Height = 21
    TabOrder = 9
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoDelay: TEdit
    Tag = 1
    Left = 46
    Top = 457
    Width = 48
    Height = 21
    MaxLength = 4
    NumbersOnly = True
    TabOrder = 10
    Text = '200'
    OnChange = AutoDelayChange
  end
  object AutoStart: TBitBtn
    Left = 8
    Top = 531
    Width = 64
    Height = 22
    Caption = 'Start'
    TabOrder = 11
    OnClick = AutoStartClick
  end
  object AutoStop: TBitBtn
    Left = 8
    Top = 552
    Width = 64
    Height = 22
    Caption = 'Stop'
    Enabled = False
    TabOrder = 12
    OnClick = AutoStopClick
  end
  object AutoKey11: TEdit
    Tag = 10
    Left = 8
    Top = 299
    Width = 48
    Height = 21
    TabOrder = 13
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey12: TEdit
    Tag = 11
    Left = 8
    Top = 326
    Width = 48
    Height = 21
    TabOrder = 14
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey13: TEdit
    Tag = 12
    Left = 8
    Top = 355
    Width = 48
    Height = 21
    TabOrder = 15
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey14: TEdit
    Tag = 13
    Left = 8
    Top = 382
    Width = 48
    Height = 21
    TabOrder = 16
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoKey15: TEdit
    Tag = 14
    Left = 8
    Top = 409
    Width = 48
    Height = 21
    TabOrder = 17
    OnChange = AutoKey1Change
    OnKeyDown = AutoKey1KeyDown
    OnKeyPress = AutoKey1KeyPress
  end
  object AutoCount1: TComboBox
    Left = 74
    Top = 28
    Width = 84
    Height = 21
    TabOrder = 18
    OnChange = AutoCountChange
  end
  object AutoCount2: TComboBox
    Tag = 1
    Left = 74
    Top = 55
    Width = 84
    Height = 21
    TabOrder = 19
    OnChange = AutoCountChange
  end
  object AutoCount3: TComboBox
    Tag = 2
    Left = 74
    Top = 82
    Width = 84
    Height = 21
    TabOrder = 20
    OnChange = AutoCountChange
  end
  object AutoCount4: TComboBox
    Tag = 3
    Left = 74
    Top = 109
    Width = 84
    Height = 21
    TabOrder = 21
    OnChange = AutoCountChange
  end
  object AutoCount5: TComboBox
    Tag = 4
    Left = 74
    Top = 136
    Width = 84
    Height = 21
    TabOrder = 22
    OnChange = AutoCountChange
  end
  object AutoCount6: TComboBox
    Tag = 5
    Left = 74
    Top = 163
    Width = 84
    Height = 21
    TabOrder = 23
    OnChange = AutoCountChange
  end
  object AutoCount7: TComboBox
    Tag = 6
    Left = 74
    Top = 190
    Width = 84
    Height = 21
    TabOrder = 24
    OnChange = AutoCountChange
  end
  object AutoCount8: TComboBox
    Tag = 7
    Left = 74
    Top = 217
    Width = 84
    Height = 21
    TabOrder = 25
    OnChange = AutoCountChange
  end
  object AutoCount9: TComboBox
    Tag = 8
    Left = 74
    Top = 245
    Width = 84
    Height = 21
    TabOrder = 26
    OnChange = AutoCountChange
  end
  object AutoCount10: TComboBox
    Tag = 9
    Left = 74
    Top = 272
    Width = 84
    Height = 21
    TabOrder = 27
    OnChange = AutoCountChange
  end
  object AutoCount11: TComboBox
    Tag = 10
    Left = 74
    Top = 299
    Width = 84
    Height = 21
    TabOrder = 28
    OnChange = AutoCountChange
  end
  object AutoCount12: TComboBox
    Tag = 11
    Left = 74
    Top = 326
    Width = 84
    Height = 21
    TabOrder = 29
    OnChange = AutoCountChange
  end
  object AutoCount13: TComboBox
    Tag = 12
    Left = 74
    Top = 355
    Width = 84
    Height = 21
    TabOrder = 30
    OnChange = AutoCountChange
  end
  object AutoCount14: TComboBox
    Tag = 13
    Left = 74
    Top = 382
    Width = 84
    Height = 21
    TabOrder = 31
    OnChange = AutoCountChange
  end
  object AutoCount15: TComboBox
    Tag = 14
    Left = 74
    Top = 409
    Width = 84
    Height = 21
    TabOrder = 32
    OnChange = AutoCountChange
  end
  object AutoExecutes1: TEdit
    Left = 174
    Top = 28
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 33
  end
  object AutoExecutes2: TEdit
    Tag = 1
    Left = 174
    Top = 55
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 34
  end
  object AutoExecutes3: TEdit
    Tag = 2
    Left = 174
    Top = 82
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 35
  end
  object AutoExecutes4: TEdit
    Tag = 3
    Left = 174
    Top = 109
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 36
  end
  object AutoExecutes5: TEdit
    Tag = 4
    Left = 174
    Top = 136
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 37
  end
  object AutoExecutes6: TEdit
    Tag = 5
    Left = 174
    Top = 162
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 38
  end
  object AutoExecutes7: TEdit
    Tag = 6
    Left = 174
    Top = 190
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 39
  end
  object AutoExecutes8: TEdit
    Tag = 7
    Left = 174
    Top = 217
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 40
  end
  object AutoExecutes9: TEdit
    Tag = 8
    Left = 174
    Top = 245
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 41
  end
  object AutoExecutes10: TEdit
    Tag = 9
    Left = 174
    Top = 272
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 42
  end
  object AutoExecutes11: TEdit
    Tag = 10
    Left = 174
    Top = 299
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 43
  end
  object AutoExecutes12: TEdit
    Tag = 11
    Left = 174
    Top = 326
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 44
  end
  object AutoExecutes13: TEdit
    Tag = 12
    Left = 174
    Top = 355
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 45
  end
  object AutoExecutes14: TEdit
    Tag = 13
    Left = 174
    Top = 382
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 46
  end
  object AutoExecutes15: TEdit
    Tag = 14
    Left = 174
    Top = 409
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 47
  end
  object AutoLoops: TEdit
    Left = 46
    Top = 481
    Width = 48
    Height = 21
    MaxLength = 6
    NumbersOnly = True
    TabOrder = 48
    OnChange = AutoDelayChange
  end
  object ClearButton: TBitBtn
    Left = 89
    Top = 552
    Width = 64
    Height = 22
    Caption = 'Clear'
    TabOrder = 49
    OnClick = ClearButtonClick
  end
  object MaxIn: TEdit
    Tag = 2
    Left = 174
    Top = 481
    Width = 48
    Height = 21
    MaxLength = 6
    NumbersOnly = True
    TabOrder = 50
    OnChange = AutoDelayChange
  end
  object MaxPercent: TEdit
    Tag = 3
    Left = 174
    Top = 508
    Width = 29
    Height = 21
    MaxLength = 3
    NumbersOnly = True
    TabOrder = 51
    OnChange = AutoDelayChange
  end
  object Loops: TEdit
    Tag = 14
    Left = 174
    Top = 448
    Width = 59
    Height = 21
    Enabled = False
    ReadOnly = True
    TabOrder = 52
  end
  object AutoLoad: TBitBtn
    Left = 172
    Top = 531
    Width = 64
    Height = 22
    Caption = 'Load'
    TabOrder = 53
    OnClick = AutoLoadClick
  end
  object AutoSave: TBitBtn
    Left = 172
    Top = 552
    Width = 64
    Height = 22
    Caption = 'Save'
    TabOrder = 54
    OnClick = AutoSaveClick
  end
  object NoEffects: TCheckBox
    Left = 5
    Top = 508
    Width = 89
    Height = 17
    Alignment = taLeftJustify
    Caption = 'No Effects'
    TabOrder = 55
    OnClick = NoEffectsClick
  end
  object Timer1: TTimer
    Enabled = False
    OnTimer = Timer1Timer
    Left = 140
    Top = 205
  end
  object Timer2: TTimer
    Enabled = False
    Interval = 100
    OnTimer = Timer2Timer
    Left = 141
    Top = 257
  end
end
