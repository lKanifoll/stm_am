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
#include "wdt.h"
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


#define CMD_UPDATE_BOOTLOADER_PAGELIST_ERASE    0x0B
#define CMD_UPDATE_BOOTLOADER_START             0x0C
#define CMD_UPDATE_BOOTLOADER_NEXT              0x0D
#define CMD_UPDATE_RAMBOOTLOADER_NEXT           0x0E
#define CMD_UPDATE_BOOTLOADER_GOTO              0x0F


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
#define BOOTLOADER_PAGES_COUNT     (BOOTLOADER_MAX_SIZE/PAGE_SIZE) // page size 2K, so it's 6 pages for BOOT
// -----------------------------------------------------------------------------
#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS + BOOTLOADER_MAX_SIZE)
//#define MAIN_PROGRAM_START_ADDRESS 0x08004000
//#define MAIN_PROGRAM_START_ADDRESS (BOOTLOADER_START_ADDRESS)

// до какого адреса считаем CRC 
#define MAIN_PROGRAM_STOP_ADDRESS (0x0801FFFF + 0x1000)
//#define MAIN_PROGRAM_STOP_ADDRESS 0x08012FFF

#define VECTOR_TABLE_CUSTOM_ADDR   0x08030000

// -----------------------------------------------------------------------------
#define SECTION_SIZE_OFFSET     0x10000
#define SECTION_1_ADDRESS       0x08003000
#define SECTION_2_ADDRESS       0x08013000
#define LOAD_SECTION_ADDRESS    2 //0x08023000

 


// -----------------------------------------------------------------------------
#define RAM_START_ADDRESS 0x20000000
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

unsigned char fw_page_buffer[2048];

unsigned long BootLoader_Offset = 0;
unsigned long BootLoader_MainAdr = 0;
unsigned long BootLoader_GotoAdr = 0;


// для bootl
void Jump_To_Adr(unsigned long gotoadr);
unsigned char isCorrectBoot(unsigned long gotoadr);
// -----------------------------------------------------------------------------
// На ядре M0 нет специального регистра для указания смещения таблицы векторов прерывания.
// типа такого:
// SCB->VTOR = ((unsigned long)MAIN_PROGRAM_START_ADDRESS); 

void Remap_Table(void)
{
  
  // Copy interrupt vector table to the RAM.
  // копируем таблицу векторов прерываний в начало оперативной памяти 
  // memcpy((void*)RAM_START_ADDRESS, (const void*)MAIN_PROGRAM_START_ADDRESS, (COUNT_INTERRUPTS*4UL));
    if(load_partition == 1)
       memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_1_ADDRESS, (COUNT_INTERRUPTS*4UL));
    if(load_partition == 2)
       memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_2_ADDRESS, (COUNT_INTERRUPTS*4UL));
   /*
   uint32_t ui32_VectorIndex[48];
    for(i = 0; i < 48; i++)
    {
        //VectorTable[ui32_VectorIndex] = *(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2));
        ui32_VectorIndex[i] = *(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS) + 0x1000;
    }   
  */
   /*
      // Copy interrupt vector table to the RAM.
    //volatile uint32_t *VectorTable = (volatile uint32_t *)0x20000000;
    //uint32_t *VectorTable = (uint32_t *)0x08030000;
    uint32_t ui32_VectorIndex = 0;
    uint32_t VectorTable[48];
    for(ui32_VectorIndex = 0; ui32_VectorIndex < 48; ui32_VectorIndex++)
    {
        if(ui32_VectorIndex == 0)
          VectorTable[ui32_VectorIndex] = (*(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2))); 
        else if(*(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2)) == 0)
          VectorTable[ui32_VectorIndex] = (*(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2))); 
        else
          VectorTable[ui32_VectorIndex] = (*(__IO uint32_t*)((uint32_t)MAIN_PROGRAM_START_ADDRESS + (ui32_VectorIndex << 2))) + 0x1000;
    } 
    //vect_buff[0] = 0xAAAAAAAA;
    //memcpy((void*)(MAIN_PROGRAM_START_ADDRESS - 4), (const void*)vect_buff, 4);
*/
  
  // memcpy((void*)vect_buff, (const void*)VectorTable, (COUNT_INTERRUPTS*4UL));
