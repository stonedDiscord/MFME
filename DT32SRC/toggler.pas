unit Toggler;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Menus, DTUtil;

type

  {Base for all toggle style components (check box, radio button, cycler, etc).}
  TTogglerBase = class(TCustomControl)
  private
    FEraseBackground: Boolean;
    FIsDown: Boolean;
    FOnPaint: TNotifyEvent;
    procedure SetIsDown(value: Boolean);
    procedure SetEraseBackground(value: Boolean);
    procedure CMDialogChar(var Message: TCMDialogChar); message CM_DIALOGCHAR;
    procedure CMTextChanged(var Message: TMessage); message CM_TEXTCHANGED;
    procedure CMEnabledChanged(var Message: TMessage); message CM_ENABLEDCHANGED;
    procedure WMEraseBkgnd(var Message: TWmEraseBkgnd); message WM_ERASEBKGND;
    procedure WMLButtonDown(var Message: TWMLButtonDown); message WM_LBUTTONDOWN;
    procedure WMLButtonUp(var Message: TWMLButtonUp); message WM_LBUTTONUP;
    procedure WMSetFocus(var Message: TWMSetFocus); message WM_SETFOCUS;
    procedure WMKillFocus(var Message: TWMKillFocus); message WM_KILLFOCUS;
    procedure MouseMove(Shift: TShiftState; X, Y: Integer); override;
    procedure KeyDown(var Key: Word; Shift: TShiftSTate); override;
    procedure KeyUp(var Key: Word; Shift: TShiftSTate); override;
  protected
    FAccelerator: Char;
    procedure Toggle; virtual; abstract;
    procedure Paint; override;
    property EraseBackground: Boolean read FEraseBackground write SetEraseBackground default False;
    property IsDown: Boolean read FIsDown;
    property OnPaint: TNotifyEvent read FOnPaint write FOnPaint;
    property TabStop default True;
  public
    constructor Create(AOwner: TComponent); override;
  end;

  {Base for check boxes and radio buttons}
  TRadioCheckBase = class(TTogglerBase)
  public
    property Color;
  protected
    function GetChecked: Boolean; virtual; abstract;
    procedure SetChecked(value: Boolean); virtual; abstract;
    property Checked: Boolean read GetChecked write SetChecked;
  end;

  {Base for check boxes}
  TCheckBoxBase = class(TRadioCheckBase)
  private
    FState: TCheckBoxState;
    procedure SetState(value: TCheckBoxState);
    procedure WMLButtonDblClk(var Message: TWMLButtonDblClk); message WM_LBUTTONDBLCLK;
  protected
    procedure Toggle; override;
    function GetChecked: Boolean; override;
    procedure SetChecked(value: Boolean); override;
    property State: TCheckBoxState read FState write SetState;
  public
    constructor Create(AOwner: TComponent); override;
  end;

  TODCheckBox = class(TCheckBoxBase)
  public
    property Canvas;
    property IsDown;
  published
    property Caption;
    property Checked;
    property Color;
    property Ctl3D;
    property DragCursor;
    property DragMode;
    property Enabled;
    property EraseBackground;
    property Font;
    property ParentColor;
    property ParentCtl3D;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property State;
    property TabOrder;
    property TabStop;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnPaint;
  end;

  {Base for radio buttons}
  TRadioButtonBase = class(TRadioCheckBase)
  private
    FChecked: Boolean;
    FGroupIndex: Integer;
    procedure WMSetFocus(var Message: TWMSetFocus); message WM_SETFOCUS;
    procedure SetGroupIndex(value: Integer);
  protected
    procedure TurnSiblingsOff;
    function GetChecked: Boolean; override;
    procedure SetChecked(value: Boolean); override;
    procedure Toggle; override;
    property GroupIndex: Integer read FGroupIndex write SetGroupIndex default 0;
  public
    constructor Create(AOwner: TComponent); override;
  end;

  TODRadioButton = class(TRadioButtonBase)
  public
    property Canvas;
    property IsDown;
  published
    property Caption;
    property Checked;
    property Color;
    property Ctl3D;
    property DragCursor;
    property DragMode;
    property Enabled;
    property EraseBackground;
    property Font;
    property GroupIndex;
    property ParentColor;
    property ParentCtl3D;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property TabOrder;
    property TabStop;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnPaint;
  end;

  {Base for cycle buttons}
  TCyclerBase = class(TTogglerBase)
  private
    FMax: Integer;
    FMin: Integer;
    FStep: Integer;
    FValue: Integer;
    procedure SetMax(value: Integer);
    procedure SetMin(value: Integer);
    procedure SetValue(value: Integer);
    procedure WMLButtonDblClk(var Message: TWMLButtonDblClk); message WM_LBUTTONDBLCLK;
  protected
    function ValidateNums: Boolean;
    procedure Toggle; override;
    property Max: Integer read FMax write SetMax default 1;
    property Min: Integer read FMin write SetMin default 0;
    property Step: Integer read FStep write FStep default 1;
    property Value: Integer read FValue write SetValue default 0;
  public
    constructor Create(AOwner: TComponent); override;
  end;

  TODCycler = class(TCyclerBase)
  public
    property Canvas;
    property IsDown;
  published
    property Caption;
    property Color;
    property Ctl3D;
    property DragCursor;
    property DragMode;
    property Enabled;
    property EraseBackground;
    property Font;
    property Max;
    property Min;
    property ParentColor;
    property ParentCtl3D;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property Step;
    property TabOrder;
    property TabStop;
    property Value;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnPaint;
  end;

  TLEDShape = (shCircle, shSquare);

  TLEDCheckBox = class(TCheckBoxBase)
  private
    FIgnoreEnabled: Boolean;
    FLitColor: TColor;
    FShape: TLEDShape;
    FUnlitColor: TColor;
    procedure SetIgnoreEnabled(Value: Boolean);
    procedure SetLitColor(Value: TColor);
    procedure SetShape(Value: TLEDShape);
    procedure SetUnlitColor(Value: TColor);
  protected
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property Caption;
    property Checked;
    property Color;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Font;
    property IgnoreEnabled: Boolean read FIgnoreEnabled write SetIgnoreEnabled default False;
    property LitColor: TColor read FLitColor write SetLitColor default clRed;
    property ParentColor;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property Shape: TLEDShape read FShape write SetShape default shSquare;
    property ShowHint;
    property State;
    property TabOrder;
    property TabStop;
    property UnlitColor: TColor read FUnlitColor write SetUnlitColor default clMaroon;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;

  TLEDRadioButton = class(TRadioButtonBase)
  private
    FIgnoreEnabled: Boolean;
    FLitColor: TColor;
    FShape: TLEDShape;
    FUnlitColor: TColor;
    procedure SetIgnoreEnabled(Value: Boolean);
    procedure SetLitColor(Value: TColor);
    procedure SetShape(Value: TLEDShape);
    procedure SetUnlitColor(Value: TColor);
  protected
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property Caption;
    property Checked;
    property Color;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Font;
    property GroupIndex;
    property IgnoreEnabled: Boolean read FIgnoreEnabled write SetIgnoreEnabled default False;
    property LitColor: TColor read FLitColor write SetLitColor default clRed;
    property ParentColor;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property Shape: TLEDShape read FShape write SetShape default shCircle;
    property ShowHint;
    property TabOrder;
    property TabStop;
    property UnlitColor: TColor read FUnlitColor write SetUnlitColor default clMaroon;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;

  TBWCCCheckBox = class(TCheckBoxBase)
  private
    FCheckColor: TColor;
    procedure SetCheckColor(Value: TColor);
  protected
    procedure HandlePaint(cvs: TCanvas);
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property Caption;
    property CheckColor: TColor read FCheckColor write SetCheckColor default clWindowText;
    property Checked;
    property Color;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Font;
    property ParentColor;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property State;
    property TabOrder;
    property TabStop;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;

  TBWCCRadioButton = class(TRadioButtonBase)
  private
    FCheckColor: TColor;
    procedure SetCheckColor(Value: TColor);
  protected
    procedure HandlePaint(cvs: TCanvas);
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property Caption;
    property CheckColor: TColor read FCheckColor write SetCheckColor default clWindowText;
    property Checked;
    property Color;
    property DragCursor;
    property DragMode;
    property Enabled;
    property Font;
    property GroupIndex;
    property ParentColor;
    property ParentFont;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property TabOrder;
    property TabStop;
    property Visible;
    property OnClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnEnter;
    property OnExit;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;


