unit Custbtn;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms, Dialogs, StdCtrls, Menus, DTUtil;

type

  TButtonBase = class(TButton)
  private
    FCanvas: TCanvas;
    FEraseBackground: Boolean;
    FIsDown: Boolean;
    procedure SetIsDown(value: Boolean);
    procedure SetEraseBackground(value: Boolean);
    procedure CNMeasureItem(var Message: TWMMeasureItem); message CN_MEASUREITEM;
    procedure CNDrawItem(var Message: TWMDrawItem); message CN_DRAWITEM;
    procedure WMLButtonDblClk(var Message: TWMLButtonDblClk); message WM_LBUTTONDBLCLK;
    procedure WMEraseBkgnd(var Message: TWmEraseBkgnd); message WM_ERASEBKGND;
  protected
    procedure Paint; virtual; abstract;
    procedure SetButtonStyle(ADefault: Boolean); override;
    procedure CreateParams(var Params: TCreateParams); override;
    property Canvas: TCanvas read FCanvas;
    property IsDown: Boolean read FIsDown;
    property EraseBackground: Boolean read FEraseBackground write SetEraseBackground default False;
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  end;

  TODButton = class(TButtonBase)
  private
    FOnPaint: TNotifyEvent;
  protected
    procedure Paint; override;
  public
    property Canvas;
    property IsDown;
  published
    property Color;
    property Ctl3D;
    property EraseBackground;
    property ParentCtl3D;
    property OnPaint: TNotifyEvent read FOnPaint write FOnPaint;
  end;

  TShadowButton = class(TButtonBase)
  private
    FBitmap: TBitmap;
    FBorderColor: TColor;
    FFaceColor: TColor;
    FShadowColor: TColor;
    FShadowOffset: Integer;
    FTextAlignment: TAlignment;
    procedure SetBitmap(value: TBitmap);
    procedure SetBorderColor(value: TColor);
    procedure SetFaceColor(value: TColor);
    procedure SetShadowColor(value: TColor);
    procedure SetShadowOffset(value: Integer);
    procedure SetTextAlignment(value: TAlignment);
    procedure BitmapChange(Sender: TObject);
  protected
    procedure Paint; override;
    procedure DoPaint(cvs: TCanvas);
  public
    constructor Create(AOwner: TComponent); override;
    destructor Destroy; override;
  published
    property Bitmap: TBitmap read FBitmap write SetBitmap;
    property BorderColor: TColor read FBorderColor write SetBorderColor default clBlack;
    property FaceColor: TColor read FFaceColor write SetFaceColor default clWhite;
    property ShadowColor: TColor read FShadowColor write SetShadowColor default clBtnShadow;
    property ShadowOffset: Integer read FShadowOffset write SetShadowOffset default 4;
    property TextAlignment: TAlignment read FTextAlignment write SetTextAlignment
      default taCenter;
  end;

implementation

constructor TButtonBase.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FCanvas := TCanvas.Create;
  FEraseBackground := False;
end;

destructor TButtonBase.Destroy;
begin
  FCanvas.Free;
  inherited Destroy;
end;

procedure TButtonBase.CreateParams(var Params: TCreateParams);
begin
  inherited CreateParams(Params);
  with Params do Style := Style or BS_OWNERDRAW;
end;

procedure TButtonBase.SetButtonStyle(ADefault: Boolean);
begin
  Invalidate;
end;

procedure TButtonBase.CNMeasureItem(var Message: TWMMeasureItem);
begin
  inherited;
  with Message.MeasureItemStruct^ do
  begin
    itemWidth := Width;
    itemHeight := Height;
  end;
end;

procedure TButtonBase.CNDrawItem(var Message: TWMDrawItem);
begin
  FCanvas.Handle := Message.DrawItemStruct^.hDC;
  FCanvas.Font := Font;
  FCanvas.Brush.Color := Color;
  FIsDown := Message.DrawItemStruct^.itemState and ODS_SELECTED <> 0;
  Paint;
  FCanvas.Handle := 0;
end;

procedure TButtonBase.SetIsDown(value: Boolean);
begin
  if FIsDown <> Value then begin
    FIsDown := Value;
    Invalidate;
  end;
end;

procedure TButtonBase.WMLButtonDblClk(var Message: TWMLButtonDblClk);
begin
  Perform(WM_LBUTTONDOWN, Message.Keys, Longint(Message.Pos));
end;

procedure TButtonBase.WMEraseBkgnd(var Message: TWmEraseBkgnd);
begin
  if FEraseBackground then
    inherited
  else
    Message.Result := 1;
end;

procedure TButtonBase.SetEraseBackground(value: Boolean);
begin
  if FEraseBackground <> value then begin
    FEraseBackground := value;
    if FEraseBackground then
      ControlStyle := ControlStyle - [csOpaque]
    else
      ControlStyle := ControlStyle + [csOpaque];
  end;
end;

procedure TODButton.Paint;
var
  CCaption: array[0..255] of Char;
  r: TRect;
