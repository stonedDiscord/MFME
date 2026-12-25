object ReelFixForm: TReelFixForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Lock Reels'
  ClientHeight = 93
  ClientWidth = 292
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poOwnerFormCenter
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Clear: TSpeedButton
    Left = 97
    Top = 56
    Width = 42
    Height = 25
    Caption = 'Clear'
    OnClick = ClearClick
  end
  object Set: TSpeedButton
    Left = 145
    Top = 56
    Width = 42
    Height = 25
    Caption = 'Load'
    OnClick = SetClick
  end
end
