 unit AnaClock;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, ExtCtrls, Menus;

type
  TAnalogClockShape = (csCircle, csSquare);
  TAnalogClock = class(TCustomControl)
  private
    cx, cy: Integer;
    FRadius: Integer;
    FSeconds: Integer;
    FTimer: TTimer;
    FShape: TAnalogClockShape;
    FFaceColor: TColor;
    FBackColor: TColor;
    FSecHandColor: TColor;
    FHandsColor: TColor;
    FTickColor: TColor;
    FOutlineColor: TColor;
    FShowSeconds: Boolean;
    FInterval: Word;
    FOnTimer: TNotifyEvent;
    procedure SetShape(Value:TAnalogClockShape);
    procedure SetFaceColor(Value: TColor);
    procedure SetBackColor(Value: TColor);
    procedure SetOutlineColor(Value: TColor);
    procedure SetSecHandColor(Value: TColor);
    procedure SetHandsColor(Value: TColor);
    procedure SetTickColor(Value: TColor);
    procedure SetInterval(Value: Word);
    procedure SetShowSeconds(Value: Boolean);
    procedure TimerExpired(Sender: TObject);
    procedure DrawClock(cvs: TCanvas);
    procedure DrawHands(cvs: TCanvas; Hour, Min: Word);
    procedure DrawSecHand(Sec: Word);
    procedure CMEnabledChanged(var Message: TMessage); message CM_ENABLEDCHANGED;
    procedure WMEraseBkgnd(var Message: TWmEraseBkgnd); message WM_ERASEBKGND;
    procedure WMPaint(var Message: TWMPaint); message WM_PAINT;
    procedure DoPaint(cvs: TCanvas; Hour, Min: Word);
    procedure PaintSecHand(Sec: Word; handwid: Integer);
  protected
    procedure Paint;override;
  public
    constructor Create(AOwner:TComponent);override;
    destructor Destroy;override;
  published
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property OnTimer: TNotifyEvent read FOnTimer write FOnTimer;
    property Align;
    property BackColor: TColor read FBackColor write SetBackColor default clBtnFace;
    property Enabled;
    property FaceColor: TColor read FFaceColor write SetFaceColor default clWindow;
    property HandsColor: TColor read FHandsColor write SetHandsColor default clActiveCaption;
    property Interval: Word read FInterval write SetInterval default 100;
    property OutlineColor: TColor read FOutlineColor write SetOutlineColor default clWindowFrame;
    property ParentShowHint;
    property PopupMenu;
    property SecHandColor: TColor read FSecHandColor write SetSecHandColor default clWindowFrame;
    property Shape: TAnalogClockShape read FShape write SetShape default csCircle;
    property ShowHint;
    property ShowSeconds: Boolean read FShowSeconds write SetShowSeconds default True;
    property TickColor: TColor read FTickColor write SetTickColor default clWindowFrame;
    property Visible;
  end;

implementation
{$R Dtools32.dcr}

const
  degree : real = (2.0 * PI /60);

constructor TAnalogClock.Create(AOwner:TComponent);
begin
  inherited Create(AOwner);
  FBackColor := clBtnFace;
  FFaceColor := clWindow;
  FHandsColor := clActiveCaption;
  FOutlineColor := clWindowFrame;
  FSecHandColor := clWindowFrame;
  FShape := csCircle;
  FShowSeconds := True;
  FTickColor := clWindowFrame;

  Width := 60;
  Height := 60;
  ControlStyle := ControlStyle + [csOpaque];
  FTimer := TTimer.Create(Self);
  FTimer.Enabled := False;
  FTimer.OnTimer := TimerExpired;
  FTimer.Interval := 100;
  FInterval := 100;
  FTimer.Enabled  := True;
  FSeconds := -1;
end;

destructor TAnalogClock.Destroy;
begin
  FTimer.Free;
  inherited Destroy;
end;

procedure TAnalogClock.CMEnabledChanged(var Message: TMessage);
begin
  FTimer.Enabled := Enabled;
end;

procedure TAnalogClock.WMEraseBkgnd(var Message: TWmEraseBkgnd);
begin
  Message.Result := -1;
end;

procedure TAnalogClock.WMPaint(var Message: TWMPaint);
begin
  if Message.DC = 0 then
    InvalidateRect(Handle, nil, False);
  inherited;
end;

procedure TAnalogClock.Paint;
var
  Hour, Min, Sec, MSec: Word;
  DrawBitmap: TBitmap;
