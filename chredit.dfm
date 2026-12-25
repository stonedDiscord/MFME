object ChrEditor: TChrEditor
  Left = 1240
  Top = 678
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Character Editor'
  ClientHeight = 210
  ClientWidth = 284
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = True
  Position = poScreenCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Load: TSpeedButton
    Left = 222
    Top = 108
    Width = 57
    Height = 25
    Caption = 'Load'
    OnClick = LoadClick
  end
  object Reset: TSpeedButton
    Left = 222
    Top = 16
    Width = 57
    Height = 25
    Caption = 'Clear'
    OnClick = ResetClick
  end
  object ClearAll: TSpeedButton
    Left = 222
    Top = 70
    Width = 57
    Height = 25
    Caption = 'Clear All'
    OnClick = ClearAllClick
  end
  object Save: TSpeedButton
    Left = 222
    Top = 131
    Width = 57
    Height = 25
    Caption = 'Save'
    OnClick = SaveClick
  end
  object Patch1: TEdit
    Left = 16
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 0
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch2: TEdit
    Tag = 1
    Left = 48
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 1
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch3: TEdit
    Tag = 2
    Left = 80
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 2
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch4: TEdit
    Tag = 3
    Left = 112
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 3
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch5: TEdit
    Tag = 4
    Left = 144
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 4
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch6: TEdit
    Tag = 5
    Left = 176
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 5
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch7: TEdit
    Tag = 6
    Left = 208
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 6
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Patch8: TEdit
    Tag = 7
    Left = 240
    Top = 176
    Width = 25
    Height = 23
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    MaxLength = 2
    ParentFont = False
    TabOrder = 7
    OnChange = PatchChange
    OnDblClick = PatchDblClick
  end
  object Box: TListBox
    Left = 20
    Top = 16
    Width = 194
    Height = 140
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -11
    Font.Name = 'Fixedsys'
    Font.Style = []
    ItemHeight = 15
    ParentFont = False
    TabOrder = 8
    OnClick = BoxClick
  end
  object OpenDialog1: TOpenDialog
    DefaultExt = '.chr'
    Filter = 'chr files ( *.chr )|*.chr'
    Options = [ofReadOnly, ofHideReadOnly, ofPathMustExist, ofFileMustExist, ofEnableSizing]
    Left = 142
    Top = 90
  end
  object SaveDialog1: TSaveDialog
    DefaultExt = 'chr'
    Filter = 'chr files ( *.chr )|*.chr'
    Options = [ofOverwritePrompt, ofHideReadOnly, ofEnableSizing]
    Left = 88
    Top = 95
  end
end
