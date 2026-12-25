object DIPLabelForm: TDIPLabelForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMaximize]
  BorderStyle = bsToolWindow
  Caption = 'DIP Label'
  ClientHeight = 105
  ClientWidth = 282
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poDesigned
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object DIPNumber: TLabel
    Left = 6
    Top = 28
    Width = 25
    Height = 13
    Caption = 'Label'
  end
  object Apply: TSpeedButton
    Left = 104
    Top = 64
    Width = 81
    Height = 25
    Caption = 'Apply'
    OnClick = ApplyClick
  end
  object Label: TEdit
    Left = 48
    Top = 25
    Width = 179
    Height = 21
    MaxLength = 29
    TabOrder = 0
  end
end
