unit Feedback;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, DTUtil;

type
  TMeterBase = class(TGraphicControl)
  private
    FBackColor: TColor;
    FBorderStyle: TBorderStyle;
    FCompleted: Longint;
    FForeColor: TColor;
    FPercent: Integer;
    FShowPercent: Boolean;
    FTotal: Longint;
    procedure CalcPercent;
    procedure DoSetCompleted(value: Longint);
    procedure SetBackColor(value: TColor);
    procedure SetBorderStyle(value: TBorderStyle);
    procedure SetCompleted(value: Longint);
    procedure SetForeColor(value: TColor);
    procedure SetPercent(value: Integer);
    procedure SetShowPercent(value: Boolean);
    procedure SetTotal(value: Longint);
  protected
    constructor Create(AOwner: TComponent); override;
    procedure CMTextChanged(var Message: TMessage); message CM_TEXTCHANGED;
  published
    property BackColor: TColor read FBackColor write SetBackColor default clWhite;
    property BorderStyle: TBorderStyle read FBorderStyle write SetBorderStyle
      default bsNone;
    property Caption;
    property Completed: Longint read FCompleted write SetCompleted default 50;
    property Font;
    property ForeColor: TColor read FForeColor write SetForeColor default clBlue;
    property ParentFont;
    property ParentShowHint;
    property Percent: Integer read FPercent write SetPercent;
    property ShowHint;
    property ShowPercent: Boolean read FShowPercent write SetShowPercent default True;
    property Total: Longint read FTotal write SetTotal default 100;
    property Visible;
  end;

  { TNeatoMeter }
  TMeterDirection = (mdLeftToRight, mdRightToLeft, mdTopToBottom, mdBottomToTop);
  TMeterStyle = (msStandard); {, msSegmented);}
  TBevelDepth = 0..10;
  TBevelType = (btNone, btInset, btRaised);
  TBitmapDrawStyle = (dsStretch, dsTile, dsTileInvert);

  TNeatoMeter = class(TMeterBase)
  private
    FBevelDepth: TBevelDepth;
    FBevelType: TBevelType;
    FBitmap: TBitmap;
    FBitmapDrawStyle: TBitmapDrawStyle;
    FDirection: TMeterDirection;
    FStyle: TMeterStyle;
    FUseFontColor: Boolean;
    procedure SetBevelDepth(value: TBevelDepth);
    procedure SetBevelType(value: TBevelType);
    procedure SetBitmap(value: TBitmap);
    procedure SetBitmapDrawStyle(value: TBitmapDrawStyle);
    procedure SetDirection(value: TMeterDirection);
    procedure SetStyle(value: TMeterStyle);
    procedure SetUseFontColor(value: Boolean);
  protected
    procedure BitmapChange(Sender: TObject);
    procedure DrawBevel(cvs: TCanvas; var r: TRect; BevelType: TBevelType);
    procedure DrawBorder(cvs: TCanvas; var r: TRect);
    procedure DrawMeter(cvs: TCanvas; var r: TRect);
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property BevelDepth: TBevelDepth read FBevelDepth write SetBevelDepth default 1;
    property BevelType: TBevelType read FBevelType write SetBevelType default btInset;
    property Bitmap: TBitmap read FBitmap write SetBitmap;
    property BitmapDrawStyle: TBitmapDrawStyle read FBitmapDrawStyle
      write SetBitmapDrawStyle default dsStretch;
    property Direction: TMeterDirection read FDirection write SetDirection
      default mdLeftToRight;
    property Style: TMeterStyle read FStyle write SetStyle default msStandard;
    property UseFontColor: Boolean read FUseFontColor write SetUseFontColor
      default False;
  end;

  TPieDirection = (pdClockwise, pdCounterClockwise);
  TPieShape = (psCircle, psEllipse);
  TPieMeter = class(TMeterBase)
  private
    FDirection: TPieDirection;
    FShape: TPieShape;
    procedure SetDirection(value: TPieDirection);
    procedure SetShape(value: TPieShape);
    procedure DrawMeter(cvs: TCanvas);
  protected
    procedure Paint; override;
  published
    constructor Create(AOwner: TComponent); override;
    property BackColor default clBtnFace;
    property Direction: TPieDirection read FDirection write SetDirection
      default pdClockwise;
    property ForeColor default clMaroon;
    property Shape: TPieShape read FShape write SetShape default psCircle;
  end;

