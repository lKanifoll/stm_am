{


                             ПРОЕКТ "BootloaderSTM32"


}


unit MainFormUnit;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs,  Menus , variables,
  StdCtrls, ExtCtrls, ComCtrls, Buttons,
  Grids, jpeg,  registry,
  inifiles , printers , Clipbrd, Gauges,

  bootloader

  ;

const

   SLEEP_WAIT_THREAD = 0;//250;

type
  TMainForm = class(TForm)
    MainMenu1: TMainMenu;
    N1: TMenuItem;
    Timer1: TTimer;
    PopupMenuDelAdmin: TPopupMenu;
    N4: TMenuItem;
    PopupMenuDelEngineer: TPopupMenu;
    MenuItem3: TMenuItem;
    PopupMenuDelOperator: TPopupMenu;
    MenuItem6: TMenuItem;
    N2: TMenuItem;
    Gotomainmenu1: TMenuItem;
    Panel6: TPanel;
    Label57: TLabel;
    LabelInfo: TLabel;
    Timer2: TTimer;
    Panel_port: TPanel;
    Label11: TLabel;
    Label266: TLabel;
    Label267: TLabel;
    LabelTX: TLabel;
    LabelRX: TLabel;
    ComboboxCOMPORT: TComboBox;
    BitBtnSaveSettings: TBitBtn;
    BitBtnRefreshcomport: TBitBtn;
    RadioGroupBaudRate: TRadioGroup;
    Label1: TLabel;
    Memo1: TMemo;
    Label2: TLabel;
    Label3: TLabel;
    Memo2: TMemo;
    Button13: TButton;
    Button14: TButton;
    OpenDialog1: TOpenDialog;
    Panel1: TPanel;
    Panel2: TPanel;
    Panel3: TPanel;
    Button1: TButton;
    Edit1: TEdit;
    Gauge1: TGauge;
    Button2: TButton;
    Button3: TButton;
    Button4: TButton;
    Button5: TButton;
    Button6: TButton;
    Button7: TButton;
    Button8: TButton;
    Button9: TButton;
    Button10: TButton;
    EditADDR: TEdit;
    ButtonStart: TButton;
    LabelSaratov: TLabel;
    ButtonProgramStop: TButton;


    procedure FormCreate(Sender: TObject);

    procedure _REFRESHCOMPORTS();


//    procedure Start_Connection();
    function ComPortAvailable(Port: PChar): Boolean;

    procedure FormClose(Sender: TObject; var Action: TCloseAction);



    procedure Timer1Timer(Sender: TObject);



    procedure Info(s:string;cl:dword);


    procedure SetCaption(s:string);





    procedure BitBtnRefreshcomportClick(Sender: TObject);



    procedure __LoadSettings();
    procedure __SaveSettings();



    procedure BitBtnSaveSettingsClick(Sender: TObject);


    procedure ComSettingsActualization();



    procedure FillHexMemo(mem:TMemo;buf:array of byte; lng:word;beginpacket:integer);
    procedure Button13Click(Sender: TObject);
    procedure Button14Click(Sender: TObject);
    procedure Button5Click(Sender: TObject);
    procedure ButtonStartClick(Sender: TObject);
    procedure Button6Click(Sender: TObject);
    procedure Button3Click(Sender: TObject);
    procedure Button4Click(Sender: TObject);
    procedure Button7Click(Sender: TObject);
    procedure Button8Click(Sender: TObject);
    procedure Button1Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure Button9Click(Sender: TObject);
    procedure ButtonProgramStopClick(Sender: TObject);
    procedure FormCloseQuery(Sender: TObject; var CanClose: Boolean);











  private
    { Private declarations }
  public
    { Public declarations }


  BLoader:CBootloader;

  end;

var
  MainForm: TMainForm;

  Need_Stop_Program:boolean = true;



implementation

uses  UnitSelectSectors,
      com_32,
      mmsystem,
      ShellApi,
      DateUtils ;

{$R *.dfm}
//{$R csada_res.res}



procedure TMainForm.FillHexMemo(mem:TMemo;buf:array of byte; lng:word;beginpacket:integer);
var tmpstring:string;
    addstring:string;
    iii:integer;
