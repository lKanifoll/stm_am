/**
  ******************************************************************************
  * @file    stm32f0xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  *
  * COPYRIGHT(c) 2018 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
/* Includes ------------------------------------------------------------------*/
#include "stm32f0xx_hal.h"
#include "stm32f0xx.h"
#include "stm32f0xx_it.h"

/* USER CODE BEGIN 0 */

#include "system.h"    
#include "serial.h"    
#include "osdp_server.h"
    
/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/

/******************************************************************************/
/*            Cortex-M0 Processor Interruption and Exception Handlers         */ 
/******************************************************************************/

/**
* @brief This function handles System tick timer.
*/    
    

unsigned char time100us = 0;
   
    
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */
  // счетчик времени
  // счетчик времени
  time100us++;
  if (time100us>=10)
  {
    GlobalTime++; 
    time100us = 0;
  }  
  
  GlobalTime100us++;

  // ---------------------------------------------------------------------------
  // механизм serial-обмена
  if(packet_rx_started1)
  //if ((GlobalTime-packet_rx_last_time1)>=TIME_BETWEEN_OSDP_FRAMES)
  if ((GlobalTime100us-packet_rx_last_time1)>=TIME_BETWEEN_OSDP_FRAMES_RPi_100us)  
    	{
          g_OSDPBufCNT1 = RxBufptr1;
          RxBufptr1 = 0;
      	  packet_rx_started1=0;
      	  gCompletePacket1=1;
    	}    
  // ---------------------------------------------------------------------------
  // ---------------------------------------------------------------------------
  // механизм serial-обмена 2
  if(packet_rx_started2)
  //if ((GlobalTime-packet_rx_last_time2)>=TIME_BETWEEN_OSDP_FRAMES)
  if ((GlobalTime100us-packet_rx_last_time2)>=TIME_BETWEEN_OSDP_FRAMES_RS485_100us)  
    	{
          g_OSDPBufCNT2 = RxBufptr2;
          RxBufptr2 = 0;
      	  packet_rx_started2=0;
      	  gCompletePacket2=1;
    	}    
  // ---------------------------------------------------------------------------
  // ---------------------------------------------------------------------------
  // механизм serial-обмена 3
  if(packet_rx_started3)
  //if ((GlobalTime-packet_rx_last_time3)>=TIME_BETWEEN_OSDP_FRAMES)
  if ((GlobalTime100us-packet_rx_last_time3)>=TIME_BETWEEN_OSDP_FRAMES_RS485_100us)  
    	{
          g_OSDPBufCNT3 = RxBufptr3;
          RxBufptr3 = 0;
      	  packet_rx_started3=0;
      	  gCompletePacket3=1;
    	}    
  // ---------------------------------------------------------------------------
  // ---------------------------------------------------------------------------
  // механизм serial-обмена 4
  if(packet_rx_started4)
  //if ((GlobalTime-packet_rx_last_time4)>=TIME_BETWEEN_OSDP_FRAMES)
  if ((GlobalTime100us-packet_rx_last_time4)>=TIME_BETWEEN_OSDP_FRAMES_RPi_100us)  
    	{
          g_OSDPBufCNT4 = RxBufptr4;
          RxBufptr4 = 0;
      	  packet_rx_started4=0;
      	  gCompletePacket4=1;
    	}    
  // ---------------------------------------------------------------------------
  
  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  HAL_SYSTICK_IRQHandler();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F0xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f0xx.s).                    */
/******************************************************************************/

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
