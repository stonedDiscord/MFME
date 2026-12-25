object OKIEditorForm: TOKIEditorForm
  Left = 0
  Top = 0
  BorderStyle = bsSizeToolWin
  Caption = 'OKI Sound ROM Editor'
  ClientHeight = 497
  ClientWidth = 736
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  Menu = MainMenu1
  OldCreateOrder = False
  OnClose = FormClose
  PixelsPerInch = 96
  TextHeight = 13
  object Label1: TLabel
    Left = 96
    Top = 8
    Width = 61
    Height = 13
    Caption = 'SOUND ROM'
  end
  object Remove: TSpeedButton
    Left = 334
    Top = 90
    Width = 67
    Height = 41
    Caption = '>'
    Enabled = False
    OnClick = RemoveClick
  end
  object Insert: TSpeedButton
    Left = 334
    Top = 140
    Width = 67
    Height = 41
    Caption = '<'
    Enabled = False
  end
  object Label2: TLabel
    Left = 478
    Top = 8
    Width = 85
    Height = 13
    Caption = 'Available Samples'
  end
  object Samples: TLabel
    Left = 170
    Top = 8
    Width = 6
    Height = 13
    Caption = '0'
  end
  object AvailableSamples: TLabel
    Left = 574
    Top = 8
    Width = 6
    Height = 13
    Caption = '0'
  end
  object Rebuild: TSpeedButton
    Left = 334
    Top = 204
    Width = 67
    Height = 41
    Caption = 'Rebuild'
    Enabled = False
    OnClick = RebuildClick
  end
  object ListView2: TListView
    Left = 20
    Top = 32
    Width = 287
    Height = 433
    Columns = <
      item
        AutoSize = True
        Caption = 'Sample'
      end
      item
        AutoSize = True
        Caption = 'Address'
      end
      item
        AutoSize = True
        Caption = 'Size'
      end
      item
        AutoSize = True
        Caption = 'Rate'
      end>
    MultiSelect = True
    RowSelect = True
    TabOrder = 0
    ViewStyle = vsReport
    OnDblClick = ListView2DblClick
    OnSelectItem = ListView2SelectItem
  end
  object ListView3: TListView
    Left = 422
    Top = 32
    Width = 287
    Height = 433
    Columns = <
      item
        AutoSize = True
        Caption = 'Sample'
      end
      item
        AutoSize = True
        Caption = 'Address'
      end
      item
        AutoSize = True
        Caption = 'Size'
      end
      item
        AutoSize = True
        Caption = 'Rate'
      end>
    MultiSelect = True
    RowSelect = True
    TabOrder = 1
    ViewStyle = vsReport
    OnDblClick = ListView3DblClick
    OnSelectItem = ListView3SelectItem
  end
  object OpenDialog1: TOpenDialog
    Options = [ofHideReadOnly, ofAllowMultiSelect, ofPathMustExist, ofFileMustExist, ofEnableSizing]
    Left = 350
    Top = 366
  end
  object SaveDialog1: TSaveDialog
    Left = 348
    Top = 412
  end
  object MainMenu1: TMainMenu
    Left = 346
    Top = 316
    object File1: TMenuItem
      Caption = 'File'
      object LoadROM: TMenuItem
        Caption = 'Load ROM(s)'
        OnClick = LoadROMClick
      end
      object SaveROM: TMenuItem
        Caption = 'Save ROM(s)'
      end
      object N1: TMenuItem
        Caption = '-'
      end
      object Exit1: TMenuItem
        Caption = 'Exit'
      end
    end
    object Sample1: TMenuItem
      Caption = 'Sample'
      object LoadWav1: TMenuItem
        Caption = 'Load Wav(s)'
        OnClick = LoadWav1Click
      end
    end
  end
end
