// ************************************** ****************** //
//             		Модуль для работы с EEPROM-памятью   //
//                  		25LС1024                     //
//                  	      Рубеж (Саратов)                //
//                 	      kirillovalex             	     //
// ********************************************************  //
#include "25LC1024.h"
#include "spi.h"
#include "stm32f0xx_hal.h"

#include "bits.h"

#include "system.h"

#define PAGE_SIZE (256L)
#define SECTOR_SIZE (16L*PAGE_SIZE)		// 4096L
#define CHIP_SIZE (8198L*SECTOR_SIZE)		// (8L*1024L*1024L)	



///#define CHIP_BUFFER_SIZE PAGE_SIZE





//#define DELAYFM for(unsigned short i=0;i<0x0FFF;i++);
//#define DELAYFM for(unsigned short i=0;i<0x0F;i++);
#define DELAYFM //Delay(6)





  // OP-codes для работы с памятью 25LC1024
#define EEPROM_READ  0x03
#define EEPROM_WRITE 0x02
#define EEPROM_WREN  0x06
#define EEPROM_WRDI  0x04
#define EEPROM_RDSR  0x05
#define EEPROM_WRSR  0x01
#define EEPROM_PE    0x42
#define EEPROM_SE    0xD8
#define EEPROM_CE    0xC7
#define EEPROM_RDID  0xAB	// JEDEC
#define EEPROM_DPD   0xB9



#define WIP BIT0



