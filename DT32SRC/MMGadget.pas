unit MMGadget;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Menus, DTUtil;

type
  TRangeControl = class(TCustomControl)
  private
    FOnChange: TNotifyEvent;
    FControl: TControl;
    FMax: Integer;
    FMin: Integer;
    FPosition: Integer;
    procedure SetControl(value: TControl);
    procedure SetMax(value: Integer);
    procedure SetMin(value: Integer);
    procedure SetPosition(value: Integer);
    procedure DoOnChange;
    procedure UpdateControl;
    procedure ValidateNums(OldPosition: Integer);
  protected
    procedure AdjustPositionFromPoint(pt: TPoint); virtual; abstract;
    procedure DoMouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer); virtual;
    procedure DoMouseMove(Sender: TObject; Shift: TShiftState;
      X, Y: Integer); virtual;
    procedure DoPaint(cvs: TCanvas); virtual; abstract;
    procedure Paint; override;
    function PointInRanger(pt: TPoint): Boolean; virtual; abstract;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property Align;
    property Color default clBtnFace;
    property Control: TControl read FControl write SetControl;
    property Enabled;
    property Max: Integer read FMax write SetMax default 10;
    property Min: Integer read FMin write SetMin default 0;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property Position: Integer read FPosition write SetPosition default 5;
    property Visible;
    property OnChange: TNotifyEvent read FOnChange write FOnChange;
  end;

{$IFDEF SLIDER}
  TSlideBar = class(TRangeControl)
  protected
    function PointInRanger(pt: TPoint): Boolean; override;
    procedure AdjustPositionFromPoint(pt: TPoint); override;
    procedure DoPaint(cvs: TCanvas); override;
  public
    constructor Create(AOwner: TComponent); override;
  end;
{$ENDIF}

  TRotaryKnob = class(TRangeControl)
  private
    FIndicatorColor: TColor;
    FSpin: Smallint;
    FSpinFactor: Smallint;
    procedure SetIndicatorColor(value: TColor);
    procedure AdjustSpin;
    procedure CalcBasicCoords(var x, y, x2, y2, cx, cy, r: Integer);
  protected
    procedure AdjustPositionFromPoint(pt: TPoint); override;
    procedure DoPaint(cvs: TCanvas); override;
    function PointInRanger(pt: TPoint): Boolean; override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property IndicatorColor: TColor read FIndicatorColor
      write SetIndicatorColor default clRed;
  end;

implementation

const
  Radians = (2.0 * PI) / 360.0;

{$IFDEF SLIDER}
constructor TSlideBar.Create(AOwner: TComponent);
begin
  Width := 60;
  Height := 20;
  inherited Create(AOwner);
end;

procedure TSlideBar.DoPaint(cvs: TCanvas);
begin
end;

procedure TSlideBar.AdjustPositionFromPoint(pt: TPoint);
begin
end;

function TSlideBar.PointInRanger(pt: TPoint): Boolean;
begin
  Result := True;
end;
{$ENDIF}

constructor TRotaryKnob.Create(AOwner: TComponent);
begin
  FIndicatorColor := clRed;
  FSpin := 0;
  FSpinFactor := 2;
  Width := 30;
  Height := 30;
  inherited Create(AOwner);
end;

procedure TRotaryKnob.AdjustPositionFromPoint(pt: TPoint);
var
  mpt, cpt: TPoint;
  angle, cx, cy, x, y, x2, y2, r, NewPosition: Integer;
  max: Longint;
begin
  CalcBasicCoords(x, y, x2, y2, cx, cy, r);
  mpt := ClientToScreen(pt);
  cpt := ClientToScreen(Point(cx, cy));
  x := (mpt.X - cpt.X);
  y := (mpt.Y - cpt.Y);
  if x <> 0 then
    angle := Abs(Round(57.3 * ArcTan(y / x)))
  else
    angle := 90;

  if x > 0 then begin
    if y > 0 then
      angle := 270 + angle
    else { y <= 0 }
      angle := 270 - angle;
  end
  else if x < 0 then begin
    if y < 0 then
      angle := 90 + angle
    else { y >= 0 }
      angle := 90 - angle;
  end
  else begin { x = 0 }
    if y < 0 then
      angle := 180
    else
      angle := 0;
  end;

  max := FMax - FMin;
  NewPosition := ((max * (angle - 35)) div 290) + FMin;

  if NewPosition < FMin then
    Position := FMin
  else if NewPosition > FMax then
    Position := FMax
  else
    Position := NewPosition;
end;

function TRotaryKnob.PointInRanger(pt: TPoint): Boolean;
var
  cx, cy, x, y, x2, y2, r, Radius: Integer;
begin
  CalcBasicCoords(x, y, x2, y2, cx, cy, r);

  Radius := Round(Sqrt(Sqr(pt.X - cx) + Sqr(pt.Y - cy)));

  if r >= Radius then
    Result := True
  else
    Result := False;
end;

procedure TRotaryKnob.SetIndicatorColor(value: TColor);
begin
  if FIndicatorColor <> value then begin
    FIndicatorColor := value;
    Invalidate;
  end;
end;

procedure TRotaryKnob.CalcBasicCoords(var x, y, x2, y2, cx, cy, r: Integer);
var
  w, h, n: Integer;
