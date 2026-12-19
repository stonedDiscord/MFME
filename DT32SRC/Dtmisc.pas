unit Dtmisc;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Controls, StdCtrls,
  Forms, ExtCtrls, Graphics, DTUtil, Menus;

type
  TDozer = class(TComponent)
  private
    FTimer: TTimer;
    FDozeTime: Longint;
    FAwake: Boolean;
    FInterval: Word;
    FDozeLength: Word;
    FOnTimer: TNotifyEvent;
    FOnWakeUp: TNotifyEvent;
    procedure SetDozeLength(value: Word);
    procedure SetInterval(value: Word);
    procedure ResolveDozeInterval;
    procedure TimerProc(Sender: TObject);
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure DozeFor(ADozeLength: Word);
    procedure Doze;
  published
    property DozeLength: Word read FDozeLength write SetDozeLength default 0;
    property Interval: Word read FInterval write SetInterval default 0;
    property OnTimer: TNotifyEvent read FOnTimer write FOnTimer;
    property OnWakeUp: TNotifyEvent read FOnWakeUp write FOnWakeUp;
  end;

  TTiledBitmap = class(TGraphicControl)
    FBitmap: TBitmap;
    procedure SetBitmap(value: TBitmap);
    procedure BitmapChange(Sender: TObject);
    procedure UpdateControlStyle;
  protected
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property Align;
    property DragCursor;
    property DragMode;
    property Bitmap: TBitmap read FBitmap write SetBitmap;
    property Enabled;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property Visible;
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;

  TFountainFill = class(TGraphicControl)
  private
    FDrawOnScreen: Boolean;
    FFromColor: TColor;
    FSteps: Integer;
    FStyle: TFountainStyle;
    FToColor: TColor;
    FUsePalette: Boolean;
    FPalette: HPalette;
    procedure FreePalette;
    procedure SetDrawOnScreen(value: Boolean);
    procedure SetFromColor(value: TColor);
    procedure SetSteps(value: Integer);
    procedure SetStyle(value: TFountainStyle);
    procedure SetToColor(value: TColor);
    procedure SetUsePalette(value: Boolean);
    procedure WMEraseBkgnd(var Message: TWmEraseBkgnd); message WM_ERASEBKGND;
  protected
    procedure Paint; override;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property Align;
    property DragCursor;
    property DragMode;
    property DrawOnScreen: Boolean read FDrawOnScreen write SetDrawOnScreen default False;
    property Enabled;
    property FromColor: TColor read FFromColor write SetFromColor default clAqua;
    property ParentShowHint;
    property PopupMenu;
    property ShowHint;
    property Steps: Integer read FSteps write SetSteps default 20;
    property Style: TFountainStyle read FStyle write SetStyle default fsHorizontal;
    property ToColor: TColor read FToColor write SetToColor default clBlack;
    property UsePalette: Boolean read FUsePalette write SetUsePalette default True;
    property Visible;
    property OnClick;
    property OnDblClick;
    property OnDragDrop;
    property OnDragOver;
    property OnEndDrag;
    property OnMouseDown;
    property OnMouseMove;
    property OnMouseUp;
  end;

  TFComboBox = class(TComboBox)
  private
    procedure FixRightClick;
  protected
    procedure CreateHandle; override;
  end;

  TFocusPanel = class(TPanel)
  protected
    procedure MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer); override;
  public
    constructor Create(AOwner: TComponent); override;
  published
    property TabStop default True;
    property OnKeyDown;
    property OnKeyPress;
    property OnKeyUp;
  end;

  TCustomHintWindow = class(THintWindow)
  private
    procedure CMFontChanged(var Message: TMessage); message CM_FONTCHANGED;
{$IFDEF WIN32}
  protected
    procedure Paint; override;
{$ENDIF}
  public
    procedure ActivateHint(Rect: TRect; const AHint: string); override;
    constructor Create(AOwner: TComponent); override;
  end;

  TCustomHint = class(TComponent)
  private
    FActive: Boolean;
    FColor: TColor;
    FFont: TFont;
    FMaxWidth: Integer;
    FStyle: THintStyle;
    procedure SetActive(value: Boolean);
    procedure SetColor(value: TColor);
    procedure SetFont(value: TFont);
    procedure SetStyle(value: THintStyle);
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
    procedure HintWindowSetup;
    function GetMaxWidthPixels: Integer;
  published
    property Active: Boolean read FActive write SetActive default True;
    property Color: TColor read FColor write SetColor;
    property Font: TFont read FFont write SetFont;
    property MaxWidth: Integer read FMaxWidth write FMaxWidth default -4;
    property Style: THintStyle read FStyle write SetStyle default hsDefault;
  end;

