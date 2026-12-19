unit Balloon;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, DTUtil;

type
  TBalloonShape = (bsRoundRect, bsRectangle);
  TBalloonShadowStyle = (ssShaded, ssSolid);
  TBalloonPosition = (bpAboveLeft, bpAboveRight, bpBelowLeft, bpBelowRight);
  TBalloonBehavior = (bbNoShowMouseDown, bbUseRegions, bbHideOnPaint);
  TBalloonBehaviors = set of TBalloonBehavior;
  TShadowDepth = 0..16;

  TBalloonProps = record
    BorderColor: TColor;
    Color: TColor;
    Font: TFont;
    MaxWidth: Integer;
    MaxWidthPixels: Integer;
    Behavior: TBalloonBehaviors;
    Position: TBalloonPosition;
    ShadowDepth: TShadowDepth;
    ShadowStyle: TBalloonShadowStyle;
    Shape: TBalloonShape;
    Style: THintStyle;
  end;
  PBalloonProps = ^TBalloonProps;

  TBalloonWindow = class(THintWindow)
  private
    FProps: PBalloonProps;
    FBalloonPosition: TBalloonPosition;
    FBackColor: TColor;
    FBorderColor: TColor;
    procedure AdjustPositionToPoint(var r: TRect; pt: TPoint);
    procedure CalcBounds;
    procedure CalcDrawMetrics(var rcText, rcRect: TRect;
      var ptsTip: array of TPoint);
    procedure CMTextChanged(var Message: TMessage); message CM_TEXTCHANGED;
    procedure DrawBalloon(cvs: TCanvas; rcRect: TRect;
      ptsTip: array of TPoint; offset: Integer; bColor, oColor: TColor);
    function CreateBalloonRegion(rcRect: TRect; ptsTip: array of TPoint;
      offset: Integer): HRgn;
    procedure InitBitmap(var bmp: TBitmap);
    procedure WMEraseBkgnd(var Message: TWmEraseBkgnd); message WM_ERASEBKGND;
    procedure WMShowWindow(var Message: TWmShowWindow); message WM_SHOWWINDOW;
  protected
    procedure CreateParams(var Params: TCreateParams); override;
    procedure WMNCPaint(var Message: TMessage); message WM_NCPAINT;
    procedure WMNCHitTest(var Message: TWMNCHitTest); message WM_NCHITTEST;
    procedure Paint; override;
  end;

  TBalloonHintWindow = class(TBalloonWindow)
  public
    constructor Create(AOwner: TComponent); override;
    procedure ActivateHint(Rect: TRect; const AHint: string); override;
  end;

{ Pardon the IFDEF code - I haven't gotten around to finishing the popup
  balloon control.
}
{$IFDEF POPUP}
  TBalloonPopupWindow = class(TBalloonWindow)
  private
    procedure WMShowWindow(var Message: TWmShowWindow); message WM_SHOWWINDOW;
  public
    procedure ActivatePopup(ctl: TControl; const AHint: string);
  end;
{$ENDIF}

  TBalloonBase = class(TComponent)
  private
    function GetBorderColor: TColor;
    function GetColor: TColor;
    function GetFont: TFont;
    function GetMaxWidth: Integer;
    function GetBehavior: TBalloonBehaviors;
    function GetPosition: TBalloonPosition;
    function GetShadowDepth: TShadowDepth;
    function GetShadowStyle: TBalloonShadowStyle;
    function GetShape: TBalloonShape;
    function GetStyle: THintStyle;
    procedure SetBorderColor(value: TColor);
    procedure SetColor(value: TColor);
    procedure SetFont(value: TFont);
    procedure SetMaxWidth(value: Integer);
    procedure SetBehavior(value: TBalloonBehaviors);
    procedure SetPosition(value: TBalloonPosition);
    procedure SetShadowDepth(value: TShadowDepth);
    procedure SetShadowStyle(value: TBalloonShadowStyle);
    procedure SetShape(value: TBalloonShape);
    procedure SetStyle(value: THintStyle);
  protected
    FProps: TBalloonProps;
    procedure SetMaxWidthPixels;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    function GetMaxWidthPixels: Integer;
  published
    property BorderColor: TColor read GetBorderColor write SetBorderColor;
    property Color: TColor read GetColor write SetColor;
    property Font: TFont read GetFont write SetFont;
    property MaxWidth: Integer read GetMaxWidth write SetMaxWidth;
    property Behavior: TBalloonBehaviors read GetBehavior write SetBehavior;
    property Position: TBalloonPosition read GetPosition write SetPosition;
    property ShadowDepth: TShadowDepth read GetShadowDepth write SetShadowDepth;
    property ShadowStyle: TBalloonShadowStyle read GetShadowStyle write SetShadowStyle default ssShaded;
    property Shape: TBalloonShape read GetShape write SetShape;
    property Style: THintStyle read GetStyle write SetStyle default hsDefault;
  end;

  TBalloonHint = class(TBalloonBase)
  private
    FActive: Boolean;
    procedure SetActive(value: Boolean);
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property Active: Boolean read FActive write SetActive;
  end;

