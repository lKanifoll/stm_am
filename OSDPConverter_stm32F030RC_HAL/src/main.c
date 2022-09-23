#include "main.h"
#include "system.h"
#include "uart.h"
#include "flash.h"
#include "bootloader_app.h"
#include "serial.h"    
#include "osdp_server.h"    
#include "adc.h"  
#include "timers.h"
#include "wiegand.h"
#include "osdp_executor.h"
//#include <string.h>
#include "spi.h"  
#include "variables.h"  

#include "wdt.h"  
#include "autonomous.h"
#include "stdlib.h"



// -------------------------------------------- For position independed code purpose
// see https://community.st.com/s/question/0D50X00009bLTTn/positionindependent-code-data-initialization
extern void __iar_data_init3(void);

extern void __iar_program_start(void);

void PI_Reset_Handler(void)
{
	SystemInit();
	__iar_data_init3();
	__iar_program_start();
}
// ----------------------------------------------------------------------------------

// ------------------ внесем в секцию версию о ПО и железе ---------------------
// в настройках линкера --keep __version_full
#pragma section = ".versionsection"
const char __version_full[] @ ".versionsection" = PROGRAM_STRING;

// -----------------------------------------------------------------------------
#define TIME_RESET_UART                 (10UL*60UL*1000UL)
#define LOAD_SECTION_ADDR               0x08030000
#define TIME_USER_DELAY                 500UL

unsigned char user_state_fase = 0;
unsigned long TimeLedChange = 0;

unsigned char reset_counter = 0;





void Start_LED_Indication(void)
{
	SwitchOffLEDs();
	LED_LINK1_ON();
	LED_LINK2_OFF();
	
	Delay(100);
	
	LED_LINK1_OFF();
	LED_LINK2_ON();
	
	Delay(100);
	
	LED_LINK1_ON();
	LED_LINK2_OFF();
	
	Delay(100);
	
	LED_LINK1_OFF();
	LED_LINK2_ON();
	
	Delay(100);
	
	LED_LINK1_ON();
	LED_LINK2_OFF();
	
	Delay(100);
	
	LED_LINK1_OFF();
	LED_LINK2_ON();
	
	Delay(100);
	
	SwitchOffLEDs();
}



void GetAddress(void)
{
	Address = 1*A0() + 2*A1() + 4*A2() + 8*A3() + 16*A4();
	OSDP_LOCAL_ADDR = Address;
}


void Process_LED(void)
{
	switch (user_state_fase)
	{
		case 0:
		if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
		{
			LED_LINK1_ON();
			LED_LINK2_OFF();
			user_state_fase++;
			TimeLedChange = GetTickCount();
		} 
		break;
		
		case 1:
		if ((GetTickCount()-TimeLedChange)>TIME_USER_DELAY)
		{
			LED_LINK1_OFF();
			LED_LINK2_ON();
			user_state_fase=0;
			TimeLedChange = GetTickCount();
		} 
		break;  
	}//switch  
}



void Process_OFF_LEDS(void)
{
	if (Need_Stop_Error_LED)
	{
		Need_Stop_Error_LED = 0;
		LED_ERROR_OFF();
	}  
	
	if (Need_Stop_RS485_LED1)
	{
		Need_Stop_RS485_LED1 = 0;
		LED_LINK1_OFF();
	}  
	
	if (Need_Stop_RS485_LED2)
	{
		Need_Stop_RS485_LED2 = 0;
		LED_LINK2_OFF();
	}  
}


unsigned char need_b_1=0;
unsigned char need_b_0=0;

uint32_t arr[512];

void swap(uint32_t *a, uint32_t *b)
{
	uint32_t temp = *a;
	*a = *b;
	*b = temp;
}
   

void QuickSort(int l, int r){
  if(l<r){
    uint32_t x = arr[(l+r)/2];
    int i = l; int j = r;
    while(i <= j){
      while(arr[i] < x) i++;
      while(arr[j] > x) j--;
      if(i<=j) swap(&arr[i++],&arr[j--]);
    }
    QuickSort(l, j);
    QuickSort(i, r);
  }
}

unsigned long long start_search = 0;
unsigned long long stop_search = 0;
uint32_t dataww = 0;
uint16_t i = 0;
uint64_t a;