begin
  DecodeTime(Now, Hour, Min, Sec, MSec);
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Height := Height;
      DrawBitmap.Width := Width;
      DoPaint(DrawBitmap.Canvas, Hour, Min);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do DoPaint(Canvas, Hour, Min);
  end;
  FSeconds := -1;
  DrawSecHand(Sec);
end;

procedure TAnalogClock.DoPaint(cvs: TCanvas; Hour, Min: Word);
begin
  DrawClock(cvs);
  DrawHands(cvs, Hour, Min);
end;

procedure TAnalogClock.DrawClock(cvs: TCanvas);
var
  x, y, w, h, s, i, wid: Integer;
  x1, y1, handwid: Integer;
begin
  with cvs do begin
    w := width;
    h := height;
    if w < h then
      s := w
    else
      s := h;
    x := (w-s) div 2;
    y := (h-s) div 2;
    w := s;
    h := s;
    Brush.Color := FBackColor;
    FillRect(ClientRect);
    Brush.Color := FFaceColor;
    Pen.Color := FOutlineColor;

    case FShape of
      csSquare: Rectangle(X,Y,X+W,Y+H);
      csCircle: Ellipse(X,Y,X+W,Y+H);
    end;

    wid := w div 2;
    cx := x + wid;
    cy := y + wid;
    handwid := Round((w div 2) * 0.90);

    Pen.Color := FTickColor;
    Brush.Color := FTickColor;
    for i := 0 to 59 do begin
      x1 := cx + Round(cos(i * degree) * handwid);
      y1 := cy + Round(sin(i * degree) * handwid);
      if i = 0 then FRadius := x1 - cx;
      case i of
        0,15,30,45:
          Ellipse(x1 - 2, y1 + 2, x1 + 2, y1 - 2);

        5,10,20,25,35,40,50,55:
          Ellipse(x1 - 1, y1 + 1, x1 + 2, y1 - 2);
      end;
    end;
  end;
end;

procedure TAnalogClock.DrawHands(cvs: TCanvas; Hour, Min: Word);
var
  p1, p2, p3, p4, p5, p6, p7, p8, p9, p10, h1, h2, h3, h4: Integer;
  MinFind, MinFix:integer;
  HourFind, HourFix, next:integer;
  handwid:integer;
begin
  with cvs do
  begin
    pen.Color := clBlack;
    brush.Color := FHandsColor;
    Pen.Mode := pmCopy;
    handwid := Round(0.90 * FRadius);
    MinFind := Min div 15;
    MinFix := Min mod 15;
    case MinFind of
      0:
        begin
          h1 := MinFix + 45;
          h2 := MinFix;
          h3 := MinFix + 15;
          h4 := MinFix + 30;
        end;
      1:
        begin
          h1 := MinFix;
          h2 := MinFix + 15;
          h3 := MinFix + 30;
          h4 := MinFix + 45;
        end;
      2:
        begin
          h1 := MinFix + 15;
          h2 := MinFix + 30;
          h3 := MinFix + 45;
          h4 := MinFix;
        end;
      3:
        begin
          h1 := MinFix + 30;
          h2 := MinFix + 45;
          h3 := MinFix;
          h4 := MinFix + 15;
        end;
    end;

    p1 := cx + Round(cos(h1 * degree) * handwid);
    p2 := cy + Round(sin(h1 * degree) * handwid);
    p3 := cx + Round(cos(h2 * degree) * (0.0625 * handwid));
    p4 := cy + Round(sin(h2 * degree) * (0.0625 * handwid));
    p5 := cx + Round(cos(h3 * degree) * (0.0625 * handwid));
    p6 := cy + Round(sin(h3 * degree) * (0.0625 * handwid));
    p7 := cx + Round(cos(h4 * degree) * (0.0625 * handwid));
    p8 := cy + Round(sin(h4 * degree) * (0.0625 * handwid));
    p9 := p1;
    p10 := p2;

    Polygon([Point(p1,p2),Point(p3,p4),Point(p5,p6),Point(p7,p8),Point(p9,p10)]);

    handwid := Round(0.60 * FRadius);

    if Hour > 12 then
      next := Hour - 12
    else
      next := Hour;
    HourFind := Next div 3;
    HourFix := Next mod 3 * 5;
    case HourFind of
      0,4:
        begin
          h1 := HourFix + 45 + Min div 12;
          h2 := HourFix + Min div 12;
          h3 := HourFix + 15 + Min div 12;
          h4 := HourFix + 30 + Min div 12;
        end;
      1:
        begin
          h1 := HourFix + Min div 12;
          h2 := HourFix + 15 + Min div 12;
          h3 := HourFix + 30 + Min div 12;
          h4 := HourFix + 45 + Min div 12;
        end;
      2:
        begin
          h1 := HourFix + 15 + Min div 12;
          h2 := HourFix + 30 + Min div 12;
          h3 := HourFix + 45 + Min div 12;
          h4 := HourFix + Min div 12;
        end;
      3:
        begin
          h1 := HourFix + 30 + Min div 12;
          h2 := HourFix + 45 + Min div 12;
          h3 := HourFix + Min div 12;
          h4 := HourFix + 15 + Min div 12;
        end;
    end;

    p1 := cx + Round(cos(h1 * degree) * handwid);
    p2 := cy + Round(sin(h1 * degree) * handwid);
    p3 := cx + Round(cos(h2 * degree) * (0.0625 * handwid));
    p4 := cy + Round(sin(h2 * degree) * (0.0625 * handwid));
    p5 := cx + Round(cos(h3 * degree) * (0.0625 * handwid));
    p6 := cy + Round(sin(h3 * degree) * (0.0625 * handwid));
    p7 := cx + Round(cos(h4 * degree) * (0.0625 * handwid));
    p8 := cy + Round(sin(h4 * degree) * (0.0625 * handwid));
    p9 := p1;
    p10 := p2;

    Polygon([Point(p1,p2),Point(p3,p4),Point(p5,p6),Point(p7,p8),Point(p9,p10)]);
  end;