/*         
   Flash_Unlock(); 
   Flash_Erase_Page(VECTOR_TABLE_CUSTOM_ADDR);
   Flash_Write(VECTOR_TABLE_CUSTOM_ADDR,(unsigned char*)VectorTable,192);
   Flash_Lock();

   Flash_Unlock(); 
   Flash_Erase_Page(VECTOR_TABLE_CUSTOM_ADDR);
   Flash_Write(VECTOR_TABLE_CUSTOM_ADDR,(unsigned char*)MAIN_PROGRAM_START_ADDRESS,192);
   Flash_Lock();   
*/
    
   __HAL_RCC_WWDG_CLK_DISABLE();
   __HAL_RCC_SYSCFG_CLK_ENABLE();
   __HAL_SYSCFG_REMAPMEMORY_SRAM();

    
}// void Remap_Table(void)
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// Переход из бутлодера в пользовательское приложение

void Jump_To_App(void)
{
/*
    __disable_irq();

    //вырубаем Systick
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;

    HAL_RCC_DeInit();
    HAL_DeInit();
    typedef void (*pFunction)(void);
    uint32_t JumpAddress = *(__IO uint32_t*)((*load_section == 1 ? SECTION_1_ADDRESS : SECTION_2_ADDRESS) + 4);
    pFunction pJump_To_Application = (pFunction)JumpAddress;
      
      __disable_irq();
      
      //Remap_Table();
     memcpy((void*)RAM_START_ADDRESS, (const void*)(*load_section == 1 ? SECTION_1_ADDRESS : SECTION_2_ADDRESS), (COUNT_INTERRUPTS*4UL));

     __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF 
     __HAL_RCC_SYSCFG_CLK_ENABLE();
     __HAL_SYSCFG_REMAPMEMORY_SRAM();      

      __set_MSP(*(__IO uint32_t*)(*load_section == 1 ? SECTION_1_ADDRESS : SECTION_2_ADDRESS));
      
      pJump_To_Application();      
*/    
    __disable_irq();

    //???????? Systick
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL  = 0;


    HAL_RCC_DeInit();
    HAL_DeInit();
  
    uint32_t  JumpAddress = 0;
    typedef void (*pFunction)(void);
    if(load_partition == 1)
    {
      JumpAddress = *(__IO uint32_t*)(SECTION_1_ADDRESS+4);
    }
    if(load_partition == 2)
    {
      JumpAddress = *(__IO uint32_t*)(SECTION_2_ADDRESS+4);
    }
    
    pFunction pJump_To_Application = (pFunction)JumpAddress;
    

    __disable_irq();
 
    Remap_Table();
    
    if(load_partition == 1)
    {
      __set_MSP(*(__IO uint32_t*)(SECTION_1_ADDRESS));
    }
    if(load_partition == 2)
    {
      __set_MSP(*(__IO uint32_t*)(SECTION_2_ADDRESS));
    }

    
    pJump_To_Application();    
    
    

    /*
    
    switch(*load_section1)
    {
    case 1:
      {
      typedef void (*pFunction)(void);
      uint32_t JumpAddress = *(__IO uint32_t*)(SECTION_1_ADDRESS + 4);
      pFunction pJump_To_Application = (pFunction)JumpAddress;
      
      __disable_irq();
      
      //Remap_Table();
     memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_1_ADDRESS, (COUNT_INTERRUPTS*4UL));

     __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF 
     __HAL_RCC_SYSCFG_CLK_ENABLE();
     __HAL_SYSCFG_REMAPMEMORY_SRAM();      

      __set_MSP(*(__IO uint32_t*)SECTION_1_ADDRESS);
      
      pJump_To_Application();      
      break;
      }
    case 2:
      {
      typedef void (*pFunction)(void);
      uint32_t JumpAddress = *(__IO uint32_t*)(SECTION_2_ADDRESS + 4);
      pFunction pJump_To_Application = (pFunction)JumpAddress;
      
      __disable_irq();
      
      //Remap_Table();
     memcpy((void*)RAM_START_ADDRESS, (const void*)SECTION_2_ADDRESS, (COUNT_INTERRUPTS*4UL));

     __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF 
     __HAL_RCC_SYSCFG_CLK_ENABLE();
     __HAL_SYSCFG_REMAPMEMORY_SRAM();      

      __set_MSP(*(__IO uint32_t*)SECTION_2_ADDRESS);
      
      pJump_To_Application();       
      break;
      }
      
    }
    */
    
    
    
  /*
    uint32_t  JumpAddress = *(__IO uint32_t*)(MAIN_PROGRAM_START_ADDRESS + 4);
    pFunction pJump_To_Application = (pFunction)JumpAddress;
    
    __disable_irq();
    
    Remap_Table();

    __set_MSP(*(__IO uint32_t*)MAIN_PROGRAM_START_ADDRESS);
    
    pJump_To_Application();
*/
}
// -----------------------------------------------------------------------------
  
  
// -----------------------------------------------------------------------------
// положительный ответ
void Ack(unsigned char* buf, unsigned short* lng, unsigned char addr)
{
  unsigned short crc16;

  *lng = 0x08;
  
  buf[0] = START_OF_MESSAGE;
  buf[1] = addr + REPLY_ADDICTION;
  buf[2] = *lng;
  buf[3] = 0x00;
  buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  buf[5] = CMD_ACK;
  
  crc16 = Calc_CRC16(buf,*lng-2); 

  buf[6] = LOBYTE(crc16);
  buf[7] = HIBYTE(crc16);
    
}
// -----------------------------------------------------------------------------



