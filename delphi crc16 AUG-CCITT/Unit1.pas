unit Unit1;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs, StdCtrls, Buttons, ExtCtrls;



type
  TForm1 = class(TForm)
    Edit1: TEdit;
    Label1: TLabel;
    RadioGroup1: TRadioGroup;
    BitBtn1: TBitBtn;
    Edit2: TEdit;
    Label2: TLabel;
    BitBtn2: TBitBtn;
    Label3: TLabel;
    Label4: TLabel;
    procedure BitBtn2Click(Sender: TObject);
    procedure BitBtn1Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  Form1: TForm1;

implementation

{$R *.dfm}
uses crc16_osdp;


// -----------------------------------------------------------------------------
function HexToInt(s: string): integer;
var
  tempt: string;
  i: integer;
begin

  tempt := '';

  if s = '' then
  begin
    result:=0;
    exit;
  end;

  for i := 1 to Length(s) do
  begin
    tempt := tempt + IntToHex(Ord(s[i]), 2);
  end;

  result := StrToInt('$' + tempt);

end;
// -----------------------------------------------------------------------------



procedure TForm1.BitBtn2Click(Sender: TObject);
begin
  edit2.SelectAll;
  edit2.CopyToClipboard();
end;

procedure TForm1.BitBtn1Click(Sender: TObject);
var st:string;
    sttemp:string;
    arr:array[0..511] of byte;
    iii:integer;
    array_length:integer;

    crc:word;

    InputFactor:word;
begin

  if Edit1.Text='' then exit;

  if self.RadioGroup1.ItemIndex<>0 then
  begin
    messageBox(handle,'ASCII-вариант не реализован', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
    exit;
  end;



  InputFactor:=2;// по 2 символа в байте

  st:=edit1.Text;

  iii:=1;
  array_length:=0;
  while iii<length(st) do
  begin
    arr[array_length]:=StrToInt('$'+copy(st,iii,InputFactor));


    inc(array_length);
    inc(iii,InputFactor);
  end;


  crc:=Calc_CRC16_OSDP(arr,array_length);

  // crc в строку
  sttemp:=inttohex(crc,2);

  if length(sttemp)<4
  then for iii:=1 to 4-length(sttemp) do
         sttemp:='0'+sttemp;


              // перевернем, чтобы было LSB MSB
  edit2.Text:=copy(sttemp,3,2)+copy(sttemp,1,2);




end;

end.
