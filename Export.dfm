object LampExportForm: TLampExportForm
  Left = 574
  Top = 592
  BorderIcons = [biSystemMenu]
  BorderStyle = bsToolWindow
  Caption = 'Lamp Image Import/Export/Mask'
  ClientHeight = 297
  ClientWidth = 623
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnShow = FormShow
  PixelsPerInch = 96
  TextHeight = 13
  object Browse: TSpeedButton
    Left = 556
    Top = 65
    Width = 51
    Height = 21
    Caption = 'Browse'
    OnClick = BrowseClick
  end
  object ExportImage1: TSpeedButton
    Left = 31
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Export'
    Enabled = False
    OnClick = ExportImage1Click
  end
  object ImportImage1: TSpeedButton
    Left = 128
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Import'
    Enabled = False
    OnClick = ImportImage1Click
  end
  object SetGraphicApply: TSpeedButton
    Left = 546
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Apply'
    OnClick = SetGraphicApplyClick
  end
  object ExtractApply: TSpeedButton
    Left = 230
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Apply'
    Enabled = False
    OnClick = ExtractApplyClick
  end
  object MaskApply: TSpeedButton
    Left = 325
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Apply'
    Enabled = False
    OnClick = MaskApplyClick
  end
  object Label1: TLabel
    Left = 15
    Top = 35
    Width = 70
    Height = 13
    Caption = 'Directory Path:'
  end
  object ExportSheet1: TSpeedButton
    Tag = 1
    Left = 31
    Top = 266
    Width = 46
    Height = 21
    Caption = 'Sheet'
    Enabled = False
    OnClick = ExportSheet1Click
  end
  object ImportSheet1: TSpeedButton
    Tag = 1
    Left = 128
    Top = 266
    Width = 46
    Height = 21
    Caption = 'Sheet'
    Enabled = False
    OnClick = ImportSheet1Click
  end
  object CopyApply: TSpeedButton
    Left = 436
    Top = 242
    Width = 46
    Height = 21
    Caption = 'Apply'
    Enabled = False
    OnClick = CopyApplyClick
  end
  object GameDir: TSpeedButton
    Left = 556
    Top = 38
    Width = 51
    Height = 21
    Caption = 'Game'
    OnClick = GameDirClick
  end
  object ExportPath: TEdit
    Left = 15
    Top = 55
    Width = 530
    Height = 21
    TabOrder = 0
    Text = 'Path'
  end
  object ExportType: TRadioGroup
    Left = 15
    Top = 92
    Width = 86
    Height = 141
    Caption = 'Export Images'
    ItemIndex = 0
    Items.Strings = (
      'None'
      'Background'
      'Off'
      'On1'
      'On2'
      'On3'
      'On4'
      'Overlapping'
      'All'
      'All + BG')
    TabOrder = 1
    OnClick = ExportTypeClick
  end
  object ImportType: TRadioGroup
    Left = 107
    Top = 92
    Width = 89
    Height = 141
    Caption = 'Import Images'
    ItemIndex = 0
    Items.Strings = (
      'None'
      'Background'
      'Off'
      'On1'
      'On2'
      'On3'
      'On4'
      'All'
      'All + BG')
    TabOrder = 2
    OnClick = ImportTypeClick
  end
  object OverWrite: TCheckBox
    Left = 15
    Top = 6
    Width = 131
    Height = 16
    Caption = 'Overwrite Existing Files'
    TabOrder = 3
  end
  object GraphicOptions: TGroupBox
    Left = 521
    Top = 92
    Width = 91
    Height = 141
    Caption = 'Set To Graphic'
    TabOrder = 4
    object Transparent: TCheckBox
      Left = 9
      Top = 20
      Width = 76
      Height = 16
      Caption = 'Transparent'
      Checked = True
      State = cbChecked
      TabOrder = 0
    end
    object ClearText: TCheckBox
      Left = 9
      Top = 40
      Width = 76
      Height = 16
      Caption = 'Clear Text'
      TabOrder = 1
    end
    object NoOutLine: TCheckBox
      Left = 9
      Top = 60
      Width = 76
      Height = 16
      Caption = 'No OutLine'
      Checked = True
      State = cbChecked
      TabOrder = 2
    end
    object Rectangle: TCheckBox
      Left = 9
      Top = 80
      Width = 76
      Height = 16
      Caption = 'Rectangle'
      TabOrder = 3
    end
    object ClearUnused: TCheckBox
      Left = 9
      Top = 99
      Width = 81
      Height = 16
      Caption = 'Clear Unused'
      TabOrder = 4
    end
  end
  object ExtractType: TRadioGroup
    Left = 202
    Top = 92
    Width = 108
    Height = 141
    Caption = 'Extract Background'
    ItemIndex = 0
    Items.Strings = (
      'None'
      'Off'
      'On1'
      'On2'
      'On3'
      'On4')
    TabOrder = 5
    OnClick = ExtractTypeClick
  end
  object MaskType: TRadioGroup
    Left = 316
    Top = 92
    Width = 77
    Height = 141
    Caption = 'Mask Images'
    ItemIndex = 0
    Items.Strings = (
      'None'
      'Off'
      'On1'
      'On2'
      'On3'
      'On4')
    TabOrder = 6
    OnClick = MaskTypeClick
  end
  object ImportAll: TCheckBox
    Left = 192
    Top = 6
    Width = 106
    Height = 16
    Caption = 'Import All Images'
    Checked = True
    State = cbChecked
    TabOrder = 7
  end
  object CopyType: TRadioGroup
    Left = 399
    Top = 92
    Width = 116
    Height = 141
    Caption = 'Copy To Background'
    ItemIndex = 0
    Items.Strings = (
      'None'
      'Off'
      'On1'
      'On2'
      'On3'
      'On4')
    TabOrder = 8
    OnClick = CopyTypeClick
  end
  object CreateMissing: TCheckBox
    Left = 192
    Top = 28
    Width = 92
    Height = 16
    Caption = 'Create Missing'
    Checked = True
    State = cbChecked
    TabOrder = 9
  end
  object OpenPictureDialog1: TOpenPictureDialog
    Filter = 'All (*.bmp)|*.bmp|Bitmaps (*.bmp)|*.bmp'
    Options = [ofHideReadOnly, ofAllowMultiSelect, ofFileMustExist, ofEnableSizing]
    Left = 411
    Top = 6
  end
end
