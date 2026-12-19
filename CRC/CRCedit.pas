unit CRCedit;

interface
uses
  Classes, ExptIntf, DsgnIntf, CRCdlg, SysUtils,
  CRCcomp, Controls, Windows, Dialogs;
//--------------------------------------------------
//--------------------------------------------------
type
  TCRCcompEditor=class(TDefaultEditor)
    function GetVerbCount:Integer;override;
    function GetVerb(Index:Integer):string;override;
    procedure ExecuteVerb(Index:Integer);override;
  end;

procedure Register;

implementation
//--------------------------------------------------
//-------------------------------------------------
function TCRCcompEditor.GetVerbCount:Integer;
begin
  Result:=1;
end; { function GetVerbCount }
//--------------------------------------------------
function TCRCcompEditor.GetVerb(Index:Integer):string;
begin
  Result:='&Update CRC';
end; { function GetVerb }
//--------------------------------------------------
procedure TCRCcompEditor.ExecuteVerb(Index:Integer);
var
  Dlg:TCRCcompDlg;
begin
  Dlg:=TCRCcompDlg.CreateWithInfo(Component);
  try
    Dlg.ShowModal;
  finally
    Dlg.Release;
  end;
end; { procedure ExecuteVerb }
//--------------------------------------------------
procedure Register;
begin
  RegisterComponents('RAS', [TrasCRC]);
  RegisterComponentEditor(TrasCRC,TCRCcompEditor);
end; { procedure Register }
//--------------------------------------------------

end.
