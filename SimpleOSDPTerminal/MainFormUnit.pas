{


                             ПРОЕКТ "Simple OSDP Terminal"


}


unit MainFormUnit;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs,  main_thread, Menus , variables,
  StdCtrls, ExtCtrls, ComCtrls, Buttons,
  Grids, jpeg,  registry,
  inifiles , printers , Clipbrd

  ;

const
   INPUTBOXMESSAGE = WM_USER + 200;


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
    ButtonConnect: TButton;
    RadioGroupBaudRate: TRadioGroup;
    Label1: TLabel;
    Memo1: TMemo;
    Label2: TLabel;
    Label3: TLabel;
    Memo2: TMemo;
    Panel1: TPanel;
    Button1: TButton;
    Panel2: TPanel;
    Label4: TLabel;
    EditADDR: TEdit;
    UpDownADDR: TUpDown;
    Editiii: TEdit;
    UpDown2: TUpDown;
    Label5: TLabel;
    Button2: TButton;
    Button3: TButton;
    Button4: TButton;
    Button5: TButton;
    Button6: TButton;
    Button7: TButton;
    Button8: TButton;
    Button9: TButton;
    Button10: TButton;
    Button11: TButton;
    Label6: TLabel;
    Edit1: TEdit;
    UpDown3: TUpDown;
    ComboBox1: TComboBox;
    Label7: TLabel;
    Edit2: TEdit;
    Label8: TLabel;
    Label9: TLabel;
    Edit3: TEdit;
    UpDown4: TUpDown;
    Label10: TLabel;
    Edit4: TEdit;
    UpDown5: TUpDown;
    Label12: TLabel;
    Edit5: TEdit;
    UpDown6: TUpDown;
    Label13: TLabel;
    Edit6: TEdit;
    UpDown7: TUpDown;
    Label14: TLabel;
    Edit7: TEdit;
    UpDown8: TUpDown;
    Button12: TButton;
    Label15: TLabel;
    Edit8: TEdit;
    Label16: TLabel;
    Edit9: TEdit;
    Label17: TLabel;
    Edit10: TEdit;
    Label18: TLabel;
    Edit11: TEdit;
    Label19: TLabel;
    Edit12: TEdit;
    Label20: TLabel;
    Edit13: TEdit;
    Label21: TLabel;
    Edit14: TEdit;
    Label22: TLabel;
    Label23: TLabel;
    Label24: TLabel;
    Label25: TLabel;
    Label26: TLabel;
    Label27: TLabel;
    Label28: TLabel;
    Label29: TLabel;
    Edit15: TEdit;
    Edit16: TEdit;
    Edit17: TEdit;
    ComboBox2: TComboBox;
    ComboBox3: TComboBox;
    ComboBox4: TComboBox;
    Edit18: TEdit;
    Edit19: TEdit;
    ComboBox5: TComboBox;
    ComboBox6: TComboBox;
    ComboBox7: TComboBox;
    Button13: TButton;
    Button14: TButton;
    LabelSaratov: TLabel;
    Button15: TButton;
    Edit20: TEdit;
    Label30: TLabel;
    ComboBox8: TComboBox;
    Edit21: TEdit;
    Label31: TLabel;
    Label32: TLabel;
    Button16: TButton;
    Button17: TButton;
    Edit22: TEdit;
    Button18MFG: TButton;
    Panel3MFG: TPanel;
    Label33: TLabel;
    Edit23Vendor: TEdit;
    Label34: TLabel;
    Edit24ReaderNum: TEdit;
    Label35: TLabel;
    UpDown1: TUpDown;
    Button18: TButton;
    Button19: TButton;
    EditKey_1: TEdit;
    Label36: TLabel;
    Label38: TLabel;
    EditKey_2: TEdit;
    Label39: TLabel;
    EditKey_3: TEdit;
    Label40: TLabel;
    EditKey_4: TEdit;
    EditKey_5: TEdit;
    Label41: TLabel;
    Label42: TLabel;
    EditKey_6: TEdit;
    Label43: TLabel;
    EditKey_7: TEdit;
    Label44: TLabel;
    EditKey_8: TEdit;
    EditKey_9: TEdit;
    Label45: TLabel;
    Label46: TLabel;
    EditKey_star: TEdit;
    Label47: TLabel;
    EditKey_0: TEdit;
    Label48: TLabel;
    EditKey_sharp: TEdit;
    BitBtn1: TBitBtn;
    EditKey_1CAL: TEdit;
    Label37: TLabel;
    Label49: TLabel;
    EditKey_2CAL: TEdit;
    Label50: TLabel;
    EditKey_3CAL: TEdit;
    Label51: TLabel;
    EditKey_4CAL: TEdit;
    EditKey_5CAL: TEdit;
    Label52: TLabel;
    Label53: TLabel;
    EditKey_6CAL: TEdit;
    Label54: TLabel;
    EditKey_7CAL: TEdit;
    Label55: TLabel;
    EditKey_8CAL: TEdit;
    EditKey_9CAL: TEdit;
    Label56: TLabel;
    Label58: TLabel;
    EditKey_starCAL: TEdit;
    Label59: TLabel;
    EditKey_0CAL: TEdit;
    Label60: TLabel;
    EditKey_sharpCAL: TEdit;
    Label61: TLabel;
    Label62: TLabel;
    LabelCardNumber: TLabel;
    Button22: TButton;
    Label67: TLabel;
    Label68: TLabel;
    EditKey_BITS: TEdit;
    EditKey_BITSCAL: TEdit;
    Panel3AP: TPanel;
    Label63: TLabel;
    Label64: TLabel;
    Label65: TLabel;
    Label66: TLabel;
    Label_NO_AP: TLabel;
    Button20: TButton;
    Button21: TButton;
    Button23: TButton;
    SG_MFG_AP: TStringGrid;
    UpDownAP: TUpDown;
    Edit23: TEdit;


    procedure FormCreate(Sender: TObject);

    procedure _REFRESHCOMPORTS();