implementation

constructor TTogglerBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  Width := 113;
  Height := 17;
  ControlStyle := ControlStyle + [csOpaque];
  FAccelerator := Chr(0);
  FEraseBackground := False;
  TabStop := True
end;

procedure TTogglerBase.CMTextChanged(var Message: TMessage);
var
  P: Integer;
begin
  inherited;
  P := Pos('&', Caption);
  if (P <> 0) and (P < Length(Caption)) and (Caption[P + 1] <> '&') then
    FAccelerator := Caption[P + 1];
  Invalidate;
end;

procedure TTogglerBase.CMEnabledChanged(var Message: TMessage);
begin
  Invalidate;
end;


procedure TTogglerBase.WMEraseBkgnd(var Message: TWmEraseBkgnd);
begin
  if FEraseBackground then
    inherited
  else
    Message.Result := 1;
end;

procedure TTogglerBase.WMLButtonDown(var Message: TWMLButtonDown);
var
  pt: TPoint;
begin
  if CanFocus then begin
    SetFocus;
    pt.X := Message.XPos;
    pt.Y := Message.YPos;
    SetIsDown(PtInRect(ClientRect, pt));
    {Repaint;}
  end;
  inherited;
end;

procedure TTogglerBase.WMLButtonUp(var Message: TWMLButtonUp);
begin
  if csCaptureMouse in ControlStyle then
    MouseCapture := False;
  if csClicked in ControlState then begin
    ControlState := ControlState - [csClicked];
    if PtInRect(ClientRect, SmallPointToPoint(Message.Pos)) then
      Toggle;
  end;
  SetIsDown(False);
  with Message do MouseUp(mbLeft, KeysToShiftState(Keys), XPos, YPos);