{$IFDEF POPUP}
  TBalloonPopup = class(TBalloonBase)
  private
    procedure ShowPopup(PopupText: string; Control: TControl);
  end;
{$ENDIF}

implementation

var
  HintProps: PBalloonProps;

{$IFDEF POPUP}
  PopupProps: PBalloonProps;
  PopupWindow: TBalloonPopupWindow;
{$ENDIF}

  FPatBitmap: TBitmap;
  MouseHasMoved: Boolean;
  BalloonHWnd: HWnd;

const
  HookID: HHook = 0;

  TipX = 15;
  TipY = 20;
  InsetA = 6;
  InsetB = InsetA + 20;
  EllipseBound = 18;
  HalfEllipseBound = 9;
  MinBalloonWidth = EllipseBound + TipX + InsetB;

type
  TVertPosition = (vpAbove, vpBelow);
  THorzPosition = (hpLeft, hpRight);

function IsKeyDown(Key: Integer): Boolean;
begin
  Result := (GetKeyState(Key) and $8000) = $8000;
end;

function IsMouseButtonDown: Boolean;
begin
  if IsKeyDown(VK_LBUTTON) or IsKeyDown(VK_RBUTTON) or IsKeyDown(VK_MBUTTON) then
    Result := True
  else
    Result := False;
end;

procedure PositionToHorzVert(pos: TBalloonPosition; var v:TVertPosition;
  var h:THorzPosition);
begin
  v := TVertPosition(Ord(pos) div 2);
  h := THorzPosition(Ord(pos) mod 2);
end;

function HorzVertToPosition(v: TVertPosition; h: THorzPosition): TBalloonPosition;
begin
  Result := TBalloonPosition(Ord(v) * 2 + Ord(h));
end;

procedure TBalloonWindow.CalcBounds;
var
  rc: TRect;
  pt: TPoint;
  MaxWidth, MaxWidthFromPoint, l, r: Integer;
  szHint: array[0..255] of char;
  AddOnX: Integer;
begin
  AddOnX := TipX + EllipseBound + FProps^.ShadowDepth;

  GetCursorPos(pt);

  l := pt.x;
  r := Screen.Width - pt.x;
  if l > r then
    MaxWidthFromPoint := l
  else
    MaxWidthFromPoint := r;

  if FProps^.MaxWidthPixels < MaxWidthFromPoint then
    MaxWidth := FProps^.MaxWidthPixels
  else
    MaxWidth := MaxWidthFromPoint;

  with Canvas do
  begin
    rc := Bounds(0, 0, MaxWidth - AddOnX, 0);
    StrPCopy(szHint, Caption);
    DrawText(Canvas.Handle, szHint, Length(Caption), rc,
            DT_CALCRECT or DT_LEFT or DT_NOPREFIX or DT_WORDBREAK);
    Width := rc.Right + AddOnX;
    if Width < MinBalloonWidth then
      Width := MinBalloonWidth;
    Height := rc.Bottom + TipY + EllipseBound + FProps^.ShadowDepth;
  end;
