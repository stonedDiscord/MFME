object FTUForm: TFTUForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Maygay FTU'
  ClientHeight = 476
  ClientWidth = 862
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnClose = FormClose
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object SpeedButton1: TSpeedButton
    Left = 56
    Top = 34
    Width = 85
    Height = 29
    Caption = 'Reel Port'
    OnClick = SpeedButton1Click
  end
  object Result: TShape
    Left = 156
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_1: TShape
    Left = 196
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_2: TShape
    Left = 218
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_3: TShape
    Left = 240
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_4: TShape
    Left = 262
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_5: TShape
    Left = 284
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_6: TShape
    Left = 306
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_7: TShape
    Left = 328
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port1_8: TShape
    Left = 350
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_1: TShape
    Left = 390
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_2: TShape
    Left = 412
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_3: TShape
    Left = 434
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_4: TShape
    Left = 456
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_5: TShape
    Left = 478
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_6: TShape
    Left = 500
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_7: TShape
    Left = 522
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port2_8: TShape
    Left = 544
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_1: TShape
    Left = 584
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_2: TShape
    Left = 606
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_3: TShape
    Left = 628
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_4: TShape
    Left = 650
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_5: TShape
    Left = 672
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_6: TShape
    Left = 694
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_7: TShape
    Left = 716
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object Port3_8: TShape
    Left = 738
    Top = 32
    Width = 20
    Height = 20
    Shape = stCircle
  end
  object SpeedButton2: TSpeedButton
    Left = 56
    Top = 69
    Width = 85
    Height = 29
    Caption = '0x94'
    OnClick = SpeedButton2Click
  end
  object SpeedButton3: TSpeedButton
    Left = 56
    Top = 101
    Width = 85
    Height = 29
    Caption = '0x91'
    OnClick = SpeedButton3Click
  end
  object SpeedButton4: TSpeedButton
    Left = 56
    Top = 136
    Width = 85
    Height = 29
    Caption = '0x92'
    OnClick = SpeedButton4Click
  end
  object SpeedButton5: TSpeedButton
    Left = 56
    Top = 171
    Width = 85
    Height = 29
    Caption = '0x95'
    OnClick = SpeedButton5Click
  end
  object SpeedButton6: TSpeedButton
    Left = 56
    Top = 206
    Width = 85
    Height = 29
    Caption = '0x96'
    OnClick = SpeedButton6Click
  end
  object SpeedButton7: TSpeedButton
    Left = 56
    Top = 244
    Width = 85
    Height = 29
    Caption = '0x97'
    OnClick = SpeedButton7Click
  end
  object SpeedButton8: TSpeedButton
    Left = 56
    Top = 279
    Width = 85
    Height = 29
    Caption = '0x98'
    OnClick = SpeedButton8Click
  end
  object SpeedButton9: TSpeedButton
    Left = 56
    Top = 314
    Width = 85
    Height = 29
    Caption = '0x99'
    OnClick = SpeedButton9Click
  end
  object SpeedButton10: TSpeedButton
    Left = 56
    Top = 349
    Width = 85
    Height = 29
    Caption = '0x9A'
    OnClick = SpeedButton10Click
  end
  object Timer1: TTimer
    Enabled = False
    Interval = 500
    OnTimer = Timer1Timer
    Left = 786
    Top = 414
  end
end
