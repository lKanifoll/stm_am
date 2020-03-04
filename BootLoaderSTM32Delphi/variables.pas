unit variables;

interface
uses Com_32, classes,StdCtrls;




const PROGRAMVERSION='08.04.2019';

//const PROGRAM_INI='SimpleOSDPTerminal.ini';

const C_SECTION='Software\Microsoft\Windows\CurrentVersion\Policies\System\';
const C_KEY='DisableTaskMgr';
const TASKMANAGER_DISABLE=FALSE;
const TASKMANAGER_ENABLE=TRUE;


const BIGSTAND_NAME='BootloaderSTM32';


// не сохранять в БД
//const DONT_SAVE_DATA=true;



//const AUTORUN_SECTION='SOFTWARE\Microsoft\Windows\CurrentVersion\Run\';
//const AUTORUN_KEY='OSDP_TERMINAL';



type

TComSettings=record
Port		:string;
BaudRate	:TBaudRate;
DataBits	:TDataBits;
Parity		:TParity;
StopBits	:TStopBits;
end;




TTxRx = record
tx,rx:longword;
end;

TStat = record
  ir,hr,di,co:TTxRx;
end;


TAlarm = record
  online:boolean;
  warning:boolean;
  error:boolean;

  warning_mask:word;
  error_mask:word;
  status_mask:word;

  duty:boolean;
  //memo:Tstrings;
  memo:TMEMO;
  status:string;

end;


//type AOFB=Array of byte;




var
  Port1Settings:TComSettings;

  BOOTLOADER_PROTECT_SECTORS_COUNT:integer;

  FLASH_SIZE:integer;
  PAGE_SIZE:integer;

  Sectors_array:array[0..255] of byte;

  need_sector:boolean;
  Page_start:integer;
  Page_stop:integer;


  need_terminate:boolean=false;

  Number_Page:byte=0;










implementation


end.



