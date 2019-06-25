#include "stm32f0xx.h"
#include "bootloader_app.h"
#include "crc32.h"
#include <string.h>
#include "system.h"
#include "serial.h"
#include "crc16.h"
#include "variables.h"
#include "uart.h"
#include "flash.h"

#include "crc32.h"

// ----------------- Commands ----------------------
#define CMD_NONE                                0x00
#define CMD_GET_VERSION                         0x01
#define CMD_GOTO_APP                            0x02
#define CMD_RESET                               0x03        
#define CMD_POLL_ERR                            0x04  

#define CMD_MASS_ERASE                          0x05
#define CMD_NOTBOOT_ERASE                       0x06
#define CMD_PAGELIST_ERASE                      0x07
#define CMD_FIRMWARE_SIZE_ERASE                 0x08

#define CMD_UPDATE_FIRMWARE_START               0x09
#define CMD_UPDATE_FIRMWARE_NEXT                0x0A

#define CMD_UPDATE_BOOTLOADER_PREPARE           0x0B
#define CMD_UPDATE_BOOTLOADER_START             0x0C
#define CMD_UPDATE_BOOTLOADER_NEXT              0x0D
// -----------------------------------------------------------------------------

#define CMD_ACK  0x40
#define CMD_NACK 0x41

#define osdp_ID       0x61
#define osdp_PDID     0x45


#define CTRL_MASK_SQN   0x03
#define CTRL_MASK_CRC16 0x04


#define SOM START_OF_MESSAGE // Start of Message

// -----------------------------------------------------------------------------

#define BOOTLOADER_MAX_SIZE        0x00003000
#define BOOTLOADER_PAGES_COUNT     (BOOTLOADER_MAX_SIZE/PAGE_SIZE)
// -----------------------------------------------------------------------------
#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS + BOOTLOADER_MAX_SIZE)

//#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS)

// до какого адреса считаем CRC 
#define MAIN_PROGRAM_STOP_ADDRESS 0x0801FFFF



// -----------------------------------------------------------------------------
#define RAM_START_ADDR 0x20000000
// -----------------------------------------------------------------------------
#define COUNT_INTERRUPTS 48
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// время до автоматического перехода из бутлодера в APP если не нажата кнопка или не получен бутлодеровский пакет
#define TIME_TO_START 5000UL
// -----------------------------------------------------------------------------

#define BOOTLOADER_ERROR_NONE 0x00
#define BOOTLOADER_ERROR_CRC  0x01


#define REPLY_ADDICTION  0x80 


unsigned char g_bootloader_error = BOOTLOADER_ERROR_NONE;// глобальные ошибки бутлодера [отдаем при запросе] 

unsigned long Flash_Addr_Offset = 0UL; // Глобальный оффсет

unsigned char bootloader_mode = 0;// режим работы бутлодера 