implementation

var
  OldComboEditProc: TFarProc;
  CustomHint: TCustomHint;
  CustomHintWindow: TCustomHintWindow;

constructor TDozer.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FDozeLength := 0;
  FInterval := 0;
  FTimer := TTimer.Create(Self);
  FTimer.OnTimer := TimerProc;
  FTimer.Enabled := False;
end;

destructor TDozer.Destroy;
begin
  if Assigned(FTimer) then FTimer.Free;
  inherited Destroy;
end;

procedure TDozer.DozeFor(ADozeLength: Word);
begin
  DozeLength := ADozeLength;
  Doze;
end;

procedure TDozer.Doze;
begin
  if Assigned(FTimer) then begin
    if FTimer.Enabled then Exit;  {Reentrancy!}
    if Interval = 0 then
      FTimer.Interval := DozeLength
    else
      FTimer.Interval := Interval;
    FDozeTime := GetTickCount;
    FTimer.Enabled := True;
    FAwake := False;
    repeat
      Application.ProcessMessages;
    until FAwake;
    if Assigned(FOnWakeUp) then FOnWakeUp(Self);
  end;
end;

procedure TDozer.TimerProc(Sender: TObject);
begin
  if Assigned(FOnTimer) then FOnTimer(Self);
  if (FDozeTime + FDozeLength) <= GetTickCount then begin
    FAwake := True;
    FTimer.Enabled := False;
  end;
end;

procedure TDozer.SetDozeLength(value: Word);
begin
  if (FDozeLength <> value) then begin
    FDozeLength := value;
    ResolveDozeInterval;
  end;
end;

procedure TDozer.SetInterval(value: Word);
begin
  if (FInterval <> value) then begin
    FInterval := value;
    ResolveDozeInterval;
  end;
end;

procedure TDozer.ResolveDozeInterval;
begin
  if (FInterval > FDozeLength) and (FDozeLength > 0) then
    FInterval := FDozeLength;
end;

constructor TTiledBitmap.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  Height := 50;
  Width := 50;
  FBitmap := TBitmap.Create;
  FBitmap.OnChange := BitmapChange;
end;

destructor TTiledBitmap.Destroy;
begin
  FBitmap.Free;
  inherited Destroy;
end;

procedure TTiledBitmap.Paint;
begin
  if not FBitmap.Empty then
    TileBitmap(Canvas, FBitmap, ClientRect)
  else if csDesigning in ComponentState then begin
    Canvas.Pen.Style := psDash;
    Canvas.Brush.Style := bsClear;
    Canvas.Rectangle(0, 0, Width, Height);
  end;
end;

procedure TTiledBitmap.UpdateControlStyle;
begin
  if not FBitmap.Empty then
    ControlStyle := ControlStyle + [csOpaque]
  else
    ControlStyle := ControlStyle - [csOpaque];
end;

procedure TTiledBitmap.SetBitmap(value: TBitmap);
begin
  FBitmap.Assign(value);
  UpdateControlStyle;
end;

procedure TTiledBitmap.BitmapChange(Sender: TObject);
begin
  Invalidate;
  UpdateControlStyle;
end;

constructor TFountainFill.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  Width := 50;
  Height := 50;
  FDrawOnScreen := False;
  FFromColor := clAqua;
  FSteps := 20;
  FStyle := fsHorizontal;
  FToColor := clBlack;
  ControlStyle := ControlStyle + [csOpaque];
  FPalette := 0;
  FUsePalette := True;
