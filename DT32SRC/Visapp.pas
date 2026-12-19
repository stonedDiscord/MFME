unit VisApp;

interface

uses
  SysUtils, WinTypes, WinProcs, Messages, Classes, Graphics, Controls,
  Forms;

type
  TVisualApp = class(TComponent)
  private
    FHelpFile: string;
    FHintColor: TColor;
    FHintPause: Integer;
    FIcon: TIcon;
    FTitle: string;
    FUpdateFormatSettings: Boolean;
    FShowMainForm: Boolean;
    FHintShortPause: Integer;
    FHintHidePause: Integer;
    { Properties and Events to set at design time}
    function GetHelpFile: string;
    procedure SetHelpFile(value: string);
    function GetHintColor: TColor;
    procedure SetHintColor(value: TColor);
    function GetHintPause: Integer;
    procedure SetHintPause(value: Integer);
    function GetIcon: TIcon;
    procedure SetIcon(value: TIcon);
    function GetTitle: string;
    procedure SetTitle(value: string);
    function GetOnActivate: TNotifyEvent;
    procedure SetOnActivate(value: TNotifyEvent);
    function GetOnDeactivate: TNotifyEvent;
    procedure SetOnDeactivate(value: TNotifyEvent);
    function GetOnException: TExceptionEvent;
    procedure SetOnException(value: TExceptionEvent);
    function GetOnIdle: TIdleEvent;
    procedure SetOnIdle(value: TIdleEvent);
    function GetOnHelp: THelpEvent;
    procedure SetOnHelp(value: THelpEvent);
    function GetOnHint: TNotifyEvent;
    procedure SetOnHint(value: TNotifyEvent);
    function GetOnMessage: TMessageEvent;
    procedure SetOnMessage(value: TMessageEvent);
    function GetOnMinimize: TNotifyEvent;
    procedure SetOnMinimize(value: TNotifyEvent);
    function GetOnRestore: TNotifyEvent;
    procedure SetOnRestore(value: TNotifyEvent);
    function GetOnShowHint: TShowHintEvent;
    procedure SetOnShowHint(value: TShowHintEvent);
{$IFDEF WIN32}
    function GetUpdateFormatSettings: Boolean;
    procedure SetUpdateFormatSettings(value: Boolean);
    function GetShowMainForm: Boolean;
    procedure SetShowMainForm(value: Boolean);
    function GetHintShortPause: Integer;
    procedure SetHintShortPause(value: Integer);
    function GetHintHidePause: Integer;
    procedure SetHintHidePause(value: Integer);
{$ENDIF}
  published
    property HelpFile: string read GetHelpFile write SetHelpFile;
    property HintColor: TColor read GetHintColor write SetHintColor;
    property HintPause: Integer read GetHintPause write SetHintPause;
    property Icon: TIcon read GetIcon write SetIcon;
    property Title: string read GetTitle write SetTitle;
    property OnActivate: TNotifyEvent read GetOnActivate write SetOnActivate;
    property OnDeactivate: TNotifyEvent read GetOnDeactivate write SetOnDeactivate;
    property OnException: TExceptionEvent read GetOnException write SetOnException;
    property OnIdle: TIdleEvent read GetOnIdle write SetOnIdle;
    property OnHelp: THelpEvent read GetOnHelp write SetOnHelp;
    property OnHint: TNotifyEvent read GetOnHint write SetOnHint;
    property OnMessage: TMessageEvent read GetOnMessage write SetOnMessage;
    property OnMinimize: TNotifyEvent read GetOnMinimize write SetOnMinimize;
    property OnRestore: TNotifyEvent read GetOnRestore write SetOnRestore;
    property OnShowHint: TShowHintEvent read GetOnShowHint write SetOnShowHint;
{$IFDEF WIN32}
    property UpdateFormatSettings: Boolean read GetUpdateFormatSettings
      write SetUpdateFormatSettings;
    property ShowMainForm: Boolean read GetShowMainForm write SetShowMainForm;
    property HintShortPause: Integer read GetHintShortPause write SetHintShortPause;
    property HintHidePause: Integer read GetHintHidePause write SetHintHidePause;
{$ENDIF}
  end;

implementation

function TVisualApp.GetHelpFile: string;
begin
  if csDesigning in ComponentState then
      Result := FHelpFile
  else
      Result := Application.HelpFile;
end;

procedure TVisualApp.SetHelpFile(value: string);
begin
  if csDesigning in ComponentState then
    FHelpFile := value
  else
    Application.HelpFile := value;
end;

function TVisualApp.GetHintColor: TColor;
begin
  if csDesigning in ComponentState then
    Result := FHintColor
  else
    Result := Application.HintColor;
end;

procedure TVisualApp.SetHintColor(value: TColor);
begin
  if csDesigning in ComponentState then
    FHintColor := value
  else
    Application.HintColor := value;
end;