end;

procedure TBalloonWindow.CMTextChanged(var Message: TMessage);
begin
  inherited;
  CalcBounds;
end;

procedure TBalloonWindow.CreateParams(var Params: TCreateParams);
begin
  inherited CreateParams(Params);
  Params.Style := WS_POPUP or WS_DISABLED;
end;

procedure TBalloonWindow.WMNCPaint(var Message: TMessage);
begin
{
  Do nothing but prevent the Delphi 3.0 THintWindow from drawing a 3D border
  around the hint window.
}
end;

procedure TBalloonWindow.WMNCHitTest(var Message: TWMNCHitTest);
begin
{
  Argh! Work around annoying Delphi 3.0 return of HTTRANSPARENT.
}
  DefaultHandler(Message);
end;

procedure TBalloonWindow.AdjustPositionToPoint(var r: TRect; pt: TPoint);
begin
  case FBalloonPosition of
    bpAboveLeft:  OffsetRect(r, pt.x - r.Right, pt.y - r.Bottom);
    bpAboveRight: OffsetRect(r, pt.x, pt.y - r.Bottom);
    bpBelowLeft:  OffsetRect(r, pt.x - r.Right, pt.y);
    bpBelowRight: OffsetRect(r, pt.x + 1, pt.y + 1);
  end;
end;

procedure TBalloonWindow.CalcDrawMetrics(var rcText, rcRect: TRect;
  var ptsTip: array of TPoint);
begin
  rcRect := Rect(0, 0, ClientRect.Right - (TipX + FProps^.ShadowDepth),
    ClientRect.Bottom - (TipY + FProps^.ShadowDepth) + 1);

  case FBalloonPosition of
    bpAboveLeft:
      begin
        ptsTip[0] := Point(ClientRect.Right - FProps^.ShadowDepth,
                           ClientRect.Bottom - FProps^.ShadowDepth);
        ptsTip[1] := Point(ptsTip[0].x - (TipX + InsetA),
                           ptsTip[0].y - TipY);
        ptsTip[2] := Point(ptsTip[0].x - (TipX + InsetB),
                           ptsTip[0].y - TipY);
      end;
    bpAboveRight:
      begin
        OffsetRect(rcRect, TipX, 0);
        ptsTip[0] := Point(0, ClientRect.Bottom - FProps^.ShadowDepth);
        ptsTip[1] := Point(ptsTip[0].x + (TipX + InsetA),
                            ptsTip[0].y - TipY);
        ptsTip[2] := Point(ptsTip[0].x + (TipX + InsetB),
                            ptsTip[0].y - TipY);
      end;
    bpBelowLeft:
      begin
        OffsetRect(rcRect, 0, TipY - 1);
        ptsTip[0] := Point(ClientRect.Right - FProps^.ShadowDepth, 0);
        ptsTip[1] := Point(ptsTip[0].x - (TipX + InsetA),
                            ptsTip[0].y + TipY - 1);
        ptsTip[2] := Point(ptsTip[0].x - (TipX + InsetB),
                            ptsTip[0].y + TipY - 1);
      end;
    bpBelowRight:
      begin
        OffsetRect(rcRect, TipX, TipY - 1);
        ptsTip[0] := Point(0, 0);
        ptsTip[1] := Point(ptsTip[0].x + (TipX + InsetA),
                            ptsTip[0].y + TipY - 1);
        ptsTip[2] := Point(ptsTip[0].x + (TipX + InsetB),
                            ptsTip[0].y + TipY - 1);
      end;
  end;
  rcText := rcRect;
  rcText.Left := rcText.Left + HalfEllipseBound;
  rcText.Top := rcText.Top + HalfEllipseBound;
  rcText.Right := rcText.Right - HalfEllipseBound;
  rcText.Bottom := rcText.Bottom - HalfEllipseBound;
end;

procedure TBalloonWindow.DrawBalloon(cvs: TCanvas; rcRect: TRect;
  ptsTip: array of TPoint; offset: Integer; bColor, oColor: TColor);
