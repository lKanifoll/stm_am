program BootLoaderSTM32;

uses
  Forms,
  MainFormUnit in 'MainFormUnit.pas' {MainForm},
  UnitSelectSectors in 'UnitSelectSectors.pas' {FormSelectSectors};

{$R *.res}

begin
  Application.Initialize;
  Application.CreateForm(TMainForm, MainForm);
  Application.CreateForm(TFormSelectSectors, FormSelectSectors);
  Application.Run;
end.
