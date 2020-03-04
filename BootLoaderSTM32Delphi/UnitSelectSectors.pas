unit UnitSelectSectors;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs, StdCtrls, Grids, ExtCtrls, ComCtrls;

type
  TFormSelectSectors = class(TForm)
    ButtonSelect: TButton;
    ButtonCancel: TButton;
    Edit1: TEdit;
    Edit2: TEdit;
    UpDown1: TUpDown;
    Label1: TLabel;
    Label2: TLabel;
    UpDown2: TUpDown;
    procedure ButtonCancelClick(Sender: TObject);
    procedure ButtonSelectClick(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  FormSelectSectors: TFormSelectSectors;

implementation
uses variables;

{$R *.dfm}


procedure TFormSelectSectors.ButtonCancelClick(Sender: TObject);
begin
  need_sector:=false;
  close;
end;

procedure TFormSelectSectors.ButtonSelectClick(Sender: TObject);
begin
  Page_start := Updown1.position;
  Page_stop  := Updown2.position;
  need_sector:=true;;
  close;
end;

end.