//    procedure Start_Connection();
    function ComPortAvailable(Port: PChar): Boolean;

    procedure FormClose(Sender: TObject; var Action: TCloseAction);



    procedure Timer1Timer(Sender: TObject);



    procedure Info(s:string;cl:dword);


    procedure SetCaption(s:string);





    procedure ButtonConnectClick(Sender: TObject);
    procedure BitBtnRefreshcomportClick(Sender: TObject);



    procedure __LoadSettings();
    procedure __SaveSettings();


    procedure GetNowTime_FillEdits();

    procedure BitBtnSaveSettingsClick(Sender: TObject);


    procedure ComSettingsActualization();
    function GetADDRGetSQN():boolean;

    procedure Button1Click(Sender: TObject);

    procedure FillHexMemo(mem:TMemo;buf:array of byte; lng:word;beginpacket:integer);
    procedure Button13Click(Sender: TObject);
    procedure Button14Click(Sender: TObject);
    procedure Button2Click(Sender: TObject);
    procedure Button3Click(Sender: TObject);
    procedure Button4Click(Sender: TObject);
    procedure Button5Click(Sender: TObject);
    procedure Button6Click(Sender: TObject);
    procedure Button7Click(Sender: TObject);
    procedure Button8Click(Sender: TObject);
    procedure Button9Click(Sender: TObject);
    procedure Button10Click(Sender: TObject);
    procedure Button11Click(Sender: TObject);
    procedure Button12Click(Sender: TObject);
    procedure Button15Click(Sender: TObject);
    procedure Button16Click(Sender: TObject);
    procedure Button17Click(Sender: TObject);
    procedure Panel6MouseDown(Sender: TObject; Button: TMouseButton;
      Shift: TShiftState; X, Y: Integer);
    procedure Button18MFGClick(Sender: TObject);
    procedure BitBtn1Click(Sender: TObject);
    procedure Button18Click(Sender: TObject);
    procedure Button19Click(Sender: TObject);
    procedure Button22Click(Sender: TObject);
    procedure Button21Click(Sender: TObject);
    procedure Button23Click(Sender: TObject);
    procedure UpDownAPClick(Sender: TObject; Button: TUDBtnType);

  private
    { Private declarations }
  public
    { Public declarations }

  m_prot:CMain_Thread;

  end;

var
  MainForm: TMainForm;

  first_login:longword=0;


  global_repaint:longword;

  need_sound:byte=0;     // надо играть
  already_sound:byte=0;  // уже играем



implementation

uses  // data
      com_32m,
      osdp_client,
      
      mmsystem,
      ShellApi,
      DateUtils ;

{$R *.dfm}
//{$R csada_res.res}


// универсальный Wiegand с проверкой четности
// 0 - все OK           1 - не распознано
function Wiegand_Converting(buf:array of byte;len:byte;var outbuf:array of byte;var error:byte):boolean;
const MAX_WIGAND_ARRAY_SIZE=128;

var
  half:byte;
  sum1:byte;
  sum2:byte;
  iii:integer;
  tmpmod,tmpmod2:byte;