var
  hBalloonRgn: HRgn;
begin
  hBalloonRgn := CreateBalloonRegion(rcRect, ptsTip, offset);
  cvs.Brush.Color := bColor;
  cvs.Brush.Style := bsSolid;
  PaintRgn(cvs.Handle, hBalloonRgn);
  cvs.Brush.Color := oColor;
  FrameRgn(cvs.Handle, hBalloonRgn, cvs.Brush.Handle, 1, 1);
  DeleteObject(hBalloonRgn);
end;

procedure TBalloonWindow.InitBitmap(var bmp: TBitmap);
begin
  bmp := TBitmap.Create;
  bmp.Height := Height;
  bmp.Width := Width;
end;

function TBalloonWindow.CreateBalloonRegion(rcRect: TRect;
  ptsTip: array of TPoint; offset: Integer): HRgn;
var
  i: Integer;
  r1, r2, r3: HRgn;
begin
  if offset > 0 then begin
    OffsetRect(rcRect, offset, offset);
    for i := 0 to 2 do begin
      ptsTip[i].x := ptsTip[i].x + offset;
      ptsTip[i].y := ptsTip[i].y + offset;
    end;
  end;

  if FProps^.Shape = bsRoundRect then
    r1 := CreateRoundRectRgn(rcRect.Left, rcRect.Top, rcRect.Right, rcRect.Bottom,
      EllipseBound, EllipseBound)
  else
    r1 := CreateRectRgnIndirect(rcRect);

  r2 := CreatePolygonRgn(ptsTip, 3, ALTERNATE);
  r3 := CreateRectRgn(0, 0, 1, 1);
  CombineRgn(r3, r2, r1, RGN_OR);
  DeleteObject(r1);
  DeleteObject(r2);

  Result := r3;
end;

procedure TBalloonWindow.Paint;
var
  rcWindow, rcRect, rcText, r: TRect;
  ptsTip: array[0..2] of TPoint;
  szHint: array[0..255] of char;
  backBitmap, drawBitmap, maskBitmap: TBitmap;
begin
  try
    CalcDrawMetrics(rcText, rcRect, ptsTip);
    GetWindowRect(Handle, rcWindow);

    InitBitmap(backBitmap);
    InitBitmap(drawBitmap);
    InitBitmap(maskBitmap);

    r := Rect(0, 0, Width, Height);
    { Copy the current screen image }
    backBitmap.Canvas.CopyRect(r, Canvas, r);

    if FProps^.ShadowDepth > 0 then
    begin
      { BitBlt screen bitmap draw area and apply pattern }
      if FProps^.ShadowStyle = ssShaded then begin
        drawBitmap.Canvas.Draw(0, 0, backBitmap);
        drawBitmap.Canvas.Brush.Bitmap := FPatBitmap;
        PatBlt(drawBitmap.Canvas.Handle, 0, 0, Width, Height, $00A000C9);
        drawBitmap.Canvas.Brush.Bitmap := nil;

        maskBitmap.Canvas.Brush.Color := clWhite;
        maskBitmap.Canvas.FillRect(r);
        maskBitmap.Canvas.Brush.Color := clBlack;
        maskBitmap.Canvas.Pen.Color := clBlack;
        DrawBalloon(maskBitmap.Canvas, rcRect, ptsTip, 0, clBlack, clBlack);
        DrawBalloon(maskBitmap.Canvas, rcRect, ptsTip, FProps^.ShadowDepth,
          clBlack, clBlack);
        BitBlt(drawBitmap.Canvas.Handle, 0, 0, Width, Height,
          maskBitmap.Canvas.Handle, 0, 0, SRCPAINT);
        BitBlt(backBitmap.Canvas.Handle, 0, 0, Width, Height,
          drawBitmap.Canvas.Handle, 0, 0, SRCAND);
      end
      else
        DrawBalloon(backBitmap.Canvas, rcRect, ptsTip, FProps^.ShadowDepth,
          clBlack, clBlack);
    end;
    DrawBalloon(backBitmap.Canvas, rcRect, ptsTip, 0,
      FBackColor, FBorderColor);
    StrPCopy(szHint, Caption);
    backBitmap.Canvas.Font := Canvas.Font;
    backBitmap.Canvas.Brush.Style := bsClear;
    DrawText(backBitmap.Canvas.Handle, szHint, Length(Caption), rcText,
      DT_LEFT or DT_NOPREFIX or DT_WORDBREAK);
    Canvas.Draw(0, 0, backBitmap);

  finally
    backBitmap.Free;
    drawBitmap.Free;
    maskBitmap.Free;
  end;