function TVisualApp.GetHintPause: Integer;
begin
  if csDesigning in ComponentState then
    Result := FHintPause
  else
    Result := Application.HintPause;
end;

procedure TVisualApp.SetHintPause(value: Integer);
begin
  if csDesigning in ComponentState then
    FHintPause := value
  else
    Application.HintPause := value;
end;

function TVisualApp.GetIcon: TIcon;
begin
  if csDesigning in ComponentState then
    Result := FIcon
  else
    Result := Application.Icon;
end;

procedure TVisualApp.SetIcon(value: TIcon);
begin
  if csDesigning in ComponentState then
    FIcon := value
  else
    Application.Icon := value;
end;

function TVisualApp.GetTitle: string;
begin
  if csDesigning in ComponentState then
    Result := FTitle
  else
    Result := Application.Title;
end;

procedure TVisualApp.SetTitle(value: string);
begin
  if csDesigning in ComponentState then
    FTitle := value
  else
    Application.Title := value;
end;

function TVisualApp.GetOnActivate: TNotifyEvent;
begin
  Result := Application.OnActivate;
end;

procedure TVisualApp.SetOnActivate(value: TNotifyEvent);
begin
  Application.OnActivate := value;
end;

function TVisualApp.GetOnDeactivate: TNotifyEvent;
begin
  Result := Application.OnDeactivate;
end;

procedure TVisualApp.SetOnDeactivate(value: TNotifyEvent);
begin
  Application.OnDeactivate := value;
end;

function TVisualApp.GetOnException: TExceptionEvent;
begin
  Result := Application.OnException;
end;

procedure TVisualApp.SetOnException(value: TExceptionEvent);
begin
  Application.OnException := value;
end;

function TVisualApp.GetOnIdle: TIdleEvent;
begin
  Result := Application.OnIdle;
end;

procedure TVisualApp.SetOnIdle(value: TIdleEvent);
begin
  Application.OnIdle := value;
end;

function TVisualApp.GetOnHelp: THelpEvent;
begin
  Result := Application.OnHelp;
end;

procedure TVisualApp.SetOnHelp(value: THelpEvent);
begin
  Application.OnHelp := value;
end;

function TVisualApp.GetOnHint: TNotifyEvent;
begin
  Result := Application.OnHint;
end;

procedure TVisualApp.SetOnHint(value: TNotifyEvent);
begin
  Application.OnHint := value;
end;

function TVisualApp.GetOnMessage: TMessageEvent;
begin
  Result := Application.OnMessage;
end;

procedure TVisualApp.SetOnMessage(value: TMessageEvent);
begin
  Application.OnMessage := value;
end;

function TVisualApp.GetOnMinimize: TNotifyEvent;
begin
  Result := Application.OnMinimize;
end;

procedure TVisualApp.SetOnMinimize(value: TNotifyEvent);
begin
  Application.OnMinimize := value;
end;

function TVisualApp.GetOnRestore: TNotifyEvent;
begin
  Result := Application.OnRestore;
end;

procedure TVisualApp.SetOnRestore(value: TNotifyEvent);
begin
  Application.OnRestore := value;
end;

function TVisualApp.GetOnShowHint: TShowHintEvent;
begin
  Result := Application.OnShowHint;
end;

procedure TVisualApp.SetOnShowHint(value: TShowHintEvent);
begin
  Application.OnShowHint := value;
end;

{$IFDEF WIN32}
function TVisualApp.GetUpdateFormatSettings: Boolean;
begin
  if csDesigning in ComponentState then
    Result := FUpdateFormatSettings
  else
    Result := Application.UpdateFormatSettings;
end;

procedure TVisualApp.SetUpdateFormatSettings(value: Boolean);
begin
  if csDesigning in ComponentState then
    FUpdateFormatSettings := value
  else
    Application.UpdateFormatSettings := value;
end;

function TVisualApp.GetShowMainForm: Boolean;
begin
  if csDesigning in ComponentState then
    Result := FShowMainForm
  else
    Result := Application.ShowMainForm;
end;

procedure TVisualApp.SetShowMainForm(value: Boolean);
begin
  if csDesigning in ComponentState then
    FShowMainForm := value
  else
    Application.ShowMainForm := value;
end;

function TVisualApp.GetHintShortPause: Integer;
begin
  if csDesigning in ComponentState then
    Result := FHintShortPause
  else
    Result := Application.HintShortPause;
end;

procedure TVisualApp.SetHintShortPause(value: Integer);
begin
  if csDesigning in ComponentState then
    FHintShortPause := value
  else
    Application.HintShortPause := value;
end;

function TVisualApp.GetHintHidePause: Integer;
begin
  if csDesigning in ComponentState then
    Result := FHintHidePause
  else
    Result := Application.HintHidePause;
end;

procedure TVisualApp.SetHintHidePause(value: Integer);
begin
  if csDesigning in ComponentState then
    FHintHidePause := value
  else
    Application.HintHidePause := value;
end;

{$ENDIF}

end.