begin
 //
  addstring:='';
  for iii:=0 to (lng - 1) do
  begin
    tmpstring:=inttohex(buf[iii],2);
    addstring:=addstring+' 0x'+ tmpstring;
  end;

  // detecting
  //if m_prot<>nil then if m_prot.m_osdp.Started
  //then
  begin

//    addstring:=addstring+' ['+m_prot.m_osdp.DetectOSDPCommand(buf[beginpacket + CMD_POSITION])+']';
  end;
  // ==============================

  mem.Lines.Add(addstring);

end;



procedure TMainForm.Info(s:string;cl:dword);
var color:dword;
begin

// --

  if s='' then LabelInfo.Visible:=false
          else LabelInfo.Visible:=true;


  color:=clGray;

  if (cl=MB_ICONINFORMATION) then color:=clGreen;

  if (cl=MB_ICONEXCLAMATION) then color:=clRed;


  LabelInfo.Color:=color;
  LabelInfo.Caption:='  '+s+'  ';
  LabelInfo.Repaint;
  Application.ProcessMessages;

end;



procedure TMainForm.SetCaption(s:string);
begin
// -------------------------------------

  self.Caption:=s;

  self.LabelSaratov.Caption:=PROGRAMVERSION + ' Saratov';
end;


function TMainForm.ComPortAvailable(Port: PChar): Boolean;
 var
   DeviceName: array[0..80] of Char;
   ComFile: THandle;
begin
   StrPCopy(DeviceName, Port);

   ComFile := CreateFile(DeviceName, GENERIC_READ or GENERIC_WRITE, 0, nil,
     OPEN_EXISTING,
     FILE_ATTRIBUTE_NORMAL, 0);

   Result := ComFile <> INVALID_HANDLE_VALUE;
   CloseHandle(ComFile);
 end;






procedure TMainForm.__LoadSettings();
var _ConfigFile:TiniFile;
    port_str:string;
    baudrate_num:Longword;

    br:TBaudRate;



    ind:word;
begin
//----------------------------
  // _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+ExtractFilename(ParamStr(0))+'.config');
  //  _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+ PROGRAM_INI );

   _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+StringReplace(ExtractFileName(ParamStr(0)),ExtractFileExt(ParamStr(0)),'',[])+'.ini');
   // showmessage(ExtractFilePath(ParamStr(0))+StringReplace(ExtractFileName(ParamStr(0)),ExtractFileExt(ParamStr(0)),'',[])+'.ini');
   port_str:=    _ConfigFile.ReadString('CONNECTION','Port'      ,'FIND');
   baudrate_num:=_ConfigFile.ReadInteger('CONNECTION','BaudRate'  ,9600);
   OSDP_ADDR := _ConfigFile.ReadInteger('OSDP','ADDR' , 1);


   BOOTLOADER_PROTECT_SECTORS_COUNT:=_ConfigFile.ReadInteger('MCU','BOOTLOADER_PROTECT_SECTORS_COUNT'  ,6);
   FLASH_SIZE:=_ConfigFile.ReadInteger('MCU','FLASH_SIZE'  ,262144);
   PAGE_SIZE:=_ConfigFile.ReadInteger('MCU','PAGE_SIZE'  ,2048);




   _ConfigFile.Free;





//----------------  1  ------------
  EditADDR.Text:=IntToStr(OSDP_ADDR);
  

  Port1Settings.Port:=port_str;
  self.ComboboxCOMPORT.Text:=Port1Settings.Port;





  case baudrate_num of
  9600:  begin br:=cbr9600;      ind:=0;  end;
  19200: begin br:=cbr19200;     ind:=1;  end;
  38400: begin br:=cbr38400;     ind:=2;  end;
  57600: begin br:=cbr57600;     ind:=3; end;
  115200:begin br:=cbr115200;    ind:=4; end;
  else   begin br:=cbr9600;      ind:=0;  end;
  end;

  self.RadioGroupBaudRate.ItemIndex:=ind;
  Port1Settings.BaudRate:=br;




  Port1Settings.DataBits:=da8;
  Port1Settings.Parity:=paNone;
  Port1Settings.StopBits:=sb1_0;



end;




