end;

procedure TTogglerBase.MouseMove(Shift: TShiftState; X, Y: Integer);
begin
  if MouseCapture and Focused then
    SetIsDown(PtInRect(ClientRect, Point(X, Y)));
  inherited MouseMove(Shift, X, Y);
end;

procedure TTogglerBase.KeyDown(var Key:Word; Shift:TShiftSTate);
begin
  if Key = vk_Space then
    SetIsDown(True)
  else if IsDown = True then
    SetIsDown(False);

  inherited KeyDown(Key, Shift);
end;

procedure TTogglerBase.KeyUp(var Key:Word;Shift:TShiftSTate);
begin
  if (Key = vk_Space) and (IsDown) then begin
    SetIsDown(False);
    Toggle;
  end;
end;

procedure TTogglerBase.CMDialogChar(var Message: TCMDialogChar);
begin
  if IsAccel(Message.CharCode, Caption) and CanFocus then begin
    Toggle;
    SetFocus;
    Message.Result := 1;
  end
  else
    inherited;
end;

function KeyDn(Keys: TKeyboardState; Index: Integer): Boolean;
begin
  Result := (Keys[Index] and $80) = $80;
end;

procedure TTogglerBase.WMSetFocus(var Message: TWMSetFocus);
begin
  inherited;
  Invalidate;
end;

procedure TTogglerBase.WMKillFocus(var Message: TWMKillFocus);
begin
  Invalidate;
end;

procedure TTogglerBase.Paint;
var
  CCaption: array[0..255] of Char;
  r: TRect;
begin
  Canvas.Font := Font;
  Canvas.Brush.Color := Color;
  if csDesigning in ComponentState then begin
    Canvas.Brush.Style := bsSolid;
    Canvas.FillRect(ClientRect);
    Canvas.Pen.Style := psDash;
    Canvas.Brush.Style := bsClear;
    Canvas.Rectangle(0, 0, Width, Height);
    r := ClientRect;
    DrawText(Canvas.Handle, StrPCopy(CCaption, Caption), -1, r,
      DT_LEFT or DT_WORDBREAK);
  end
  else
    if Assigned(FOnPaint) then FOnPaint(Self);
end;

procedure TTogglerBase.SetEraseBackground(value: Boolean);
begin
  if FEraseBackground <> value then begin
    FEraseBackground := value;
    if FEraseBackground then
      ControlStyle := ControlStyle - [csOpaque]
    else
      ControlStyle := ControlStyle + [csOpaque];
  end;
end;

procedure TTogglerBase.SetIsDown(value: Boolean);
begin
  if FIsDown <> Value then begin
    FIsDown := Value;
    Invalidate;
  end;
end;

constructor TCheckBoxBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FState := cbUnchecked;
end;