end;

procedure TBalloonWindow.WMEraseBkgnd(var Message: TWMEraseBkgnd);
begin
  Message.Result := 1;
end;

procedure TBalloonWindow.WMShowWindow(var Message: TWmShowWindow);
begin
  inherited;
  if not Message.Show then begin
    BalloonHwnd := 0;
    if HookID <> 0 then begin
      UnhookWindowsHookEx(HookID);
      HookID := 0;
    end;
  end;
end;

{ *************** TBalloonHintWindow *************** }
constructor TBalloonHintWindow.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FProps := HintProps;
end;

{$IFNDEF WIN32}
function HintHookProc(Code: Integer; wParam: Word; lParam: Longint): Longint; export;
{$ELSE}
function HintHookProc(Code: Integer; wParam: Longint; lParam: Longint): Longint; stdcall;
{$ENDIF}
var
  msg: PMsg;
  r, rUpdate, rBalloon: TRect;
  p: TPoint;
begin
  if Code >= 0 then begin
    msg := PMsg(lParam);
    case msg^.message of
      wm_NCLButtonDown, wm_NCRButtonDown, wm_NCMButtonDown,
      wm_LButtonDown, wm_RButtonDown, wm_MButtonDown:
        Application.CancelHint;

{$IFNDEF WIN32}
      wm_MouseMove:
        if MouseHasMoved then
          Application.CancelHint
        else if not Assigned(SetWindowRgn) then
          MouseHasMoved := True;
{$ENDIF}

      wm_Paint:
        if (msg^.HWnd <> BalloonHWnd)
          and (bbHideOnPaint in HintProps^.Behavior) then begin
          GetUpdateRect(msg^.HWnd, rUpdate, False);
          p.x := rUpdate.Left;
          p.y := rUpdate.Top;
          ClientToScreen(msg^.HWnd, p);
          rUpdate.Left := p.x;
          rUpdate.Top := p.y;
          p.x := rUpdate.Right;
          p.y := rUpdate.Bottom;
          ClientToScreen(msg^.HWnd, p);
          rUpdate.Right := p.x;
          rUpdate.Bottom := p.y;

          GetWindowRect(BalloonHWnd, rBalloon);
{$IFNDEF WIN32}
          if IntersectRect(r, rUpdate, rBalloon) <> 0 then
            Application.CancelHint;
{$ELSE}
          if IntersectRect(r, rUpdate, rBalloon) then
            Application.CancelHint;
{$ENDIF}
        end;
    end;
  end;
  result := CallNextHookEx(HookID, Code, wParam, lParam);
end;

procedure TBalloonHintWindow.ActivateHint(Rect: TRect; const AHint: string);
var
  v: TVertPosition;
  h: THorzPosition;
  FontHandle: HFont;
  bkColor, txColor: TColor;
  rcRect, rcText, r: TRect;
  ptsTip: array[0..2] of TPoint;
  pt: TPoint;
  hBalloonRgn, hShadowRgn, hTotalRgn: HRgn;