implementation

const Radians = (2.0 * PI) / 100.0;

constructor TPieMeter.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := (ControlStyle - [csSetCaption]) + [csOpaque];
  FDirection := pdClockwise;
  BackColor := clBtnFace;
  ForeColor := clMaroon;
  Width := 60;
  Height := 60;
end;

procedure TPieMeter.DrawMeter(cvs: TCanvas);
var
  AdjPercent, cx, cy, x, y, px, py, w, h, w2, h2, n: Integer;
  s: string;
  r: TRect;
begin
  cvs.Brush.Color := BackColor;
  cvs.FillRect(ClientRect);
  if Percent > 0 then begin
    cvs.Brush.Color := ForeColor;
    w := Width;
    h := Height;
    case FShape of
      psCircle:
        begin
          if w < h then
             n := w
          else
             n := h;
          x := (w - n) div 2;
          y := (h - n) div 2;
          w := n;
          h := n;
        end;
      psEllipse:
        begin
          x := 0;
          y := 0;
        end;
    end;
    w2 := (w div 2);
    h2 := (h div 2);
    cx := x + w2;
    cy := y + h2;
    w := w2 * 2;
    h := h2 * 2;

    if BorderStyle = bsNone then
      cvs.Pen.Style := psClear
    else
      cvs.Pen.Color := clWindowFrame;

    if Percent = 100 then cvs.Ellipse(x, y, x + w, y + h)
    else begin
      if Percent > 25 then
        AdjPercent := Percent - 25
      else
        AdjPercent := Percent + 75;

      py := cy + Round(sin(AdjPercent * Radians) * (h2));
      if FDirection = pdCounterClockwise then begin
        px := cx - Round(cos(AdjPercent * Radians) * (w2));
        cvs.Pie(x, y, x + w, y + h, cx - 1, y - 1, px - 1, py - 1);
      end
      else begin
        px := cx + Round(cos(AdjPercent * Radians) * (w2));
        cvs.Pie(x, y, x + w, y + h, px - 1, py - 1, cx - 1, y - 1);
      end;
    end;
  end;
  if Length(Caption) > 0 then
    s := Caption
  else if ShowPercent then
    s := IntToStr(Percent) + '%'
  else
    s := '';
  if s <> '' then begin
    cvs.Font := Font;
    cvs.Brush.Style := bsClear;
    r := ClientRect;
{$IFNDEF WIN32}
    DrawText(cvs.Handle, @s[1], Length(s), r,
      DT_CENTER or DT_NOPREFIX or DT_SINGLELINE or DT_VCENTER);
{$ELSE}
    DrawText(cvs.Handle, PChar(s), Length(s), r,
      DT_CENTER or DT_NOPREFIX or DT_SINGLELINE or DT_VCENTER);
{$ENDIF}
  end;
end;

procedure TPieMeter.Paint;
var
  DrawBitmap: TBitmap;
begin
  try
    try
      DrawBitmap := TBitmap.Create;
      DrawBitmap.Width := Width;
      DrawBitmap.Height := Height;
      DrawMeter(DrawBitmap.Canvas);
      Canvas.Draw(0, 0, DrawBitmap);
    finally
      DrawBitmap.Free;
    end;
  except
    on EOutOfResources do DrawMeter(Canvas);
  end;
end;

procedure TPieMeter.SetDirection(value: TPieDirection);
begin
  if value <> FDirection then begin
    FDirection := value;
    RePaint;
  end;
end;

procedure TPieMeter.SetShape(value: TPieShape);
begin
  if value <> FShape then begin
    FShape := value;
    RePaint;
  end;
end;

constructor TMeterBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FBackColor := clWhite;
  FBorderStyle := bsNone;
  FCompleted := 50;
  FForeColor := clBlue;
  FPercent := 50;
  FShowPercent := True;
  FTotal := 100;
end;

procedure TMeterBase.CMTextChanged(var Message: TMessage);
begin
  Repaint;
end;

procedure TMeterBase.SetBackColor(value: TColor);
begin
  if value <> FBackColor then begin
    FBackColor := value;
    Repaint;
  end;
end;

