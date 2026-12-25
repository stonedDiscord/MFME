object LampCreatorForm: TLampCreatorForm
  Left = 595
  Top = 308
  BorderIcons = [biSystemMenu, biMinimize]
  BorderStyle = bsToolWindow
  Caption = 'Lamp Creator'
  ClientHeight = 371
  ClientWidth = 972
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poMainFormCenter
  OnClose = FormClose
  OnDestroy = FormDestroy
  OnShow = FormShow
  DesignSize = (
    972
    371)
  PixelsPerInch = 96
  TextHeight = 13
  object CreateLit: TSpeedButton
    Left = 759
    Top = 275
    Width = 81
    Height = 26
    Caption = 'Mask On'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object CreateMaskBlack: TSpeedButton
    Tag = 1
    Left = 759
    Top = 337
    Width = 81
    Height = 26
    Caption = 'Mask Black'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object CreateMaskWhite: TSpeedButton
    Tag = 2
    Left = 759
    Top = 307
    Width = 81
    Height = 26
    Caption = 'Mask White'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object Label1: TLabel
    Left = 766
    Top = 205
    Width = 61
    Height = 13
    Caption = 'Min Pixel Diff'
  end
  object Label2: TLabel
    Left = 851
    Top = 205
    Width = 91
    Height = 13
    Caption = 'Min ON Pixel Value'
  end
  object DiffsBlue: TSpeedButton
    Tag = 3
    Left = 854
    Top = 337
    Width = 81
    Height = 26
    Caption = 'Diffs Blue'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object DiffsGreen: TSpeedButton
    Tag = 4
    Left = 854
    Top = 307
    Width = 81
    Height = 26
    Caption = 'Diffs Green'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object DiffsRed: TSpeedButton
    Tag = 5
    Left = 854
    Top = 275
    Width = 81
    Height = 26
    Caption = 'Diffs Red'
    Enabled = False
    Visible = False
    OnClick = CreateLitClick
  end
  object Label3: TLabel
    Left = 534
    Top = 11
    Width = 109
    Height = 13
    Caption = 'Off Image/Background'
  end
  object Label4: TLabel
    Left = 332
    Top = 11
    Width = 46
    Height = 13
    Caption = 'On Image'
  end
  object Label5: TLabel
    Left = 831
    Top = 11
    Width = 26
    Height = 13
    Caption = 'Mask'
  end
  object Label6: TLabel
    Left = 337
    Top = 227
    Width = 49
    Height = 13
    Caption = 'Brightness'
  end
  object Label7: TLabel
    Left = 576
    Top = 227
    Width = 49
    Height = 13
    Caption = 'Brightness'
  end
  object OnPercent: TLabel
    Left = 392
    Top = 227
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object OffPercent: TLabel
    Left = 631
    Top = 227
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object LampWizard: TSpeedButton
    Left = 443
    Top = 337
    Width = 85
    Height = 26
    Caption = 'Lamp Wizard'
    Enabled = False
    OnClick = WizardClick
  end
  object MaskImages1: TSpeedButton
    Left = 8
    Top = 337
    Width = 88
    Height = 26
    Caption = 'ReMask Images'
    OnClick = MaskImages1Click
  end
  object UpdateOns: TSpeedButton
    Tag = 2
    Left = 332
    Top = 287
    Width = 76
    Height = 26
    Caption = 'Update'
    Enabled = False
    OnClick = UpdateClick
  end
  object UpdateOffs: TSpeedButton
    Tag = 1
    Left = 571
    Top = 287
    Width = 76
    Height = 26
    Caption = 'Update'
    Enabled = False
    OnClick = UpdateClick
  end
  object Label8: TLabel
    Left = 134
    Top = 344
    Width = 90
    Height = 13
    Anchors = [akLeft]
    Caption = 'Transparent Colour'
  end
  object Label9: TLabel
    Left = 341
    Top = 268
    Width = 39
    Height = 13
    Caption = 'Contrast'
  end
  object Label10: TLabel
    Left = 581
    Top = 268
    Width = 39
    Height = 13
    Caption = 'Contrast'
  end
  object UpdateOns2: TSpeedButton
    Tag = 3
    Left = 87
    Top = 287
    Width = 76
    Height = 26
    Caption = 'Update'
    Enabled = False
    OnClick = UpdateClick
  end
  object Label11: TLabel
    Left = 65
    Top = 11
    Width = 117
    Height = 13
    Caption = 'On2 Image / Red Lamps'
  end
  object Label12: TLabel
    Left = 95
    Top = 227
    Width = 49
    Height = 13
    Caption = 'Brightness'
  end
  object On2Percent: TLabel
    Left = 150
    Top = 227
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object Label14: TLabel
    Left = 100
    Top = 268
    Width = 39
    Height = 13
    Caption = 'Contrast'
  end
  object On2ContrastPercent: TLabel
    Left = 145
    Top = 268
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object OnContrastPercent: TLabel
    Left = 386
    Top = 268
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object OffContrastPercent: TLabel
    Left = 626
    Top = 268
    Width = 26
    Height = 13
    Caption = '100%'
  end
  object Result: TImage32
    Left = 731
    Top = 30
    Width = 236
    Height = 166
    BitmapAlign = baCenter
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Color = clYellow
    ParentColor = False
    PopupMenu = PopupMenu1
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 2
  end
  object OnImage: TImage32
    Left = 247
    Top = 30
    Width = 236
    Height = 166
    BitmapAlign = baCenter
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Color = clYellow
    ParentColor = False
    PopupMenu = PopupMenu1
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 0
  end
  object Background: TImage32
    Left = 489
    Top = 30
    Width = 236
    Height = 166
    BitmapAlign = baCenter
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Color = clYellow
    ParentColor = False
    PopupMenu = PopupMenu1
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 1
  end
  object Diff: TEdit
    Left = 776
    Top = 224
    Width = 46
    Height = 21
    MaxLength = 3
    TabOrder = 3
    Text = '5'
    OnChange = DiffChange
  end
  object Filter: TEdit
    Left = 871
    Top = 224
    Width = 46
    Height = 21
    MaxLength = 3
    TabOrder = 4
    Text = '10'
    OnChange = FilterChange
  end
  object OnBrightness: TScrollBar
    Left = 267
    Top = 207
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 5
    OnChange = OnBrightnessChange
  end
  object OffBrightness: TScrollBar
    Left = 506
    Top = 207
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 6
    OnChange = OffBrightnessChange
  end
  object TransparentColour: TPanel
    Left = 107
    Top = 340
    Width = 21
    Height = 21
    Anchors = [akLeft]
    BevelOuter = bvNone
    Color = clLime
    ParentBackground = False
    TabOrder = 7
    OnMouseDown = TransparentColourMouseDown
  end
  object OnContrast: TScrollBar
    Left = 267
    Top = 246
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 8
    OnChange = OnContrastChange
  end
  object OffContrast: TScrollBar
    Left = 506
    Top = 246
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 9
    OnChange = OffContrastChange
  end
  object On2Image: TImage32
    Left = 5
    Top = 30
    Width = 236
    Height = 166
    BitmapAlign = baCenter
    CheckerBoard = False
    CheckerSize = 10
    CheckerColourOn = clSilver
    CheckerColourOff = clWhite
    Color = clYellow
    ParentColor = False
    PopupMenu = PopupMenu1
    Scale = 1.000000000000000000
    ScaleMode = smResize
    TabOrder = 10
  end
  object On2Brightness: TScrollBar
    Left = 25
    Top = 205
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 11
    OnChange = On2BrightnessChange
  end
  object On2Contrast: TScrollBar
    Left = 25
    Top = 246
    Width = 196
    Height = 16
    Max = 768
    PageSize = 0
    Position = 255
    TabOrder = 12
    OnChange = On2ContrastChange
  end
  object OpenPictureDialog1: TOpenPictureDialog
    DefaultExt = 'bmp'
    Filter = 'Images | *.bmp; *.jpg; *.png'
    Left = 177
    Top = 52
  end
  object SavePictureDialog1: TSavePictureDialog
    DefaultExt = 'bmp'
    Filter = 'All (*.bmp)|*.bmp|Bitmaps (*.bmp)|*.bmp'
    Left = 339
    Top = 55
  end
  object PopupMenu1: TPopupMenu
    OnPopup = PopupMenu1Popup
    Left = 650
    Top = 58
    object GraphicEditor: TMenuItem
      Caption = 'Open in Graphic Editor'
      OnClick = GraphicEditorClick
    end
    object LoadImage1: TMenuItem
      Caption = 'Load Image'
      Enabled = False
      OnClick = LoadImage1Click
    end
    object SaveImage: TMenuItem
      Caption = 'Save Image'
      Enabled = False
      OnClick = SaveImageClick
    end
    object UpdateBackground: TMenuItem
      Caption = 'Update Background'
      Enabled = False
      OnClick = UpdateBackgroundClick
    end
    object SetasBackground: TMenuItem
      Caption = 'Set as Background'
      OnClick = SetasBackgroundClick
    end
    object GetBackground: TMenuItem
      Caption = 'Get Background'
      Enabled = False
      OnClick = GetBackgroundClick
    end
    object CopyOtherImage1: TMenuItem
      Caption = 'Copy Other Image'
      Visible = False
      OnClick = CopyOtherImageClick
    end
    object ResetImage: TMenuItem
      Caption = 'Reset Image'
      OnClick = ResetImageClick
    end
    object Preview1: TMenuItem
      Caption = 'Preview'
      OnClick = Preview1Click
    end
  end
  object ColorDialog1: TColorDialog
    Options = [cdFullOpen, cdAnyColor]
    Left = 578
    Top = 60
  end
end
