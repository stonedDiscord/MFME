object FoldersForm: TFoldersForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu]
  Caption = 'Additional Game Folders'
  ClientHeight = 357
  ClientWidth = 385
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  Position = poDesigned
  OnClose = FormClose
  DesignSize = (
    385
    357)
  PixelsPerInch = 96
  TextHeight = 13
  object AddFolder: TSpeedButton
    Left = 20
    Top = 289
    Width = 77
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Add Folder'
    OnClick = AddFolderClick
    ExplicitTop = 458
  end
  object DeleteFolder: TSpeedButton
    Left = 108
    Top = 289
    Width = 77
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Remove Folder'
    Enabled = False
    OnClick = DeleteFolderClick
    ExplicitTop = 458
  end
  object ClearList: TSpeedButton
    Left = 20
    Top = 320
    Width = 77
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Clear List'
    OnClick = ClearListClick
    ExplicitTop = 489
  end
  object CloseButton: TSpeedButton
    Left = 285
    Top = 320
    Width = 77
    Height = 25
    Anchors = [akLeft, akBottom]
    Caption = 'Close'
    OnClick = CloseButtonClick
  end
  object Folders: TListBox
    Left = 20
    Top = 14
    Width = 342
    Height = 246
    AutoComplete = False
    Anchors = [akLeft, akTop, akRight, akBottom]
    ExtendedSelect = False
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'Tahoma'
    Font.Style = []
    ParentFont = False
    TabOrder = 0
    OnClick = FoldersClick
  end
end