begin
{$IFDEF POPUP}
  if BalloonHWnd <> 0 then begin
    Application.CancelHint;
    Exit;
  end;
{$ENDIF}

  if (bbNoShowMouseDown in FProps^.Behavior) and IsMouseButtonDown then begin
    Application.CancelHint;
    Exit;
  end;

  Caption := AHint;

  case FProps^.Style of
    hsDefault:
      begin
        Canvas.Font := DefaultHintFont;
        FBackColor := Application.HintColor;
        FBorderColor := clWindowFrame;
      end;
    hsCustom:
      begin
        Canvas.Font := FProps^.Font;
        FBackColor := FProps^.Color;
        FBorderColor := FProps^.BorderColor;
      end;
    hsSystem:
      begin
        SetSystemToolTipProps(FontHandle, Canvas.Font.PixelsPerInch, bkColor, txColor);
        Canvas.Font.Handle := FontHandle;
        Canvas.Font.Color := txColor;
        FBackColor := bkColor;
        FBorderColor := clWindowFrame;
      end;
  end;

  CalcBounds;
  GetCursorPos(pt);
  FBalloonPosition := FProps^.Position;

  r := ClientRect;
  AdjustPositionToPoint(r, pt);
  PositionToHorzVert(FBalloonPosition, v, h);

  if r.Top + Height > Screen.Height then
    v := vpAbove;
  if r.Top < 0 then
    v := vpBelow;
  if r.Left + Width > Screen.Width then
    h := hpLeft;
  if r.Left < 0 then
    h := hpRight;

  FBalloonPosition := HorzVertToPosition(v, h);
  if FBalloonPosition <> FProps^.Position then
  begin
    r := ClientRect;
    AdjustPositionToPoint(r, pt);
  end;

  SetWindowPos(Handle, HWND_TOPMOST, r.Left, r.Top, 0,
    0, SWP_SHOWWINDOW or SWP_NOACTIVATE or SWP_NOSIZE);
  if not (bbUseRegions in FProps^.Behavior) then begin
{$IFNDEF WIN32}
    if Assigned(SetWindowRgn) then
      SetWindowRgn(Handle, 0, True);
    HookID := SetWindowsHookEx(wh_GetMessage, HintHookProc, HInstance, GetCurrentTask);
{$ELSE}
    HookID := SetWindowsHookEx(wh_GetMessage, HintHookProc, HInstance, GetCurrentThreadID);
    SetWindowRgn(Handle, 0, True);
{$ENDIF}
    MouseHasMoved := False;
    BalloonHWnd := Handle;
  end
  else begin
    CalcDrawMetrics(rcText, rcRect, ptsTip);
    if FProps^.ShadowDepth > 0 then
      hShadowRgn := CreateBalloonRegion(rcRect, ptsTip, FProps^.ShadowDepth)
    else
      hShadowRgn := 0;
    hBalloonRgn := CreateBalloonRegion(rcRect, ptsTip, 0);
    if hShadowRgn <> 0 then begin
      hTotalRgn := CreateRectRgn(0, 0, 1, 1);
      CombineRgn(hTotalRgn, hBalloonRgn, hShadowRgn, RGN_OR);
      DeleteObject(hBalloonRgn);
      DeleteObject(hShadowRgn);
      SetWindowRgn(Handle, hTotalRgn, True);
    end
    else
      SetWindowRgn(Handle, hBalloonRgn, True);
  end;
end;

{$IFDEF POPUP}
{ *************** TBalloonPopupWindow *************** }

procedure TBalloonPopupWindow.WMShowWindow(var Message: TWmShowWindow);
begin
  inherited;
  if not Message.Show then begin
    FProps := nil;
    PopupProps := nil;
  end;
end;

function PopupHookProc(Code: Integer; wParam: Word; lParam: Longint): Longint; export;
var
  msg: PMsg;
  r, rUpdate, rBalloon: TRect;
  p: TPoint;
