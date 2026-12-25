object ComponentsForm: TComponentsForm
  Left = 781
  Top = 567
  BorderStyle = bsSizeToolWin
  Caption = 'ComponentsForm'
  ClientHeight = 526
  ClientWidth = 784
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  FormStyle = fsStayOnTop
  OldCreateOrder = False
  Position = poScreenCenter
  PixelsPerInch = 96
  TextHeight = 13
  object ListView: TListView
    Left = 0
    Top = 0
    Width = 784
    Height = 526
    Align = alClient
    Columns = <
      item
        Caption = 'Num'
        ImageIndex = 0
        Tag = 1
        Width = 70
      end
      item
        Alignment = taRightJustify
        Caption = 'Name'
        ImageIndex = 0
        Tag = 2
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'In View'
        ImageIndex = 0
        Tag = 3
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'Visible'
        ImageIndex = 0
        Tag = 3
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'In Group'
        ImageIndex = 0
        Tag = 4
        Width = 90
      end
      item
        Alignment = taRightJustify
        Caption = 'X'
        ImageIndex = 0
        Tag = 5
      end
      item
        Alignment = taRightJustify
        Caption = 'Y'
        ImageIndex = 0
        Tag = 6
      end
      item
        Alignment = taRightJustify
        Caption = 'Width'
        ImageIndex = 0
        Tag = 7
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'Height'
        ImageIndex = 0
        Tag = 8
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'Lamps'
        ImageIndex = 0
        Tag = 9
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'Button'
        ImageIndex = 0
        Tag = 10
        Width = 80
      end
      item
        Alignment = taRightJustify
        Caption = 'Shortcut'
        ImageIndex = 0
        Tag = 11
        Width = 90
      end
      item
        Alignment = taRightJustify
        Caption = 'Shortcut 2'
        ImageIndex = 0
        Tag = 12
        Width = 90
      end
      item
        Alignment = taRightJustify
        Caption = 'Coin'
        ImageIndex = 0
        Tag = 13
        Width = 70
      end
      item
        Alignment = taRightJustify
        Caption = 'Lock'
        ImageIndex = 0
        Tag = 14
        Width = 70
      end
      item
        Alignment = taRightJustify
        Caption = 'Intersects'
        ImageIndex = 0
        Tag = 15
        Width = 90
      end
      item
        Alignment = taRightJustify
        Caption = 'Z-Order'
        Width = 80
      end>
    GridLines = True
    MultiSelect = True
    RowSelect = True
    PopupMenu = PopupMenu
    TabOrder = 0
    ViewStyle = vsReport
    OnColumnClick = ListViewColumnClick
  end
  object PopupMenu: TPopupMenu
    OnPopup = PopupMenuPopup
    Left = 609
    Top = 53
    object Delete: TMenuItem
      Caption = 'Delete'
      OnClick = DeleteClick
    end
    object Visible1: TMenuItem
      Caption = 'Visible'
      Checked = True
      OnClick = Visible1Click
    end
    object AddToGroup1: TMenuItem
      Caption = 'Add/Remove Group'
      OnClick = AddToGroup1Click
    end
    object SendToBack1: TMenuItem
      Caption = 'Send To Back'
      OnClick = SendToBack1Click
    end
    object BringToFront1: TMenuItem
      Caption = 'Bring To Front'
      OnClick = BringToFront1Click
    end
    object Properties: TMenuItem
      Caption = 'Properties'
      OnClick = PropertiesClick
    end
    object N1: TMenuItem
      Caption = '-'
    end
    object DeleteNotInView: TMenuItem
      Caption = 'Delete Offscreen Comps'
      OnClick = DeleteNotInViewClick
    end
  end
end
