#include "spi.h"
#include "stm32f0xx_hal.h"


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
  
  
  // PA 5 6 7
  GPIO_InitStruct.Pin = SPI_PIN_SCK | SPI_PIN_MISO | SPI_PIN_MOSI;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF0_SPI1;
  HAL_GPIO_Init(SPI_PORT, &GPIO_InitStruct);  
    
  
  // --------------------------------------------  
  
  

  // CPOL=0 CPHA=0 - не заботимс€
  
  SPI1->CR1 = SPI_CR1_MSTR | SPI_CR1_BR; // Master  + Baudrate PCLK/4
  SPI1->CR2 = SPI_CR2_DS_2 | SPI_CR2_DS_1 | SPI_CR2_DS_0; // Datasize 8 bits
  
  SPI1->CR1 |= SPI_CR1_LSBFIRST ;
  SPI1->CR2 |= SPI_CR2_FRXTH ;
  
  
  SPI1->CR2 |= SPI_CR2_SSOE; // no multi
  
  SPI1->CR1 |= SPI_CR1_SPE ; // SPI Enable

  

  
}



/*

void Init_SPI_FRAM_keyb(void)
{
  D5_D7_LATCH_DIR = 1;
  D5_D7_LATCH_SEL = 0;
  
  D10_D12_LATCH_SET = 1;	// SH/~LD у 74HC165
  D10_D12_LATCH_DIR = 1;
  D10_D12_LATCH_SEL = 0;
  
  PINSEL1_bit.P0_17 = 3;	// P0.17 - MISO
  PINMODE1_bit.P0_17 = 0;
  PINSEL1_bit.P0_18 = 3;	// P0.18 - MOSI
  PINSEL0_bit.P0_15 = 3;	// P0.15 - SCK
  
  // CS for fram
  FIO1DIR_bit.P1_6=1;   
 
  S0SPCR_bit.CPHA=0;          // передний фронт
  S0SPCR_bit.CPOL=0;          // active high
  S0SPCR_bit.MSTR=1;          // Master
  S0SPCR_bit.LSBF=0;         
  S0SPCR_bit.SPIE=0;          // no int

  SPTCR = 0;

  S0SPCCR = 18;	// CCLK / 18 = 4 MHz
 
  PCONP_bit.PCSPI = 1;
  PCLKSEL0_bit.PCLK_SPI = 1;
}

void ReInit_SPI_FRAM(void)
{
      
        
        
        
        // SPCR
	S0SPCR_bit.BITENABLE=0;     // 8 bit
        
        

        
        // ----------------  
        //PINMODE1_bit.P0_17 = 0;
  
	D5_D7_LATCH_SET = 1;	// STCP у 74HC595 и CLK INH у 74HC165
}

void ReInit_SPI_keyb(void)
{
  S0SPCR_bit.BITENABLE = 1;
  S0SPCR_bit.BITS = 12;
  D5_D7_LATCH_CLR = 1;	// STCP у 74HC595 и CLK INH у 74HC165
}
*/

/*
// запись байта SPI
void SPI_Write(unsigned char bb)
{
  S0SPDR=bb;
  while (!(S0SPSR_bit.SPIF)){};
}

// чтение байта SPI
unsigned char SPI_Read(void)
{
  S0SPDR=0;
  while (!(S0SPSR_bit.SPIF)){};
  return S0SPDR;
}
*/
/*

// запись байта SPI
void SPI_Write(unsigned char bb)
{
  S0SPDR=bb;
#ifndef SIMULATOR    
  while (!(S0SPSR_bit.SPIF)){};
#endif    
}

// чтение байта SPI
unsigned char SPI_Read(void)
{
  
  S0SPDR=0;
#ifndef SIMULATOR  
  while (!(S0SPSR_bit.SPIF)){};
#endif  
  return S0SPDR;
  
}



// чтение байта SPI
unsigned char SPI_Read_Empty(void)// пустое чтение
{
  
  S0SPDR=0;
#ifndef SIMULATOR  
  while (!(S0SPSR_bit.SPIF)){};
#endif  

  return 0;
}






ushort SPI_SR_keyb(ushort D)
{
  D10_D12_LATCH_CLR = 1;
  D5_D7_LATCH_CLR = 1;
  D10_D12_LATCH_SET = 1;
  S0SPDR = D;
//  S0SPDR = 0xA04;	//debug
#ifndef SIMULATOR
  while (S0SPSR_bit.SPIF == 0);	// todo
#endif
  D5_D7_LATCH_SET = 1;
  return S0SPDR;
};

*/


/*
void Init_SPI_FRAM(void)
{
 
   SSP0CR1_bit.SSE = 0;   
  
  
  PCLKSEL1_bit.PCLK_SSP0 = 0x1; // —обственно частота SCLK задаетс€ этим регистром. ƒелитель = 1
  
  PCONP_bit.PCSSP0 = 1;
  
       // ¬ыбираем периферию
	PINSEL1_bit.P0_18=2;	// mosi

	PINSEL0_bit.P0_15=2;	// sck
	PINSEL1_bit.P0_17=2;	// miso

        PINSEL1_bit.P0_16=2;	// ssel
  
  SSP0CR0_bit.DSS = 0xf;
  SSP0CR0_bit.FRF = 0x00;   
  SSP0CR0_bit.SPH = 0;
  SSP0CR0_bit.SPO = 0;
  SSP0CR0_bit.SCR = 0x01;   

  SSP0CR1_bit.LBM = 0;
//  SSP0CR1_bit.SSE = 1;    
  SSP0CR1_bit.MS = 0;  
  SSP0CR1_bit.SOD = 0;  
  
  SSP0CPSR_bit.CPSDVSR = 0x4; // 2
  
  SSP0IMSC_bit.RORIM = 0;   
  SSP0IMSC_bit.RTIM = 0;    
  SSP0IMSC_bit.RXIM = 0;    
  SSP0IMSC_bit.TXIM = 0;    
  
  
  SSP0CR1_bit.SSE=1;
}

//// kirillovalex
void SPI_Write(unsigned char bb )// SSP0
{
    
	while ( !(SSP0SR_bit.TNF) );
	SSP0DR = bb;


	while ( !(SSP0SR_bit.BSY) );
  
}


//// kirillovalex
unsigned char SPI_Read(void)// SSP0
{
 unsigned char bb;
//	SSP0DR = 0xFF;
	while ( !(SSP0SR_bit.RNE) );
	bb = SSP0DR;
	
  return bb; 
}




*/