// действия при загрузке приложения
procedure TMainForm.FormCreate(Sender: TObject);
var deltaW:integer;
    deltaH:integer;
    myRect: TGridRect;

    iii:integer;
begin
  DecimalSeparator:='.';
  application.UpdateFormatSettings:=false;



  BLoader:=CBootloader.Create();


//showmessage(Application.ExeName);halt;

{
   self.Width:=Screen.Width;
   self.Top:=0;
   self.Left:=0;
   self.WindowState:=wsMaximized;
}
//   pagecontrol1.ActivePageIndex:=0; // графики
//   pagecontrol3.ActivePageIndex:=0; // первый график

  try
   // mkdir
   //if
//   CreateDir(ExtractFilePath(ParamStr(0))+INFO_DIR);
   //then ShowMessage('Новый каталог создан');


   ///////////////// на работе не палимся!!!!
  // __ShareDBFolder();
 finally
 end;


 self._REFRESHCOMPORTS();

 //Port1Settings.Port:='com20';
  __LoadSettings;




  self.SetCaption(BIGSTAND_NAME);



end;

{
///////////////!!!!!!!!!!!!!!!!!!!!!
// старт/стоп общения
procedure TMainForm.Start_Connection();
begin
// -------------------------
// _____________________________________________________________________________
///  if edit7.text='' then begin MessageBox(handle,'Не выбран Com-порт','Ошибка',MB_ICONEXCLAMATION+MB_OK);exit;end;
// _____________________________________________________________________________



if N1.Caption='СТАРТ'
then begin

     if m_prot<>nil
        then begin
        m_prot.mf_StopService();
        m_prot.Free();
        m_prot:=nil;
        end;

    m_prot:=CModbus_Thread.Create();

    // ________________________________







    // ________________________________

   ///if (not m_prot.mf_StartService(Port1Settings))
   if (not m_prot.mf_StartService(Port1Settings.Port))
   then begin
        m_prot.Free();
        m_prot:=nil;
        MessageBox(handle,'Порт не открыт','Обмена не будет',MB_ICONEXCLAMATION+MB_OK);
        end
   else begin
        m_prot.Resume;

        N1.Caption:='СТОП';
        end;
    end
else begin
     N1.Caption:='СТАРТ';
     if m_prot<>nil
     then begin
        m_prot.mf_StopService();
        m_prot.Free();
        m_prot:=nil;
        end;





     end;


// -------------------------
end;
}


procedure TMainForm.FormClose(Sender: TObject; var Action: TCloseAction);
begin
  ButtonProgramStopClick(Sender);
  sleep(50);


// -------------------------------
  if BLoader<>nil
  then
  begin
    BLoader.Destroy();
    BLoader:=nil;
  end;
// --------------------------------



  // off taskmgr
//  if self.__Get_TaskMgr_Status=TASKMANAGER_DISABLE  then
//  self.__Set_TaskMgr_Status(TASKMANAGER_ENABLE);



//SecurityOff();
// -------------------------------

// --------------------------------

end;







procedure TMainForm.Timer1Timer(Sender: TObject);
var iii:integer;
    v:single;
    md:word;

    f:single;
    my_tx,my_rx:DWORD;
    s:string;
begin



//    if m_prot=nil then exit;
//    if not m_prot.m_osdp.Started then exit;


// -----------------
// -----------------









end;












// ====================================================

procedure TMainForm.ComSettingsActualization();
var
    br:TBaudRate;

begin


  Port1Settings.Port:=ComboboxComport.Text;


  case RadioGroupBaudrate.ItemIndex of
  0:   begin br:=cbr9600;      end;
  1:   begin br:=cbr19200;     end;
  2:   begin br:=cbr38400;     end;
  3:  begin br:=cbr57600;     end;
  4:  begin br:=cbr115200;    end;
  else begin br:=cbr9600;      end;
  end;
  Port1Settings.BaudRate:=br;



  Port1Settings.DataBits:=da8;
  Port1Settings.Parity:=paNone;
  Port1Settings.StopBits:=sb1_0;




  OSDP_ADDR := strtoint(EditADDR.Text);



end;




















// -----------------------------------------------------------------------------
procedure TMainForm.Button13Click(Sender: TObject);
begin
  memo1.Clear;