// -----------------------------------------------------------------------------
// отрицательный ответ, в теле код ошибки
void Nack(unsigned char* buf, unsigned short* lng, unsigned char addr, unsigned char reason)
{
  unsigned short crc16;
    
  *lng = 0x09;
  
  buf[0] = START_OF_MESSAGE;
  buf[1] = addr + REPLY_ADDICTION;
  buf[2] = *lng;
  buf[3] = 0x00;
  buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  buf[5] = CMD_NACK;
  buf[6] = reason;//
  
  crc16 = Calc_CRC16(buf,*lng-2); 

  buf[7] = LOBYTE(crc16);
  buf[8] = HIBYTE(crc16);
  
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// ответ на запрос ошибок
void Poll_Err_Reply(unsigned char* buf, unsigned short* lng, unsigned char addr, unsigned char err)
{
  unsigned short crc16;
    
  *lng = 0x09;
  
  buf[0] = START_OF_MESSAGE;
  buf[1] = addr + REPLY_ADDICTION;
  buf[2] = *lng;
  buf[3] = 0x00;
  buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  buf[5] = CMD_POLL_ERR;
  buf[6] = err;//
  
  crc16 = Calc_CRC16(buf,*lng-2); 

  buf[7] = LOBYTE(crc16);
  buf[8] = HIBYTE(crc16);
  
}
// -----------------------------------------------------------------------------


// -----------------------------------------------------------------------------
// ответ на запрос версии
void GetVersion(unsigned char* buf, unsigned short* lng, unsigned char addr)
{
  unsigned short crc16;
    
  *lng = 0x0C;
  
  buf[0] = START_OF_MESSAGE;
  buf[1] = addr + REPLY_ADDICTION;
  buf[2] = *lng;
  buf[3] = 0x00;
  buf[4] = (RxHeader.ctrl & CTRL_MASK_SQN) + CTRL_MASK_CRC16;//0x04;
  buf[5] = CMD_GET_VERSION;
  
  buf[6] = PROGRAM_VERSION_MAJOR;
  buf[7] = PROGRAM_VERSION_MINOR;
  buf[8] = PROGRAM_VERSION_BUILD;
  buf[9] = MODEL_NUMBER;
  
  crc16 = Calc_CRC16(buf,*lng-2); 

  buf[10] = LOBYTE(crc16);
  buf[11] = HIBYTE(crc16);
  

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


uint32_t calculated_crc;
unsigned char isCorrectApp(unsigned char from_server) 
{
  
  uint32_t* read_crc;
   
  if(load_partition == 2)
  {
      read_crc =(uint32_t*)(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 4); 
      
      __NOP();
      
      calculated_crc = calcCrc32((uint8_t*)SECTION_2_ADDRESS,(SECTION_SIZE_OFFSET - 4));
      
      if(calculated_crc == *read_crc)
      {
        if(from_server)
        {
           Flash_Unlock(); 
          
          Flash_Erase_Page(SECTION_2_ADDRESS);
          Flash_Write(SECTION_2_ADDRESS,(unsigned char*)fw_page_buffer,2048);
          
          calculated_crc = calcCrc32((uint8_t*)SECTION_2_ADDRESS,(SECTION_SIZE_OFFSET - 4));
          unsigned long *last_fw_page = (unsigned long *)(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
          memcpy(fw_page_buffer, last_fw_page, 2048);
          memcpy(&fw_page_buffer[2044], (unsigned char*)&calculated_crc, 4);
          Flash_Erase_Page(SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048);
          Flash_Write((SECTION_2_ADDRESS + SECTION_SIZE_OFFSET - 2048),(unsigned char*)fw_page_buffer,2048);
          Flash_Lock();
        }

        return 1;
      }
  }
    
  
  if(load_partition == 1)
  {
      read_crc =(uint32_t*)(SECTION_1_ADDRESS + SECTION_SIZE_OFFSET - 4); 
      
      __NOP();
      
      calculated_crc = calcCrc32((uint8_t*)SECTION_1_ADDRESS,(SECTION_SIZE_OFFSET - 4)); //    
      if(calculated_crc == *read_crc)
      {
        return 1;
      }
  }
    
  
  return 0;
  
  //////return 1;
}

// ----------------------------------
//              PDID
// ----------------------------------
void server_osdp_PDID(unsigned char* buf, unsigned short* lng)
{
        unsigned short crc16;
        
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


        crc16 = Calc_CRC16(buf,*lng-2); 

        buf[18] = LOBYTE(crc16);
        buf[19] = HIBYTE(crc16);

	
}
// ----------------------------------




unsigned char need_jump_to_app = 0;
 

void Jump5sec(void)
{
  // ---------------------------------------------------------------------------
  //                Обязательный переход
  // ---------------------------------------------------------------------------  
  // по истечении какого то времени, если нет обновления - стартуем основную программу
  // если есть возможность проверить целостность ее - проверяем

    if ( bootloader_mode == MODE_NORMAL )
    {
      if (GetTickCount() < TIME_TO_START)
      {
        return;
      }
      else
      {
        need_jump_to_app = 1; // start after 5 sec
      }
    }
    
    if( bootloader_mode == MODE_FORCIBLY )
    {
      need_jump_to_app = 1; // start immediately
    }
    
    if (need_jump_to_app)
    {
      if(load_partition == 2)
      {
        if (isCorrectApp(0))
        {
          Jump_To_App();
        }
        else
        {
          load_partition = 1;
          
          if (isCorrectApp(0))
          {
            Flash_Unlock(); 
            
            Flash_Erase_Page(LOAD_SECTION_ADDR);
            Flash_Write(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);

            Flash_Lock();  
            
            Jump_To_App();
          }
          else
          {
            need_jump_to_app = 0;
            g_bootloader_error = BOOTLOADER_ERROR_CRC;
          }        
        } 
      }
      if(load_partition == 1)
      {
        if (isCorrectApp(0))
        {
          Jump_To_App();
        }
        else
        {
          load_partition = 2;
          
          if (isCorrectApp(0))
          {
            Flash_Unlock(); 
            
            Flash_Erase_Page(LOAD_SECTION_ADDR);
            Flash_Write(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);

            Flash_Lock();  
            
            Jump_To_App();
          }
          else
          {
            need_jump_to_app = 0;
            g_bootloader_error = BOOTLOADER_ERROR_CRC;
          }
        }
      }
    }
    
    
    
    
    /*
    
    if ( bootloader_mode == MODE_NORMAL)
    {
      if (GetTickCount()>TIME_TO_START)
      {
        if (isCorrectApp(0))
        {
          Jump_To_App();
        }
        else 
        {
          need_jump_to_app = 0;
          g_bootloader_error = BOOTLOADER_ERROR_CRC;
        }
      }
    }// TIME_TO_START
    else if ( bootloader_mode == MODE_FORCIBLY)
    {
      if (isCorrectApp(0))
      {
        Jump_To_App();
      }
      else 
      {
        need_jump_to_app = 0;
        g_bootloader_error = BOOTLOADER_ERROR_CRC;
      }        
    }
  } // need_jump_to_app*/
  // ---------------------------------------------------------------------------
}



//unsigned char* TxBuf;
uint16_t temp_addr_frame = 0;

// -----------------------------------------------------------------------------
// Главный бутлодер-обработчик 
void Process_Bootloader(unsigned char* buf, unsigned short* buflng)
{

  uint32_t vector_t_buf[4];
  unsigned short fw_page_ptr = 0;
  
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
    case osdp_ID:     
         {   
                      /////bootloader_mode = MODE_BOOTLOADER_WORK;
                      server_osdp_PDID(buf, buflng);
                      UART_Send(buf, *buflng);
            break;
         } 
      
      
    // -----------------------------------------  
    // получить версии бутлодера - все виды, что есть  
    case CMD_GET_VERSION:
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           // отправить пакет
           GetVersion(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);

           break;
         }    
    // -----------------------------------------
    // перейти к запуску приложения     
    case CMD_GOTO_APP:
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
          if(load_partition == 2)
          {
            load_partition = 1;
          }
          else if(load_partition == 1)
          {
            load_partition = 2;
          } 
          
           if (isCorrectApp(1))
           {
              Flash_Unlock(); 

              Flash_Erase_Page(LOAD_SECTION_ADDR);
              Flash_Write(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);
              
              Flash_Lock();
              
              Jump_To_App();
           }
           else 
           {
              NVIC_SystemReset();
              g_bootloader_error = BOOTLOADER_ERROR_CRC;
           }
           break;
         }    
    // -----------------------------------------  
    // Сброс контроллера     
    case CMD_RESET:      
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           NVIC_SystemReset();
           break;
         }    
    // -----------------------------------------
    // запрос ошибок     
    case CMD_POLL_ERR:      
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           Poll_Err_Reply(buf, buflng, RxHeader.addr, g_bootloader_error);
           UART_Send(buf, *buflng);
           
           break;
         }    
    // -----------------------------------------
    // Полное стирание чипа - пока заблокировано = выдаю NACK = но механизм есть     
    // возникает резонный вопрос: НАКОЙ (тут обычно другое слово). - Для возможного развития бутлодера     
    case CMD_MASS_ERASE: // наверн не выполним никогда     
         {
           bootloader_mode = MODE_BOOTLOADER_WORK;
           
           //Ack(RxHeader.addr + 0x80);
           
           Nack(buf, buflng, ADDR, NACK_REASON_UNKNOWN_CMD);
           UART_Send(buf, *buflng);
           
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
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           // ------------------------------------------------------------------
           __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF
           Stop_UARTS();
           // ------------------------------------------------------------------
           //--------------------------
           if(load_partition == 2)
           {
             Flash_Unlock(); 
             for (unsigned char pages=0; pages < 32; pages++)
             {
               Flash_Erase_Page(SECTION_1_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)pages);
             }       
             Flash_Lock();
           }
           if(load_partition == 1)
           {
             Flash_Unlock(); 
             for (unsigned char pages=0; pages < 32; pages++)
             {
               Flash_Erase_Page(SECTION_2_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)pages);
             }       
             Flash_Lock();            
           } 
           //-----------------------------
           /*
           Flash_Unlock(); 
           for (unsigned char iii=0; iii<(ALLOW_PAGES_COUNT-BOOTLOADER_PAGES_COUNT); iii++)
           {
             
             ///// test Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS+(unsigned long)PAGE_SIZE*2UL);
             Flash_Erase_Page(MAIN_PROGRAM_START_ADDRESS+(unsigned long)PAGE_SIZE*(unsigned long)iii);
              
           }
           */
           
           
           // ------------------------------------------------------------------
           InitWDT();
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
           unsigned char tmpbuf[256];
           
           count = p_data[0];
           memcpy((void*)tmpbuf,(void*)&p_data[1],count);
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           // ------------------------------------------------------------------
           __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF
           Stop_UARTS();
           // ------------------------------------------------------------------
           
           
           Flash_Unlock(); 
           for (unsigned char iii=0; iii<count; iii++)
             if ((tmpbuf[iii]>(BOOTLOADER_PAGES_COUNT-1))&&(tmpbuf[iii]<ALLOW_PAGES_COUNT)) Flash_Erase_Page(BOOTLOADER_START_ADDRESS+PAGE_SIZE*tmpbuf[iii]); // проверка, чтобы не затерли бутлодер
           Flash_Lock(); 

           // ------------------------------------------------------------------
           InitWDT();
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

           
           Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(buf, *buflng);
           
           /*

           // ------------------------------------------------------------------
           __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF 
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
           InitWDT();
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
           memcpy((void*)&offs, (void*)&p_data[0], 2);
           Flash_Addr_Offset = ((unsigned long)offs) << 16;//0x08000000;
           
           if (Flash_Addr_Offset < BOOTLOADER_START_ADDRESS)
           {Flash_Addr_Offset = BOOTLOADER_START_ADDRESS; }  
           //-----------------------------
           if(load_partition == 1)
           {
             Flash_Addr_Offset += SECTION_SIZE_OFFSET;
           }
           //------------------------------
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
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
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
          // fw_page_buffer

           if(load_partition == 1)
           {
             if(Flash_Addr_Offset+adr < 0x08013800)
             {
               if(adr < 0x30C0)
               {
                   memcpy((void*)vector_t_buf, FlashBuf, 16);
                   
                   for(uint8_t i = 0; i < 4; i++)
                   {
                     if((vector_t_buf[i] != 0) && ((vector_t_buf[i] & 0xFF000000) != 0x20000000))
                     {
                       vector_t_buf[i] += SECTION_SIZE_OFFSET;
                     }
                   }
                   memcpy(&fw_page_buffer[fw_page_ptr], (unsigned char*)vector_t_buf, 16);
                   fw_page_ptr += 16;
               }
               else
               {
                  memcpy(&fw_page_buffer[fw_page_ptr], FlashBuf, 16);
                  fw_page_ptr += 16;
               }
               
               
               if ((Flash_Addr_Offset+adr)>=(SECTION_2_ADDRESS))
               {  
                 Flash_Unlock(); 
                 Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
                 Flash_Lock();
               }              
                /*
               if ((Flash_Addr_Offset+adr)>=(SECTION_2_ADDRESS))
               {  
                 Flash_Unlock(); 
                 Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)vector_t_buf,lng);
                 Flash_Lock();
               }*/
             }
             else
             {
               if ((Flash_Addr_Offset+adr)>=(SECTION_2_ADDRESS))
               {  
                 Flash_Unlock(); 
                 Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
                 Flash_Lock();
               }
             }           
           }
           else
           if (!((Flash_Addr_Offset+adr)<(SECTION_1_ADDRESS)))
           {  
             Flash_Unlock(); 
             Flash_Write(Flash_Addr_Offset+adr,(unsigned char*)FlashBuf,lng);
             Flash_Lock();
           }
           //Flash_Addr_Offset +=lng;
           break;
         }    
    // -----------------------------------------
         
         
    // -----------------------------------------
    // Перспективная система обновления бутлодера (в смысле в перспективе)
    // -----------------------------------------   
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_PAGELIST_ERASE:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           //Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           //UART_Send(buf, *buflng);
           unsigned char count;
           unsigned char tmpbuf[256];
           
           // ------------ защита ----------------------------------------------
           if (  (p_data[0] == 0x00) 
               ||(p_data[0] == 0xFF)
               ||(p_data[0] != ~p_data[1])
              )
           {
             Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
             UART_Send(buf, *buflng);
             break;
           }  
           // ------------------------------------------------------------------
           
           count = p_data[2];
           memcpy((void*)tmpbuf,(void*)&p_data[3],count);
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           // ------------------------------------------------------------------
           __HAL_RCC_WWDG_CLK_DISABLE();// WDT RCC OFF
           Stop_UARTS();
           // ------------------------------------------------------------------
           
           Flash_Unlock(); 
           for (unsigned char iii=0; iii<count; iii++)
             //if ((tmpbuf[iii]>(BOOTLOADER_PAGES_COUNT-1))&&(tmpbuf[iii]<ALLOW_PAGES_COUNT)) 
                 Flash_Erase_Page(BOOTLOADER_START_ADDRESS+PAGE_SIZE*tmpbuf[iii]); // проверка, чтобы не затерли бутлодер
           Flash_Lock(); 

           // ------------------------------------------------------------------
           InitWDT();
           ReInit_UARTS(); 
           // ------------------------------------------------------------------


           
           g_bootloader_error = BOOTLOADER_ERROR_NONE;
             
           
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_START:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;
           
           //Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           //UART_Send(buf, *buflng);
           
           // ------------ защита ----------------------------------------------
           if (  (p_data[0] == 0x00) 
               ||(p_data[0] == 0xFF)
               ||(p_data[0] != ~p_data[1])
              )
           {
             Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
             UART_Send(buf, *buflng);
             break;
           }  
           // ------------------------------------------------------------------
           
           
           
           // пришел глобальный адрес для начала прошивки
           // запомнили его для дальнейшей записи
           memcpy((void*)&BootLoader_MainAdr,(void*)&p_data[2],4);

           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);

           
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_NEXT:  
         {
           unsigned short lng;
           unsigned short adr;
           
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           // ------------ защита ----------------------------------------------
           if (  (p_data[0] == 0x00) 
               ||(p_data[0] == 0xFF)
               ||(p_data[0] != ~p_data[1])
              )
           {
             Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
             UART_Send(buf, *buflng);
             break;
           }  
           // ------------------------------------------------------------------
           
           
           //Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           //UART_Send(buf, *buflng);
           memcpy((void*)&adr,(void*)&p_data[2],2);
           memcpy((void*)&lng,(void*)&p_data[4],2);
           memcpy((void*)FlashBuf,(void*)&p_data[6],lng);
           
           __NOP();
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           //if (!((Flash_Addr_Offset+adr)<MAIN_PROGRAM_START_ADDRESS))
           {  
             Flash_Unlock(); 
             Flash_Write(BootLoader_MainAdr+adr,(unsigned char*)FlashBuf,lng);
             Flash_Lock();
           }   
                  
           
           break;
         }    
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_RAMBOOTLOADER_NEXT:  
         {
           unsigned short lng;
           unsigned short adr;

           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           // ------------ защита ----------------------------------------------
           if (  (p_data[0] == 0x00) 
               ||(p_data[0] == 0xFF)
               ||(p_data[0] != ~p_data[1])
              )
           {
             Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
             UART_Send(buf, *buflng);
             break;
           }  
           // ------------------------------------------------------------------
           
           
           //Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           //UART_Send(buf, *buflng);
           memcpy((void*)&adr,(void*)&p_data[2],2);
           memcpy((void*)&lng,(void*)&p_data[4],2);
           memcpy((void*)FlashBuf,(void*)&p_data[6],lng);
           
           __NOP();
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           // копируем память             
           memcpy((void*)((unsigned long*)(BootLoader_MainAdr+adr)),(void*)FlashBuf,lng);  
                  
           
           break;
         }    
         
    // -----------------------------------------
    // это хз как пока     
    case CMD_UPDATE_BOOTLOADER_GOTO:  
         {
           bootloader_mode = MODE_WAITING_UPDATE_BOOTLOADER;

           //Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           //UART_Send(buf, *buflng);

           // ------------ защита ----------------------------------------------
           if (  (p_data[0] == 0x00) 
               ||(p_data[0] == 0xFF)
               ||(p_data[0] != ~p_data[1])
              )
           {
             Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
             UART_Send(buf, *buflng);
             break;
           }  
           // ------------------------------------------------------------------
           
           
           
           memcpy((void*)&BootLoader_GotoAdr,(void*)&p_data[2],4);
           
           Ack(buf, buflng, RxHeader.addr);
           UART_Send(buf, *buflng);
           
           if (isCorrectBoot(BootLoader_GotoAdr))
           Jump_To_Adr(BootLoader_GotoAdr);
           else {g_bootloader_error = BOOTLOADER_ERROR_CRC;}
           break;
           
           
           break;
         }    

    // -----------------------------------------
    default:
         {
           Nack(buf, buflng, RxHeader.addr, NACK_REASON_UNKNOWN_CMD);
           UART_Send(buf, *buflng);
           
           break;
         }
    // -----------------------------------------
    }// switch  
    
    RxHeader.cmd = CMD_NONE;// сбросим команду в 0, чтобы повторно не зайти в обработчик
  
  }// if (RxHeader.cmd)
  
 
}// void Process_Bootloader(void)