void main(void)
{
	HAL_Init();
	
	/* Configure the system clock */
	SystemClock_Config();
	init_card_vault(ADR_START_CARDS);
	
	/* Initialize all configured peripherals */
	/*
	for(uint16_t i = 0; i<512;i++)
	{
		arr[i] = i;
	}

	Flash_Unlock();

	Flash_Erase_Page(ADR_START_CARDS);

	Flash_Wait_Busy();

	Flash_Write(ADR_START_CARDS, (unsigned char*)&arr, sizeof(arr)*4);

	Flash_Lock(); 
	
	
	for(uint16_t i = 0; i<512;i++)
	{
		arr[i] = i+512;
	}

	Flash_Unlock();

	Flash_Erase_Page(ADR_START_CARDS+2048);

	Flash_Wait_Busy();

	Flash_Write(ADR_START_CARDS+2048, (unsigned char*)&arr, sizeof(arr)*4);

	Flash_Lock(); 
	
	
	for(uint16_t i = 0; i<512;i++)
	{
		arr[i] = i+1024;
	}

	Flash_Unlock();

	Flash_Erase_Page(ADR_START_CARDS+4096);

	Flash_Wait_Busy();

	Flash_Write(ADR_START_CARDS+4096, (unsigned char*)&arr, sizeof(arr)*4);

	Flash_Lock(); 
	
	
	start_search = GetGlobalCount();
	
	for(; i<(2048*3);i+=4)
	{
		dataww = *(uint32_t*)(ADR_START_CARDS+i);
		if(dataww == 1535)
		{
			break;
		}
	}
	stop_search = GetGlobalCount();
	*/
	GPIO_Init();
	
	Load_Settings();
	
	Init_UART3();
	Init_UART4();
	
	Init_Timers();
	
	Init_ADC();
	
	//Init_SPI();
	
	CS_OFF();
	NHOLDS_OFF();
	
	g_OSDPBuf3 = Rx3Buf;
	g_OSDPBuf4 = Rx4Buf;
	
	Init_Process_OSDP();
	
	SERIAL_NUMBER = Load_Serial();
	
	Load_KeyPad_Calib(0); // калибровки keypad 
	Load_KeyPad_Calib(1); // калибровки keypad 
	
	Load_ConfigAP(); // настройки точки доступа
	
	//InitWDT();
	
	__enable_irq();
	
	LED_CONTROL(SYSTEM_LED_COLOR_RED,SYSTEM_LED_CHANNEL1,SYSTEM_LED_OFF);
	LED_CONTROL(SYSTEM_LED_COLOR_RED,SYSTEM_LED_CHANNEL2,SYSTEM_LED_OFF);
	LED_CONTROL(SYSTEM_LED_COLOR_GREEN,SYSTEM_LED_CHANNEL1,SYSTEM_LED_OFF);
	LED_CONTROL(SYSTEM_LED_COLOR_GREEN,SYSTEM_LED_CHANNEL2,SYSTEM_LED_OFF);
	
	BEEP_CONTROL(SYSTEM_BEEP_CHANNEL1,SYSTEM_BEEP_OFF);
	BEEP_CONTROL(SYSTEM_BEEP_CHANNEL2,SYSTEM_BEEP_OFF);
	
	Start_LED_Indication();
	
	GetAddress();
	
	need_first_AI = 1; // при старте отдадим AI
	need_first_DI = 1; // при старте отдадим DI 
	
	//-------------------------- Read section number for start app
	Flash_Unlock();  
	Flash_Read(LOAD_SECTION_ADDR,(unsigned char*)&load_partition,4);
	if(load_partition == 0xFFFFFFFF)
	{
		load_partition = 1;
	}
	Flash_Lock();  
	/*
	if(load_partition == 1)
	{
	LED_LINK1_ON();
}
	else if(load_partition == 2)
	{
	LED_LINK2_ON();
}*/
	//--------------------------
	while (1)
	{
		
		//WDT();// implementing robust system
		

		
		// Этот код придется закомментировать, т.к. делаем автономную систему ->
		// при отсутствии связи = будем сами принимать решения о выпуске по карте и кнопке
		// в указанной точке
		/*
		// -------------------------------------------------------------------------
		// защита выживаемости
		tmp_ulong = reinit_rx3_last_time;
		if ((GetTickCount() - tmp_ulong) > TIME_RESET_UART)
		{
		ReInit_UART3(New_BaudRate);
		reinit_rx3_last_time = GetTickCount();
	}
		
		tmp_ulong = reinit_rx4_last_time;
		if ((GetTickCount() - tmp_ulong) > TIME_RESET_UART)
		{
		ReInit_UART4(New_BaudRate);
		reinit_rx4_last_time = GetTickCount();
	}
		// -------------------------------------------------------------------------
		*/
		
		/////////// выкл. в 0.30.1 
		/////////// вкл.  в 0.31.1 - но уже другой алгоритм
		Process_Autonomous(); // работа при отсутствии пакетов 
		
		///////////////////////////////////////////////    Process_User_Button_Action();
		
		// ------- Управление светодиодной индикацией ------------------------------
		///////////////////////Process_LED(); // на первых порах использовал
		// -------------------------------------------------------------------------
		
		// -------- Коммуникационная процедура -------------------------------------
		Process_Serial();
		// -------------------------------------------------------------------------
		
		// -------- Опрос брелоков доступа и карт ----------------------------------
		Process_Wiegand();
		// -------------------------------------------------------------------------
		
		// -------- Работа с выполнением задач -------------------------------------
		Process_Executor();
		// -------------------------------------------------------------------------
		
		// -------------------------------------------------------------------------
		Process_OFF_LEDS();
		// -------------------------------------------------------------------------
		
		// -------------------------------------------------------------------------
		Process_Tamper(); // наблюдение за тампером
		// -------------------------------------------------------------------------
		
		
		// -------------------------------------------------------------------------
		//////////////////////////////////////////////////////////////Process_SPI();
		// -------------------------------------------------------------------------
		
		
		// -------------------------------------------------------------------------
		Process_ADC();
		// -------------------------------------------------------------------------
		
		
		
		// Если нет питания - сигнализируем 
		if (LowPower() == POWER_STATE_FAILURE) 
		{
			//RASPBERRY_GPIO11_SET(); 
			Polling_Reason.power_on_was_send = 0;
			
			if (!Polling_Reason.power_off_was_send)
			{Polling_Reason.power = 1;Polling_Reason.power_state = POWER_STATE_FAILURE; Polling_Reason.power_off_was_send = 1;}
		} 
		else 
		{
			//RASPBERRY_GPIO11_RESET();
			Polling_Reason.power_off_was_send = 0;
			
			if (!Polling_Reason.power_on_was_send)
			{Polling_Reason.power = 1;Polling_Reason.power_state = POWER_STATE_NORMAL; Polling_Reason.power_on_was_send = 1;}
		} 
		// --------
		
		
		// -------------- возможная калибровка KEYPAD -------------------------------
		Process_KEY_Calib(); // все ограничения внутри
		// --------------------------------------------------------------------------
		
		///////////////////////////////////////////////////////    Process_Bootloader();
		
	}// while
	
}// main