end;

procedure TAnalogClock.PaintSecHand(Sec: Word; handwid: Integer);
var
  x, y, FixSec: Integer;
begin
  if Sec > 15 then
    FixSec := Sec - 15
  else
    FixSec := 45 + Sec;
  x := cx + Round((cos(FixSec * degree)) * handwid);
  y := cy + Round((sin(FixSec * degree)) * handwid);
  Canvas.MoveTo(cx,cy);
  Canvas.LineTo(x, y);
end;

procedure TAnalogClock.DrawSecHand(Sec: Word);
var
  handwid: integer;
begin
  if FShowSeconds = True then begin
    if Sec = 0 then
      Sec := 0;
    handwid := Round(0.90 * FRadius);
    Canvas.Pen.Mode := pmXor;
    Canvas.Pen.Color := ColorToRGB(FFaceColor) Xor ColorToRGB(FSecHandColor);
    if FSeconds <> -1 then
      PaintSecHand(FSeconds, handwid);
    FSeconds := Sec;
    PaintSecHand(FSeconds, handwid);
  end;
end;

procedure TAnalogClock.TimerExpired(Sender: TObject);
var
  Hour, Min, Sec, MSec: Word;
begin
  DecodeTime(Now, Hour, Min, Sec, MSec);
  if Sec <> FSeconds then
    if Sec = 0 then
      Invalidate
    else
      DrawSecHand(Sec);
  if Assigned(FOnTimer) then
    FOnTimer(Self);
end;

procedure TAnalogClock.SetShape(Value:TAnalogClockShape);
begin
   if FShape <> Value then begin
      FShape := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetInterval(Value: Word);
begin
  if FInterval <> Value then begin
    FInterval := Value;
    FTimer.Interval := Value;
  end;
end;

procedure TAnalogClock.SetFaceColor(Value:TColor);
begin
   if FFaceColor <> Value then begin
      FFaceColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetBackColor(Value:TColor);
begin
   if FBackColor <> Value then begin
      FBackColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetOutlineColor(Value:TColor);
begin
   if FOutlineColor <> Value then begin
      FOutlineColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetSecHandColor(Value:TColor);
begin
   if FSecHandColor <> Value then begin
      FSecHandColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetHandsColor(Value:TColor);
begin
   if FHandsColor <> Value then begin
      FHandsColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetTickColor(Value:TColor);
begin
   if FTickColor <> Value then begin
      FTickColor := Value;
      Invalidate;
   end;
end;

procedure TAnalogClock.SetShowSeconds(Value:Boolean);
begin
   if FShowSeconds <> Value then begin
      FShowSeconds := Value;
      Invalidate;
   end;
end;

end.