// -----------------------------------------------------------------------------
// На ядре M0 нет специального регистра для указания смещения таблицы векторов прерывания.
// типа такого:
// SCB->VTOR = ((unsigned long)MAIN_PROGRAM_START_ADDRESS); 
void Remap_Table(void)
{
  
  // Copy interrupt vector table to the RAM.
  // копируем таблицу векторов прерываний в начало оперативной памяти 
   memcpy((void*)RAM_START_ADDR, (const void*)MAIN_PROGRAM_START_ADDRESS, (COUNT_INTERRUPTS*4UL));

  
  
  

    // Copy interrupt vector table to the RAM.
    //volatile uint32_t *VectorTable = (volatile uint32_t *)0x20000000;
    //uint32_t ui32_VectorIndex = 0;
 
    //for(ui32_VectorIndex = 0; ui32_VectorIndex < 48; ui32_VectorIndex++)
    {
    //    VectorTable[ui32_VectorIndex] = *(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2));
    }
 
   // __HAL_RCC_AHB_FORCE_RESET();
 
    //  Enable SYSCFG peripheral clock
    //__HAL_RCC_SYSCFG_CLK_ENABLE();
    //__HAL_SYSCFG_REMAPMEMORY_SRAM();  
    //__HAL_RCC_AHB_RELEASE_RESET();
     
   __HAL_RCC_SYSCFG_CLK_ENABLE();
   __HAL_SYSCFG_REMAPMEMORY_SRAM();
    
    
    
    // Remap RAM into 0x0000 0000  
  
  
  
  
  
  
  
  


/*  
  
   // работает и без HAL 
  __enable_irq();
  SYSCFG->CFGR1 |= SYSCFG_CFGR1_MEM_MODE;  
  RCC->APB2ENR |= RCC_APB2ENR_SYSCFGCOMPEN;
  __disable_irq();
  __enable_irq();
  __HAL_RCC_AHB_FORCE_RESET();

  //  Enable SYSCFG peripheral clock
  __HAL_RCC_SYSCFG_CLK_ENABLE();

  __HAL_RCC_AHB_RELEASE_RESET();

  
  __HAL_SYSCFG_REMAPMEMORY_SRAM();
  __disable_irq();
  */
}// void Remap_Table(void)
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Переход из бутлодера в пользовательское приложение
void Jump_To_App(void)
{
  /*
  
  unsigned long Jump_Address;
  typedef void (*pFunction)(void);
  pFunction pJump_To_Application;// определим функцию
  
  
  // этим кусочком заменим, для отладки, чтобы видно было в debugger
  //uint32_t *pMem = (uint32_t *)MAIN_PROGRAM_START_ADDRESS;
  //  __set_MSP(*pMem);
  //  pMem++;
  //  void (*pJump_To_Application)(void) = (void (*)(void))(*pMem);

  
  // выключил все прерывания  
  __disable_irq();
  NVIC_DisableIRQ(SysTick_IRQn);
  NVIC_DisableIRQ(USART1_IRQn);
  NVIC_DisableIRQ(FLASH_IRQn);
 
  
  // важно ! ---------------------------------
  SysTick->CTRL  = SysTick_CTRL_CLKSOURCE_Msk;
  // -----------------------------------------
  
  Remap_Table();
  
  
  
  
  Jump_Address = *(__IO uint32_t*) (MAIN_PROGRAM_START_ADDRESS + 4UL);// +4 байта = указатель на reset handler
  
  pJump_To_Application = (pFunction) Jump_Address;
  
  // Initialize user application's Stack Pointer
  __set_MSP(*(__IO unsigned long*) MAIN_PROGRAM_START_ADDRESS);
  
  pJump_To_Application();// Yahhooo мы свободны!
  */
    __disable_irq();
    /*
//отключаем все прерывания в NVIC
NVIC->ICER[0] = 0xFFFFFFFF;
NVIC->ICER[1] = 0xFFFFFFFF;
NVIC->ICER[2] = 0xFFFFFFFF;

//очищаем все pending bit
NVIC->ICPR[0] = 0xFFFFFFFF;
NVIC->ICPR[1] = 0xFFFFFFFF;
NVIC->ICPR[2] = 0xFFFFFFFF;

//Peripheral risit enable (не трогаем reserved bits)
RCC->APB1RSTR = 0x3E7EC83F;
RCC->APB2RSTR = 0x00005E7D;
//Peripheral  risit disable
RCC->APB1RSTR = 0;
RCC->APB2RSTR = 0;
//Peripheral  disable clock
RCC->APB1ENR = 0;
RCC->APB2ENR = 0;
*/
//вырубаем Systick
SysTick->CTRL = 0;
SysTick->LOAD = 0;
SysTick->VAL  = 0;


    HAL_RCC_DeInit();
    HAL_DeInit();
  
    
    typedef void (*pFunction)(void);
  
    uint32_t  JumpAddress = *(__IO uint32_t*)(MAIN_PROGRAM_START_ADDRESS + 4);
    pFunction pJump_To_Application = (pFunction)JumpAddress;
    
  
    
    //
    __disable_irq();
    /*
    NVIC_DisableIRQ(SysTick_IRQn);
    NVIC_DisableIRQ(USART3_6_IRQn);

    NVIC_DisableIRQ(SysTick_IRQn);
    NVIC_DisableIRQ(USART2_IRQn);
 
    NVIC_DisableIRQ(WWDG_IRQn);
    NVIC_DisableIRQ(RTC_IRQn);
    NVIC_DisableIRQ(FLASH_IRQn);
    NVIC_DisableIRQ(RCC_IRQn);
    NVIC_DisableIRQ(EXTI0_1_IRQn);
    NVIC_DisableIRQ(EXTI2_3_IRQn);
    NVIC_DisableIRQ(EXTI4_15_IRQn);
    NVIC_DisableIRQ(DMA1_Channel1_IRQn);
    NVIC_DisableIRQ(DMA1_Channel2_3_IRQn);
    NVIC_DisableIRQ(DMA1_Channel4_5_IRQn);
    NVIC_DisableIRQ(ADC1_IRQn);
    NVIC_DisableIRQ(TIM1_BRK_UP_TRG_COM_IRQn);
    NVIC_DisableIRQ(TIM1_CC_IRQn);
    NVIC_DisableIRQ(TIM3_IRQn);
    NVIC_DisableIRQ(TIM6_IRQn);
    NVIC_DisableIRQ(TIM7_IRQn);
    NVIC_DisableIRQ(TIM14_IRQn);
    NVIC_DisableIRQ(TIM15_IRQn);
    NVIC_DisableIRQ(TIM16_IRQn);
    NVIC_DisableIRQ(TIM17_IRQn);
    NVIC_DisableIRQ(I2C1_IRQn);
    NVIC_DisableIRQ(I2C2_IRQn);
    NVIC_DisableIRQ(SPI1_IRQn);
    NVIC_DisableIRQ(SPI2_IRQn);
    NVIC_DisableIRQ(USART1_IRQn);
    NVIC_DisableIRQ(USART2_IRQn);
    NVIC_DisableIRQ(USART3_6_IRQn);  
    
    */
    
   //__set_PRIMASK(1);
    Remap_Table();
  //__set_PRIMASK(0);

    //__enable_irq();
    //__HAL_RCC_SYSCFG_CLK_ENABLE();
  
    
    __set_MSP(*(__IO uint32_t*)MAIN_PROGRAM_START_ADDRESS);
    

    
    
    pJump_To_Application();
 
  
}
// -----------------------------------------------------------------------------
  
  







