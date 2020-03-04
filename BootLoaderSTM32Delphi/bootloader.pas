unit bootloader;

interface
uses Windows, Classes, syncobjs, com_32, variables, crc16_AUG_CCITT, forms,
  SysUtils, dialogs;

const
  ERR_OK = 0; // OK
const
  ERR_TIMEOUT = 1; // TIMEOUT
const
  ERR_INV_RESP = 2; // Invalid Response
const
  ERR_CRC = 3; // CRC Error
const
  ERR_WR_PORT = 8; // Write Comm Error
const
  ERR_RD_PORT = 9; // Read Comm Error
const
  ERR_NOT_INT = 10; // Open Comm error

const
  COUNT_OF_REPEAT = 1; // повторять не будем

const
  CMD_POSITION = 5;

type
  CBootloader = class
  protected
    //m_node:byte;
    //m_adr:byte;
    m_terminated: boolean;
    m_com: TCom_32;
    m_dwSilentInterval: DWORD;
    m_lTimeOut: DWORD;
    m_sect: TCriticalSection;
    m_comsect: TCriticalSection;
    m_tx, m_rx: DWORD;
    function SendGetPack(var buf: array of byte; var lng: integer): WORD;

  private
  public
    constructor Create();
    destructor Destroy(); override;
    function StartService(ps: TComSettings): boolean;
    //function mf_StartService(portname:string):boolean;
    procedure StopService();
    function Started(): boolean;
    function GetTXTR(var tx: DWORD; var rx: DWORD): boolean;
    // return ERR_XXX Code
    // function mb_LoopbackTest(nAddr:WORD):WORD;

    function Bootloader_GetVersion(Addr: byte; var anRegValues: array of byte):
      WORD;
    function Bootloader_GoToApp(Addr: byte; var anRegValues: array of byte):
      WORD;
    function Bootloader_Reset(Addr: byte; var anRegValues: array of byte): WORD;
    function Bootloader_Poll_Err(Addr: byte; var anRegValues: array of byte):
      WORD;
    function Bootloader_MassErase(Addr: byte; var anRegValues: array of byte):
      WORD;
    function Bootloader_NotBootErase(Addr: byte; var anRegValues: array of
      byte): WORD;
    function Bootloader_PageListErase(Addr: byte; Count: byte; pagelistbuf: array
      of byte;
      var anRegValues: array of byte): WORD;
    function Bootloader_FirmwareSizeErase(Addr: byte; FirmwareSize:longword;
                                             var anRegValues:  array of byte): WORD;
    function Bootloader_UpdateFirmwareStart(Addr: byte;Offset:word; var anRegValues:
                                                            array of byte): WORD;
    function Bootloader_UpdateFirmwareNext(Addr: byte;adrbuf:word;inputbuf:
    array of byte;Size:word; var anRegValues:array of byte): WORD;

  end;

const
  SOM = $53; // Start of Message

const
  REPLY_ADDICTION = $80; //

const
  CTRL_MASK_CRC16 = $04;

  // Commands

const
  CMD_NONE = $00;
const
  CMD_GET_VERSION = $01;
const
  CMD_GOTO_APP = $02;
const
  CMD_RESET = $03;
const
  CMD_POLL_ERR = $04;

const
  CMD_MASS_ERASE = $05;
const
  CMD_NOTBOOT_ERASE = $06;
const
  CMD_PAGELIST_ERASE = $07;
const
  CMD_FIRMWARE_SIZE_ERASE = $08;

const
  CMD_UPDATE_FIRMWARE_START = $09;
const
  CMD_UPDATE_FIRMWARE_NEXT = $0A;

const
  CMD_UPDATE_BOOTLOADER_PREPARE = $0B;
const
  CMD_UPDATE_BOOTLOADER_START = $0C;
const
  CMD_UPDATE_BOOTLOADER_NEXT = $0D;

var
  OSDP_ADDR: byte = 0;
  //SQN:byte=0;

implementation

uses mainformunit;

function CBootloader.SendGetPack(var buf: array of byte; var lng: integer):
  WORD; // послать бинарную область и получить ответ
var
  crc16: word;
  dw: DWORD;
  buf_ptr: integer;