begin
  if Code >= 0 then begin
    msg := PMsg(lParam);
    case msg^.message of
      wm_KeyDown, wm_SysKeyDown, wm_ActivateApp,
      wm_NCLButtonDown, wm_NCRButtonDown, wm_NCMButtonDown,
      wm_LButtonDown, wm_RButtonDown, wm_MButtonDown:
        PopupWindow.Hide;
      wm_Paint:
        if (msg^.HWnd <> BalloonHWnd)
          and (bbHideOnPaint in FProps^.Behavior) then begin
          GetUpdateRect(msg^.HWnd, rUpdate, False);
          p.x := rUpdate.Left;
          p.y := rUpdate.Top;
          ClientToScreen(msg^.HWnd, p);
          rUpdate.Left := p.x;
          rUpdate.Top := p.y;
          p.x := rUpdate.Right;
          p.y := rUpdate.Bottom;
          ClientToScreen(msg^.HWnd, p);
          rUpdate.Right := p.x;
          rUpdate.Bottom := p.y;

          GetWindowRect(BalloonHWnd, rBalloon);
          if IntersectRect(r, rUpdate, rBalloon) <> 0 then
            PopupWindow.Hide;
        end;
    end;
  end;
  CallNextHookEx(HookID, Code, wParam, lParam);
end;

procedure TBalloonPopupWindow.ActivatePopup(ctl: TControl; const AHint: string);
var
  pt: TPoint;
  r: TRect;
  v: TVertPosition;
  h: THorzPosition;
begin
  FProps := PopupProps;
  Caption := AHint;

  CalcBounds;
  pt.x := ctl.ClientOrigin.x + (ctl.Width div 2);
  pt.y := ctl.ClientOrigin.y + (ctl.Height div 2);
  FBalloonPosition := FProps^.Position;

  r := ClientRect;
  AdjustPositionToPoint(r, pt);
  PositionToHorzVert(FBalloonPosition, v, h);

  if r.Top + Height > Screen.Height then
    v := vpAbove;
  if r.Top < 0 then
    v := vpBelow;
  if r.Left + Width > Screen.Width then
    h := hpLeft;
  if r.Left < 0 then
    h := hpRight;

  FBalloonPosition := HorzVertToPosition(v, h);
  if FBalloonPosition <> FProps^.Position then
  begin
    r := ClientRect;
    AdjustPositionToPoint(r, pt);
  end;

  SetWindowPos(Handle, HWND_TOPMOST, r.Left, r.Top, 0,
    0, SWP_SHOWWINDOW or SWP_NOACTIVATE or SWP_NOSIZE);
  BalloonHWnd := Handle;
  HookID := SetWindowsHookEx(wh_MsgFilter, PopupHookProc, HInstance, GetCurrentTask);
end;
{$ENDIF}

{ *************** TBalloonBase *************** }
constructor TBalloonBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FProps.Font := TFont.Create;
  Position := bpAboveRight;
  ShadowDepth := 8;
  ShadowStyle := ssShaded;
  Shape := bsRoundRect;
  MaxWidth := -4;
  Color := Application.HintColor;
  Style := hsDefault;
  Behavior := [bbNoShowMouseDown, bbUseRegions, bbHideOnPaint];
end;

destructor TBalloonBase.Destroy;
begin
  FProps.Font.Free;
  inherited Destroy;
end;

function TBalloonBase.GetBorderColor: TColor;
begin
  Result := FProps.BorderColor;
end;

procedure TBalloonBase.SetBorderColor(value: TColor);
begin
  FProps.BorderColor := value;
end;

function TBalloonBase.GetColor: TColor;
begin
  Result := FProps.Color;
end;

procedure TBalloonBase.SetColor(value: TColor);
begin
  FProps.Color := value;
end;

function TBalloonBase.GetFont: TFont;
begin
  Result := FProps.Font;
end;

procedure TBalloonBase.SetFont(value: TFont);
begin
  FProps.Font.Assign(value);
end;

function TBalloonBase.GetMaxWidth: Integer;
begin
  Result := FProps.MaxWidth;
end;

procedure TBalloonBase.SetMaxWidth(value: Integer);
begin
  if value < Screen.Width then
    FProps.MaxWidth := value
  else
    FProps.MaxWidth := Screen.Width;
  SetMaxWidthPixels;
end;

procedure TBalloonBase.SetMaxWidthPixels;
begin
  if MaxWidth < 0 then
    FProps.MaxWidthPixels := Screen.Width div Abs(MaxWidth)
  else
    FProps.MaxWidthPixels := MaxWidth;
end;