// -----------------------------------------------------------------------------
// Read data from memory array beginning at selected address
// -----------------------------------------------------------------------------
void ReadData(unsigned long adr, unsigned char* buf, unsigned long lng)
{
   // 0. CS on
   CS_ON(); 
   // 1. send EEPROM_READ
   SPI1_Write(EEPROM_READ);
   // 2. send 24-bit adr
   SPI1_Write((adr&0x00FF0000)>>16);
   SPI1_Write((adr&0x0000FF00)>>8);
   SPI1_Write((adr&0x000000FF));
   // 3. собственно сам read - бесконечно по кругу, если надо
   for (unsigned long iii = 0; iii<lng; iii++)
   {
     buf[iii] = SPI1_Read();
   }  
   // 4. CS off
   CS_OFF(); 
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Write data to memory array beginning at selected address
// -----------------------------------------------------------------------------
void WriteData(unsigned long adr, unsigned char* buf, unsigned long lng)
{
  // 0. WREN();
  WREN();


  DELAYFM;


  // 1. CS on
  CS_ON(); 
  // 2. send EEPROM_WRITE
  SPI1_Write(EEPROM_WRITE);
  // 3. send adr
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  // 4. write array
  for (unsigned long iii = 0; iii<lng; iii++ )
  {
    SPI1_Write(buf[iii]);
  }  
  // 5. CS off
  CS_OFF();
  
  DELAYFM;
  
  
  // 6. WRDIS();
  WRDIS();
  

}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Set the write enable latch (enable write operations)
// -----------------------------------------------------------------------------
void WREN(void)
{
  // CS
  CS_ON(); 
  // send EEPROM_WREN
  SPI1_Write(EEPROM_WREN);
  // CS
  CS_OFF(); 
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Reset the write enable latch (disable write operations)
// -----------------------------------------------------------------------------
void WRDIS(void)
{ 
  // CS 
  CS_ON(); 
  // send EEPROM_WRDI
  SPI1_Write(EEPROM_WRDI);
  // CS
  CS_OFF(); 
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Read STATUS register
// -----------------------------------------------------------------------------
unsigned char ReadStatusReg(void)
{
  unsigned char res = 0;
  // send EEPROM_RDSR
  // read REGISTER
  
  return res;
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// 25LC1024 is busy
// -----------------------------------------------------------------------------
unsigned char Busy(void)
{

  unsigned char res = 0;
  
  if (ReadStatusReg() & WIP) res = 1;
  
  return res;

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Write STATUS register 
// -----------------------------------------------------------------------------
void WriteStatusReg(unsigned char sr)
{
  // send EEPROM_WRSR
  // send REGISTER
  
  return;
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Page Erase – erase one page in memory array
// -----------------------------------------------------------------------------
void PageErase(unsigned long adr)
{

  // send WREN
  WREN();

 DELAYFM;

  // CS on
  CS_ON();
  // send EEPROM_PE
  SPI1_Write(EEPROM_PE);
  // send adr 24-bit
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  
  // CS off
  CS_OFF();
}
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Sector Erase – erase one sector in memory array
// -----------------------------------------------------------------------------
void SectorErase(unsigned long adr)
{
  // send WREN
  WREN();  

  DELAYFM;
  
  // CS on
  CS_ON();
  // send EEPROM_SE
  SPI1_Write(EEPROM_SE);
  // send adr 24-bit
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  // wait 10 ms
  
  
  // CS off
  CS_OFF();

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Chip Erase – erase all sectors in memory array
// -----------------------------------------------------------------------------
void ChipErase(void)
{

  // send WREN
  WREN();  

  DELAYFM;

  // CS on
  CS_ON();
  // send EEPROM_CE
  SPI1_Write(EEPROM_CE);

  // CS off
  CS_OFF();

}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
unsigned char Release_From_Deep_Power_Down_And_Electronic_Signature(void)
{
  unsigned char signid = 0;
  unsigned long adr = 0;
  
  CS_ON();
  
  DELAYFM;
  
  SPI1_Write(EEPROM_RDID);
    
  SPI1_Write((adr&0x00FF0000)>>16);
  SPI1_Write((adr&0x0000FF00)>>8);
  SPI1_Write((adr&0x000000FF));
  
  signid = SPI1_Read();
  
  CS_OFF();
    
  return signid;
  
}












/*

// 
#define WIP BIT0


// predefinitions --------------------------------------------------------------

void Enter_4B(unsigned char FlashNum);

void Set_WEL_bit(unsigned char FlashNum);

unsigned char WriteFlashBuf_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng);
unsigned char ReadFlashBuf_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng, unsigned long maxsize);

unsigned char Read_Status_Register_MX25L256(unsigned char FlashNum);
void Write_Status_Register_MX25L256(unsigned char FlashNum,unsigned char sr);

void Read_ID_MX25L256(unsigned char FlashNum,unsigned char* ManID, unsigned char* MemTyp,unsigned char* MemCap);

void WaitMePlease(unsigned char FlashNum);

unsigned char StoreField_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng);
unsigned char ReStoreField_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng, unsigned long maxsize);

unsigned long CalcFormat(unsigned long adr,unsigned long lng);

void ThroughRead(unsigned long adr,unsigned char* buf, unsigned long lng, unsigned long maxsize);
void ThroughWrite(unsigned long adr,unsigned char* buf, unsigned long lng);

void ChunkBufferWrite(unsigned long adr,unsigned char* buf, unsigned long lng);


// -----------------------------------------------------------------------------





// _____________________________________________________________________________
// вход в 4-и mode = будем везде его использовать (EN4B)
void Enter_4B(unsigned char FlashNum)
{
        NORFLASHSELECT(FlashNum);        // Chip Select
        
	DELAYFM;                              // Задержка 
		
	SSP1Send(EN4B);		              // команда входа в режим
        
	DELAYFM;

        NORFLASHDESELECT(FlashNum);      // Chip DeSelect

	DELAYFM;

}


// _____________________________________________________________________________





// _____________________________________________________________________________
// Установка признака записи WEL-бита 
void Set_WEL_bit(unsigned char FlashNum)
{

        NORFLASHSELECT(FlashNum);        // Chip Select
        
	DELAYFM;                              // Задержка (опционально)[тут и далее] 
		
	SSP1Send(WREN);		              // команда на разрешение записи WRITE ENABLE
        
	DELAYFM;

        NORFLASHDESELECT(FlashNum);      // Chip DeSelect

	DELAYFM;

}



// _____________________________________________________________________________
// общая часть нескольких функций
void SEND_ADR(unsigned long adr)
{

        // далее 4 байта адреса
	SSP1Send((adr >> 24)&0x000000FF);
	DELAYFM;	

	SSP1Send((adr >> 16)&0x000000FF);
	DELAYFM;	

	SSP1Send((adr >> 8 )&0x000000FF);
	DELAYFM;	

 	SSP1Send( adr       &0x000000FF);
	DELAYFM;	

}
// _____________________________________________________________________________


// _____________________________________________________________________________
// пишем от 1 до 256 байт
// процедура записи буфера во flash, 1 - успешная запись  - собственно - всегда успешно - проверять тут не будем
unsigned char WriteFlashBuf_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng)
{
 
        Init_SPI_NOR();
  
        Enter_4B(FlashNum);                       // -> ENTER 4-BYTE MODE
        
	Set_WEL_bit(FlashNum);              // Установка WEL-бита
  
  
	NORFLASHSELECT(FlashNum);      // ChipSelect

	DELAYFM;

        SSP1Send(WRITE);		// команда на запись WRITE
      
        DELAYFM;

        SEND_ADR(adr);

	for (unsigned long idx = 0; idx < lng; idx++){ SSP1Send(buf[idx]); }// записываем все данные

        DELAYFM;
        
        while ( !(SSP1SR_bit.TFE) );//пока  ! Tx Fifo Empty
  
        DELAYFM;DELAYFM;DELAYFM;DELAYFM;DELAYFM;DELAYFM;        
        
	NORFLASHDESELECT(FlashNum);// снимем чипселект

	return 1;
}
// _____________________________________________________________________________


// _____________________________________________________________________________
// читаем от 1 до бескон. байт
// процедура чтения буфера из flash, 1 - ПРОЧИТАЛИ
unsigned char ReadFlashBuf_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng, unsigned long maxsize)
{
//        unsigned char eject;
        if (lng>maxsize) return 0;
  
        Init_SPI_NOR();
  
        Enter_4B(FlashNum);                       // -> ENTER 4-BYTE MODE        
        
	NORFLASHSELECT(FlashNum);

	DELAYFM;

        SSP1Send(READ);			// команда чтение
        				
	DELAYFM;	

        SEND_ADR(adr);        
        
        unsigned char eject=SSP1DR;// 4b
        eject=SSP1DR;eject=SSP1DR;eject=SSP1DR;eject=SSP1DR;eject=SSP1DR;// здесь вычитываем из буферного регистра, что сами же в него и записали = 4 раза +1
        //bufL[0]=SSP1DR;bufL[1]=SSP1DR;bufL[2]=SSP1DR;bufL[3]=SSP1DR;
	for(unsigned long idx=0;idx<lng;idx++){ buf[idx]=SSP1Receive();}// читаем
  	//for(unsigned long idx=0;idx<lng;idx++){ bufL[idx+4]=SSP1Receive();}// читаем
      
        DELAYFM;

	NORFLASHDESELECT(FlashNum);// снимем чипселект
	return 1;
}
// _____________________________________________________________________________









// _____________________________________________________________________________
// Чтение Статусного регистра
unsigned char Read_Status_Register_MX25L256(unsigned char FlashNum)
{
  unsigned char sr;
//  unsigned char eject;  

        
//  debug  = SET WEL in Status Register        
//    	Set_WEL_bit(FlashNum);

        Init_SPI_NOR();
  
        NORFLASHSELECT(FlashNum);			// включим чипселект
        
	DELAYFM;

  
        SSP1Send(RDSR);		//  READ STATUS REGISTER
        
	DELAYFM;
        
 
        unsigned char eject = SSP1DR;           // вычитываем из статусного регистра, что сами в него послали (при RDSR) - иначе данные будут сдвинуты
       
        sr=SSP1Receive();         // а теперь реальное чтение статуса
        
	DELAYFM;
        
	NORFLASHDESELECT(FlashNum);// снимем чипселект

	return sr;
}
// _____________________________________________________________________________


// _____________________________________________________________________________
void Write_Status_Register_MX25L256(unsigned char FlashNum,unsigned char sr)
{

  
  	Set_WEL_bit(FlashNum);

  
	NORFLASHSELECT(FlashNum);

	DELAYFM;

        SSP1Send(WRSR);		// команда на запись SR
 
	DELAYFM;
            
        SSP1Send(sr);

        DELAYFM;

        NORFLASHDESELECT(FlashNum);	
}
// _____________________________________________________________________________



// _____________________________________________________________________________
// прочитаем ID микросхемы = по даташиту BFh 25h 4Bh
void Read_ID_MX25L256(unsigned char FlashNum,unsigned char* ManID, unsigned char* MemTyp,unsigned char* MemCap)
{

//unsigned char eject;  
        
        Init_SPI_NOR();


        NORFLASHSELECT(FlashNum);
        
        
	DELAYFM;
		

	SSP1Send(RDID);		      // read ID
        
	DELAYFM;
        
        
        unsigned char eject = SSP1DR;               // забираем из буфера, что ранее в него толкали 
        // а теперь реальное чтение ))
        *ManID=SSP1Receive();         // id
        
	DELAYFM;

        *MemTyp=SSP1Receive();        // type
        
	DELAYFM;        

        *MemCap=SSP1Receive();        // capacity
        
	DELAYFM;        
        
	NORFLASHDESELECT(FlashNum);// снимем чипселект


}
// _____________________________________________________________________________




// _____________________________________________________________________________
// СТИРАЕМ ВСЕ!
void Chip_Erase(unsigned char FlashNum)
{
        Init_SPI_NOR();

        Enter_4B(FlashNum);                       // -> ENTER 4-BYTE MODE
        
        Set_WEL_bit(FlashNum);        // set WEL_bit в статусном регистре

	NORFLASHSELECT(FlashNum);// chip select

	DELAYFM;

        SSP1Send(BE); 		      // команда на булку
 
	DELAYFM;

        NORFLASHDESELECT(FlashNum);	
        
        
        WaitMePlease(FlashNum);

}
// _____________________________________________________________________________

// _____________________________________________________________________________
// СТИРАЕМ ВСЕ!
// валидный адрес - адрес внутри сектора сектора от 0-3FFFFh - 64 штуки от 0 до 63
void Sector_Erase(unsigned char FlashNum,unsigned long adr)
{
        
        Init_SPI_NOR();

        Enter_4B(FlashNum);                       // -> ENTER 4-BYTE MODE        
        
        Set_WEL_bit(FlashNum);        // set WEL_bit в статусном регистре

	NORFLASHSELECT(FlashNum);// chip select

	DELAYFM;

        SSP1Send(SE); 		      // команда на Sector erase
 
        SEND_ADR(adr);
        
        NORFLASHDESELECT(FlashNum);	
        
        
        WaitMePlease(FlashNum);

}
// _____________________________________________________________________________





// ====================== Команды более высокого уровня ========================

// ожидание сброса бита "Занятости памяти"
// _____________________________________________________________________________
void WaitMePlease(unsigned char FlashNum)
{
  while (0!=(Read_Status_Register_MX25L256(FlashNum)&WIP));
}
// _____________________________________________________________________________






// =============================================================================


// _____________________________________________________________________________
// сюда приходят данные не более чем 256b = ограничение - в вышестоящей F
unsigned char StoreField_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng)
{
        unsigned long newadr;

  
       // ЕСЛИ НАЧАЛО СТРАНИЦЫ - это еще и начало сектора - тогда форматируем
       if (0==(adr%SECTOR_SIZE))
       {
              Sector_Erase(FlashNum,adr);                                // форматируем сектор
             // WaitMePlease(FlashNum); // проверка на оконченность операции формата

       }           

       
       newadr=(adr/PAGE_SIZE+1L)*PAGE_SIZE;// адрес следующей страницы = поэтому +1
       
       if (lng<=(newadr-adr))
       {
            WriteFlashBuf_MX25L256(FlashNum,adr,buf, lng);// пишем        
       
       }  
       else
       {
            WriteFlashBuf_MX25L256(FlashNum,adr,buf,(newadr-adr));// сначала в хвост страницы запишем
  
            WaitMePlease(FlashNum);            


            if (0==(newadr%SECTOR_SIZE))
            {
              Sector_Erase(FlashNum,newadr);                                // форматируем сектор
              //WaitMePlease(FlashNum); // проверка на оконченность операции формата

            }           

            WriteFlashBuf_MX25L256(FlashNum,newadr,buf+(newadr-adr),lng-(newadr-adr));// теперь остатки в новую страницу
            
       }// else  
       

       
       
                     
            
            
        
          
    
        // проверка на ненулевое значение WIP-бита статусного регистра, что говорит о завершении внутренней записи в микросхеме
        // пока бит не обнулится - писать далее нельзя, ограничиваем тут, временем.
        // для единичной записи - не критично, а вот если будет массовая запись,
        // то тут обеспечим качественную запись.
        // Выше по уровню алгоритм разбивает посылки на группы по 256 байт, а 
        // здесь обеспечиваем "бесперебойную" работу путем окладывания след. записи до обнуления WIP-бита
        WaitMePlease(FlashNum);

        

	return 0;


}


#define COUNT_REREAD_NOR 1
// _____________________________________________________________________________
// прочитать область с двубайтной кс в конце (ret 1=OK)
unsigned char ReStoreField_MX25L256(unsigned char FlashNum,unsigned long adr, unsigned char *buf, unsigned long lng, unsigned long maxsize)
{
	unsigned char rep;
        unsigned char rez;
//	unsigned short crc;
	// чтение
	rep = 0;rez=0;
	while ((rep < COUNT_REREAD_NOR)&&(!rez)) 
        {
		rep++;
		if (ReadFlashBuf_MX25L256(FlashNum,adr, buf, lng, maxsize)) 
		{
                          rez=1;
		}
	}
	return rez;



}
// _____________________________________________________________________________



// _____________________________________________________________________________
// размер единого адресного пространств
unsigned long GetFullSize(void)
{
  return (CHIP_SIZE*2L);          // Вернем размер двух микросхем
}
// _____________________________________________________________________________

// _____________________________________________________________________________
// размер сектора
unsigned long GetMX25L256SectorSize(void)
{
  return (SECTOR_SIZE);          // Вернем размер сектора [ибо стирается тока посекторно] 
}
// _____________________________________________________________________________





// _____________________________________________________________________________
unsigned long CalcFormat(unsigned long adr,unsigned long lng)
{
   unsigned long iii;
   unsigned long cc;
   unsigned long tempadr;
   unsigned char flnum;
//   unsigned short cnt;
   
   
   if ((adr+lng)>GetFullSize()){return 0;}
   
   cc=(lng/SECTOR_SIZE);
   if (lng%SECTOR_SIZE) cc++;
   if ((adr%SECTOR_SIZE)) cc++;
   
   for (iii=0;iii<cc;iii++)
   {
      tempadr=iii*SECTOR_SIZE;
      if (tempadr>(CHIP_SIZE-1)) {flnum=NORFLASH_2;tempadr-=CHIP_SIZE;}else{flnum=NORFLASH_1;}
   
      Sector_Erase(flnum,tempadr);
     //WaitMePlease(flnum);
   }  
   

   return cc;// вернули количество секторов

}
// _____________________________________________________________________________





// _____________________________________________________________________________
// сквозная запись в 2 микросхемы как в единое пространство
void ThroughWrite(unsigned long adr,unsigned char* buf, unsigned long lng)
{
unsigned long offs;  

  
  if ((adr+lng)>GetFullSize()){return;}
  
  
  if (adr>(CHIP_SIZE-1))// адрес больше размера микросхемы
  {
     StoreField_MX25L256(NORFLASH_2,(adr-CHIP_SIZE),buf,lng);  // пишем во вторую микросхему
     
  }// adr chip size
  else
  {
      if ((adr+lng)<=CHIP_SIZE)// все нужные адреса для записи находятся в юрисдикции первой микросхемы
      {
        StoreField_MX25L256(NORFLASH_1,adr,buf,lng);  // пишем в первую микросхему
      }
      else// попали на стык микросхем
      {
          offs=(CHIP_SIZE-adr);
          
          if (offs) StoreField_MX25L256(NORFLASH_1,adr,buf,offs);        // пишем в первую
          
          StoreField_MX25L256(NORFLASH_2,0,buf+offs,lng-offs); // затем во вторую
      }
      
  }// else chip size  
  
  
  
}
// _____________________________________________________________________________



// _____________________________________________________________________________
void ChunkBufferWrite(unsigned long adr,unsigned char* buf, unsigned long lng)
{
  unsigned long count,countlast;
  unsigned long iii;
  
  
    
  
    if (lng<=CHIP_BUFFER_SIZE)// размер записываем данных меньше размера чанка = пишем сразу все
    {
        ThroughWrite(adr,buf,lng);
    }
    else // иначе придется постараться
    {
        count=lng/CHIP_BUFFER_SIZE;   // считаем количество полных чанков
        for (iii=0;iii<count;iii++)
        {
            ThroughWrite(adr+iii*CHIP_BUFFER_SIZE,buf+iii*CHIP_BUFFER_SIZE,CHIP_BUFFER_SIZE);  // пишем 
        
        }// for
        
        countlast=lng-(count*CHIP_BUFFER_SIZE);// теперь остатки 
        if (countlast>0)// если конечно они есть
        {
            ThroughWrite(adr+count*CHIP_BUFFER_SIZE,buf+count*CHIP_BUFFER_SIZE,countlast);  
        
        }  
        
    }// else  
}
// _____________________________________________________________________________




// _____________________________________________________________________________
void ThroughRead(unsigned long adr,unsigned char* buf, unsigned long lng, unsigned long maxsize)
{
unsigned long offs;  
  
  if ((adr+lng)>GetFullSize()){return;}
  
  
  if (adr>(CHIP_SIZE-1))// адрес больше размера микросхемы
  {
     ReStoreField_MX25L256(NORFLASH_2,(adr-CHIP_SIZE),buf,lng,maxsize);  // читаем из второй микросхемы
  }// adr chip size
  else
  {
      if ((adr+lng)<=(CHIP_SIZE)) // все нужные адреса для чтения находятся в юрисдикции первой микросхемы
      {
        ReStoreField_MX25L256(NORFLASH_1,adr,buf,lng, maxsize);  // читаем из первой микросхемы
      }
      else  // попали на стык микросхем
      {   
          offs=(CHIP_SIZE-adr);                         
          if (offs) ReStoreField_MX25L256(NORFLASH_1,adr,buf,offs,maxsize);          // читаем из первой
          ReStoreField_MX25L256(NORFLASH_2,0,buf+offs,lng-offs,maxsize);   // потом из второй
      }
      
  }// else chip size  
  

}
// _____________________________________________________________________________

*/