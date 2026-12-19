unit DTUtil;

interface

uses WinTypes, WinProcs, Classes, Graphics, Controls, SysUtils, ShellApi;

type
TFountainStyle = (fsHorizontal, fsVertical, fsCircular);
THintStyle = (hsDefault, hsCustom, hsSystem);
{$IFDEF WIN32}
TLogFont16 = packed record
  lfHeight: SmallInt;
  lfWidth: SmallInt;
  lfEscapement: SmallInt;
  lfOrientation: SmallInt;
  lfWeight: SmallInt;
  lfItalic: Byte;
  lfUnderline: Byte;
  lfStrikeOut: Byte;
  lfCharSet: Byte;
  lfOutPrecision: Byte;
  lfClipPrecision: Byte;
  lfQuality: Byte;
  lfPitchAndFamily: Byte;
  lfFaceName: array[0..lf_FaceSize - 1] of Char;
end;
{$ENDIF}

function LeftStr(s: string; cnt: Integer): string;
function Mid(s: string; idx, cnt: Integer): string;
function RightStr(s: string; cnt: Integer): string;
function LTrim(s: string): string;
function RTrim(s: string): string;
{$IFNDEF WIN32}
function Trim(s: string): string;
{$ENDIF}

function ScaleNum(value, limit, percent: Integer): Integer;
function ScaleColor(color: TColor; HowMuch: Integer): TColor;
function ScaleRGB(color: TColor; HowMuch: Integer): TColor;
function GetColorStep(FromColor, ToColor: TColor; Steps, Step: Integer): TColor;
function CreateFountainFillPalette(FromColor, ToColor: TColor; Steps: Integer): HPalette;
procedure DrawFountainFill(Canvas: TCanvas; FromColor, ToColor: TColor;
  Steps: Integer; Style: TFountainStyle; Height, Width: Integer;
  Palette: HPalette; DrawOnCanvas: Boolean);
procedure TileBitmap(Canvas: TCanvas; Bitmap: TBitmap; Bounds: TRect);

procedure SetSystemToolTipProps(var Handle: HFont; FontPixelsPerInch: Integer;
  var BackColor, TextColor: TColor);

var
{$IFNDEF WIN32}
  RegQueryValueEx: function(Key: Longint; lpszValueName: PChar;
    var lpdwReserved, lpdwType: Longint; lpbData: Pointer;
    var lpcbData: Longint): Longint;

  SetWindowRgn: function(Window: HWnd; Rgn: HRgn; Redraw: Boolean): Integer;
{$ENDIF}

  DefaultHintFont: TFont;

{$IFNDEF WIN32}
const
  HKEY_CURRENT_USER = $80000001;
  COLOR_INFOTEXT = 23;
  COLOR_INFOBK = 24;
{$ENDIF}

implementation

function LeftStr(s: string; cnt: Integer): string;
begin
  Result := Copy(s, 1, cnt);
end;

function Mid(s: string; idx, cnt: Integer): string;
begin
  Result := Copy(s, idx, cnt);
end;

function RightStr(s: string; cnt: Integer): string;
begin
  if cnt > Length(s) then
    Result := s
  else
    Result := Copy(s, (Length(s) - cnt) + 1, cnt);
end;

{$IFNDEF WIN32}
function LTrim(s: string): string;
var
  i: Integer;
begin
  i := 1;
  while (i <= Length(s)) and (s[i] = ' ') do
    Inc(i);
  Result := Copy(s, i, 256);
end;

function RTrim(s: string): string;
var
  j: Integer;
begin
  j := Length(s);
  while (j > 0) and (s[j] = ' ') do
    Dec(j);
  Result := Copy(s, 1, j);
end;

function Trim(s: string): string;
var
  i, j: Integer;
begin
  i := 1;
  while (i <= Length(s)) and (s[i] = ' ') do
    Inc(i);
  j := Length(s);
  while (j > 0) and (s[j] = ' ') do
    Dec(j);
  Result := Copy(s, i, (j - i) + 1);
end;

