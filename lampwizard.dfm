object LampWizardForm: TLampWizardForm
  Left = 0
  Top = 0
  BorderIcons = [biSystemMenu, biMaximize]
  BorderStyle = bsSizeToolWin
  Caption = 'Create Lamps Wizard'
  ClientHeight = 466
  ClientWidth = 662
  Color = clBtnFace
  Constraints.MinHeight = 134
  Constraints.MinWidth = 670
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
  OnDestroy = FormDestroy
  OnKeyDown = FormKeyDown
  OnKeyUp = FormKeyUp
  OnMouseWheel = FormMouseWheel
  PixelsPerInch = 96
  TextHeight = 13
  object Panel1: TPanel
    Left = 0
    Top = 0
    Width = 662
    Height = 101
    Align = alTop
    TabOrder = 0
    DesignSize = (
      662
      101)
    object ClearSelections: TSpeedButton
      Left = 128
      Top = 16
      Width = 87
      Height = 23
      Caption = 'Clear Selections'
      Enabled = False
      OnClick = ClearSelectionsClick
    end
    object Label2: TLabel
      Left = 544
      Top = 29
      Width = 25
      Height = 13
      Anchors = [akTop, akRight]
      Caption = 'Scale'
      ExplicitLeft = 734
    end
    object Label3: TLabel
      Left = 463
      Top = 14
      Width = 6
      Height = 13
      Anchors = [akRight]
      Caption = '1'
      ExplicitLeft = 653
      ExplicitTop = 7
    end
    object Label4: TLabel
      Left = 633
      Top = 14
      Width = 18
      Height = 13
      Anchors = [akRight]
      Caption = '100'
      ExplicitLeft = 625
      ExplicitTop = 10
    end
    object Label8: TLabel
      Left = 490
      Top = 62
      Width = 93
      Height = 13
      Anchors = [akTop, akRight]
      Caption = 'Transparent Colour'
      ExplicitLeft = 482
    end
    object Refresh: TSpeedButton
      Left = 594
      Top = 59
      Width = 57
      Height = 21
      Anchors = [akTop, akRight]
      Caption = 'Refresh'
      OnClick = RefreshClick
      ExplicitLeft = 586
    end
    object DeleteAll: TSpeedButton
      Left = 128
      Top = 45
      Width = 87
      Height = 23
      Caption = 'Delete Created'
      OnClick = DeleteAllClick
    end
    object Label5: TLabel
      Left = 232
      Top = 61
      Width = 3
      Height = 13
    end
    object Label6: TLabel
      Left = 233
      Top = 13
      Width = 64
      Height = 13
      Caption = 'Draw Mode : '
    end
    object Label7: TLabel
      Left = 233
      Top = 29
      Width = 63
      Height = 13
      Caption = 'Creating     : '
    end
    object DrawMode: TLabel
      Left = 302
      Top = 13
      Width = 16
      Height = 13
      Caption = 'Off'
    end
    object Creating: TLabel
      Left = 302
      Top = 29
      Width = 3
      Height = 13
    end
    object Label1: TLabel
      Left = 12
      Top = 78
      Width = 188
      Height = 13
      Caption = 'Hold Shift or Ctrl to start Free Form cut'
      Visible = False
    end
    object Scale: TScrollBar
      Left = 476
      Top = 17
      Width = 151
      Height = 16
      Anchors = [akRight]
      LargeChange = 4
      Min = 1
      PageSize = 0
      Position = 1
      TabOrder = 0
      OnChange = ScaleChange
    end
    object GroupBox1: TGroupBox
      Left = 386
      Top = 0
      Width = 63
      Height = 80
      Anchors = [akTop, akRight]
      Caption = 'View'
      TabOrder = 1
      object OnView: TRadioButton
        Tag = 2
        Left = 8
        Top = 46
        Width = 37
        Height = 13
        Caption = 'On'
        TabOrder = 0
        OnClick = ViewClick
      end
      object OffView: TRadioButton
        Tag = 1
        Left = 8
        Top = 30
        Width = 39
        Height = 13
        Caption = 'Off'
        TabOrder = 1
        OnClick = ViewClick
      end
      object MaskView: TRadioButton
        Left = 8
        Top = 14
        Width = 51
        Height = 13
        Caption = 'Mask'
        TabOrder = 2
        OnClick = ViewClick
      end
      object On2View: TRadioButton
        Tag = 3
        Left = 8
        Top = 62
        Width = 41
        Height = 13
        Caption = 'On 2'
        TabOrder = 3
        OnClick = ViewClick
      end
    end
    object TransparentColour: TPanel
      Left = 463
      Top = 58
      Width = 21
      Height = 21
      Anchors = [akTop, akRight]
      BevelOuter = bvNone
      Color = clLime
      ParentBackground = False
      TabOrder = 2
      OnMouseDown = TransparentColourMouseDown
    end
    object GroupBox3: TGroupBox
      Left = 4
      Top = 0
      Width = 131
      Height = 75
      Caption = 'Lamp From Mask'
      TabOrder = 3
      object AutoCreate: TSpeedButton
        Left = 8
        Top = 16
        Width = 87
        Height = 23
        Caption = 'Create All'
        Enabled = False
        OnClick = AutoCreateClick
      end
      object CreateSelected: TSpeedButton
        Tag = 1
        Left = 8
        Top = 45
        Width = 87
        Height = 23
        Caption = 'Create Selected'
        Enabled = False
        OnClick = CreateClick
      end
    end
  end
  object Panel2: TPanel
    Left = 0
    Top = 101
    Width = 662
    Height = 365
    Align = alClient
    Caption = 'Panel2'
    TabOrder = 1
    object Sheet: TImgView32
      Left = 1
      Top = 1
      Width = 660
      Height = 342
      Align = alClient
      CheckerBoard = True
      CheckerSize = 10
      CheckerColourOn = clSilver
      CheckerColourOff = clWhite
      Color = clSilver
      ParentColor = False
      Scale = 1.000000000000000000
      ScaleMode = smScale
      ScrollBars.ShowHandleGrip = True
      ScrollBars.Style = rbsDefault
      SizeGrip = sgNone
      OverSize = 0
      TabOrder = 0
      OnMouseDown = SheetMouseDown
      OnMouseLeave = SheetMouseLeave
      OnMouseMove = SheetMouseMove
      OnMouseUp = SheetMouseUp
    end
    object StatusBar1: TStatusBar
      Left = 1
      Top = 343
      Width = 660
      Height = 21
      BiDiMode = bdLeftToRight
      DoubleBuffered = False
      Panels = <
        item
          Text = 'X = 0, Y = 0'
          Width = 100
        end
        item
          Text = 'BG Colour = 00000000'
          Width = 123
        end
        item
          Text = 'ON1 Colour = 00000000'
          Width = 131
        end
        item
          Text = 'ON2 Colour = 00000000'
          Width = 131
        end
        item
          Text = 'Created : 0'
          Width = 90
        end
        item
          Text = 'Loaded : 0'
          Width = 90
        end>
      ParentBiDiMode = False
      ParentDoubleBuffered = False
    end
  end
  object ColorDialog1: TColorDialog
    Options = [cdFullOpen, cdAnyColor]
    Left = 28
    Top = 94
  end
end