procedure TCheckBoxBase.WMLButtonDblClk(var Message: TWMLButtonDblClk);
begin
  Perform(WM_LBUTTONDOWN, Message.Keys, Longint(Message.Pos));
end;

procedure TCheckBoxBase.Toggle;
begin
  Checked := not Checked;
end;

function TCheckBoxBase.GetChecked: Boolean;
begin
  Result := State = cbChecked;
end;

procedure TCheckBoxBase.SetChecked(value: Boolean);
begin
  if value then
    State := cbChecked
  else
    State := cbUnchecked;
end;

procedure TCheckBoxBase.SetState(value: TCheckBoxState);
begin
  if FState <> value then begin
    FState := value;
    Invalidate;
    Click;
  end;
end;

constructor TRadioButtonBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FGroupIndex := 0;
end;

procedure TRadioButtonBase.Toggle;
begin
  Checked := True;
end;

procedure TRadioButtonBase.TurnSiblingsOff;
var
  i: Integer;
  Sibling: TRadioButtonBase;
begin
  if Parent <> nil then
    for i := 0 to Parent.ControlCount - 1 do
      if Parent.Controls[i] is TRadioButtonBase then begin
        Sibling := TRadioButtonBase(Parent.Controls[i]);
        if (Sibling <> Self) and (Sibling.GroupIndex = GroupIndex) then
          TRadioButtonBase(Sibling).SetChecked(False);
      end;
end;

function TRadioButtonBase.GetChecked: Boolean;
begin
  result := FChecked;
end;

procedure TRadioButtonBase.SetChecked(Value: Boolean);
begin
  if FChecked <> Value then begin
    FChecked := Value;
    TabStop := Value;
    Invalidate;
    if Value then begin
      TurnSiblingsOff;
      Click;
    end;
  end;
end;

procedure TRadioButtonBase.SetGroupIndex(value: Integer);
begin
  if FGroupIndex <> value then begin
    FGroupIndex := value;
    if FChecked then TurnSiblingsOff;
  end;
end;

procedure TRadioButtonBase.WMSetFocus(var Message: TWMSetFocus);
var
  Keys: TKeyboardState;
begin
  GetKeyboardState(Keys);
  if KeyDn(Keys,VK_LEFT) or KeyDn(Keys,VK_RIGHT) or KeyDn(Keys,VK_UP) or
    KeyDn(Keys,VK_DOWN) then begin
    Toggle;
  end;
  inherited;
end;

constructor TCyclerBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FMax := 1;
  FMin := 0;
  FStep := 1;
  FValue := 0;
end;

procedure TCyclerBase.WMLButtonDblClk(var Message: TWMLButtonDblClk);
begin
  Perform(WM_LBUTTONDOWN, Message.Keys, Longint(Message.Pos));
end;

function TCyclerBase.ValidateNums: Boolean;
begin
  Result := False;
  if Min >= Max then Min := Max - 1;
  if FValue > Max then begin
    FValue := Max;
    Result := True;
  end;
  if FValue < Min then begin
    FValue := Min;
    Result := True;
  end;
end;

procedure TCyclerBase.Toggle;
var
  NewValue: Integer;
begin
  NewValue := FValue;
  Inc(NewValue, FStep);
  if NewValue < FMin then NewValue := FMax;
  if NewValue > FMax then NewValue := FMin;
  Value := NewValue;
end;

procedure TCyclerBase.SetMin(value: Integer);
begin
  if FMin <> value then begin
    FMin := value;
    if ValidateNums then
      Click;
  end;
end;

procedure TCyclerBase.SetMax(value: Integer);
begin
  if FMax <> value then begin
    FMax := value;
    if ValidateNums then
      Click;
  end;
end;

procedure TCyclerBase.SetValue(value : Integer);
begin
  if FValue <> value then begin
    FValue := value;
    ValidateNums;
    Invalidate;
    Click;
  end;
end;

procedure DrawLEDEdge(Shape: TLEDShape; cvs: TCanvas; r: TRect;
  HiColor, LoColor: TColor);
