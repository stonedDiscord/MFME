object MaskForm: TMaskForm
  Left = 0
  Top = 0
  AlphaBlend = True
  AlphaBlendValue = 180
  BorderIcons = []
  BorderStyle = bsNone
  ClientHeight = 500
  ClientWidth = 868
  Color = clBlack
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnHide = FormHide
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Timer1: TTimer
    Enabled = False
    Interval = 50
    OnTimer = Timer1Timer
    Left = 804
    Top = 444
  end
end