function TBalloonBase.GetMaxWidthPixels: Integer;
begin
  Result := FProps.MaxWidthPixels;
end;

function TBalloonBase.GetBehavior: TBalloonBehaviors;
begin
  Result := FProps.Behavior;
end;

procedure TBalloonBase.SetBehavior(value: TBalloonBehaviors);
begin
{$IFNDEF WIN32}
  if bbUseRegions in value  then begin
    if not Assigned(SetWindowRgn) then
      value := value - [bbUseRegions];
  end;
{$ENDIF}
  FProps.Behavior := value;
end;

function TBalloonBase.GetPosition: TBalloonPosition;
begin
  Result := FProps.Position;
end;

procedure TBalloonBase.SetPosition(value: TBalloonPosition);
begin
  FProps.Position := value;
end;

function TBalloonBase.GetShadowDepth: TShadowDepth;
begin
  Result := FProps.ShadowDepth;
end;

procedure TBalloonBase.SetShadowDepth(value: TShadowDepth);
begin
  FProps.ShadowDepth := value;
end;

function TBalloonBase.GetShadowStyle: TBalloonShadowStyle;
begin
  Result := FProps.ShadowStyle;
end;

procedure TBalloonBase.SetShadowStyle(value: TBalloonShadowStyle);
begin
  FProps.ShadowStyle := value;
end;

function TBalloonBase.GetShape: TBalloonShape;
begin
  Result := FProps.Shape;
end;

procedure TBalloonBase.SetShape(value: TBalloonShape);
begin
  FProps.Shape := value;
end;

function TBalloonBase.GetStyle: THintStyle;
begin
  Result := FProps.Style;
end;

procedure TBalloonBase.SetStyle(value: THintStyle);
begin
{$IFNDEF WIN32}
  if (value = hsSystem) and not (csDesigning in ComponentState) then begin
    if not Assigned(RegQueryValueEx) then
      value := hsDefault;
  end;
{$ENDIF}
  FProps.Style := value;
end;

{ *************** TBalloonHint *************** }
constructor TBalloonHint.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  HintProps := @FProps;
  Active := True;
end;

destructor TBalloonHint.Destroy;
begin
  HintProps := nil;
  Active := False;
  inherited Destroy;
end;

procedure TBalloonHint.SetActive(value: Boolean);
var
  OldShowHint: Boolean;
begin
  FActive := value;
  if not (csDesigning in ComponentState) and
    not (csDestroying in Application.ComponentState) then begin
    OldShowHint := Application.ShowHint;
    Application.ShowHint := False;
    if value then
      HintWindowClass := TBalloonHintWindow
    else
      HintWindowClass := THintWindow;
    Application.ShowHint := OldShowHint;
  end;
end;

{$IFDEF POPUP}
{ *************** TBalloonPopup *************** }
procedure TBalloonPopup.ShowPopup(PopupText: string; Control: TControl);
begin
  if Assigned(PopupProps) then
    PopupWindow.Hide;
  PopupProps := @FProps;
  if not Assigned(PopupWindow) then
      PopupWindow := TBalloonPopupWindow.Create(Owner);
  PopupWindow.ActivatePopup(Control, PopupText);
end;

{$ENDIF}

{ *************  Misc. routines **************** }
procedure CreatePatternBitmap;
var
  i, x, y: Integer;
begin
  FPatBitmap := TBitmap.Create;
  with FPatBitmap do
  begin
    Width := 8;
    Height := 8;
    Canvas.FillRect(Rect(0, 0, 8, 8));
    for i := 0 to 64 do begin
      if i mod 2 = 0 then begin
        x := i mod 8;
        y := i div 8;
        if y mod 2 = 1 then Inc(x);
        Canvas.Pixels[x, y] := clBlack;
      end;
    end;
  end;
end;

procedure DoneBalloon; far;
begin
{$IFDEF POPUP}
  if Assigned(PopupWindow) then
    PopupWindow.Free;
{$ENDIF}

  FPatBitmap.Free;
end;

initialization
  CreatePatternBitmap;
  AddExitProc(DoneBalloon);
end.