begin
  cvs.Pen.Color := LoColor;
  case Shape of
    shCircle:
      begin
        cvs.Arc(r.left, r.top, r.right, r.bottom,
          r.left, r.bottom, r.right, r.top);
        cvs.Pen.Color := HiColor;
        cvs.Arc(r.left, r.top, r.right, r.bottom,
          r.right, r.top, r.left, r.bottom);
      end;
    shSquare:
      begin
        cvs.MoveTo(r.right, r.top);
        cvs.LineTo(r.right, r.bottom);
        cvs.LineTo(r.left - 1, r.bottom);
        cvs.Pen.Color := HiColor;
        cvs.MoveTo(r.right, r.top);
        cvs.LineTo(r.left, r.top);
        cvs.LineTo(r.left, r.bottom + 1);
      end;
  end;
end;

procedure PaintLED(Shape: TLEDShape; Control: TRadioCheckBase; cvs: TCanvas;
  Caption: string; IgnoreEnabled: Boolean; LEDColor: TColor);
var
  r: TRect;
  HiColor, LoColor: TColor;
  CCaption: array[0..255] of Char;
const
  Size = 12;
  HalfSize = 6;
begin
  with Control do begin
    cvs.FillRect(ClientRect);
    r.left := Size + 6;
    r.right := r.left + (Width - r.left);
    r.top := 0;
    r.bottom := 0;
    StrPCopy(CCaption, Caption);
    DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK or DT_CALCRECT);
    OffsetRect(r, 0, (Height div 2) - ((r.bottom - r.top) div 2));
    if Focused then
      cvs.DrawFocusRect(Rect(r.left - 1, r.top, r.right + 1, r.bottom + 1));
    cvs.Brush.Style := bsClear;  {This resets Brush.Color!}
    if (not Enabled) and (not IgnoreEnabled) then
      cvs.Font.Color := ScaleColor(cvs.Font.Color, 50);
    DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK);
    cvs.Brush.Style := bsSolid;

    HiColor := ScaleColor(LEDColor, 50);
    LoColor := ScaleColor(LEDColor, -50);
    r.left := 1;
    r.top := (Height div 2) - HalfSize;
    r.right := r.left + Size + 1;
    r.bottom := r.top + size + 1;
    cvs.Pen.Style := psSolid;

    if Shape = shCircle then begin
      cvs.Pen.Width := 2;
      DrawLEDEdge(Shape, cvs, r, HiColor, LoColor);
      cvs.Pen.Width := 1;
      InflateRect(r, -1, -1);
    end
    else begin
      DrawLEDEdge(Shape, cvs, r, HiColor, LoColor);
      InflateRect(r, -1, -1);
      DrawLEDEdge(Shape, cvs, r, HiColor, LoColor);
    end;
    cvs.Brush.Color := LEDColor;
    cvs.Pen.Style := psClear;
    case Shape of
      shCircle:
        cvs.Ellipse(r.left, r.top, r.right, r.bottom);
      shSquare:
        begin
          OffsetRect(r, 1, 1);
          cvs.Rectangle(r.left, r.top, r.right, r.bottom);
        end;
    end;
  end;
end;

procedure HandleLEDPaint(Shape: TLEDShape; Control: TRadioCheckBase; Canvas: TCanvas;
  Caption: string; IgnoreEnabled: Boolean; LEDColor: TColor);
var
  DrawBitmap: TBitmap;
begin
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Width := Control.Width;
      DrawBitmap.Height := Control.Height;
      DrawBitmap.Canvas.Brush.Color := Canvas.Brush.Color;
      DrawBitmap.Canvas.Font := Canvas.Font;
      PaintLED(Shape, Control, DrawBitmap.Canvas, Caption, IgnoreEnabled, LEDColor);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do
      PaintLED(Shape, Control, Canvas, Caption, IgnoreEnabled, LEDColor);
  end;
end;

constructor TLEDCheckBox.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FIgnoreEnabled := False;
  FShape := shSquare;
  FLitColor := clRed;
  FUnlitColor := clMaroon;
end;

procedure TLEDCheckBox.Paint;
var
  clr: TColor;
begin
  case State of
    cbUnChecked:
      clr := UnLitColor;
    cbChecked:
      clr := LitColor;
    cbGrayed:
      clr := GetColorStep(ColorToRGB(UnLitColor), ColorToRGB(LitColor), 100, 50);
  end;
  Canvas.Font := Font;
  Canvas.Brush.Color := Color;
  HandleLEDPaint(Shape, Self, Canvas, Caption, IgnoreEnabled, clr);
end;

procedure TLEDCheckBox.SetIgnoreEnabled(Value: Boolean);
begin
  if FIgnoreEnabled <> Value then begin
    FIgnoreEnabled := Value;
    if not Enabled then
      Invalidate;
  end;