end;

destructor TFountainFill.Destroy;
begin
  FreePalette;
  inherited Destroy;
end;

procedure TFountainFill.FreePalette;
begin
  if FPalette <> 0 then begin
    DeleteObject(FPalette);
    FPalette := 0;
  end;
end;

procedure TFountainFill.Paint;
begin
  if UsePalette and (FPalette = 0) then
    FPalette := CreateFountainFillPalette(FromColor, ToColor, Steps);
  DrawFountainFill(Canvas, FromColor, ToColor, Steps, Style, Height, Width,
    FPalette, DrawOnScreen);
end;

procedure TFountainFill.WMEraseBkgnd(var Message: TWmEraseBkgnd);
begin
  Message.Result := 1;
end;

procedure TFountainFill.SetDrawOnScreen(value: Boolean);
begin
  if FDrawOnScreen <> Value then
    FDrawOnScreen := Value;
end;

procedure TFountainFill.SetFromColor(value: TColor);
begin
  if FFromColor <> value then begin
    FFromColor := value;
    FreePalette;
    Refresh;
  end;
end;

procedure TFountainFill.SetSteps(value: Integer);
begin
  if value < 1 then
    value := 1
  else if value > 255 then
    value := 255;
  if FSteps <> value then begin
    FSteps := value;
    FreePalette;
    Refresh;
  end;
end;

procedure TFountainFill.SetStyle(value: TFountainStyle);
begin
  if FStyle <> value then begin
    FStyle := value;
    Refresh;
  end;
end;

procedure TFountainFill.SetToColor(value: TColor);
begin
  if FToColor <> value then begin
    FToColor := value;
    FreePalette;
    Refresh;
  end;
end;

procedure TFountainFill.SetUsePalette(value: Boolean);
begin
  if FUsePalette <> value then begin
    FUsePalette := value;
    FreePalette;
    Refresh;
  end;
end;

{ This window procedure fixes the right-click menu for Windows 95.  Under
  Windows 95, right-clicking the edit box in a combo box will display a
  standard menu which includes Undo, Cut, Copy, etc.  We want our popup menu to
  appear instead so we forward the message to the parent window which will be
  the combo box. }
function ComboEditProc(Window: HWnd; msg: Word; wp: Word; lp: Longint): Longint; export;
begin
  case Msg of
    WM_RBUTTONDOWN, WM_RBUTTONUP:
      Result := CallWindowProc(
        TFarProc(GetWindowLong(GetParent(Window), GWL_WNDPROC)),
        Window, msg, wp, lp);
    else
      Result := CallWindowProc(OldComboEditProc, Window, msg, wp, lp);
  end;
end;

procedure TFComboBox.FixRightClick;
var
  Window: HWnd;
begin
  if HiByte(LoWord(GetVersion)) > 11 then begin
    Window := GetWindow(Handle, GW_CHILD);
    if Window <> 0 then
      OldComboEditProc := TFarProc(SetWindowLong(Window, GWL_WNDPROC,
        Longint(@ComboEditProc)));
  end;
end;

procedure TFComboBox.CreateHandle;
begin
  if WindowHandle = 0 then begin
    inherited CreateHandle;
    if (Handle <> 0) and ((Style = csDropDown) or (Style = csSimple)) then
      FixRightClick;
  end;
end;

constructor TFocusPanel.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  TabStop := True;
end;

procedure TFocusPanel.MouseDown(Button: TMouseButton; Shift: TShiftState; X, Y: Integer);
begin
  inherited MouseDown(Button, Shift, X, Y);
  if not (csDesigning in ComponentState) and CanFocus and (Button = mbLeft) then
    SetFocus;
end;

constructor TCustomHintWindow.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  CustomHintWindow := Self;
  CustomHint.HintWindowSetup;
end;

{$IFDEF WIN32}
procedure TCustomHintWindow.Paint;
var
  R: TRect;
begin
  R := ClientRect;
  Inc(R.Left, 1);
  DrawText(Canvas.Handle, PChar(Caption), -1, R, DT_LEFT or DT_NOPREFIX or
    DT_WORDBREAK);