begin    
    half := len div 2;
    sum1 := 0;
    sum2 := 0;
    error := 0;

    if ((len<>26)and(len<>34)and(len<>42)and(len<>50)and(len<>58)) 
    then
    begin error := 1; result:=false; exit; end; // (  |  )

    if (len > MAX_WIGAND_ARRAY_SIZE) then begin error := 1;result:=false; exit; end;
  
    for iii := 0 to (MAX_WIGAND_ARRAY_SIZE div 8)-1 do
      outbuf[iii] := 0;

    for iii := 1 to (len-1)-1 do
    begin

      // -----------------------------------------------------------------------
      if (iii<half)
      then sum1:=sum1+buf[iii]
      else sum2:=sum2+buf[iii];// для подсчета четности/нечетности
      // -----------------------------------------------------------------------
      if (iii mod 8) = 0 then tmpmod:=1  else tmpmod:=0;
      if (iii mod 8) = 0 then tmpmod2:=0 else tmpmod2:=1;

        outbuf[(iii div 8) - tmpmod] := outbuf[(iii div 8) - tmpmod] + (buf[iii] shl ((8*((iii div 8) + (tmpmod2))) - iii));

    end;

  if ((sum1 mod 2) <> buf[0]) then error := 1;    // Первый бит чётности (старшей половины кода) ставится в 1 если количество единиц в его половине кода нечётное.
  if ((sum2 mod 2) = buf[len-1]) then error := 1;// Последний бит чётности (младшей половины кода) ставится в 1 если количество единиц в его половине кода чётное.

  result:=true;

end;



function Wiegand_to_CardNumber(buf:array of byte;len:byte;var outbuf:array of byte;var lng:byte; var error:byte):boolean;
const MAX_WIGAND_ARRAY_SIZE=128;

var
  iii:integer;
  jjj:integer;
  last_bit:byte;
  tmpmod:byte;

begin
    error := 0;

    if ((len = 24) or (len = 32) or (len = 40) or (len = 48) or (len = 56) )
     then begin

            for iii:=0 to len-1 do
            begin
              outbuf[iii] := buf[iii];
            end;
            lng := len div 8;
            error := 0; result:=true; exit;

           end;


    if ((len<>26)and(len<>34)and(len<>42)and(len<>50)and(len<>58))
    then
    begin error := 1; result:=false; exit; end; // (  |  )



    if (len > MAX_WIGAND_ARRAY_SIZE) then begin error := 1;result:=false; exit; end;



    if (len mod 8) = 0 then tmpmod:=0 else tmpmod:=1;
    lng :=  (len div 8) + tmpmod;

    last_bit := len mod 8;
    if last_bit<>0 then last_bit:= last_bit -1;

    for iii := 0 to (lng - 1) do
      outbuf[iii] := 0;



    for iii := 0 to (lng - 1) do
    begin

      // взяли 7 бит (старший отрезали)
      outbuf[iii]:= (buf[iii] and $7F) shl 1;

       if (iii =(lng - 1))
        then outbuf[iii]:= outbuf[iii] and (not (1 shr last_bit))

        else outbuf[iii]:= outbuf[iii] + ((buf[iii+1] and $80) shr 7);

    end;

    if ((len - 2) mod 8) = 0  then tmpmod:=0 else tmpmod:=1;
    lng:=((len - 2) div 8)  + tmpmod;

    result:=true;

end;




procedure TMainForm.GetNowTime_FillEdits();
var SystemTime: TSystemTime;
    Year,Month,Day:word;

begin
// ----------------------------------------
  DateTimeToSystemTime(Now(),SystemTime);

  Edit2.Text :=inttostr(SystemTime.wYear);
  Updown4.position := SystemTime.wMonth;
  Updown5.position := SystemTime.wDay;
  Updown6.position := SystemTime.wHour;
  Updown7.position := SystemTime.wMinute;
  Updown8.position := SystemTime.wSecond;

end;

procedure TMainForm.FillHexMemo(mem:TMemo;buf:array of byte; lng:word;beginpacket:integer);
var tmpstring:string;
    addstring:string;
    iii:integer;


    outbuf:array[0..255] of byte;
    len:byte;
    lngC:byte;
    tmplenadd:byte;
    kkk:integer;
    cn:string;
    error:byte;
