unit Unit1;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs, StdCtrls;

type
  TForm1 = class(TForm)
    Edit1: TEdit;
    Label1: TLabel;
    Button1: TButton;
    Edit2: TEdit;
    Button2: TButton;
    Edit3: TEdit;
    OpenDialog1: TOpenDialog;
    SaveDialog1: TSaveDialog;
    Button3: TButton;
    Label2: TLabel;
    procedure FormCreate(Sender: TObject);
    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure Button3Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  Form1: TForm1;

implementation

{$R *.dfm}

procedure TForm1.FormCreate(Sender: TObject);
begin
    opendialog1.InitialDir := ExtractFilePath(ParamStr(0));
    savedialog1.InitialDir := ExtractFilePath(ParamStr(0));
end;

procedure TForm1.Button1Click(Sender: TObject);
begin
  opendialog1.FileName :=  opendialog1.InitialDir + '\test';
  if opendialog1.Execute
  then begin
         edit2.Text:=opendialog1.FileName;
       end;
end;

procedure TForm1.Button2Click(Sender: TObject);
begin
  opendialog1.FileName :=  opendialog1.InitialDir + '\test2';
  if savedialog1.Execute
  then begin
         edit3.Text:=savedialog1.FileName;
       end;

end;

procedure TForm1.Button3Click(Sender: TObject);
const MAX_BUF_SIZE = 256;
var
    f:textfile;
    f_out:textfile;
    st:string;
    subst:string;

    twobyte:array[1..2] of byte;
    onebyte:byte;

    new_offset:word;
    err:integer;

    offset:word;

    iii:integer;

    Global_Offset:word;

    adr_long:longword;

    recordtype:byte;

    lng:byte;
    cs, cs_calc:byte;



    buf:array[0..(MAX_BUF_SIZE-1)] of byte;

    is_edit:boolean;

    err_calc:integer;

    line_count:integer;




    datastring:string;



begin



  if edit2.Text = '' then begin messageBox(handle,'Исходный файл не выбран', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  if edit3.Text = '' then begin messageBox(handle,'Конечный файл не выбран', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
////////////  if edit1.Text = '' then begin messageBox(handle,'Смещение не выбрано', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  if not FileExists(edit2.Text) then begin messageBox(handle,'Исходный файл отсутствует', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

//////////  val('$'+edit1.Text,new_offset,err);
/////////  if err<>0 then begin messageBox(handle,'Смещение неверное', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  label2.Caption:='';

  err_calc:=0;

  assignfile(f,edit2.Text);
  reset(f);

  assignfile(f_out,edit3.Text);
  rewrite(f_out);


  line_count:=0;

  while not EOF(f) do
  begin
    inc(line_count) ;


    is_edit:=true;
    readln(f,st);
    if st[1] = ':'
    then begin
           // РАЗМЕР
           subst:='$'+copy(st,2,2);
           val(subst,lng,err);
           if err<>0 then begin inc(err_calc); continue; end;

           // OFFSET ADDR
           subst:='$'+copy(st,4,2);
           val(subst,twobyte[2],err);
           if err<>0 then begin inc(err_calc); continue; end;

           subst:='$'+copy(st,6,2);
           val(subst,twobyte[1],err);
           if err<>0 then begin inc(err_calc); continue; end;

           move(twobyte,offset,2);

           // TYPE
           subst:='$'+copy(st,8,2);
           val(subst,recordtype,err);
           if err<>0 then begin inc(err_calc); continue; end;


           // ----------------------------------------------------


          // тут основное

          if recordtype = 0
          then begin



                 // DATA
                 datastring:=copy(st,10,length(st)-1-2-4-2-2);
                 if (datastring = 'FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF')
                 then begin
                        is_edit:=false;
                      end;


               end;// 0

{
          if recordtype = 4
          then begin
                 subst:='$'+copy(st,10,4);
                 val(subst,Global_Offset,err);
                 if err<>0 then begin continue; end;

               end;
}
{
          if recordtype = 5
          then begin
                 subst:='$'+copy(st,10,8);
                 val(subst,adr_long,err);
                 if err<>0 then begin inc(err_calc); continue; end;

                 adr_long:= adr_long + new_offset;

                 subst:=inttohex(adr_long,2);

                 is_edit:=true;
                 st[10]:=subst[1];
                 st[11]:=subst[2];
                 st[12]:=subst[3];
                 st[13]:=subst[4];
                 st[14]:=subst[5];
                 st[15]:=subst[6];
                 st[16]:=subst[7];



               end;
}
          {
          // ----------------- когда уже все подделали - надо КС поменять ------
          if (is_edit)
          then begin
                 // DATA
                 for iii:=1 to lng do
                 begin
                   subst:='$'+copy(st,10+(2*(iii-1)),2);
                   val(subst,onebyte,err);
                   if err<>0 then  begin inc(err_calc); break; end;;
                   buf[iii-1]:=onebyte;
                 end;
                if err<>0 then continue;

               // OFFSET ADDR
               subst:='$'+copy(st,4,2);
               val(subst,twobyte[2],err);
               if err<>0 then begin inc(err_calc);continue; end;

               subst:='$'+copy(st,6,2);
               val(subst,twobyte[1],err);
               if err<>0 then begin inc(err_calc); continue; end;

               move(twobyte,offset,2);


               // Подсчет контрольной суммы -------------------------
               cs_calc:=lng+LOBYTE(offset)+HIBYTE(offset)+recordtype;
               for iii:=1 to lng do
                 cs_calc:=cs_calc+buf[iii-1];

               cs_calc:=(not cs_calc) + 1;


              // КС
              subst:=inttohex(cs_calc,2);

              st[2+2+4+2+lng*2]   :=subst[1];
              st[2+2+4+2+lng*2 +1]:=subst[2];

            end;
            }

           // пишем
           if (is_edit) then writeln(f_out,st);
         end;// :

  end; // while

  closefile(f);
  closefile(f_out);

  label2.Caption:='Строк в файле: ' + inttostr(line_count);
  if err_calc<>0 then messageBox(handle,PANSICHAR('Ошибок: ' + inttostr(err_calc)) , 'Ошибка',MB_OK+MB_ICONEXCLAMATION);

end;

end.
