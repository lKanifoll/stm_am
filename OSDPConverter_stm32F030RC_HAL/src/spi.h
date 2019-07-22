#ifndef __SPI_H__
#define __SPI_H__

#ifdef __cplusplus
extern "C" {
#endif
  

  
  
#define CS_PORT GPIOA  
#define CS_PIN  GPIO_PIN_3    
  
#define CS_ON()  HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET) 
#define CS_OFF() HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET)   
  
  
void Init_SPI(void);  
  
void SPI1_Write(unsigned short bb);
unsigned short SPI1_Read(void);  
  


void Process_SPI(void);



#ifdef __cplusplus
}
#endif


#endif