begin
 //
  LabelCardNumber.Caption:='';

  addstring:='';
  for iii:=0 to (lng - 1) do
  begin
    tmpstring:=inttohex(buf[iii],2);
    addstring:=addstring+' 0x'+ tmpstring;
  end;

  // detecting
  if m_prot<>nil then if m_prot.m_osdp.Started
  then
  begin

    addstring:=addstring+' ['+m_prot.m_osdp.DetectOSDPCommand(buf[beginpacket + CMD_POSITION])+']';
  end;
  // ==============================

  if (buf[beginpacket + CMD_POSITION] = osdp_RAW)
  then
  begin
    len := buf[beginpacket + CMD_POSITION +3];

    if Wiegand_to_CardNumber(buf[beginpacket + CMD_POSITION+5], len, outbuf, lngC, error)
    then
    begin
      cn:='';
      for kkk:=0 to (lngC -1) do
        cn := cn + ' 0x' + inttohex(outbuf[kkk],2);

      LabelCardNumber.Caption:= 'CARD:' + cn;
    end;

  end;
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



   _ConfigFile.Free;





//----------------  1  ------------
  //EditADDR.Text:=IntToStr(OSDP_ADDR);
  UpDownADDR.Position:=OSDP_ADDR;

  Port1Settings.Port:=port_str;
  self.ComboboxCOMPORT.Text:=Port1Settings.Port;





  case baudrate_num of
  9600:  begin br:=cbr9600;      ind:=0;  end;
  19200: begin br:=cbr19200;     ind:=1;  end;
  38400: begin br:=cbr38400;     ind:=2;  end;
  57600: begin br:=cbr57600;     ind:=3; end;
  115200:begin br:=cbr115200;    ind:=4; end;
  921600:begin br:=cbr115200;    ind:=5; end;
  else   begin br:=cbr9600;      ind:=0;  end;
  end;

  self.RadioGroupBaudRate.ItemIndex:=ind;
  Port1Settings.BaudRate:=br;




  Port1Settings.DataBits:=da8;
  Port1Settings.Parity:=paNone;
  Port1Settings.StopBits:=sb1_0;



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
  cbr921600:  begin baudrate_num:=921600;  end;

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















// действия при загрузке приложения
procedure TMainForm.FormCreate(Sender: TObject);
var deltaW:integer;
    deltaH:integer;
    myRect: TGridRect;

    iii:integer;
begin
  DecimalSeparator:='.';
  application.UpdateFormatSettings:=false;

//showmessage(Application.ExeName);halt;

   GetNowTime_FillEdits();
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
  self.Button22.Caption := CAPTION_BUTTON_MODE_AP;
  self.Panel3AP.Visible := false;
  self.Panel3MFG.Visible := false;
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

  // off taskmgr
//  if self.__Get_TaskMgr_Status=TASKMANAGER_DISABLE  then
//  self.__Set_TaskMgr_Status(TASKMANAGER_ENABLE);



//SecurityOff();
// -------------------------------
  if m_prot<>nil
  then begin
    m_prot.mf_StopService();
    m_prot.Free();
    m_prot:=nil;
    end;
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

   //  exit;



    if m_prot=nil then exit;
    if not m_prot.m_osdp.Started then exit;


// -----------------
   m_prot.m_osdp.GetTXTR(my_tx,my_rx);
   str(my_tx,s); labelTX.caption:=s;
   str(my_rx,s); labelRX.caption:=s;
   //f:=m_prot.mf_GetPercent();
  // str(f:0:6,s);EditConnectionPercent.Text:=s;
// -----------------









end;






/////////////// !!!!!!!!!!!!!
{
procedure TMainForm.Button5Click(Sender: TObject);
var dw:DWORD;OK:boolean;

    value:WORD;

    err:integer;



    RegADR,werr:word;
    size:word;

    p:array of word;
begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
// _____________________________________________________________________________

  RegADR:=self.UpDownHR.Position;
  size:=1;

  VAL(EditHRval.Text,value,err);
  if (err<>0)then begin showmessage('bad value'); exit; end;

  p:=@value;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);
  werr:=m_prot.m_modbus.mb_PresetMultipleRegisters(m_prot.DEV_ADR,RegADR,size,p);

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
  if (not OK)
    then begin
               messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
         end
    else begin
               messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
         end;

// ***
end;
}





procedure TMainForm.BitBtnSaveSettingsClick(Sender: TObject);
begin
  self.__SaveSettings();
end;



