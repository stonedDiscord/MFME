unit Ledgadgt;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, Menus, ExtCtrls;

type
  TMultPoint = record
    X: Single;
    Y: Single;
  end;
  TLEDDrawMode = (dmPolygon,dmLine);
  TSegmentSize = 1..16;
  TLEDGadget = class(TGraphicControl)
  private
    pts: array[0..107] of TPoint;
    special: boolean;
    FAlignment: TAlignment;
    FBackColor: TColor;
    FColumns: Integer;
    FDrawMode: TLEDDrawMode;
    FUnlitColor: TColor;
    FLitColor: TColor;
    FDrawOnScreen: Boolean;
    FRows: Integer;
    FSegmentSize: TSegmentSize;
    function  checkCaption(s:string):string;
    procedure CMTextChanged(var Message: TMessage); message CM_TEXTCHANGED;
    procedure initSeg(var pts: array of TPoint);
    function  newOffset(xOry:char;oldOffset:integer):integer;
    procedure parseCaption(cvs: TCanvas; pts: array of TPoint);
    procedure paintLED(cvs: TCanvas);
    procedure paintSeg(seg:integer;paintColor:TColor;cvs: TCanvas; pts: array of TPoint;offsetX, offsetY:Integer);
    procedure ResetBounds(r, c, p: Integer);
    procedure SetAlignment(Value: TAlignment);
    procedure SetSegmentSize(Value:TSegmentSize);
    procedure SetLitColor(Value:TColor);
    procedure SetUnlitColor(Value:TColor);
    procedure SetRows(Value:Integer);
    procedure SetColumns(Value:Integer);
    procedure SetBackColor(Value:TColor);
    procedure SetDrawOnScreen(Value:Boolean);
    procedure SetDrawMode(Value:TLEDDrawMode);
    procedure WhatSegs(seg:word;cvs: TCanvas; pts: array of TPoint;offsetX, offsetY:Integer);
  protected
    procedure Paint;override;
    property Alignment: TAlignment read FAlignment write SetAlignment default taLeftJustify;
    property Columns: Integer read FColumns write SetColumns default 4;
    property Rows: Integer read FRows write SetRows default 1;
  public
    constructor Create(AOwner:TComponent);override;
  published
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
    property BackColor:TColor read FBackColor write SetBackColor default clBlack;
    property DrawMode: TLEDDrawMode read FDrawMode write SetDrawMode default dmPolygon;
    property DrawOnScreen: Boolean read FDrawOnScreen write SetDrawOnScreen default False;
    property UnlitColor: TColor read FUnlitColor write SetUnlitColor default clGreen;
    property LitColor: TColor read FLitColor write SetLitColor default clLime;
    property ParentShowHint;
    property PopupMenu;
    property SegmentSize: TSegmentSize read FSegmentSize write SetSegmentSize default 2;
    property ShowHint;
    property Visible;
  end;

  TLEDLabel = class(TLEDGadget)
  published
    property Caption;
    property Columns;
    property Rows;
  end;

  TLEDClock = class(TLEDGadget)
  private
    LastTime: TDateTime;
    FTimer: TTimer;
    FInterval: Word;
    FShowSeconds: Boolean;
    FOnTimer: TNotifyEvent;
    procedure SetInterval(Value: Word);
    procedure SetShowSeconds(Value: Boolean);
    procedure CMEnabledChanged(var Message: TMessage); message CM_ENABLEDCHANGED;
    procedure TimerExpired(Sender: TObject);
    procedure AdjustColumns;
  public
    constructor Create(AOwner:TComponent);override;
    destructor Destroy;override;
  published
    property OnTimer: TNotifyEvent read FOnTimer write FOnTimer;
    property Enabled;
    property Interval: Word read FInterval write SetInterval default 100;
    property ShowSeconds: Boolean read FShowSeconds write SetShowSeconds default True;
  end;