begin
  result := ERR_NOT_INT;
  crc16 := Calc_CRC16(buf, lng - 2);
  buf[lng - 2] := LOBYTE(crc16);
  buf[lng - 1] := HIBYTE(crc16);
  //Block resource;
  m_comsect.Enter();
  if (Started()) and (not m_terminated) then
  begin


    move(buf[0], buf[1], lng);
    buf[0] := $FF;
    inc(lng);



    mainform.FillHexMemo(mainform.Memo1, buf, lng, 1);

    inc(m_tx);
    //result:=ERR_WR_PORT;
    //Clear RxTx Buffers
    PurgeComm(m_Com.fHandle, (PURGE_TXABORT or PURGE_RXABORT or PURGE_TXCLEAR or
      PURGE_RXCLEAR));
    //SetCommTimeouts(m_com.fhandle,cto_tx);

    m_com.Write(buf, lng);

    lng := 0;

    result := ERR_TIMEOUT;
    sleep(10);
    dw := GetTickCount();

    //SetCommTimeouts(m_com.fhandle,cto_rx);
    while (m_com.InQueCount() = 0) and (not m_terminated) and ((GetTickCount() -
      dw) < m_lTimeOut) do
      sleep(1);
    if (m_com.InQueCount() <> 0) then
    begin
      result := ERR_RD_PORT;
      //SetCommTimeouts(m_com.fhandle,cto_rx);
      lng := m_com.Read(buf, 512);
    end;

    buf_ptr := 0;
    //if buf[0]=$FF then cmd_pos:=1;

    while (buf[buf_ptr] = $FF) and (lng > 0) do
    begin
      inc(buf_ptr);
      dec(lng);
    end;

    if lng <> 0 then
      mainform.FillHexMemo(mainform.Memo2, buf, lng + buf_ptr, buf_ptr);

    if (lng >= 7) and (not m_terminated) then
    begin
      result := ERR_CRC;

      if (buf_ptr <> 0) then
      begin
        move(buf[buf_ptr], buf[0], lng);
      end;

      crc16 := (buf[lng - 1] shl 8) or buf[lng - 2];
      //showmessage(inttohex(crc16,2));
      //showmessage(inttohex(Calc_CRC16_OSDP(AOFB(dword(@buf)+1),lng-2-buf_ptr),2));
      //showmessage(inttohex(DWORD(@buf[0]),2));
      //showmessage(inttohex(DWORD(@buf[1]),2));

      //showmessage(inttohex(Calc_CRC16_OSDP(buf,lng-2),2));

      if (crc16 = Calc_CRC16(buf, lng - 2)) then
      begin
        lng := lng - 2;
        result := ERR_OK;
        inc(m_rx);
      end;
    end;

  end;

  m_comsect.Leave();
end;

constructor CBootloader.Create();
begin
  inherited Create();
  m_tx := 0;
  m_rx := 0;
  m_com := TCom_32.Create(nil);
  m_comsect := TCriticalSection.Create;
  m_sect := TCriticalSection.Create;
  m_terminated := true;
  m_dwSilentInterval := 50;
  //m_lTimeOut:=1000;
  //m_lTimeOut:=50;
  // m_lTimeOut:=500;
  m_lTimeOut := 200;
end;

destructor CBootloader.Destroy();
begin
  StopService();
  m_com.Free();
  m_sect.Free();
  m_comsect.Free();
  inherited Destroy;
end;

function CBootloader.GetTXTR(var tx: DWORD; var rx: DWORD): boolean;
begin
  m_comsect.Enter();
  tx := m_tx;
  rx := m_rx;
  m_comsect.Leave();
  result := true;
end;

function CBootloader.StartService(ps: TComSettings): boolean;
var
  dwSilentInterval: DWORD;
  dcb: TDCB;
  par: single;
  cto: COMMTIMEOUTS;
begin
  if (Started()) then
    StopService();
  m_com.DeviceName := ps.Port;
  //m_com.BaudRate:=cbr9600;// именно тут скорость!!! и нигде иначе ХОХОХО
  m_com.BaudRate := ps.BaudRate;
  //m_com.BaudRate:=cbr57600;

  m_com.Parity := paNone;
  m_com.Stopbits := sb1_0;
  m_com.Databits := da8;

  m_com.Open();
  if (not Started()) then
  begin
    result := false;
    exit;
  end;
  // Настройка таймаутов на задачу
  GetCommState(m_com.fhandle, dcb);
  par := dcb.ByteSize;
  dwSilentInterval := round(((par + 4.0) * 4.0 * 1000.0) / (dcb.BaudRate)) + 1;
  // интервал между пакетами MODBUS  4 символа
  if (dwSilentInterval > m_dwSilentInterval) then
    m_dwSilentInterval := dwSilentInterval;
  GetCommTimeouts(m_com.fhandle, cto);
  cto.ReadIntervalTimeout := m_dwSilentInterval; //Max Char Interval
  cto.ReadTotalTimeoutMultiplier := round(((par + 4.0) * (1.0) * 1000.0) /
    (dcb.BaudRate)); // время одного байта
  if (cto.ReadTotalTimeoutMultiplier <= 0) then
    cto.ReadTotalTimeoutMultiplier := 1;
  cto.ReadTotalTimeoutConstant := m_lTimeOut;
  cto.WriteTotalTimeoutMultiplier := m_dwSilentInterval;
  cto.WriteTotalTimeoutConstant := m_lTimeOut;
  SetCommTimeouts(m_com.fhandle, cto);
  m_terminated := false;
  result := true;