void Jump_To_Adr(unsigned long gotoadr)
{
    __disable_irq();
     //вырубаем Systick
     SysTick->CTRL = 0;
     SysTick->LOAD = 0;
     SysTick->VAL  = 0;


     HAL_RCC_DeInit();
     HAL_DeInit();
  
    
     typedef void (*pFunction)(void);
  
     uint32_t  JumpAddress = *(__IO uint32_t*)(gotoadr + 4);
     pFunction pJump_To_Application = (pFunction)JumpAddress;
    
     //Remap_Table
     memcpy((void*)RAM_START_ADDRESS, (const void*)gotoadr, (COUNT_INTERRUPTS*4UL));
    __HAL_RCC_SYSCFG_CLK_ENABLE();
    __HAL_SYSCFG_REMAPMEMORY_SRAM();
    

    
    __set_MSP(*(__IO uint32_t*)gotoadr);
    
     pJump_To_Application();
 
  
}



unsigned char isCorrectBoot(unsigned long gotoadr) 
{
  
  uint32_t* read_crc;
  uint32_t calculated_crc; 
  
  // Flash_Read(MAIN_PROGRAM_STOP_ADDRESS-3,&read_crc,4);
  read_crc =(uint32_t*)(gotoadr + BOOTLOADER_MAX_SIZE-3); 
  
  __NOP();
  
  calculated_crc = calcCrc32((uint8_t*)gotoadr,(BOOTLOADER_MAX_SIZE - 3)); //
  
  return (calculated_crc == *read_crc);
  

  //////return 1;
}