procedure TMainForm.ButtonConnectClick(Sender: TObject);
begin
{
   //   LIc_EDIT.Visible:=false;


  // ----------------------------------------------
 if  UpperCase(Port1Settings.Port)='FIND'
 then Port1Settings.Port:=FormSettings.__FINDCOMPORT();
  // ----------------------------------------------
  if (UpperCase(Port1Settings.Port)='NONE')
  then messageBox(handle,'На компьютере не найдены COM-порты', 'Ошибка',MB_OK+MB_ICONEXCLAMATION)
  else begin
         if (ComPortAvailable(PCHAR(Port1Settings.Port)))
         then Start_Connection()
         else messageBox(handle,'Выбранный COM-порт недоступен', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
       end
  // ----------------------------------------------
}
  ComSettingsActualization();
// _____________________________________________________________________________
  if self.ComboboxCOMPORT.text='' then begin MessageBox(handle,'Не выбран COM-порт','Ошибка',MB_ICONEXCLAMATION+MB_OK);exit;end;
// _____________________________________________________________________________


if UpperCase(ButtonConnect.Caption)='CONNECT'
then begin
       Button13Click(Sender);
       Button14Click(Sender);

     if m_prot<>nil
        then begin
        m_prot.mf_StopService();
        m_prot.Free();
        m_prot:=nil;
        end;


   // _____________________________________________________________________________
   if (not ComPortAvailable(PCHAR('\\.\'+ComboboxCOMPORT.text))) then begin messageBox(handle,'Выбранный COM-порт недоступен', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);exit;end;
   // _____________________________________________________________________________



    m_prot:=CMain_Thread.Create();

    // ________________________________

    // ________________________________

   if (not m_prot.mf_StartService(Port1Settings))
   then begin
        m_prot.Free();
        m_prot:=nil;
        MessageBox(handle,'Порт не открыт','Обмена не будет',MB_ICONEXCLAMATION+MB_OK);
        end
   else begin
        m_prot.Resume;

        ButtonConnect.Caption:='STOP';
        end;
    end
else begin
     ButtonConnect.Caption:='Connect';
     if m_prot<>nil
     then begin
        m_prot.mf_StopService();
        m_prot.Free();
        m_prot:=nil;
        end;
     end;





end;

procedure TMainForm.BitBtnRefreshcomportClick(Sender: TObject);
begin
  self._REFRESHCOMPORTS;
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
  5:  begin br:=cbr921600;    end;

  else begin br:=cbr9600;      end;
  end;
  Port1Settings.BaudRate:=br;



  Port1Settings.DataBits:=da8;
  Port1Settings.Parity:=paNone;
  Port1Settings.StopBits:=sb1_0;




  OSDP_ADDR := strtoint(EditADDR.Text);



end;

procedure TMainForm.Button1Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_POLL(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

function TMainForm.GetADDRGetSQN():boolean;//1 - хорошо 0 -  плохо
var err:integer;
    f:integer;

begin
//
  result:=true;

  val(EditAddr.Text,f,err);

  if err<>0 then begin result:=false; end;
  if ((f<0)or(f>$7F)) then begin  result:=false; end;

  OSDP_ADDR:=f;

  sqn:=updown2.Position;

end;

procedure TMainForm.Button13Click(Sender: TObject);
begin
  memo1.Clear;
end;

procedure TMainForm.Button14Click(Sender: TObject);
begin
  memo2.Clear;
end;

procedure TMainForm.Button2Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_ID(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

procedure TMainForm.Button3Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_CAP(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button4Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_LSTAT(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

procedure TMainForm.Button5Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_ISTAT(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button6Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_OSTAT(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button7Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_RSTAT(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button8Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..11] of byte;
    timer:word;

    f:integer;
    err:integer;


begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val(edit13.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный номер считывателя', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[0]:=f;

  val(edit14.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный номер светодиода', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[1]:=f;

  // temporary
  b[2]:=combobox2.ItemIndex;

  val(edit16.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное ON time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[3]:=f;

  val(edit17.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное OFF time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[4]:=f;

  b[5]:=combobox4.ItemIndex;
  b[6]:=combobox5.ItemIndex;

  val(edit15.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный таймер', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  Timer:=f;

  // permanent
  b[7]:=combobox3.ItemIndex;

  val(edit18.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное ON time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[8]:=f;

  val(edit19.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное OFF time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[9]:=f;

  b[10]:=combobox6.ItemIndex;
  b[11]:=combobox7.ItemIndex;



  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_LED(OSDP_ADDR,sqn+CTRL_MASK_CRC16,b[0],b[1],b[2],b[3],b[4],b[5],b[6],Timer,b[7],b[8],b[9],b[10],b[11],p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

procedure TMainForm.Button9Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

    f:integer;
    err:integer;

    b:array[0..4] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val(edit8.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный номер считывателя', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[0]:=f;

  val(edit9.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная тональность', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[1]:=f;

  val(edit10.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное ON time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[2]:=f;

  val(edit11.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное OFF time', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[3]:=f;

  val(edit12.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное количество повторов', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[4]:=f;


  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_BUZ(OSDP_ADDR,sqn+CTRL_MASK_CRC16,b[0],b[1],b[2],b[3],b[4],p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button10Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

    f:integer;
    err:integer;

    year:word;
    month,day,hours,minutes,seconds:byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;



  val(edit8.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный год', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  year:=f;

  month:=updown4.Position;
  day:=updown5.Position;
  hours:=updown6.Position;
  minutes:=updown7.Position;
  seconds:=updown8.Position;



  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_TDSET(OSDP_ADDR,sqn+CTRL_MASK_CRC16,year,month,day,hours,minutes,seconds,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button11Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

    n_addr:byte;
    n_baudrate:dword;

    f:integer;
    err:integer;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  // =====
  val(edit1.Text,f,err);
  if (err<>0)then begin messageBox(handle,'Неправильный новый адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit;  end;
  n_addr:=f;
  // =====
  n_baudrate:=strtoint(combobox1.text);
  // =====

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_COMSET(OSDP_ADDR,sqn+CTRL_MASK_CRC16,n_addr,n_baudrate,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button12Click(Sender: TObject);
begin
  GetNowTime_FillEdits();
end;

procedure TMainForm.Button15Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..11] of byte;
    timer:word;

    f:integer;
    err:integer;

    
begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val(edit20.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный номер канала', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[0]:=f;

  // control code
  b[1]:=combobox8.ItemIndex;

  val(edit21.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный таймер', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  Timer:=f;




  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_OUT(OSDP_ADDR,sqn+CTRL_MASK_CRC16,b[0],b[1],Timer,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;


procedure TMainForm.Button16Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_BOOTLOADER(OSDP_ADDR,sqn+CTRL_MASK_CRC16,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

procedure TMainForm.Button17Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;

    serial_num:dword;

    f:DWORD;
    err:integer;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if Edit22.Text = '' then  begin messageBox(handle,'Поле серийного номера пусто', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  // =====

  val(edit22.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Серийный номер неверно задан', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  serial_num:=f;


  (Sender as TButton).Enabled:=false;







  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_SERIAL(OSDP_ADDR,sqn+CTRL_MASK_CRC16,serial_num,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;

procedure TMainForm.Panel6MouseDown(Sender: TObject; Button: TMouseButton;
  Shift: TShiftState; X, Y: Integer);

begin
  if (ssShift in Shift) then
  begin
    button17.Visible := not button17.Visible;
    edit22.Visible := not edit22.Visible;


    Button18MFG.Visible:= not Button18MFG.Visible;

  end;


end;

procedure TMainForm.Button18MFGClick(Sender: TObject);
begin
  Panel3MFG.Visible := not Panel3MFG.Visible;
  self.Panel3AP.Visible := false;
  self.Button22.Caption := CAPTION_BUTTON_MODE_AP;

end;

procedure TMainForm.BitBtn1Click(Sender: TObject);
begin
  EditKey_1CAL.Text := EditKey_1.Text;
  EditKey_2CAL.Text := EditKey_2.Text;
  EditKey_3CAL.Text := EditKey_3.Text;
  EditKey_4CAL.Text := EditKey_4.Text;
  EditKey_5CAL.Text := EditKey_5.Text;
  EditKey_6CAL.Text := EditKey_6.Text;
  EditKey_7CAL.Text := EditKey_7.Text;
  EditKey_8CAL.Text := EditKey_8.Text;
  EditKey_9CAL.Text := EditKey_9.Text;
  EditKey_starCAL.Text := EditKey_star.Text;
  EditKey_0CAL.Text := EditKey_0.Text;
  EditKey_sharpCAL.Text := EditKey_sharp.Text;

  EditKey_BITSCAL.Text := EditKey_BITS.Text;
end;



// -----------------------------------------------------------------------------
//                        0x80 MFG  subCMD = 1
// -----------------------------------------------------------------------------
procedure TMainForm.Button18Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..12] of byte;

    f:integer;
    err:integer;

    vendor:longword;
    SubCMD:byte;

    buflen:byte;
    offset:integer;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val('$'+Edit23Vendor.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный VENDOR ID', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  vendor := f;

  SubCMD := osdp_MFG_Command_ID_Read_KeyCalib;// $01;

  b[0]:=UpDown1.Position; // reader num




  buflen := 1;



  EditKey_1.Text:='';
  EditKey_2.Text:='';
  EditKey_3.Text:='';
  EditKey_4.Text:='';
  EditKey_5.Text:='';
  EditKey_6.Text:='';
  EditKey_7.Text:='';
  EditKey_8.Text:='';
  EditKey_9.Text:='';
  EditKey_star.Text:='';
  EditKey_0.Text:='';
  EditKey_sharp.Text:='';

  EditKey_BITS.Text:='';



  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_MFG(OSDP_ADDR,sqn+CTRL_MASK_CRC16,vendor,SubCMD, b, buflen,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);


               offset:=11;
               EditKey_1.Text:=inttohex(p[offset+0],2);
               EditKey_2.Text:=inttohex(p[offset+1],2);
               EditKey_3.Text:=inttohex(p[offset+2],2);
               EditKey_4.Text:=inttohex(p[offset+3],2);
               EditKey_5.Text:=inttohex(p[offset+4],2);
               EditKey_6.Text:=inttohex(p[offset+5],2);
               EditKey_7.Text:=inttohex(p[offset+6],2);
               EditKey_8.Text:=inttohex(p[offset+7],2);
               EditKey_9.Text:=inttohex(p[offset+8],2);
               EditKey_star.Text:=inttohex(p[offset+9],2);
               EditKey_0.Text:=inttohex(p[offset+10],2);
               EditKey_sharp.Text:=inttohex(p[offset+11],2);

               EditKey_BITS.Text:=inttohex(p[offset+12],2);














         end;

  (Sender as TButton).Enabled:=true;

// ***
end;

procedure TMainForm.Button19Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..(12+1)] of byte;

    f:integer;
    err:integer;

    vendor:longword;
    SubCMD:byte;

    buflen:byte;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________


  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val('$'+Edit23Vendor.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный VENDOR ID', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  vendor := f;

  SubCMD := osdp_MFG_Command_ID_Write_KeyCalib;//$02;

  b[0]:=UpDown1.Position; // reader num


  val('$'+EditKey_1CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 1', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[1] := f;

  val('$'+EditKey_2CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 2', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[2] := f;

  val('$'+EditKey_3CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 3', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[3] := f;

  val('$'+EditKey_4CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 4', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[4] := f;

  val('$'+EditKey_5CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 5', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[5] := f;

  val('$'+EditKey_6CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 6', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[6] := f;


  val('$'+EditKey_7CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 7', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[7] := f;

  val('$'+EditKey_8CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 8', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[8] := f;

  val('$'+EditKey_9CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 9', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[9] := f;

  val('$'+EditKey_starCAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша *', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[10] := f;

  val('$'+EditKey_0CAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша 0', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[11] := f;

  val('$'+EditKey_sharpCAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная клавиша #', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[12] := f;

  val('$'+EditKey_BITSCAL.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильная длина битов', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[13] := f;

  buflen := (12 +1) + 1;// 30.10.2020


  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_MFG(OSDP_ADDR,sqn+CTRL_MASK_CRC16,vendor,SubCMD, b, buflen,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

// ***
end;




procedure TMainForm.Button22Click(Sender: TObject);
begin
  Label_NO_AP.Visible := false;

  if (self.Button22.Caption = CAPTION_BUTTON_MODE_AP)
  then begin
         self.Button22.Caption := CAPTION_BUTTON_MODE_KEY;
         self.Panel3AP.Visible := true;
       end
   else begin
          self.Button22.Caption := CAPTION_BUTTON_MODE_AP;
          self.Panel3AP.Visible := false;
        end;



end;

procedure TMainForm.Button21Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..512] of byte;

    f:integer;
    err:integer;

    vendor:longword;
    SubCMD:byte;

    buflen:byte;
    AddLng:byte;

    iii:integer;

begin



//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________

   Label_NO_AP.Visible := false;
  

  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val('$'+Edit23Vendor.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный VENDOR ID', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  vendor := f;

  SubCMD := osdp_MFG_Command_ID_Write_ConfigAP;



  if Sender = Button20 then
  begin
    AddLng :=0;
  end;

  if Sender = Button21 then
  begin
          {
  val(self.EditAP_Taget0.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное устройство 0', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[0] := f;

  val(self.EditAP_Relay0.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное реле 0', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[1] := f;

  val(self.EditAP_Time0.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильное время 0', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  b[2] := f;

           }
   for iii := 0 to UpdownAP.Position-1 do
   begin
     val(self.SG_MFG_AP.Cells[0,iii],f,err);
     if (err<>0) then begin messageBox(handle,PAnsiChar('Неправильное устройство '+ inttostr (iii+1)), 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
     if ((f<0)or ((f>5) and (f<32)) or (f>33))then begin messageBox(handle,PAnsiChar('Неправильное устройство '+ inttostr (iii+1)), 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;


     b[0 + iii*3] := f;

     val(self.SG_MFG_AP.Cells[1,iii],f,err);
     if (err<>0) then begin messageBox(handle,PAnsiChar('Неправильное реле '+ inttostr (iii+1)), 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
     if ((f < 0) or ( f > 1)) then begin messageBox(handle,PAnsiChar('Неправильное реле '+ inttostr (iii+1)), 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
     b[1 + iii*3] := f;

     val(self.SG_MFG_AP.Cells[2,iii],f,err);
     if (err<>0) then begin messageBox(handle,PAnsiChar('Неправильное время ' + inttostr (iii+1)), 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
     b[2 + iii*3] := f;


   end;


   AddLng:= UpdownAP.Position * 3;
  end;






  buflen := AddLng;


  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_MFG(OSDP_ADDR,sqn+CTRL_MASK_CRC16,vendor,SubCMD, b, buflen,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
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

procedure TMainForm.Button23Click(Sender: TObject);
var dw:DWORD;
    OK:boolean;
    werr:word;

    p:array[0..512] of byte;
    b:array[0..12] of byte;

    f:integer;
    err:integer;

    vendor:longword;
    SubCMD:byte;

    buflen:byte;
    offset:integer;

    iii:integer;

begin
//
// _____________________________________________________________________________
  if m_prot=nil then begin exit;end;
  if not m_prot.m_osdp.Started then exit;
// _____________________________________________________________________________

  Label_NO_AP.Visible := false;

  if not GetADDRGetSQN() then begin messageBox(handle,'Неправильный адрес', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;

  val('$'+Edit23Vendor.Text,f,err);
  if (err<>0) then begin messageBox(handle,'Неправильный VENDOR ID', 'Ошибка',MB_OK+MB_ICONEXCLAMATION); exit; end;
  vendor := f;

  SubCMD := osdp_MFG_Command_ID_Read_ConfigAP;


  buflen := 0;


  (Sender as TButton).Enabled:=false;

  self.m_prot.Disable_RX:=true;
  sleep(SLEEP_WAIT_THREAD);

  werr:=m_prot.m_osdp.client_osdp_MFG(OSDP_ADDR,sqn+CTRL_MASK_CRC16,vendor,SubCMD, b, buflen,p);

  /////////showmessage(inttostr(werr));

  OK:=(werr=ERR_OK);
  self.m_prot.Disable_RX:=false;
  if (not OK)
    then begin
               //messageBox(handle,'Команда не записана', 'Ошибка',MB_OK+MB_ICONEXCLAMATION);
               INFO('Команда не записана',MB_ICONEXCLAMATION);
         end
    else begin
               //messagebox(handle,'Команда записана','OK',MB_OK+MB_ICONINFORMATION);
               INFO('Команда записана',MB_ICONINFORMATION);


               offset:=10;

               buflen := WORD(p[2]) + (WORD(p[3])shl 8);
               buflen := buflen - 12;
               if (buflen = 0)
               then
               begin
                 Label_NO_AP.Visible := true;
                 self.UpDownAP.Position := 1;
                 SG_MFG_AP.RowCount := UpDownAP.Position;
                 self.SG_MFG_AP.Cells[0,0]:='';
                 self.SG_MFG_AP.Cells[1,0]:='';
                 self.SG_MFG_AP.Cells[2,0]:='';

               end
               else
               begin
                  buflen := buflen div 3;

                  if ((buflen>0) and (buflen<=8))
                  then
                  begin
                    self.UpDownAP.Position := buflen;
                    SG_MFG_AP.RowCount := UpDownAP.Position;

                    
                    for iii:=0 to buflen-1 do
                    begin
                      self.SG_MFG_AP.Cells[0,iii] := inttostr(p[offset + 3*iii]);
                      self.SG_MFG_AP.Cells[1,iii] := inttostr(p[offset + 3*iii + 1]);
                      self.SG_MFG_AP.Cells[2,iii] := inttostr(p[offset + 3*iii + 2]);
                    end;

                  end;

               end;















         end;

  (Sender as TButton).Enabled:=true;

// ***
end;


procedure TMainForm.UpDownAPClick(Sender: TObject; Button: TUDBtnType);
begin
  SG_MFG_AP.RowCount := UpDownAP.Position;
end;

end.