procedure TMeterBase.SetBorderStyle(value: TBorderStyle);
begin
  if value <> FBorderStyle then begin
    FBorderStyle := value;
    Repaint;
  end;
end;

procedure TMeterBase.CalcPercent;
var
  OldPercent: Integer;
begin
  OldPercent := FPercent;
  FPercent := (100 * FCompleted) div FTotal;
  if FPercent <> OldPercent then
    Repaint;
end;

procedure TMeterBase.DoSetCompleted(value: Longint);
begin
  if value < FTotal then
    FCompleted := value
  else
    FCompleted := FTotal;

  CalcPercent;
end;

procedure TMeterBase.SetCompleted(value: Longint);
begin
  if value <> FCompleted then
    DoSetCompleted(value);
end;

procedure TMeterBase.SetForeColor(value: TColor);
begin
  if value <> FForeColor then begin
    FForeColor := value;
    Repaint;
  end;
end;

procedure TMeterBase.SetPercent(value: Integer);
begin
  if value <> FPercent then begin
    if value > 100 then value := 100;
    FPercent := value;
    FCompleted := (FTotal * FPercent) div 100;
    Repaint;
  end;
end;

procedure TMeterBase.SetShowPercent(value: Boolean);
begin
  if value <> FShowPercent then begin
    FShowPercent := value;
    Repaint;
  end;
end;

procedure TMeterBase.SetTotal(value: Longint);
begin
  if value <> FTotal then begin
    if value <> 0 then
      FTotal := value
    else
      FTotal := 1;

    DoSetCompleted(FCompleted);
  end;
end;

constructor TNeatoMeter.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := (ControlStyle - [csSetCaption]) + [csOpaque];

  FBevelDepth := 1;
  FBevelType := btInset;
  FBitmap := TBitmap.Create;
  FBitmap.OnChange := BitmapChange;
  FBitmapDrawStyle := dsStretch;
  FDirection := mdLeftToRight;
  FStyle := msStandard;
  FUseFontColor := False;
  Width := 180;
  Height := 25;
end;

destructor TNeatoMeter.Destroy;
begin
  FBitmap.Free;
  inherited Destroy;
end;

procedure TNeatoMeter.BitmapChange(Sender: TObject);
begin
  Repaint;
end;

procedure TNeatoMeter.DrawBevel(cvs: TCanvas; var r: TRect;
  BevelType: TBevelType);
var
  i: Integer;
  clTL, clBR: TColor;
begin
  if BevelType = btInset then
  begin
    clTL := clBtnShadow;
    clBR := clBtnHighlight;
  end
  else
  begin
    clTL := clBtnHighlight;
    clBR := clBtnShadow;
  end;

  with cvs do
    for i := 1 to FBevelDepth do
    begin
      Pen.Color := clBR;
      MoveTo(r.Left, r.Bottom - 1);
      LineTo(r.Right - 1, r.Bottom - 1);
      LineTo(r.Right - 1, r.Top);
      Pen.Color := clTL;
      LineTo(r.Left, r.Top);
      LineTo(r.Left, r.Bottom - 1);
      InflateRect(r, -1, -1);
    end;
end;

procedure TNeatoMeter.DrawBorder(cvs: TCanvas; var r: TRect);
begin
  with cvs do
  begin
    Brush.Style := bsClear;
    Pen.Color := clWindowFrame;
    Rectangle(r.Left, r.Top, r.Right, r.Bottom);
    InflateRect(r, -1, -1);
  end;
end;

procedure TNeatoMeter.DrawMeter(cvs: TCanvas; var r: TRect);
var
  s: string;
  x, y: Integer;
  r1, r2: TRect;
  FontColor: TColor;