end;

procedure CBootloader.StopService();
begin
  m_terminated := true;
  PurgeComm(m_Com.fHandle, (PURGE_TXABORT or PURGE_RXABORT or PURGE_TXCLEAR or
    PURGE_RXCLEAR));
  m_com.Close();
end;

function CBootloader.Started(): boolean;
begin
  result := m_com.Enabled();
end;

// -----------------------------------------------------------------------------
//                        simple concept
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_GetVersion(Addr: byte; var anRegValues: array of
  byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_GET_VERSION;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_GoToApp(Addr: byte; var anRegValues: array of
  byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_GOTO_APP;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_Reset(Addr: byte; var anRegValues: array of
  byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_RESET;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_Poll_Err(Addr: byte; var anRegValues: array of
  byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_POLL_ERR;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_MassErase(Addr: byte; var anRegValues: array of
  byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_MASS_ERASE;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_NotBootErase(Addr: byte; var anRegValues: array
  of byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_NOTBOOT_ERASE;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_PageListErase(Addr: byte; Count: byte;
  pagelistbuf: array
  of byte; var anRegValues: array of byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8 + Count + 1;

  CTRL := CTRL_MASK_CRC16;

  CMD := CMD_PAGELIST_ERASE;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    abyQuery[6] := Count;

    for iii := 0 to Count - 1 do
      abyQuery[7 + iii] := pagelistbuf[iii];

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_FirmwareSizeErase(Addr: byte; FirmwareSize:longword;
                                             var anRegValues:  array of byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8 + sizeof(longword);

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_FIRMWARE_SIZE_ERASE;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    move(FirmwareSize, abyQuery[6], sizeof(longword));

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_UpdateFirmwareStart(Addr: byte;Offset:word; var anRegValues:
  array of byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8 + sizeof(word);

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_UPDATE_FIRMWARE_START;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    move(Offset,abyQuery[6],sizeof(word));

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

function CBootloader.Bootloader_UpdateFirmwareNext(Addr: byte;adrbuf:word;inputbuf:array of byte;Size:word; var anRegValues:
  array of byte): WORD;
var
  abyQuery: array[0..511] of byte;
  nReplyLength: word;
  iRetry: longint;
  QUERY_LENGHT: integer;
  iii: integer;

  CTRL: byte;
  CMD: byte;
begin
  QUERY_LENGHT := 8+2*sizeof(word)+Size;

  CTRL := CTRL_MASK_CRC16;
  CMD := CMD_UPDATE_FIRMWARE_NEXT;

  result := ERR_INV_RESP;
  iRetry := 0;

  while ((iRetry < COUNT_OF_REPEAT) and (ERR_OK <> result)) do
  begin

    //osdp message
    abyQuery[0] := SOM;
    abyQuery[1] := Addr;
    abyQuery[2] := LOBYTE(QUERY_LENGHT);
    abyQuery[3] := HIBYTE(QUERY_LENGHT);
    abyQuery[4] := CTRL;
    abyQuery[5] := CMD;

    move(adrbuf,abyQuery[6],sizeof(word));
    move(Size,abyQuery[6+sizeof(word)],sizeof(word));
    move(inputbuf[0],abyQuery[6+2*sizeof(word)],Size);

    result := SendGetPack(abyQuery, QUERY_LENGHT);

    if (result = ERR_OK) then
    begin
      if ((abyQuery[0] <> SOM) or (abyQuery[1] <> (Addr + REPLY_ADDICTION)))
        then
      begin
        result := ERR_INV_RESP;
        exit;
      end
      else
      begin
        nReplyLength := ((abyQuery[3] shl 8) + abyQuery[2]);

        for iii := 0 to nReplyLength do
        begin
          anRegValues[iii] := abyQuery[iii];
        end;

      end;
    end; // if (result=ERR_OK)
    inc(iRetry);
  end; // while
end;
// -----------------------------------------------------------------------------

end.