begin
  if csDesigning in ComponentState then begin
    FCanvas.Brush.Style := bsSolid;
    FCanvas.FillRect(ClientRect);
    FCanvas.Pen.Style := psDash;
    FCanvas.Brush.Style := bsClear;
    FCanvas.Rectangle(0, 0, Width, Height);
    r := ClientRect;
    DrawText(FCanvas.Handle, StrPCopy(CCaption, Caption), -1, r,
      DT_LEFT or DT_WORDBREAK);
  end
  else
    if Assigned(FOnPaint) then FOnPaint(Self);
end;

constructor TShadowButton.Create(AOwner: TComponent);
begin
  inherited Create(AOwner);
  FBitmap := TBitmap.Create;
  FBitmap.OnChange := BitmapChange;
  FBorderColor := clBlack;
  FFaceColor := clWhite;
  FShadowColor := clBtnShadow;
  FShadowOffset := 4;
  FTextAlignment := taCenter;
end;

destructor TShadowButton.Destroy;
begin
  FBitmap.Free;
  inherited Destroy;
end;

procedure TShadowButton.BitmapChange(Sender: TObject);
begin
  Invalidate;
end;

procedure TShadowButton.DoPaint(cvs: TCanvas);
var
  r, tr: TRect;
  CCaption: array[0..255] of Char;
  ABorderColor, AFaceColor: TColor;
  AlignFlag: Word;
begin
  cvs.Font := Font;
  if Enabled then begin
    ABorderColor := BorderColor;
    AFaceColor := FaceColor;
  end
  else begin
    ABorderColor := ScaleColor(BorderColor, 50);
    AFaceColor := ScaleColor(FaceColor, 50);
    cvs.Font.Color := ScaleColor(Font.Color, 50);
  end;
  cvs.Brush.Color := Color;

  cvs.FillRect(ClientRect);

  r := Rect(ShadowOffset, ShadowOffset, Width, Height);
  if not IsDown then begin
    cvs.Pen.Style := psClear;
    cvs.Brush.Color := ShadowColor;
    cvs.FillRect(r);
    OffsetRect(r, -ShadowOffset, -ShadowOffset);
    cvs.Pen.Style := psSolid;
  end;
  cvs.Brush.Color := AFaceColor;
  cvs.Pen.Color := ABorderColor;
  cvs.Rectangle(r.left, r.top, r.right, r.bottom);
  InflateRect(r, -1, -1);
  if Default then begin
    cvs.Rectangle(r.left, r.top, r.right, r.bottom);
    InflateRect(r, -1, -1);
  end;

  if not FBitmap.Empty then
    TileBitmap(cvs, FBitmap, r);

  if Focused then begin
    InflateRect(r, -2, -2);
    cvs.DrawFocusRect(r);
    InflateRect(r, -2, -2);
  end
  else
    InflateRect(r, -4, -4);

  case TextAlignment of
    taLeftJustify:  AlignFlag := DT_LEFT;
    taCenter:       AlignFlag := DT_CENTER;
    taRightJustify: AlignFlag := DT_RIGHT;
  end;

  tr := r;
  DrawText(cvs.Handle, StrPCopy(CCaption, Caption), -1, tr,
    AlignFlag or DT_WORDBREAK or DT_CALCRECT);

  OffsetRect(tr, 0, ((r.bottom - r.top) div 2) - ((tr.bottom - tr.top) div 2));

  tr.left := r.left;
  if (tr.top < r.top) then tr.top := r.top;
  tr.right := r.right;
  if (tr.bottom > r.bottom) then tr.bottom := r.bottom;
  cvs.Brush.Style := bsClear;
  DrawText(cvs.Handle, StrPCopy(CCaption, Caption), -1, tr,
    AlignFlag or DT_WORDBREAK);
  cvs.Brush.Style := bsSolid;
end;

procedure TShadowButton.Paint;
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

procedure TShadowButton.SetBitmap(value: TBitmap);
begin
  FBitmap.Assign(value);
end;

procedure TShadowButton.SetBorderColor(value: TColor);
begin
  if FBorderColor <> value then begin
    FBorderColor := value;
    Invalidate;
  end;
end;

procedure TShadowButton.SetFaceColor(value: TColor);
begin
  if FFaceColor <> value then begin
    FFaceColor := value;
    Invalidate;
  end;
end;

procedure TShadowButton.SetShadowColor(value: TColor);
begin
  if FShadowColor <> value then begin
    FShadowColor := value;
    Invalidate;
  end;
end;

procedure TShadowButton.SetShadowOffset(value: Integer);
begin
  if value < 0 then value := 0;
  if FShadowOffset <> value then begin
    FShadowOffset := value;
    Invalidate;
  end;
end;

procedure TShadowButton.SetTextAlignment(value: TAlignment);
begin
  if FTextAlignment <> value then begin
    FTextAlignment := value;
    Invalidate;
  end;
end;

end.