{$ELSE}

function LTrim(s: string): string;
begin
  Result := TrimLeft(s);
end;

function RTrim(s: string): string;
begin
  Result := TrimRight(s);
end;

{$ENDIF}

function ScaleNum(value, limit, percent: Integer): Integer;
begin
  Result := value + (((limit - value) * percent) div 100);
end;

function ScaleColor(color: TColor; HowMuch: Integer): TColor;
begin
  Result := ScaleRGB(ColorToRGB(color), HowMuch);
end;

function ScaleRGB(color: TColor; HowMuch: Integer): TColor;
var
  percent, limit: Integer;
begin
  percent := Abs(HowMuch);
  if HowMuch > 0 then
    limit := 255
  else
    limit := 0;
  Result := RGB(ScaleNum(GetRValue(color), limit, percent),
                ScaleNum(GetGValue(color), limit, percent),
                ScaleNum(GetBValue(color), limit, percent));
end;

function GetColorStep(FromColor, ToColor: TColor; Steps, Step: Integer): TColor;
var
  fR, fG, fB: Byte;  {from RGB}
  sR, sG, sB: Integer; {step RGB}
begin
  fR := GetRValue(FromColor);
  fG := GetGValue(FromColor);
  fB := GetBValue(FromColor);
  sR := GetRValue(ToColor) - fR;
  sG := GetGValue(ToColor) - fG;
  sB := GetBValue(ToColor) - fB;
  Result := RGB(fR + MulDiv(Step, sR, Steps - 1),
                           fG + MulDiv(Step, sG, Steps - 1),
                           fB + MulDiv(Step, sB, Steps - 1));
end;

function CreateFountainFillPalette(FromColor, ToColor: TColor; Steps: Integer): HPalette;
var
  i, AllocSize: Integer;
  Palette: HPalette;
  LogPalette: PLogPalette;
  CurColor: TColor;
begin
  Palette := 0;

  AllocSize := SizeOf(TLogPalette) + ((Steps + 1)* SizeOf(TPaletteEntry));
  LogPalette := AllocMem(AllocSize);

  if LogPalette <> nil then begin
    LogPalette^.palVersion:=$0300;
    LogPalette^.palNumEntries := Steps;

    FromColor := ColorToRGB(FromColor);
    ToColor := ColorToRGB(ToColor);
    CurColor := FromColor;

    for i := 0 to Steps do begin
      LogPalette^.palPalEntry[i].peRed := GetRValue(CurColor);
      LogPalette^.palPalEntry[i].peGreen := GetGValue(CurColor);
      LogPalette^.palPalEntry[i].peBlue := GetBValue(CurColor);
      if (Steps < 2) or (FromColor = ToColor) then
        begin
          Result := 0;
          Exit;
        end;
      CurColor := GetColorStep(FromColor, ToColor, Steps, i);
    end;

    Palette := CreatePalette(LogPalette^);
    FreeMem(LogPalette, AllocSize);
  end;

  Result := Palette;
end;

procedure DoDrawFountainFill(Canvas: TCanvas; FromColor, ToColor: TColor;
  Steps: Integer; Style: TFountainStyle; Height, Width: Integer; Palette: HPalette);
var
  i: Integer;
  r: TRect;
  Size, curSize, StepsToGo: Integer;
  Color: TColor;
  OldPenStyle: TPenStyle;
  OldBrushColor: TColor;
  OldBrushStyle: TBrushStyle;