end;
{$ENDIF}

procedure TCustomHintWindow.CMFontChanged(var Message: TMessage);
begin
  inherited;
  Canvas.Font := Font;
  Width := Canvas.TextWidth(Caption) + 6;
  Height := Canvas.TextHeight(Caption) + 4;
end;

procedure TCustomHintWindow.ActivateHint(Rect: TRect; const AHint: string);
var
  CHint: array[0..255] of Char;
  r: TRect;
  MaxWidth: Integer;
begin
  CustomHint.HintWindowSetup;
  MaxWidth := CustomHint.GetMaxWidthPixels;
  if MaxWidth > Screen.Width then
    MaxWidth := Screen.Width;
  r := Bounds(0, 0, MaxWidth, 0);
  DrawText(Canvas.Handle, StrPCopy(CHint, AHint), -1, r,
    DT_CALCRECT or DT_LEFT or DT_WORDBREAK or DT_NOPREFIX);
  OffsetRect(r, Rect.left, Rect.top);
  Inc(r.right, 6);
  Inc(r.bottom, 5);
  Rect := r;
  inherited ActivateHint(Rect, AHint);
end;

constructor TCustomHint.Create(AOwner: TComponent);
begin
  CustomHint := Self;
  FStyle := hsDefault;
  inherited Create(AOwner);
  Active := True;
  FColor := Application.HintColor;
  FFont := TFont.Create;
  FFont.Name := 'MS Sans Serif';
  FFont.Size := 8;
  FMaxWidth := -4;
end;

destructor TCustomHint.Destroy;
begin
  if Assigned(FFont) then FFont.Free;
  Active := False;
  inherited Destroy;
end;

procedure TCustomHint.HintWindowSetup;
var
  FontHandle: HFont;
  bkColor, txColor: TColor;
begin
  if Assigned(CustomHintWindow) then begin
    case FStyle of
      hsDefault:
        begin
          CustomHintWindow.Color := Application.HintColor;
          CustomHintWindow.Font.Assign(DefaultHintFont);
        end;
      hsCustom:
        begin
          CustomHintWindow.Color := FColor;
          CustomHintWindow.Font.Assign(Font);
        end;
      hsSystem:
        begin
          SetSystemToolTipProps(FontHandle,
            CustomHintWindow.Canvas.Font.PixelsPerInch, bkColor, txColor);
          CustomHintWindow.Color := bkColor;
          CustomHintWindow.Font.Handle := FontHandle;
          CustomHintWindow.Font.Color := txColor;
        end;
    end;
  end;
end;

function TCustomHint.GetMaxWidthPixels: Integer;
begin
  if FMaxWidth < 0 then
    Result := Screen.Width div Abs(FMaxWidth)
  else if FMaxWidth = 0 then
    Result := Screen.Width
  else
    Result := FMaxWidth;
end;

procedure TCustomHint.SetActive(value: Boolean);
var
  OldShowHint: Boolean;
begin
  FActive := value;
  if not (csDesigning in ComponentState) and
    not (csDestroying in Application.ComponentState) then begin
    OldShowHint := Application.ShowHint;
    Application.ShowHint := False;
    if value then
      HintWindowClass := TCustomHintWindow
    else
      HintWindowClass := THintWindow;
    Application.ShowHint := OldShowHint;
  end;
end;

procedure TCustomHint.SetColor(value: TColor);
begin
  if value <> FColor then begin
    FColor := value;
    HintWindowSetup;
  end;
end;

procedure TCustomHint.SetFont(value: TFont);
begin
  FFont.Assign(value);
  HintWindowSetup;
end;

procedure TCustomHint.SetStyle(value: THintStyle);
begin
{$IFNDEF WIN32}
  if (value = hsSystem) and not (csDesigning in ComponentState) then begin
    if not Assigned(RegQueryValueEx) then
      value := hsDefault;
  end;
{$ENDIF}
  FStyle := value;
  HintWindowSetup;
end;

end.
