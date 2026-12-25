object SnapshotForm: TSnapshotForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  BorderStyle = bsSingle
  Caption = 'Information'
  ClientHeight = 86
  ClientWidth = 242
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  FormStyle = fsStayOnTop
  KeyPreview = True
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnKeyDown = FormKeyDown
  PixelsPerInch = 96
  TextHeight = 13
  object Yes: TSpeedButton
    Left = 40
    Top = 50
    Width = 65
    Height = 19
    Caption = 'Yes'
    OnClick = YesClick
  end
  object No: TSpeedButton
    Left = 126
    Top = 50
    Width = 65
    Height = 19
    Caption = 'No'
    OnClick = NoClick
  end
  object Label1: TLabel
    Left = 28
    Top = 18
    Width = 176
    Height = 13
    Caption = 'No Snapshots found, Take one now?'
  end
end