end;

procedure TMainForm.Button14Click(Sender: TObject);
begin
  memo2.Clear;
end;




procedure TMainForm.BitBtnRefreshcomportClick(Sender: TObject);
begin
  self._REFRESHCOMPORTS;
end;


procedure TMainForm.BitBtnSaveSettingsClick(Sender: TObject);
begin
  self.__SaveSettings();
end;

procedure TMainForm.__SaveSettings();
var _ConfigFile:TiniFile;
  
    baudrate_num:Longword;

begin

  ComSettingsActualization();



  case Port1Settings.BaudRate of
  cbr9600:    begin baudrate_num:=9600;    end;
  cbr19200:   begin baudrate_num:=19200;   end;
  cbr38400:   begin baudrate_num:=38400;   end;
  cbr57600:   begin baudrate_num:=57600;   end;
  cbr115200:  begin baudrate_num:=115200;  end;
  else        begin baudrate_num:=9600;    end;
  end;




//----------------------------
  // _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+ExtractFilename(ParamStr(0))+'.config');
  // _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+ PROGRAM_INI );
  _ConfigFile:= TIniFile.Create(ExtractFilePath(ParamStr(0))+StringReplace(ExtractFileName(ParamStr(0)),ExtractFileExt(ParamStr(0)),'',[])+'.ini');

 // showmessage(ExtractFilePath(ParamStr(0))+StringReplace(ExtractFileName(ParamStr(0)),ExtractFileExt(ParamStr(0)),'',[])+'.ini');

   _ConfigFile.WriteString('CONNECTION','Port',      Port1Settings.Port);

   _ConfigFile.WriteInteger('CONNECTION','BaudRate', baudrate_num);

   _ConfigFile.WriteString('OSDP','ADDR', inttostr(OSDP_ADDR));

   _ConfigFile.Free;


end;

procedure TMainForm._REFRESHCOMPORTS();
var
  reg : TRegistry;
  ts : TStrings;
  i : integer;

  _tempTXT:string;
  _tempTXT2:string;

begin
  _tempTXT:= ComboboxCOMPORT.Text;


  ComboboxCOMPORT.Clear;
  ComboboxCOMPORT.Text:=_tempTXT;



  reg := TRegistry.Create;
  reg.RootKey := HKEY_LOCAL_MACHINE;
  reg.OpenKey('hardware\devicemap\serialcomm',
              false);
  ts := TStringList.Create;
  reg.GetValueNames(ts);
  for i := 0 to ts.Count -1 do begin
    ComboboxCOMPORT.Items.add(reg.ReadString(ts.Strings[i]));


  end;
  ts.Free;
  reg.CloseKey;
  reg.free;
end;