begin
  OldPenStyle := Canvas.Pen.Style;
  OldBrushColor := Canvas.Brush.Color;
  OldBrushStyle := Canvas.Brush.Style;
  Canvas.Brush.Style := bsSolid;

  if (Steps < 2) or (ColorToRGB(FromColor) = ColorToRGB(ToColor)) then begin
    Canvas.Brush.Color := FromColor;
    Canvas.FillRect(Rect(0, 0, Width, Height));
    Canvas.Brush.Color := OldBrushColor;
    Exit;
  end;

  FromColor := ColorToRGB(FromColor);
  ToColor := ColorToRGB(ToColor);

  Canvas.Pen.Style := psClear;
  case Style of
    fsHorizontal:
      begin
        r.left := 0;
        r.right := Width;
      end;
    fsVertical:
      begin
        r.top := 0;
        r.bottom := Height;
      end;
    fsCircular:
      begin
        StepsToGo := Steps;
        Size := Round(SqRt(Sqr(Height * 1.0) + Sqr(Width * 1.0)) + 0.5);
      end;
  end;
  for i := 0 to Steps do begin
    Color := GetColorStep(FromColor, ToColor, Steps, i);
    if Palette <> 0 then
      Color := Color or $02000000;
    Canvas.Brush.Color := Color;

    case Style of
      fsHorizontal, fsVertical:
        begin
          if Style = fsHorizontal then begin
            r.top := MulDiv(i, Height, Steps);
            r.bottom := MulDiv(i + 1, Height, Steps);
          end
          else begin
            r.left := MulDiv(i, Width, Steps);
            r.right := MulDiv(i + 1, Width, Steps);
          end;
          Canvas.FillRect(r);
        end;
      fsCircular:
        begin
          curSize := MulDiv(StepsToGo, Size, Steps);
          r.left := (Width div 2) - (curSize div 2);
          r.top := (Height div 2) - (curSize div 2);
          r.right := r.left + curSize;
          r.bottom := r.top + curSize;
          Canvas.Ellipse(r.left, r.top, r.right, r.bottom);
          Dec(StepsToGo);
        end;
    end;
  end;
  Canvas.Pen.Style := OldPenStyle;
  Canvas.Brush.Color := OldBrushColor;
  Canvas.Brush.Style := OldBrushStyle;
end;

function SetCanvasPalette(Canvas: TCanvas; Palette: HPalette): HPalette;
begin
  if Palette <> 0 then
    begin
      Result := SelectPalette(Canvas.Handle, Palette, False);
      RealizePalette(Canvas.Handle);
    end
  else
    Result := 0
end;

procedure DrawFountainFill(Canvas: TCanvas; FromColor, ToColor: TColor;
  Steps: Integer; Style: TFountainStyle; Height, Width: Integer; Palette: HPalette;
  DrawOnCanvas: Boolean);
var
  DrawBitmap: TBitmap;
  OldPalette: HPalette;
begin
  if not DrawOnCanvas then
    try
      try
        DrawBitmap := TBitmap.Create;
        DrawBitmap.Width := Width;
        DrawBitmap.Height := Height;
        OldPalette := SetCanvasPalette(DrawBitmap.Canvas, Palette);
        DoDrawFountainFill(DrawBitmap.Canvas, FromColor, ToColor, Steps, Style,
          Height, Width, Palette);
        SetCanvasPalette(DrawBitmap.Canvas, OldPalette);
        Canvas.CopyMode := cmSrcCopy;
        SetCanvasPalette(Canvas, Palette);
        Canvas.Draw(0, 0, DrawBitmap);
      finally
        DrawBitmap.Free;
      end;
    except
      on EOutOfResources do
        DrawOnCanvas := True;
    end;
  if DrawOnCanvas then begin
    SetCanvasPalette(Canvas, Palette);
    DoDrawFountainFill(Canvas, FromColor, ToColor, Steps, Style,
      Height, Width, Palette);
  end;
end;

procedure TileBitmap(Canvas: TCanvas; Bitmap: TBitmap; Bounds: TRect);
var
  i, j, x, y, rows, cols, rw, rh, bw, bh, w, h: Integer;
