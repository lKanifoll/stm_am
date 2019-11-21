#include "spi.h"
#include "stm32f0xx_hal.h"
//#include "system.h"
#include "25LC1024.h"
#include "system.h"


#define SPI_PORT GPIOA
#define SPI_PIN_SCK  GPIO_PIN_5
#define SPI_PIN_MISO GPIO_PIN_6
#define SPI_PIN_MOSI GPIO_PIN_7

void Init_SPI(void)
{

  GPIO_InitTypeDef GPIO_InitStruct;

  // GPIO Ports Clock Enable
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_SPI1_CLK_ENABLE();

  
  // CS
  GPIO_InitStruct.Pin = CS_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(CS_PORT, &GPIO_InitStruct);    
  
  // NHOLD
  GPIO_InitStruct.Pin = NHOLD_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  HAL_GPIO_Init(NHOLD_PORT, &GPIO_InitStruct);    
  

  
  // PA 5 6 7
  GPIO_InitStruct.Pin = SPI_PIN_SCK | SPI_PIN_MISO | SPI_PIN_MOSI;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF0_SPI1;
  HAL_GPIO_Init(SPI_PORT, &GPIO_InitStruct);  
    
  
  // --------------------------------------------  
  
  

  // CPOL=0 CPHA=0 - не заботимся
  SPI1->CR1 = SPI_CR1_MSTR ;// master
  SPI1->CR1 |= SPI_CR1_BR ; // Baudrate PCLK/256 - oh, yeah, baby, this is really slow!!!
  // test SPI_CR1_BR_0 //PCLK/4
    
  SPI1->CR2 = SPI_CR2_DS_2 | SPI_CR2_DS_1 | SPI_CR2_DS_0; // Datasize 8 bits
  
  ////SPI1->CR1 |= SPI_CR1_LSBFIRST ;
  
  SPI1->CR1 |= SPI_CR1_SSM + SPI_CR1_SSI;
  
  SPI1->CR2 |= SPI_CR2_FRXTH ; // !!!!!!!!!!!!!! чтоб 1 байт в RX чекала
  
  SPI1->CR2 |= SPI_CR2_SSOE; // no multi
  
  SPI1->CR1 |= SPI_CR1_SPE ; // SPI Enable

  
}










void SPI1_Write(unsigned short bb)//
{
        //  По этому для проверки возможности записать новые данные в DR необходимо дождаться освобождения регистра DR (установки бита TXE в 1)
        while ( !(SPI1->SR & SPI_SR_TXE) );
	*(uint8_t *)&(SPI1->DR) = bb;
        // для отключения CS следует дождаться окончания передачи (сброса бита BSY в 0).
        while ( (SPI1->SR & SPI_SR_BSY) );
        
        // долго возился - пока не подсказали особенность spi у stm32 
        // после записи надо "выбрать" FIFO - или каждый раз  "продвинуть" сдвиговый регистр
        while (!(SPI1->SR & SPI_SR_RXNE));
	bb = *(uint8_t *)&SPI1->DR;
	while ( (SPI1->SR & SPI_SR_BSY) );        
}
  
  

unsigned char SPI1_Read(void)//
{
 unsigned char bb;
 
        *(uint8_t *)&(SPI1->DR) = 0; 
	while (!(SPI1->SR & SPI_SR_RXNE));
	bb = *(uint8_t *)&SPI1->DR;
	while ( (SPI1->SR & SPI_SR_BSY) );
  return bb;                            
}


        
unsigned char write_spi = 0;        
unsigned char need_write_spi = 0;

unsigned char read_spi = 0;        
unsigned char need_read_spi = 0;

unsigned char spi0x29 = 0;        
unsigned char need_read_id = 0;

unsigned char sr = 0;
unsigned char need_sr = 0;

        //unsigned long time_


unsigned char tmpbuf[10];


unsigned long time_spi = 0UL;
unsigned long time2_spi = 0UL;


void Process_SPI(void)
{

  if (need_write_spi)
  {
    need_write_spi = 0;
    
    tmpbuf[0] = 0x31; 
    WriteData(0,tmpbuf,1);
  
  }  
  
  if (need_read_spi)
  {
    need_read_spi = 0;
    
    ReadData(00,tmpbuf,1);
  
  }  

  
  if (need_read_id)
  if ((GetTickCount()-time_spi)>200UL)  
  {
    //need_read_id = 0;
    time_spi =  GetTickCount();
    spi0x29 = Release_From_Deep_Power_Down_And_Electronic_Signature();
  }  
  

  
  
  if (need_sr)
  if ((GetTickCount()-time2_spi)>200UL)      
  {
    //need_sr = 0;
    time2_spi = GetTickCount();
    sr  = Read_Status_Register();
  
  }  
  
}// Process