begin
  w := Width - 3;
  h := Height - 3;
  if w < h then
    n := w
  else
    n := h;

  x := (w - n) div 2;
  y := (h - n) div 2;
  r := (n div 2);
  cx := x + r;
  cy := y + r;
  x2 := x + n;
  y2 := y + n;
end;

procedure TRotaryKnob.AdjustSpin;
begin
  FSpin := FSpin + FSpinFactor;
  if FSpin > 9 then begin
    FSpin := 6;
    FSpinFactor := -2;
  end
  else if FSpin < 0 then begin
    FSpin := 2;
    FSpinFactor := 2;
  end;
end;

procedure TRotaryKnob.DoPaint(cvs: TCanvas);
var
  cx, cy, x, y, x2, y2, r, n: Integer;
  x45, y45: Integer;
  angle: Single;
begin
  CalcBasicCoords(x, y, x2, y2, cx, cy, r);
  with cvs do
  begin
    Brush.Color := Color;
    Pen.Style := psClear;
    FillRect(ClientRect);
    Brush.Color := ScaleColor(clBtnShadow, -25);
    Ellipse(x + 3, y + 3, x2 + 3, y2 + 3);

    { Draw knob surface }
    Brush.Color := clBtnFace;
    Ellipse(x, y, x2, y2);

    { Draw knob reflection }
    x45 := Abs(Round(cos((45 - FSpin) * Radians) * r));
    y45 := Abs(Round(sin((45 - FSpin) * Radians) * r));
    Brush.Color := clBtnShadow;
    Pie(x, y, x2, y2, cx + x45, cy - y45, cx, y);
    Pie(x, y, x2, y2, cx - x45, cy + y45, cx, y2);

    Brush.Color := clBtnHighlight;
    Pie(x, y, x2, y2, cx - x45, cy - y45, x, cy);
    Pie(x, y, x2, y2, cx + x45, cy + y45, x2, cy);

    { Draw outside edge }
    Pen.Style := psSolid;
    Brush.Style := bsClear;
    Pen.Color := ScaleColor(clBtnShadow, -50);
    Ellipse(x, y, x2, y2);

    if FPosition = 0 then
      FPosition := 0;
    if FPosition = 100 then
      FPosition := 100;
    angle := (290.0 * (FPosition - FMin)) / (FMax - FMin) + 35.0;
    if angle > 270 then
      angle := angle - 270
    else
      angle := angle + 90;

    x := cx + Round(cos(angle * Radians) * r * 0.70);
    y := cy + Round(sin(angle * Radians) * r * 0.70);

    n := r div 6;
    if n < 1 then n := 1;
    Pen.Color := FIndicatorColor;
    Brush.Color := FIndicatorColor;
    Ellipse(x - n, y - n, x + n, y + n);
  end;
  AdjustSpin;
end;

constructor TRangeControl.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := [csCaptureMouse, csOpaque];
  FControl := nil;
  FMax := 10;
  FMin := 0;
  FPosition := 5;
  Color := clBtnFace;
  OnMouseDown := DoMouseDown;
  OnMouseMove := DoMouseMove;
end;

procedure TRangeControl.DoMouseDown(Sender: TObject; Button: TMouseButton;
  Shift:TShiftState; X, Y: Integer);
var
  pt: TPoint;
begin
  if Button = mbLeft then begin
    pt := Point(X, Y);
    if PointInRanger(pt) then
      AdjustPositionFromPoint(pt);
  end;
end;

procedure TRangeControl.DoMouseMove(Sender: TObject; Shift: TShiftState;
  X, Y: Integer);
begin
  if MouseCapture then
    AdjustPositionFromPoint(Point(X, Y));
end;

procedure TRangeControl.DoOnChange;
begin
    if Assigned(FOnChange) then FOnChange(Self);
end;

procedure TRangeControl.Paint;
var
  DrawBitmap: TBitmap;
begin
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Width := Width;
      DrawBitmap.Height := Height;
      DoPaint(DrawBitmap.Canvas);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do DoPaint(Canvas);
  end;
end;

procedure TRangeControl.UpdateControl;
var
  Buffer: array[0..7] of Char;
begin
  if Assigned(FControl) then
    Control.SetTextBuf(StrPCopy(Buffer, IntToStr(FPosition)));
end;

procedure TRangeControl.ValidateNums(OldPosition: Integer);
begin
  if FMin >= FMax then FMin := FMax - 1;
  if FPosition > FMax then FPosition := FMax;
  if FPosition < FMin then FPosition := FMin;
  if OldPosition <> FPosition then begin
    DoOnChange;
    UpdateControl;
  end;
  Repaint;
end;

procedure TRangeControl.SetControl(value: TControl);
begin
  if FControl <> value then begin
    FControl := value;
    UpdateControl;
  end;
end;

procedure TRangeControl.SetMin(value: Integer);
begin
  if FMin <> value then begin
    FMin := value;
    ValidateNums(FPosition);
  end;
end;

procedure TRangeControl.SetMax(value: Integer);
begin
  if FMax <> value then begin
    FMax := value;
    ValidateNums(FPosition);
  end;
end;

procedure TRangeControl.SetPosition(value : Integer);
var
  OldPosition: Integer;
begin
  if FPosition <> value then begin
    OldPosition := FPosition;
    FPosition := value;
    ValidateNums(OldPosition);
  end;
end;

{procedure TRangeControl.SetOnChange(value: TNotifyEvent);
begin
  FOnChange := OnChange;
end;}

end.