begin
  if Length(Caption) > 0 then
    s := Caption
  else if ShowPercent then
    s := IntToStr(Percent) + '%'
  else
    s := '';

  x := (Longint(r.Right - r.Left) * Completed) div Total;
  y := (Longint(r.Bottom - r.Top) * Completed) div Total;
  case FDirection of
    mdLeftToRight:
      begin
        r1 := Rect(r.Left, r.Top, r.Left + x, r.Bottom);
        r2 := Rect(r.Left + x, r.Top, r.Right, r.Bottom);
      end;
    mdRightToLeft:
      begin
        r1 := Rect(r.Right - x, r.Top, r.Right, r.Bottom);
        r2 := Rect(r.Left, r.Top, r.Right - x, r.Bottom);
      end;
    mdTopToBottom:
      begin
        r1 := Rect(r.Left, r.Top, r.Right, r.Top + y);
        r2 := Rect(r.Left, r.Top + y, r.Right, r.Bottom);
      end;
    mdBottomToTop:
      begin
        r1 := Rect(r.Left, r.Bottom - y, r.Right, r.Bottom);
        r2 := Rect(r.Left, r.Top, r.Right, r.Bottom - y);
      end;
  end;

  cvs.Font := Font;
  cvs.Brush.Style := bsSolid;
  case FStyle of
    msStandard:
      with cvs do
      begin
        x := ClientRect.Right div 2;
        y := (ClientRect.Bottom - TextHeight('X')) div 2;
        SetTextAlign(Handle, TA_CENTER or TA_TOP);
        if FBitmap.Empty then
        begin
          FontColor := Font.Color;
          if not FUseFontColor then
            Font.Color := BackColor;
          Brush.Color := ForeColor;
          TextRect(r1, x, y, s);
          if Percent < 100 then
          begin
            if not FUseFontColor then
              Font.Color := ForeColor;
            Brush.Color := BackColor;
            TextRect(r2, x, y, s);
          end;
          Font.Color := FontColor;
        end
        else
        begin
          case FBitmapDrawStyle of
            dsStretch:
              begin
                StretchDraw(r1, FBitmap);
                Brush.Color := BackColor;
                FillRect(r2);
              end;
            else
              begin
                case FBitmapDrawStyle of
                  dsTile:
                    begin
                      TileBitmap(cvs, FBitmap, r1);
                      Brush.Color := BackColor;
                      FillRect(r2);
                    end;
                  dsTileInvert:
                    begin
                      TileBitmap(cvs, FBitmap, r);
                      Brush.Color := clWhite;
                      PatBlt(Handle, r2.Left, r2.Top,
                        r2.Right - r2.Left, r2.Bottom - r2.Top, PATINVERT);
                    end;
                end;
              end;
          end;
          Brush.Style := bsClear;
          TextRect(r, x, y, s);
        end;
      end;
  end;
end;

procedure TNeatoMeter.Paint;
var
  r: TRect;
  drawBitmap: TBitmap;
begin
  r := ClientRect;

  try
    drawBitmap := TBitmap.Create;
    drawBitmap.Width := r.Right;
    drawBitmap.Height := r.Bottom;
    if FBorderStyle <> bsNone then
      DrawBorder(drawBitmap.Canvas, r);
    if (FBevelDepth > 0) and (FBevelType <> btNone) then
      DrawBevel(drawBitmap.Canvas, r, FBevelType);

    DrawMeter(drawBitmap.Canvas, r);
    Canvas.Draw(0, 0, drawBitmap);
  finally
    drawBitmap.Free;
  end;
end;

procedure TNeatoMeter.SetBevelDepth(value: TBevelDepth);
begin
  if value <> FBevelDepth then begin
    FBevelDepth := value;
    Repaint;
  end;
end;

procedure TNeatoMeter.SetBevelType(value: TBevelType);
begin
  if value <> FBevelType then begin
    FBevelType := value;
    Repaint;
  end;
end;

procedure TNeatoMeter.SetBitmap(value: TBitmap);
begin
  if value <> FBitmap then begin
    FBitmap.Assign(value);
    Repaint;
  end;
end;

procedure TNeatoMeter.SetBitmapDrawStyle(value: TBitmapDrawStyle);
begin
  if value <> FBitmapDrawStyle then begin
    FBitmapDrawStyle := value;
    if FBitmap <> nil then
      Repaint;
  end;
end;

procedure TNeatoMeter.SetDirection(value: TMeterDirection);
begin
  if value <> FDirection then begin
    FDirection := value;
    Repaint;
  end;
end;

procedure TNeatoMeter.SetStyle(value: TMeterStyle);
begin
  if value <> FStyle then begin
    FStyle := value;
    Repaint;
  end;
end;

procedure TNeatoMeter.SetUseFontColor(value: Boolean);
begin
  if value <> FUseFontColor then begin
    FUseFontColor := value;
    Repaint;
  end;
end;

end.