procedure TMainForm.Button5Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_GetVersion(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.ButtonStartClick(Sender: TObject);
begin
  if ButtonStart.Caption = 'СТАРТ'
  then // стартуем
  begin

      ComSettingsActualization();

      if BLoader.Started then BLoader.StopService;

      BLoader.StartService(Port1Settings);


      if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

      ButtonStart.Caption := 'СТОП';

  end
  else  // стопаем
  begin

     BLoader.StopService;

     ButtonStart.Caption := 'СТАРТ';

  end;

end;

procedure TMainForm.Button6Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_Poll_Err(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.Button3Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_GoToApp(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.Button4Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_Reset(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.Button7Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_MassErase(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.Button8Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  ComSettingsActualization();

  werr:=BLoader.Bootloader_NotBootErase(OSDP_ADDR,p);

  OK:=(werr=ERR_OK);

  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
         end;



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.Button1Click(Sender: TObject);
begin
  opendialog1.InitialDir := ExtractFilePath(ParamStr(0));
  if (opendialog1.Execute)
  then begin
         edit1.Text := opendialog1.FileName;

       end;
end;




function TextSize(FileName: string): integer;
var
  tmp: TStringList;
begin
  if FileExists(FileName) then
  begin
    tmp := TStringList.Create;
    tmp.LoadFromFile(FileName);
    Result := tmp.Count;
    tmp.Free;
  end
  else
    Result := -1;
end;








procedure TMainForm.Button2Click(Sender: TObject);
const MAX_BUF_SIZE = 256;
      SIZE_OF_HEADER = 8;
var f:textfile;
    st:string;
    subst:string;
    lng:byte;
    offset:word;
    dw:DWORD;
    OK:boolean;
    werr:word;
    //buf:array[0..15] of byte;
    buf:array[0..(MAX_BUF_SIZE-1)] of byte;
    p:array[0..512] of byte;
    err:integer;
    iii:integer;
    onebyte:byte;

    twobyte:array[1..2] of byte;

    err_global:integer;
    err_read:integer;
    err_send:integer;
    err_string:string;
    gau:integer;

    recordtype:integer;

    cs, cs_calc:byte;
    global_offset:word;
begin
  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;

  (Sender as TButton).Enabled:=false;

  Need_Stop_Program:=false;
  ButtonProgramStop.Visible:=true;
  Panel1.Enabled:=false;Panel2.Enabled:=false;


  ComSettingsActualization();


  err_global:=0;
  err_read:=0;
  err_send:=0;









  if edit1.Text<>''
  then begin

         self.Gauge1.MinValue:=0;
         gau:=0;
         self.Gauge1.MaxValue:=TextSize(edit1.Text);





         if FileExists(edit1.Text)
         then begin
                assignfile(f,edit1.Text);
                reset(f);




                while not EOF(f) do
                begin
                  // ------------------------------- Выход ---------------------
                  if Need_Stop_Program then begin
                                              Need_Stop_Program:=true;
                                              ButtonProgramStop.Visible:=false;
                                              (Sender as TButton).Enabled:=true;
                                              Panel1.Enabled:=true;Panel2.Enabled:=true;
                                              exit;
                                            end;
                  // -----------------------------------------------------------


                  inc(gau);
                  self.Gauge1.Progress:=gau;

                  Application.ProcessMessages;

                  readln(f,st);
                  if st[1] = ':'
                  then begin
                         // РАЗМЕР
                         subst:='$'+copy(st,2,2);
                         val(subst,lng,err);
                         if err<>0 then begin inc(err_read); continue; end;

                         // OFFSET ADDR
                         subst:='$'+copy(st,4,2);
                         val(subst,twobyte[2],err);
                         if err<>0 then begin inc(err_read); continue; end;

                         subst:='$'+copy(st,6,2);
                         val(subst,twobyte[1],err);
                         if err<>0 then begin inc(err_read); continue; end;

                         move(twobyte,offset,2);



                         // TYPE
                         subst:='$'+copy(st,8,2);
                         val(subst,recordtype,err);
                         if err<>0 then begin inc(err_read); continue; end;


                         // ----------------------------------------------------
                         // Если длина записи = больше размера буфера - она по протоколу не более 256 вместе со служ. инф.
                         // а вообще оно не более 16 всегда
                         if (lng > (MAX_BUF_SIZE+SIZE_OF_HEADER))
                         then
                         begin
                           err_read:=31337;
                           break;
                         end;
                         // ----------------------------------------------------



                         // DATA
                         for iii:=1 to lng do
                         begin

                           subst:='$'+copy(st,10+(2*(iii-1)),2);
                           val(subst,onebyte,err);
                           if err<>0 then  begin inc(err_read); break; end;;

                           buf[iii-1]:=onebyte;

                         end;

                         if err<>0 then continue;


                        // КС
                        subst:='$'+copy(st,2+2+4+2+lng*2,2);
                        val(subst,cs,err);
                        if err<>0 then
                        begin
                          inc(err_read);
                          continue;
                        end;;





                         // Проверка контрольной суммы -------------------------
                         cs_calc:=lng+LOBYTE(offset)+HIBYTE(offset)+recordtype;
                         for iii:=1 to lng do
                            cs_calc:=cs_calc+buf[iii-1];

                         cs_calc:=(not cs_calc) + 1;


                         if (cs <> cs_calc)
                         then
                         begin
                           inc(err_read);
                           continue;
                         end;


                         // ----------------------------------------------------



                         // ----------------------------------------------------
                         if recordtype=4 // посылаем offset только 0x04 Тип
                         then
                         begin


                           global_offset:=word(buf[1])+(word(buf[0]) shl 8);// получаем $0800
                           //if (global_offset<>$0800) // эту проверку возможно надо будет отключить или модифицировать, т.к. пока только такое встречалось
                           //then begin
                           //       err_read:=65535;
                           //       break;
                           //     end;


                           werr:= BLoader.Bootloader_UpdateFirmwareStart(OSDP_ADDR,global_offset,p);
                           OK:=(werr=ERR_OK);
                           if (not OK)
                           then begin
                                  err_send:=65535;
                                  break;
                                end;
                         end; // recordtype 4



                         // ----------------------------------------------------





                         // ----------------------------------------------------
                         if recordtype=0 // посылаем только 0x00 Тип
                         then
                         begin
                           //
                           werr:=BLoader.Bootloader_UpdateFirmwareNext(OSDP_ADDR,offset,buf,lng,p);
                         end; // recordtype 0
                         //else continue;
                         // ----------------------------------------------------
                         OK:=(werr=ERR_OK);

                         if (not OK) then inc(err_send);

                      end// ПОИСК ":"
                       else inc(err_read);


                end;//EOF
                closefile(f);
              end  // exist
         else begin inc(err_global); messageBox(handle,'Файл недоступен', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); end;
      end
  else begin inc(err_global);messageBox(handle,'Файл не выбран', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); end;

  if(
     (err_global<>0) or
     (err_read<>0)   or
     (err_send<>0)
    )
  then begin

         if (err_read<>0) then err_string:='Ошибок чтения: '+inttostr(err_read) + ' . ';
         if (err_send<>0) then err_string:=err_string+'Ошибок записи в контроллер: '+ inttostr(err_send)+ ' . ';

         INFO('Firmware не записано. ' + err_string,MB_ICONEXCLAMATION);
       end
  else INFO('Firmware записано',MB_ICONINFORMATION);

  self.Gauge1.Progress:=self.Gauge1.MaxValue;

  Panel1.Enabled:=true;Panel2.Enabled:=true;  
  Need_Stop_Program:=true;
  ButtonProgramStop.Visible:=false;
  (Sender as TButton).Enabled:=true;
end; // butt2cl






procedure TMainForm.Button9Click(Sender: TObject);
var Pages_Count:integer;
    Erase_Pages_Count:byte;
    iii:integer;
    dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
begin


  if BLoader=nil then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;
  if not BLoader.Started then begin messageBox(handle,'Com-порт не открыт', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;end;


  (Sender as TButton).Enabled:=false;


  Pages_Count:=ROUND(FLASH_SIZE / PAGE_SIZE);
  need_sector:=false;


  FillChar(Sectors_array,0,sizeof(Sectors_array));// memset

  // начинаем то с нуля, так что имеено значение туда пишем
  FormSelectSectors.UpDown1.Min:=BOOTLOADER_PROTECT_SECTORS_COUNT;
  FormSelectSectors.UpDown2.Min:=BOOTLOADER_PROTECT_SECTORS_COUNT;

  FormSelectSectors.UpDown1.Max:=Pages_Count-1;
  FormSelectSectors.UpDown2.Max:=Pages_Count-1;

  FormSelectSectors.showmodal;


  if need_sector
  then
  begin
     ComSettingsActualization();

     for iii:=FormSelectSectors.UpDown1.Position to FormSelectSectors.UpDown2.Position do
       Sectors_array[iii-FormSelectSectors.UpDown1.Position]:=iii;

       Erase_Pages_Count:=FormSelectSectors.UpDown2.Position - FormSelectSectors.UpDown1.Position +1;
       werr:=BLoader.Bootloader_PageListErase(OSDP_ADDR,Erase_Pages_Count,Sectors_array,p);
       OK:=(werr=ERR_OK);

       if (not OK)
       then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
            end
       else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);
            end;


  end;// need



  (Sender as TButton).Enabled:=true;
end;

procedure TMainForm.ButtonProgramStopClick(Sender: TObject);
begin
  Need_Stop_Program:=true;
end;

procedure TMainForm.FormCloseQuery(Sender: TObject; var CanClose: Boolean);
begin
  if not Need_Stop_Program
  then
  begin
    CanClose:=false;
    messageBox(handle,'Остановите программирование', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
  end;

end;

end.












