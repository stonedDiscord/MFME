object SimulatorForm: TSimulatorForm
  Left = 0
  Top = 0
  BorderStyle = bsSizeToolWin
  Caption = 'EM Simulator'
  ClientHeight = 666
  ClientWidth = 944
  Color = clBtnFace
  DoubleBuffered = True
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnClose = FormClose
  OnShow = FormShow
  DesignSize = (
    944
    666)
  PixelsPerInch = 96
  TextHeight = 13
  object Start: TSpeedButton
    Left = 14
    Top = 626
    Width = 57
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Start'
    OnClick = StartClick
  end
  object Stop: TSpeedButton
    Left = 86
    Top = 627
    Width = 57
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Stop'
    Enabled = False
    OnClick = StopClick
    ExplicitTop = 342
  end
  object Step: TSpeedButton
    Left = 156
    Top = 627
    Width = 57
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Step'
    Enabled = False
    OnClick = StepClick
    ExplicitTop = 347
  end
  object Reset: TSpeedButton
    Left = 228
    Top = 627
    Width = 57
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Reset'
    Enabled = False
    OnClick = ResetClick
  end
  object Label1: TLabel
    Left = 628
    Top = 634
    Width = 30
    Height = 13
    ParentCustomHint = False
    Anchors = [akLeft, akBottom]
    Caption = 'Speed'
    Color = clBtnFace
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentColor = False
    ParentFont = False
    ParentShowHint = False
    ShowHint = False
  end
  object Sounds: TCheckBox
    Left = 304
    Top = 629
    Width = 59
    Height = 21
    Anchors = [akLeft, akBottom]
    Caption = 'Sounds'
    Checked = True
    State = cbChecked
    TabOrder = 0
    OnClick = SoundsClick
  end
  object SpeedBar: TTrackBar
    Left = 382
    Top = 630
    Width = 237
    Height = 21
    Anchors = [akLeft, akBottom]
    DoubleBuffered = False
    Max = 100
    ParentDoubleBuffered = False
    Position = 100
    PositionToolTip = ptBottom
    TabOrder = 1
    OnChange = SpeedBarChange
  end
end