// -----------------------------------------------------------------------------
// положительный ответ
void Ack(unsigned char addr)
{
  unsigned short crc16;

  g_pcktcnt = 0x08;
  
  Tx3Buf[0] = START_OF_MESSAGE;
  Tx3Buf[1] = addr + REPLY_ADDICTION;
  Tx3Buf[2] = g_pcktcnt;
  Tx3Buf[3] = 0x00;
  Tx3Buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  Tx3Buf[5] = CMD_ACK;
  
  crc16 = Calc_CRC16(Tx3Buf,g_pcktcnt-2); 

  Tx3Buf[6] = LOBYTE(crc16);
  Tx3Buf[7] = HIBYTE(crc16);
    
}
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
// отрицательный ответ, в теле код ошибки
void Nack(unsigned char addr, unsigned char reason)
{
  unsigned short crc16;
    
  g_pcktcnt = 0x09;
  
  Tx3Buf[0] = START_OF_MESSAGE;
  Tx3Buf[1] = addr + REPLY_ADDICTION;
  Tx3Buf[2] = g_pcktcnt;
  Tx3Buf[3] = 0x00;
  Tx3Buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  Tx3Buf[5] = CMD_NACK;
  Tx3Buf[6] = reason;//
  
  crc16 = Calc_CRC16(Tx3Buf,g_pcktcnt-2); 

  Tx3Buf[7] = LOBYTE(crc16);
  Tx3Buf[8] = HIBYTE(crc16);
  
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// ответ на запрос ошибок
void Poll_Err_Reply(unsigned char addr, unsigned char err)
{
  unsigned short crc16;
    
  g_pcktcnt = 0x09;
  
  Tx3Buf[0] = START_OF_MESSAGE;
  Tx3Buf[1] = addr + REPLY_ADDICTION;
  Tx3Buf[2] = g_pcktcnt;
  Tx3Buf[3] = 0x00;
  Tx3Buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  Tx3Buf[5] = CMD_POLL_ERR;
  Tx3Buf[6] = err;//
  
  crc16 = Calc_CRC16(Tx3Buf,g_pcktcnt-2); 

  Tx3Buf[7] = LOBYTE(crc16);
  Tx3Buf[8] = HIBYTE(crc16);
  
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// ответ на запрос версии
void GetVersion(unsigned char addr)
{
  unsigned short crc16;
    
  g_pcktcnt = 0x0C;
  
  Tx3Buf[0] = START_OF_MESSAGE;
  Tx3Buf[1] = addr + REPLY_ADDICTION;
  Tx3Buf[2] = g_pcktcnt;
  Tx3Buf[3] = 0x00;
  Tx3Buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  Tx3Buf[5] = CMD_GET_VERSION;
  
  Tx3Buf[6] = PROGRAM_VERSION_MAJOR;
  Tx3Buf[7] = PROGRAM_VERSION_MINOR;
  Tx3Buf[8] = PROGRAM_VERSION_BUILD;
  Tx3Buf[9] = MODEL_NUMBER;
  
  crc16 = Calc_CRC16(Tx3Buf,g_pcktcnt-2); 

  Tx3Buf[10] = LOBYTE(crc16);
  Tx3Buf[11] = HIBYTE(crc16);
  

}
// -----------------------------------------------------------------------------
uint32_t calcCrc32(uint8_t* data, uint32_t len)
{
   uint32_t* pBuffer = (uint32_t*) data;
   uint32_t BufferLength = len/4;
   uint32_t index = 0;
   uint32_t res = 0;

   RCC->AHBENR  |= RCC_AHBENR_CRCEN;  
   
   CRC->CR |= CRC_CR_RESET; 

   for(index = 0; index < BufferLength; index++)
   {
     CRC->DR = pBuffer[index];
   }

   res = CRC->DR;
   RCC->AHBENR  &= ~RCC_AHBENR_CRCEN;  
   
   return res;
}

unsigned char isCorrectApp() 
{
  
  uint32_t* read_crc;
  uint32_t calculated_crc; 
  
  // Flash_Read(MAIN_PROGRAM_STOP_ADDRESS-3,&read_crc,4);
  read_crc =(uint32_t*)(MAIN_PROGRAM_STOP_ADDRESS-3); 
  
  __NOP();
  
  calculated_crc = calcCrc32((uint8_t*)MAIN_PROGRAM_START_ADDRESS,(MAIN_PROGRAM_STOP_ADDRESS - MAIN_PROGRAM_START_ADDRESS - 3)); //
  
  return (calculated_crc == *read_crc);
  

  //////return 1;
}

// ----------------------------------
//              PDID
// ----------------------------------
void server_osdp_PDID(unsigned char* buf, unsigned short* lng)
{

	*lng = 0x14;	
	
	buf[0]  = SOM;
	buf[1]  = RxHeader.addr + REPLY_ADDICTION;
	buf[2]  = LOBYTE(*lng);	
	buf[3]  = HIBYTE(*lng);	
	buf[4]  = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;
	buf[5]  = osdp_PDID;
	buf[6]  = VENDOR & 0x000000FF;
	buf[7]  = (VENDOR & 0x0000FF00) >> 8;
	buf[8]  = (VENDOR & 0x00FF0000) >> 16;
	buf[9]  = MODEL_NUMBER;
	buf[10] = MODEL_VERSION;
	buf[11] = (SERIAL_NUMBER & 0x000000FF);
	buf[12] = (SERIAL_NUMBER & 0x0000FF00) >> 8;
	buf[13] = (SERIAL_NUMBER & 0x00FF0000) >> 16;
	buf[14] = (SERIAL_NUMBER & 0xFF000000) >> 24;
	buf[15] = PROGRAM_VERSION_MAJOR;
	buf[16] = PROGRAM_VERSION_MINOR;
	buf[17] = PROGRAM_VERSION_BUILD;
	
}
// ----------------------------------










unsigned char need_jump_to_app = 1;
// -----------------------------------------------------------------------------
// Главный бутлодер-обработчик 
void Process_Bootloader(void)
{

  // ---------------------------------------------------------------------------
  //                Обязательный переход
  // ---------------------------------------------------------------------------  
  // по истечении какого то времени, если нет обновления - стартуем основную программу
  // если есть возможность проверить целостность ее - проверяем
  if (need_jump_to_app)
  {
    if ( bootloader_mode == MODE_NORMAL)
    if (GetTickCount()>TIME_TO_START)
    {
      // старая проверка - если на месте ПО было FFFFFFFF - не стартуем
      //uint32_t *pMem = (uint32_t *)MAIN_PROGRAM_START_ADDRESS;
      //if (*pMem != 0xFFFFFFFF)
      // сейчас проверяем CRC 
      
      if (isCorrectApp()) 
      Jump_To_App();
      else {need_jump_to_app = 0;g_bootloader_error = BOOTLOADER_ERROR_CRC;}
    }// TIME_TO_START
  } // need_jump_to_app
  // ---------------------------------------------------------------------------


  
  
  // Работа с COM-портом:
  // 1 - Получить версию ПО бутлодера
  // 2 - Переход в приложение по команде
  // 3 - Обновление бутлодера
  // 4 - Обновление приложения
  // 5 - Перезагрузка
  
  // -----------------------------------------
  // проверяем команду из сериального обработчика
  if (RxHeader.cmd)
  {
  
    
    switch (RxHeader.cmd)
    {
    // ----- 25.06.2019 добавим ID 
    case osdp_ID:     server_osdp_PDID(Tx3Buf, &g_pcktcnt);
  
      
      
    // -----------------------------------------  
    // получить версии бутлодера - все виды, что есть  
    case CMD_GET_VERSION:
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           // отправить пакет
           GetVersion(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           break;
         }    
    // -----------------------------------------
    // перейти к запуску приложения     
    case CMD_GOTO_APP:
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           if (isCorrectApp())
           Jump_To_App();
           else {g_bootloader_error = BOOTLOADER_ERROR_CRC;}
           break;
         }    
    // -----------------------------------------  
    // Сброс контроллера     
    case CMD_RESET:      
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           NVIC_SystemReset();
           break;
         }    
    // -----------------------------------------
    // запрос ошибок     
    case CMD_POLL_ERR:      
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           Poll_Err_Reply(RxHeader.addr, g_bootloader_error);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           
           break;
         }    
    // -----------------------------------------
    // Полное стирание чипа - пока заблокировано = выдаю NACK = но механизм есть     
    // возникает резонный вопрос: НАКОЙ (тут обычно другое слово). - Для возможного развития бутлодера     
    case CMD_MASS_ERASE: // наверн не выполним никогда     
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           //Ack(RxHeader.addr + 0x80);
           
           Nack(ADDR, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           
           g_bootloader_error = BOOTLOADER_ERROR_NONE;
           
           //Flash_Unlock(); 
           //Flash_Mass_Erase();
           //Flash_Lock(); 

           break;
         }    
    // ----------------------------------------- 
    // стирание страниц всех кроме BOOT-сектора (выделенного под bootloader)
    case CMD_NOTBOOT_ERASE:      
         {
           bootloader_mode = MODE_WAITING_UPDATE_FIRMWARE;

           unsigned long size;

           memcpy((void*)&size,(void*)&p_data[0],4);
           
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           
           // ------------------------------------------------------------------
           Stop_UARTS();
           // ------------------------------------------------------------------
           
           
           Flash_Unlock(); 
           for (unsigned char iii=0; iii<(ALLOW_PAGES_COUNT-BOOTLOADER_PAGES_COUNT); iii++)
           {
             
             ///// test Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS+(unsigned long)PAGE_SIZE*2UL);
             Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)iii);
              
           }
           
           Flash_Lock();
           
           // ------------------------------------------------------------------
           ReInit_UARTS(); 
           // ------------------------------------------------------------------
           
           
           g_bootloader_error = BOOTLOADER_ERROR_NONE;
           //Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS);
           
           
           break;
         }    
    // -----------------------------------------
    // стирание по списку страниц (0,1,2,3,4,5,6,7,8,9,)
    // при этом блокируем стирание адресов ниже MAIN_PROGRAM_START_ADDRESS
    // это страницы 0,1,2,3,4,5 -      
    case CMD_PAGELIST_ERASE:      
         {
           bootloader_mode = MODE_WAITING_UPDATE_FIRMWARE;

           unsigned char count;
           unsigned char buf[256];
           
           count = p_data[0];
           memcpy((void*)buf,(void*)&p_data[1],count);
           
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           
           // ------------------------------------------------------------------
           Stop_UARTS();
           // ------------------------------------------------------------------
           
           
           Flash_Unlock(); 
           for (unsigned char iii=0; iii<count; iii++)
             if ((buf[iii]>(BOOTLOADER_PAGES_COUNT-1))&&(buf[iii]<ALLOW_PAGES_COUNT)) Flash_Erase_Page(BOOTLOADER_START_ADDRESS+PAGE_SIZE*buf[iii]); // проверка, чтобы не затерли бутлодер
           Flash_Lock(); 

           // ------------------------------------------------------------------
           ReInit_UARTS(); 
           // ------------------------------------------------------------------


           
           g_bootloader_error = BOOTLOADER_ERROR_NONE;
           
           break;
         }    
    // -----------------------------------------    
    // стирание страниц по размеру приложения - спускаем размер прошивки и оно само все делает
    // после разбора Intel hex формата - понял, что такая фича неудачная - отдаем NACK      
    case CMD_FIRMWARE_SIZE_ERASE:      
         {
           bootloader_mode = MODE_WAITING_UPDATE_FIRMWARE;

           //unsigned long size;
           
           //memcpy((void*)&size,(void*)&p_data[0],4);

           
           Nack(RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           /*

           // ------------------------------------------------------------------
           Stop_UARTS();
           // ------------------------------------------------------------------
           
 
           Ack(RxHeader.addr + 0x80);
           UART_Send(TxBuf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           //if (size<PAGE_SIZE){Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS);}
           //else
           { unsigned char imax;// стереть секторов подряд 
             
             imax = (unsigned char) (size/(unsigned long)PAGE_SIZE);
             if (!(size%PAGE_SIZE)) imax++;
             
             Flash_Unlock();
             for (unsigned char iii=0; iii<imax; iii++)
               Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS+PAGE_SIZE*iii);
             
             Flash_Lock();

           // ------------------------------------------------------------------
           ReInit_UARTS(); 
           // ------------------------------------------------------------------

           }
           */
           break;
         }    
    // -----------------------------------------     
    // Начало обновления прошивки - посылка offset               
    case CMD_UPDATE_FIRMWARE_START:
         {// Intel hex 
          // директива H167  = Запись расширенного адреса
           unsigned short offs;
           bootloader_mode = MODE_WAITING_UPDATE_FIRMWARE;
           memcpy((void*)&offs,(void*)&p_data[0],2);
           Flash_Addr_Offset = ((unsigned long)offs)<<16;//0x08000000;
           
           if (Flash_Addr_Offset<BOOTLOADER_START_ADDRESS)
           {Flash_Addr_Offset = BOOTLOADER_START_ADDRESS; }  
             
             
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}
           
           
           break;
         }    
    // -----------------------------------------
    // пакет с данными прошивки     
    case CMD_UPDATE_FIRMWARE_NEXT:  
         {
           unsigned short lng;
           unsigned short adr;
           
           bootloader_mode = MODE_WAITING_UPDATE_FIRMWARE;

           memcpy((void*)&adr,(void*)&p_data[0],2);
           memcpy((void*)&lng,(void*)&p_data[2],2);
           memcpy((void*)FlashBuf,(void*)&p_data[4],lng);
           
           __NOP();
           
           Ack(RxHeader.addr);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}

           
           
           if (!((Flash_Addr_Offset+adr)<MAIN_PROGRAM_START_ADDRESS))
           {  
             Flash_Unlock(); 
             Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
             Flash_Lock();
           }   
           //Flash_Addr_Offset +=lng;
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_PREPARE:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           Nack(RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}
           
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_START:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;
           
           Nack(RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}
           
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_NEXT:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           Nack(RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}
           
           break;
         }    
    // -----------------------------------------
    default:
         {
           Nack(RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(Tx3Buf,g_pcktcnt);
           while(!UART_Transmission_Complete()) {}
           break;
         }
    // -----------------------------------------
    }// switch  
    
    RxHeader.cmd = CMD_NONE;// сбросим команду в 0, чтобы повторно не зайти в обработчик
  
  }// if (RxHeader.cmd)
  
 
}// void Process_Bootloader(void)



