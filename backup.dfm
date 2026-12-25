object BackupForm: TBackupForm
  Left = 598
  Top = 465
  BorderIcons = []
  BorderStyle = bsToolWindow
  Caption = 'Backup Progress'
  ClientHeight = 70
  ClientWidth = 427
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poOwnerFormCenter
  Visible = True
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 4
    Top = 22
    Width = 21
    Height = 13
    Caption = 'Files'
  end
  object Size: TLabel
    Left = 370
    Top = 22
    Width = 6
    Height = 13
    Caption = '0'
  end
  object Label2: TLabel
    Left = 4
    Top = 49
    Width = 45
    Height = 13
    Caption = 'Backups:'
  end
  object Backups: TLabel
    Left = 54
    Top = 49
    Width = 11
    Height = 13
    Caption = '0'
  end
  object Bar1: TImage32
    Left = 54
    Top = 18
    Width = 311
    Height = 20
    BitmapAlign = baTopLeft
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Scale = 1.000000000000000000
    ScaleMode = smNormal
    TabOrder = 0
  end
end