end;

procedure TLEDCheckBox.SetLitColor(Value: TColor);
begin
  if FLitColor <> Value then begin
    FLitColor := Value;
    if Checked then
      Invalidate;
  end;
end;

procedure TLEDCheckBox.SetShape(Value: TLEDShape);
begin
  if FShape <> Value then begin
    FShape := Value;
    Invalidate;
  end;
end;

procedure TLEDCheckBox.SetUnlitColor(Value: TColor);
begin
  if FUnlitColor <> Value then begin
    FUnlitColor := Value;
    if not Checked then
      Invalidate;
  end;
end;

constructor TLEDRadioButton.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FIgnoreEnabled := False;
  FShape := shCircle;
  FLitColor := clRed;
  FUnlitColor := clMaroon;
end;

procedure TLEDRadioButton.Paint;
var
  clr: TColor;
begin
  if Checked then
    clr := LitColor
  else
    clr := UnlitColor;
  Canvas.Font := Font;
  Canvas.Brush.Color := Color;
  HandleLEDPaint(Shape, Self, Canvas, Caption, IgnoreEnabled, clr);
end;

procedure TLEDRadioButton.SetIgnoreEnabled(Value: Boolean);
begin
  if FIgnoreEnabled <> Value then begin
    FIgnoreEnabled := Value;
    if not Enabled then
      Invalidate;
  end;
end;

procedure TLEDRadioButton.SetLitColor(Value: TColor);
begin
  if FLitColor <> Value then begin
    FLitColor := Value;
    if Checked then
      Invalidate;
  end;
end;

procedure TLEDRadioButton.SetShape(Value: TLEDShape);
begin
  if FShape <> Value then begin
    FShape := Value;
    Invalidate;
  end;
end;

procedure TLEDRadioButton.SetUnlitColor(Value: TColor);
begin
  if FUnlitColor <> Value then begin
    FUnlitColor := Value;
    if not Checked then
      Invalidate;
  end;
end;

constructor TBWCCCheckBox.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FCheckColor := clWindowText;
  { Color := clBtnFace; }
end;

procedure TBWCCCheckBox.HandlePaint(cvs: TCanvas);
var
  r: TRect;
  CCaption: array[0..255] of Char;
const
  Size = 12;
  HalfSize = 6;
begin
  {Draw the text}
  cvs.Font := Font;
  cvs.Brush.Color := Color;
  cvs.FillRect(ClientRect);
  r.left := Size + 6;
  r.right := r.left + (Width - r.left);
  r.top := 0;
  r.bottom := 0;
  StrPCopy(CCaption, Caption);
  DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK or DT_CALCRECT);
  OffsetRect(r, 0, (Height div 2) - ((r.bottom - r.top) div 2));
  if Focused then
    cvs.DrawFocusRect(Rect(r.left - 1, r.top, r.right + 1, r.bottom + 1));
  cvs.Brush.Style := bsClear;  {This resets Brush.Color!}
  if not Enabled then
    cvs.Font.Color := ScaleColor(cvs.Font.Color, 50);
  DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK);

  r.left := 1;
  r.top := (Height div 2) - HalfSize;
  r.right := r.left + Size + 1;
  r.bottom := r.top + size + 1;
  cvs.Pen.Style := psSolid;

  {Draw the check}
  if State <> cbUnChecked then begin
    if State = cbChecked then
      cvs.Pen.Color := FCheckColor
    else
      cvs.Pen.Color := clBtnShadow;
    {Left side of check}
    cvs.MoveTo(r.left + 2, r.bottom - 6);
    cvs.LineTo(r.left + 2, r.bottom - 1);
    cvs.MoveTo(r.left + 3, r.bottom - 7);
    cvs.LineTo(r.left + 3, r.bottom - 2);
    {slant of check}
    cvs.LineTo(r.right - 1, r.top + 2);
    cvs.MoveTo(r.right - 3, r.top + 3);
    cvs.LineTo(r.left + 1, r.bottom - 1);
  end;

  {Draw the box}
  if IsDown then begin
    cvs.Pen.Color := clBlack;
    cvs.Pen.Width := 2;
    OffsetRect(r, 1, 1);
    cvs.Rectangle(r.left, r.top, r.right, r.bottom);
    cvs.Pen.Width := 1;
  end
  else begin
    cvs.Pen.Color := clBtnShadow;
    cvs.MoveTo(r.left + 1, r.bottom);
    cvs.LineTo(r.right, r.bottom);
    cvs.LineTo(r.right, r.top);
    cvs.Pen.Color := clBtnHighlight;
    cvs.MoveTo(r.right - 1, r.top);
    cvs.LineTo(r.left, r.top);
    cvs.LineTo(r.left, r.bottom);
  end;