implementation
const
  nSegs: array[0..17] of Smallint =
  (6,6,4,6,4,6,6,6,6,4,6,4,6,6,4,5,4,4);
  multPts: array[0..107] of TMultPoint =
  {Top}
  ((X:2.0;Y:2.0),(X:3.0;Y:1.0),(X:11.0;Y:1.0),(X:12.0;Y:2.0),(X:11.0;Y:3.0),(X:3.0;Y:3.0),
  {Top Left Side}
  (X:2.0;Y:3.0),(X:3.0;Y:4.0),(X:3.0;Y:12.0),(X:2.0;Y:13.0),(X:1.0;Y:12.0),(X:1.0;Y:4.0),
  {Top Left Horizontal Bar}
{  (X:3.5;Y:4.0),(X:5.5;Y:9.0),(X:5.5;Y:13.0),(X:3.5;Y:8.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),}
  (X:3.5;Y:2.8),(X:5.5;Y:7.8),(X:5.5;Y:13.0),(X:3.5;Y:8.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Top Middle Horizontal Bar}
  (X:7.0;Y:3.0),(X:8.0;Y:4.0),(X:8.0;Y:12.0),(X:7.0;Y:13.0),(X:6.0;Y:12.0),(X:6.0;Y:4.0),
  {Top Right Horizontal Bar}
{  (X:10.5;Y:4.0),(X:10.5;Y:8.0),(X:8.5;Y:13.0),(X:8.5;Y:9.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),}
  (X:10.5;Y:2.8),(X:10.5;Y:8.0),(X:8.5;Y:13.0),(X:8.5;Y:7.8),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Top Right Side}
  (X:12.0;Y:3.0),(X:13.0;Y:4.0),(X:13.0;Y:12.0),(X:12.0;Y:13.0),(X:11.0;Y:12.0),(X:11.0;Y:4.0),
  {Middle Left}
  (X:2.0;Y:14.0),(X:3.0;Y:13.0),(X:6.0;Y:13.0),(X:7.0;Y:14.0),(X:6.0;Y:15.0),(X:3.0;Y:15.0),
  {Middle Right}
  (X:7.0;Y:14.0),(X:8.0;Y:13.0),(X:11.0;Y:13.0),(X:12.0;Y:14.0),(X:11;Y:15.0),(X:8.0;Y:15.0),
  {Bottom Left Side}
  (X:2.0;Y:15.0),(X:3.0;Y:16.0),(X:3.0;Y:24.0),(X:2.0;Y:25.0),(X:1.0;Y:24.0),(X:1.0;Y:16.0),
  {Bottom Left Horizontal Bar}
{  (X:5.5;Y:15.0),(X:5.5;Y:19.0),(X:3.5;Y:24.0),(X:3.5;Y:20.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),}
  (X:5.5;Y:15.0),(X:5.5;Y:20.2),(X:3.5;Y:25.2),(X:3.5;Y:20.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Bottom Middle Horizontal Bar}
  (X:7.0;Y:15.0),(X:8.0;Y:16.0),(X:8.0;Y:24.0),(X:7.0;Y:25.0),(X:6.0;Y:24.0),(X:6.0;Y:16.0),
  {Bottom Right Horizontal Bar}
{  (X:8.5;Y:15.0),(X:10.5;Y:20.0),(X:10.5;Y:24.0),(X:8.5;Y:19.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),}
  (X:8.5;Y:15.0),(X:10.5;Y:20.0),(X:10.5;Y:25.2),(X:8.5;Y:20.2),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Bottom Right Side}
  (X:12.0;Y:15.0),(X:13.0;Y:16.0),(X:13.0;Y:24.0),(X:12.0;Y:25.0),(X:11.0;Y:24.0),(X:11.0;Y:16.0),
  {Bottom}
  (X:2.0;Y:26.0),(X:3.0;Y:25.0),(X:11.0;Y:25.0),(X:12.0;Y:26.0),(X:11.0;Y:27.0),(X:3.0;Y:27.0),
  {Period}
  (X:14.0;Y:25.0),(X:16.0;Y:25.0),(X:16.0;Y:27.0),(X:14.0;Y:27.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Coma}
  (X:14.0;Y:25.0),(X:16.0;Y:25.0),(X:16.0;Y:27.0),(X:13.0;Y:30.0),(X:14.0;Y:27.0),(X:0.0;Y:0.0),
  {Colon(Top)}
  (X:6.0;Y:10.0),(X:8.0;Y:10.0),(X:8.0;Y:12.0),(X:6.0;Y:12.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0),
  {Colon(Bottom)}
  (X:6.0;Y:16.0),(X:8.0;Y:16.0),(X:8.0;Y:18.0),(X:6.0;Y:18.0),(X:0.0;Y:0.0),(X:0.0;Y:0.0));

  Segments: Array[0..90] of Word =
  ($0000,$3B70,$1320,$0001,$0300,$0002,$0840,$CCCC,$1020,$8784,
  { ' '     *      +    ,     -     .     /     0     1     2  }
   $870C,$4708,$C30C,$C38C,$8408,$C78C,$C70C,$0810,$2040,$C788,
  {   3     4     5     6     7     8     9     <     >     A  }
   $952C,$C084,$942C,$C384,$C380,$C18C,$4788,$9024,$048C,$4A90,
  {   B     C     D     E     F     G     H     I     J     K  }
   $4084,$6C88,$6498,$C48C,$C780,$C49E,$C790,$C30C,$9020,$448C,
  {   L     M     N     O     P     Q     R     S     T     U  }
   $48C0,$44D8,$2850,$2820,$8844,$2010,$C788,$952C,$C084,$942C,
  {   V     W     X     Y     Z     \     a     b     c     d  }
   $C384,$C380,$C18C,$4788,$9024,$048C,$4A90,$4084,$6C88,$6498,
  {   e     f     g     h     i     j     k     l     m     n  }
   $C48C,$C780,$C49E,$C790,$C214,$9020,$448C,$48C0,$44D8,$2850,
  {   o     p     q     r     s     t     u     v     w     x  }
   $2820,$8844,$FFFC,$0B44,$8520,$4080,$0408,$0004,$0800,$0304,
  {   y     z     :    £     ?     |      |     _     '     =  }
   $D48C,$CC8C,$C58C,$C49C,$C4AC,$C4CC,$C68C,$E48C,$1324,$D32C,
  {   0     0     0     0     0     0     0     0     '     $  }
   $1400);
  {   "                                                        }

  SegIndex: Array[0..64] of integer =
  (0 ,19,20,21,22,23,24,25,
   26,27,28,29,30,31,32,33,
   34,35,36,37,38,39,40,41,
   42,43,44,75,45,76,88,77,
    0,80,90,73,89,81,82,78,
   17,18, 1, 2, 3, 4, 5, 6,
    7, 8, 9,10,11,12,13,14,
   15,16,84,85,86,79,87,74,
   72
  );

  multLinePts: array[0..35] of TMultPoint =
  {Top}
  ((X:2.0;Y:2.0),(X:6.0;Y:2.0),
  {Top Left Side}
  (X:2.0;Y:3.0), (X:2.0;Y:7.0),
  {Top Left Horizontal Bar}
  (X:2.0;Y:3.0), (X:3.5;Y:7.0),
  {Top Middle Horizontal Bar}
  (X:4.0;Y:3.0), (X:4.0;Y:7.0),
  {Top Right Horizontal Bar}
  (X:6.0;Y:3.0),(X:4.5;Y:7.0),
  {Top Right Side}
  (X:6.0;Y:3.0),(X:6.0;Y:7.0),
  {Middle Left}
  (X:2.0;Y:8.0),(X:4.0;Y:8.0),
  {Middle Right}
  (X:4.0;Y:8.0),(X:6.0;Y:8.0),
  {Bottom Left Side}
  (X:2.0;Y:9.0),(X:2.0;Y:13.0),
  {Bottom Left Horizontal Bar}
  (X:3.5;Y:9.0),(X:2.0;Y:13.0),
  {Bottom Middle Horizontal Bar}
  (X:4.0;Y:9.0),(X:4.0;Y:13.0),
  {Bottom Right Horizontal Bar}
  (X:4.5;Y:9.0),(X:6.0;Y:13.0),
  {Bottom Right Side}
  (X:6.0;Y:9.0),(X:6.0;Y:13.0),
  {Bottom}
  (X:2.0;Y:14.0),(X:6.0;Y:14.0),
  {Period}
  (X:7.0;Y:14.0),(X:7.5;Y:14.0),
  {Coma}
  (X:7.0;Y:14.0),(X:6.0;Y:16.0),
  {Colon(Top)}
  (X:4.0;Y:5.0),(X:4.0;Y:6.0),
  {Colon(Bottom)}
  (X:4.0;Y:9.0),(X:4.0;Y:10.0));

function TLEDGadget.checkCaption(s:string):string;
begin
  if Length(s) > 0 then
    if (Ord(s[1]) = 44) or (Ord(s[1]) = 46) then
      s := ' ' + s;
  checkCaption := s;
end;

constructor TLEDGadget.Create(AOwner:TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := [csCaptureMouse, csClickEvents, csOpaque, csSetCaption, csDoubleClicks];
  Width := 75;
  Height := 31;
  FAlignment := taLeftJustify;
  FLitColor := clLime;
  FUnlitColor := $00004000;
  FBackColor := clBlack;
  FSegmentSize := 2;
  FRows := 1;
  FColumns := 4;
  FDrawOnScreen := False;
  FDrawMode := dmPolygon;
  initSeg(pts);
end;

procedure TLEDGadget.CMTextChanged(var Message: TMessage);
begin
  inherited;
  Invalidate;
end;

procedure TLEDGadget.initSeg(var pts: array of TPoint);
var
  i: Integer;
  X, Y:Single;
begin
  special := False;
  if FDrawMode = dmPolygon then begin
    if FSegmentSize = 1 then begin
      for i := 0 to 35 do begin
        X := multLinePts[i].X;
        Y := multLinePts[i].Y;
        pts[i].X := Round(X * FSegmentSize);
        pts[i].Y := Round(Y * FSegmentSize);
        special := True;
      end;
    end
    else
      for i := 0 to 107 do begin
        X := multPts[i].X;
        Y := multPts[i].Y;
        pts[i].X := Round(X * (FSegmentSize - 1));
        pts[i].Y := Round(Y * (FSegmentSize - 1));
      end;
    end
  else
    for i := 0 to 35 do begin
      X := multLinePts[i].X;
      Y := multLinePts[i].Y;
      pts[i].X := Round(X * FSegmentSize);
      pts[i].Y := Round(Y * FSegmentSize);
    end;
end;

function TLEDGadget.newOffset(xOry:char;oldOffset:integer):integer;
begin
  if (xOry = 'x')then
    if (FDrawMode = dmPolygon) and (special <> True) then
      newOffset := oldOffset + 17 * (FSegmentSize - 1)
    else
      newOffset := oldOffset + 8 * FSegmentSize
  else
    if (FDrawMode = dmPolygon) and (special <> True) then
      newOffset := oldOffset + 30 * (FSegmentSize -1)
    else
      newOffset := oldOffset + 20 * FSegmentSize;
end;

procedure TLEDGadget.Paint;
var
  digBMP: TBitmap;
begin
  if FDrawOnScreen = True then
    paintLED(Canvas)
  else
    begin
      try
        try
          digBMP := TBitmap.Create;
          digBMP.Width := Width;
          digBMP.Height := Height;
          paintLED(digBMP.Canvas);
          Canvas.CopyMode := cmSrcCopy;
          Canvas.Draw(0,0,digBMP);
        finally
          digBMP.Free;
        end;
      except
        on EOutOfResources do paintLED(Canvas);
      end;
    end;
end;

procedure TLEDGadget.paintLED(cvs: TCanvas);
begin
{  initSeg(pts); }
  cvs.Brush.Color := FBackColor;
  cvs.FillRect(ClientRect);
  parseCaption(cvs, pts);
end;

procedure TLEDGadget.paintSeg(seg:integer;paintColor:TColor; cvs: TCanvas; pts: array of TPoint;offsetX, offsetY:Integer);
var
  i: Integer;
  drawPts: array[0..5] of TPoint;
begin
  Dec(seg);
  if (FDrawMode = dmPolygon) and (special <> True) then begin
    cvs.Pen.Style := psClear;
    cvs.Brush.Color := paintColor;
    for i := 0 to 5 do begin
      drawPts[i].X := offsetX + pts[seg * 6 + i].X;
      drawPts[i].Y := offsetY + pts[seg * 6 + i].Y;
    end;
    Polygon(cvs.Handle, drawPts, nSegs[seg]);
  end
  else begin
    for i := 0 to 1 do begin
      drawPts[i].X := offsetX + pts[seg * 2 + i].X;
      drawPts[i].Y := offsetY + pts[seg * 2 + i].Y;
    end;
    cvs.Pen.Style := psSolid;
    cvs.Pen.Color := paintColor;
    cvs.Pen.Width := FSegmentSize;
    Cvs.MoveTo(drawPts[0].X,drawPts[0].Y);
    Cvs.LineTo(drawPts[1].X,drawPts[1].Y);
  end;
end;

procedure TLEDGadget.parseCaption(cvs: TCanvas; pts: array of TPoint);
var
  nextChar,lastChar:char;
  i,x,onRow,charsPerLine:integer;
  temp:word;
  offsetX, offsetY: Integer;
  useCaption:string;
begin
  lastChar := #0;
  offsetX := FSegmentSize;
  offsetY := 0;
  useCaption := checkCaption(Caption);
  onRow := 1;
  charsPerLine := 0;
  for i := 1 to length(useCaption) do begin
    nextChar := useCaption[i];
    case Ord(nextChar) of
      0..64: begin
        if (nextChar = '.') or (nextChar = ',') then begin
          if (lastChar = '.') or (lastChar = ',') then begin
            WhatSegs(Segments[SegIndex[Ord(nextChar)]], cvs, pts,offsetX, offsetY);
            offsetX := newOffset('x',offsetX);
          end
          else begin
            if (FDrawMode = dmPolygon) and (special <> True) then
              offsetX := offsetX - (17 * (FSegmentSize - 1))
            else
              offsetX := offsetX - (8 * FSegmentSize);
            temp := (Segments[SegIndex[Ord(nextChar)]] or Segments[SegIndex[Ord(lastChar)]]);
            WhatSegs(temp, cvs, pts,offsetX, offsetY);
            offsetX := newOffset('x',offsetX);
          end;
        end
        else begin
          if charsPerLine = FColumns then begin
            onRow := onRow + 1;
            if onRow > FRows then
              exit;
            offsetY := newOffset('y',offsetY);
            offsetX := FSegmentSize;
            charsPerLine := 0
          end
          else begin
            WhatSegs(Segments[SegIndex[Ord(nextChar)]], cvs, pts,offsetX, offsetY);
            offsetX := newOffset('x',offsetX);
            charsPerLine := charsPerLine + 1;
          end;
        end;
      end;
    end;
    lastChar := nextChar;
  end;
  for x := 1 to (FColumns - charsPerLine) do begin
    WhatSegs(Segments[SegIndex[0]], cvs, pts,offsetX, offsetY);
    offsetX := newOffset('x',offsetX);
  end;
  if (FColumns * FRows) > Length(caption) then begin
    for x := onRow + 1 to FRows do begin
      offsetX := FSegmentSize;
      offsetY := newOffset('y',offsetY);
      for i := 1 to FColumns do begin
        WhatSegs(Segments[SegIndex[0]], cvs, pts,offsetX, offsetY);
        offsetX := newOffset('x',offsetX);
      end;
    end;
  end;
end;

procedure TLEDGadget.ResetBounds(r, c, p: Integer);
begin
  FRows := r;
  FColumns := c;
  FSegmentSize := p;
  if (FDrawMode = dmPolygon) and (FSegmentSize <> 1) then
    SetBounds(Left,Top,2 + FColumns * 17 * (FSegmentSize - 1),FRows * 30 * (FSegmentSize - 1))
  else
    if FSegmentSize = 1 then
      SetBounds(Left,Top,FColumns * 9 * FSegmentSize ,FRows * 20 * FSegmentSize)
    else
      SetBounds(Left,Top,FColumns * 9 * FSegmentSize - (7 * FSegmentSize) ,FRows * 20 * FSegmentSize);
  Invalidate;
end;

procedure TLEDGadget.SetAlignment(Value: TAlignment);
begin
  if FAlignment <> Value then begin
    FAlignment := Value;
    Invalidate;
  end;
end;

procedure TLEDGadget.SetBackColor(Value:TColor);
begin
  if FBackColor <> Value then begin
    FBackColor := Value;
    Invalidate;
  end;
end;

procedure TLEDGadget.SetColumns(Value:Integer);
begin
  if FColumns <> Value then
    ResetBounds(FRows, Value, FSegmentSize);
end;

procedure TLEDGadget.SetDrawMode(Value:TLEDDrawMode);
begin
  if FDrawMode <> Value then begin
    FDrawMode := Value;
    ResetBounds(FRows, FColumns, FSegmentSize);
  end;
end;

procedure TLEDGadget.SetUnlitColor(Value:TColor);
begin
  if FUnlitColor <> Value then begin
    FUnlitColor := Value;
    Invalidate;
  end;
end;

procedure TLEDGadget.SetLitColor(Value:TColor);
begin
  if FLitColor <> Value then begin
    FLitColor := Value;
    Invalidate;
  end;
end;

procedure TLEDGadget.SetDrawOnScreen(Value:Boolean);
begin
  if FDrawOnScreen <> Value then
    FDrawOnScreen := Value;
    Invalidate;
end;

procedure TLEDGadget.SetSegmentSize(Value:TSegmentSize);
begin
  if FSegmentSize <> Value then
    ResetBounds(FRows, FColumns, Value);
end;

procedure TLEDGadget.SetRows(Value:Integer);
begin
  if FRows <> Value then
    ResetBounds(Value, FColumns, FSegmentSize);
end;

procedure TLEDGadget.WhatSegs(seg:word; cvs: TCanvas; pts: array of TPoint; offsetX, offsetY:Integer);
var
  i:integer;
  bit:word;
  paintColor:TColor;
  skipPaintSeg:Boolean;
begin
  begin
    bit := $8000;
    for i := 1 to 16 do begin
      skipPaintSeg := False;
      if (seg and bit) = bit then
        paintColor := FLitColor
      else begin
        if (i = 15) or (i = 16) then
          skipPaintSeg := True;
        paintColor := FUnlitColor;
      end;

      if (not skipPaintSeg) and (ColorToRGB(paintColor) <> ColorToRGB(FBackColor)) then
          PaintSeg(i,paintColor, cvs, pts,offsetX, offsetY);
      bit := bit div 2;
    end;
  end;
end;

constructor TLEDClock.Create(AOwner:TComponent);
begin
  inherited Create(AOwner);
  ControlStyle := ControlStyle - [csSetCaption];
  LastTime := 0.0;
  FTimer := TTimer.Create(Self);
  FTimer.OnTimer := TimerExpired;
  FTimer.Interval := 100;
  FInterval := 100;
  FShowSeconds := True;
  FTimer.Enabled  := True;
  AdjustColumns;
  TimerExpired(Self);
end;

destructor TLEDClock.Destroy;
begin
  FTimer.Free;
  inherited Destroy;
end;

procedure TLEDClock.AdjustColumns;
begin
  if FShowSeconds then
    Columns := 8
  else
    Columns := 5;
end;

procedure TLEDClock.CMEnabledChanged(var Message: TMessage);
begin
  FTimer.Enabled := Enabled;
end;

procedure TLEDClock.TimerExpired(Sender: TObject);
var
  s: string;
  Hour, Min, Sec, MSec: Word;
  CurTime: TDateTime;
begin
  DecodeTime(Now, Hour, Min, Sec, MSec);
  CurTime := EncodeTime(Hour, Min, Sec, 0);
  if LastTime <> CurTime then begin
    LastTime := CurTime;
    s := TimeToStr(CurTime);
    if (Ord(s[2]) > Ord('9')) or (Ord(s[2]) < Ord('0')) then
      s := ' ' + s;
    Caption := s;
  end;
  if Assigned(FOnTimer) then
    FOnTimer(Self);
end;

procedure TLEDClock.SetInterval(Value: Word);
begin
  if FInterval <> Value then begin
    FInterval := Value;
    FTimer.Interval := Value;
  end;
end;

procedure TLEDClock.SetShowSeconds(Value:Boolean);
begin
   if FShowSeconds <> Value then begin
      FShowSeconds := Value;
      AdjustColumns;
      Invalidate;
   end;
end;


end.
