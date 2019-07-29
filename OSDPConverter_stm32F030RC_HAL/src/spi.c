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
  SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_BR; // Master  + Baudrate PCLK/4
  SPI1->CR2 = SPI_CR2_DS_2 | SPI_CR2_DS_1 | SPI_CR2_DS_0; // Datasize 8 bits
  
  //SPI1->CR1 |= SPI_CR1_LSBFIRST ;
  SPI1->CR2 |= SPI_CR2_FRXTH ;
  
  
  
  SPI1->CR2 |= SPI_CR2_SSOE; // no multi
  
  SPI1->CR1 |= SPI_CR1_SPE ; // SPI Enable

  

  
}










void SPI1_Write(unsigned short bb)//
{
        
	
        while ( !(SPI1->SR & SPI_SR_TXE) );
	*(uint8_t *)&(SPI1->DR) = bb;
        while ( (SPI1->SR & SPI_SR_BSY) );

}



unsigned short SPI1_Read(void)//
{
 unsigned short bb;
 
        SPI1->DR = 0; 
	while (!(SPI1->SR & SPI_SR_RXNE));
	bb = SPI1->DR;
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
    
    tmpbuf[0] = 0x33; 
    WriteData(0,tmpbuf,1);
  
  }  
  
  if (need_read_spi)
  {
    need_read_spi = 0;
    
    ReadData(0,tmpbuf,1);
  
  }  

  
  if (need_read_id)
  if ((GetTickCount()-time_spi)>200UL)  
  {
    //need_read_id = 0;
    time_spi = GetTickCount();
    spi0x29 = Release_From_Deep_Power_Down_And_Electronic_Signature();
  }  
  

  if (need_sr)
  if ((GetTickCount()-time2_spi)>200UL)      
  {
    need_sr = 0;
    time2_spi = GetTickCount();
    sr  = Read_Status_Register();
  
  }  
  
}// Process