end;

procedure TBWCCCheckBox.Paint;
var
  DrawBitmap: TBitmap;
begin
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Width := Width;
      DrawBitmap.Height := Height;
      HandlePaint(DrawBitmap.Canvas);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do
      HandlePaint(Canvas);
  end;
end;


procedure TBWCCCheckBox.SetCheckColor(Value: TColor);
begin
  if FCheckColor <> Value then begin
    FCheckColor := Value;
    if Checked then
      Invalidate;
  end;
end;

constructor TBWCCRadioButton.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FCheckColor := clWindowText;
  { Color := clBtnFace; }
end;

procedure TBWCCRadioButton.HandlePaint(cvs: TCanvas);
var
  r: TRect;
  pt: TPoint;
  HiColor, LoColor: TColor;
  CCaption: array[0..255] of Char;
const
  Size = 12;
  HalfSize = 6;
  CheckRadius = 2;
begin
  {Draw the text}
  cvs.Font := Font;
  cvs.Brush.Color := Color;
  cvs.FillRect(ClientRect);
  r.left := Size + 6;
  r.right := r.left + (Width - r.left);
  r.top := 0;
  r.bottom := 0;
  StrPCopy(CCaption, Caption);
  DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK or DT_CALCRECT);
  OffsetRect(r, 0, (Height div 2) - ((r.bottom - r.top) div 2));
  if Focused then
    cvs.DrawFocusRect(Rect(r.left - 1, r.top, r.right + 1, r.bottom + 1));
  cvs.Brush.Style := bsClear;  {This resets Brush.Color!}
  if not Enabled then
    cvs.Font.Color := ScaleColor(cvs.Font.Color, 50);
  DrawText(cvs.Handle, CCaption, -1, r, DT_WORDBREAK);

  {Draw the box}
  cvs.Pen.Style := psSolid;
  if IsDown then begin
    HiColor := clBlack;
    LoColor := clBlack;
  end
  else if Checked then begin
    HiColor := clBtnShadow;
    LoColor := clBtnHighlight;
  end
  else begin
    HiColor := clBtnHighlight;
    LoColor := clBtnShadow;
  end;

  r.left := 1;
  r.top := (Height div 2) - HalfSize;
  r.right := r.left + Size;
  r.bottom := r.top + Size;
  pt.x := r.left + HalfSize;
  pt.y := r.top + HalfSize;

  cvs.Pen.Color := HiColor;
  cvs.MoveTo(pt.x, r.top);
  cvs.LineTo(r.left, pt.y);
  cvs.LineTo(pt.x, r.bottom);
  cvs.Pen.Color := LoColor;
  cvs.LineTo(r.right, pt.y);
  cvs.LineTo(pt.x, r.top);

  {Draw the check}
  if Checked then begin
    {This is tedious but a filled polygon sure seems like overkill!}
    cvs.Pen.Color := FCheckColor;
    cvs.MoveTo(pt.x, r.top + 4);
    cvs.LineTo(pt.x, r.bottom - 3);
    cvs.MoveTo(pt.x - 1, r.top + 5);
    cvs.LineTo(pt.x - 1, r.bottom - 4);
    cvs.MoveTo(pt.x + 1, r.top + 5);
    cvs.LineTo(pt.x + 1, r.bottom - 4);
    cvs.MoveTo(pt.x - 2, r.top + 6);
    cvs.LineTo(pt.x + 3, r.top + 6);
  end;

end;

procedure TBWCCRadioButton.Paint;
var
  DrawBitmap: TBitmap;
begin
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Width := Width;
      DrawBitmap.Height := Height;
      HandlePaint(DrawBitmap.Canvas);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do
      HandlePaint(Canvas);
  end;
end;

procedure TBWCCRadioButton.SetCheckColor(Value: TColor);
begin
  if FCheckColor <> Value then begin
    FCheckColor := Value;
    if Checked then
      Invalidate;
  end;
end;


end.