begin
  rw := Bounds.right - Bounds.left;
  rh := Bounds.bottom - Bounds.top;
  bw := Bitmap.Width;
  bh := Bitmap.Height;

  rows := rh div bh;
  if ((rh mod bh) > 0) or (rows = 0) then
    Inc(rows);

  cols := rw div bw;
  if ((rw mod bw) > 0) or (cols = 0) then
    Inc(cols);

  x := Bounds.left;
  y := Bounds.top;
  for i := 1 to rows do begin
    if (y + bh) <= rh then
      h := bh
    else
      h := rh - (bh * (i - 1));
    for j := 1 to cols do begin
      if (x + bw) <= rw then
        w := bw
      else
        w := rw - (bw * (j - 1));
      Canvas.CopyRect(Rect(x, y, x + w, y + h), Bitmap.Canvas, Rect(0, 0, w, h));
      Inc(x, bw);
    end;
    x := Bounds.left;
    Inc(y, bh);
  end;
end;

procedure CreateDefaultHintFont;
begin
  DefaultHintFont := TFont.Create;
  DefaultHintFont.Name := 'MS Sans Serif';
  DefaultHintFont.Size := 8;
end;

procedure DoneDTUtil; far;
begin
  DefaultHintFont.Free;
end;

procedure SetSystemToolTipProps(var Handle: HFont; FontPixelsPerInch: Integer;
  var BackColor, TextColor: TColor);
var
  FontKey: HKey;
  Size: Longint;
{$IFNDEF WIN32}
  LongNULL: Longint absolute 0:0;
{$ELSE}
  LogFont16: TLogFont16;
{$ENDIF}
  LogFont: TLogFont;
begin
  if RegOpenKey(HKEY_CURRENT_USER, 'Control Panel\Desktop\WindowMetrics',
    FontKey) = ERROR_SUCCESS then begin
{$IFNDEF WIN32}
    Size := SizeOf(LogFont);
    RegQueryValueEx(FontKey, 'StatusFont', LongNULL, LongNULL, @LogFont, Size);
{$ELSE}
    Size := 1;
    //  Get the size of the font structure
    RegQueryValueEx(FontKey, 'StatusFont', nil, nil, @LogFont, @Size);
    if Size = SizeOf(LogFont16) then begin
      RegQueryValueEx(FontKey, 'StatusFont', nil, nil, @LogFont16, @Size);
      LogFont.lfHeight := LogFont16.lfHeight;
      LogFont.lfWidth := LogFont16.lfWidth;
      LogFont.lfEscapement := LogFont16.lfEscapement;
      LogFont.lfOrientation := LogFont16.lfOrientation;
      LogFont.lfWeight := LogFont16.lfWeight;
      LogFont.lfItalic := LogFont16.lfItalic;
      LogFont.lfUnderline := LogFont16.lfUnderline;
      LogFont.lfStrikeOut := LogFont16.lfStrikeOut;
      LogFont.lfCharSet := LogFont16.lfCharSet;
      LogFont.lfOutPrecision := LogFont16.lfOutPrecision;
      LogFont.lfClipPrecision := LogFont16.lfClipPrecision;
      LogFont.lfQuality := LogFont16.lfQuality;
      LogFont.lfPitchAndFamily := LogFont16.lfPitchAndFamily;
      StrCopy(LogFont.lfFaceName, LogFont16.lfFaceName);
    end
    else
        RegQueryValueEx(FontKey, 'StatusFont', nil, nil, @LogFont, @Size);
{$ENDIF}
    RegCloseKey(FontKey);
    LogFont.lfHeight := (LogFont.lfHeight * -1) * FontPixelsPerInch div 72;
    Handle := CreateFontIndirect(LogFont);
  end;
  TextColor := GetSysColor(COLOR_INFOTEXT);
  BackColor := GetSysColor(COLOR_INFOBK);
end;


{$IFNDEF WIN32}
var
  hLib: THandle;
{$ENDIF}
initialization
{$IFNDEF WIN32}
  hLib := LoadLibrary('krnl386.exe');
  @RegQueryValueEx := GetProcAddress(hLib, 'RegQueryValueEx');
  FreeLibrary(hLib);
  hLib := LoadLibrary('user.exe');
  @SetWindowRgn := GetProcAddress(hLib, 'SetWindowRgn');
  FreeLibrary(hLib);
{$ENDIF}
  CreateDefaultHintFont;
  AddExitProc(DoneDTUtil);
end.
