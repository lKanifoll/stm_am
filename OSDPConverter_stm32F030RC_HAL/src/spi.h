#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif
  

  
  
#define CS_PORT GPIOA  
#define CS_PIN  GPIO_PIN_4    
  
#define CS_ON()  HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET) 
#define CS_OFF() HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET)   


#define NHOLD_PORT GPIOB  
#define NHOLD_PIN  GPIO_PIN_15

#define NHOLD_ON()   HAL_GPIO_WritePin(NHOLD_PORT, NHOLD_PIN, GPIO_PIN_RESET) 
#define NHOLDS_OFF() HAL_GPIO_WritePin(NHOLD_PORT, NHOLD_PIN, GPIO_PIN_SET)   
  
  
void Init_SPI(void);  
  
void SPI1_Write(unsigned short bb);
unsigned short SPI1_Read(void);  
  


void Process_SPI(void);



#ifdef __cplusplus
}
#endif


#endif


