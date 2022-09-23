#include "wiegand.h"
#include "timers.h"
#include "system.h"
#include "osdp_crc16.h"
#include "flash.h"

#define TTL_CARD 5000UL

unsigned long time_card_present[READER_CHANNELS] = {0,0};// сколько времени прошло с момента активации карты, если ее никто не запросил
unsigned char Any_Card_Connect[READER_CHANNELS] = {0,0};// приложили карту - проверили, что норм по четности 


unsigned char complete_card[READER_CHANNELS] = {0,0};// измерение закончено

unsigned long time_start_card[READER_CHANNELS] = {0,0};// время начала измерения
unsigned long time_last_card[READER_CHANNELS] = {0,0};// время последнего принятого бита

unsigned char card_array_channel[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE];// массив с битами

unsigned char back_card_array_channel[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE];// держим архив запасной


unsigned short card_array_length[READER_CHANNELS] = {0,0}; // длина архива реальная

unsigned short back_card_array_length[READER_CHANNELS] = {0,0};// запасная длина


unsigned char Card[READER_CHANNELS][MAX_WIGAND_ARRAY_SIZE/8]; // распознанная карта

unsigned char Card_Error[READER_CHANNELS] = {0,0};// ошибка бита четности/нечетности

unsigned char Be_Raw[READER_CHANNELS] = {0,0}; // пусть хоть RAW-дата отдаст



unsigned short back_calib_bits_length[READER_CHANNELS] = {0,0}; // запомнить для калибровки длину послыки KEY 


// -------------------------- для клавиатуры -----------------------------------
// признак клавиатуры - количество символов - возьмем 2 байта - обычно 1, но сделаем запас, вдруг
// будут какие нить чумные уникод-клавы
#define LIMIT_KEYBOARD_DETECTING_HI 16





#define TTL_KEY 5000UL


// т.к. у нас есть с битами четности и нечетности, а есть без них, то будем просто по длине искать
#define LIMIT_CARD_AUTONOMOUS_DETECTING 24



// 112233445566778899**00##
#define FULL_SEQUENCE_KEY_COUNT_IN_CALIB (KEY_COUNT*2)





unsigned char wiegand_keyboard_digits_count[READER_CHANNELS] = {0,0};
unsigned char wiegand_keyboard_sequence_data[READER_CHANNELS][MAX_WIGAND_KEYBOARD_ARRAY_SIZE];// буфер для последовательности чисел

unsigned char wiegand_keyboard_calib_digits_count[READER_CHANNELS] = {0,0};
unsigned char wiegand_keyboard_calib_sequence_data[READER_CHANNELS][FULL_SEQUENCE_KEY_COUNT_IN_CALIB];// буфер для последовательности чисел




unsigned long time_key_sequence_present[READER_CHANNELS] = {0,0};// сколько времени прошло с момента активации карты, если ее никто не запросил

uint32_t calcCrc32(uint8_t* data, uint32_t len);

// детектировали нахождение в режиме калибровки
unsigned char need_keys_calib[READER_CHANNELS] = {0,0};// CALIBMODE

// восстановили из flash настройки
unsigned char calib_restore_succesful[READER_CHANNELS] = {0,0};

// девственно-чистые калибровки
#define IS_VIRGIN (!calib_restore_succesful[idx])

#define TIME_START_CALIB_AFTER_RESTART (10UL*60UL*1000UL)

#define CAN_CALIB (GetTickCount()<TIME_START_CALIB_AFTER_RESTART)

// -----------------------------------------------------------------------------
#define CARD_PAGES		16
#define MAX_CARDS_TO_STORE (CARD_PAGES*PAGE_SIZE)/(sizeof(uint32_t)) - 2 // 8192 - 2 (TCardVault)  = 8190 cards 
/*
#pragma pack(push,1) 
typedef struct 
{
	uint16_t cards_left_on_page; 
	uint16_t crc16;
}TCardPageInfo; 
#pragma pack(pop)
*/
#pragma pack(push,4) 
typedef struct 
{
	unsigned long current_page;
	unsigned long *next_sell;
	unsigned long crc32;
}TCardVault; 
#pragma pack(pop)

TCardVault CardVault;

unsigned long arrdf;

void init_card_vault(unsigned long addr)
{
	//*((unsigned long*)&CardVault.next_sell) = addr;
	CardVault.next_sell = (unsigned long *)addr;
	CardVault.crc32 = calcCrc32((uint8_t*)CardVault.next_sell, (CARD_PAGES*PAGE_SIZE) - 8);
}

unsigned char add_card_to_vault(unsigned char* data, unsigned short length)
{
	Flash_Unlock();

// need to add read all data from current page? then add card and write page back
	
	unsigned long tmp_page[PAGE_SIZE];
	//memcpy(tmp_page, currentPage, PAGE_SIZE);

	Flash_Erase_Page((unsigned long)&CardVault.next_sell);

	Flash_Wait_Busy();

	Flash_Write((unsigned long)&CardVault.next_sell, (unsigned char*)&data, length);

	Flash_Lock(); 
	
	CardVault.next_sell++;
	
	return 0;
}
// -----------------------------------------------------------------------------


/*
void Wiegand_26_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf, unsigned char* error)
{
//   0   1-8  9-16 17-24 25

 unsigned char half = len/2;
 unsigned char sum1 = 0;
 unsigned char sum2 = 0;
    
    *error = 0;
  
    for (unsigned char iii = 0; iii<(MAX_WIGAND_ARRAY_SIZE/8); iii++)
      outbuf[iii] = 0;

    
    for (unsigned char iii = 1; iii<len-1; iii++)
    {
      
      // -----------------------------------------------------------------------
      if (iii<half) sum1+=buf[iii]; else sum2+=buf[iii];
      // -----------------------------------------------------------------------
      
      if (iii<9) // первый байт
      {
        outbuf[0] += (buf[iii] << (7-(iii-1)));
      } 
      else// 1
      {  
        if ((iii>9)&&(iii<17)) 
        {
          outbuf[1] += (buf[iii] << (15-(iii-1)));
        }
        else // 2
        {
          //if ((iii>16)&&(iii<25)) 
          //{
            outbuf[2] += (buf[iii] << (23-(iii-1)));
          //}
        } // else 2
      } // else 1
    } // for

  if ((sum1 % 2) != buf[0]) *error = 1;
  if ((sum2 % 2) == buf[len-1]) *error = 1; 
}

void Wiegand_34_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf, unsigned char* error)
{
// 0 1-8 9-16 17-24 25-32 33  

 unsigned char half = len/2;
 unsigned char sum1 = 0;
 unsigned char sum2 = 0;
    
    *error = 0;

  
    for (unsigned char iii = 0; iii<(MAX_WIGAND_ARRAY_SIZE/8); iii++)
      outbuf[iii] = 0;

  
    for (unsigned char iii = 1; iii<len-1; iii++)
    {

      // -----------------------------------------------------------------------
      if (iii<half) sum1+=buf[iii]; else sum2+=buf[iii];
      // -----------------------------------------------------------------------

      if (iii<9) // первый байт
      {
        outbuf[0] += (buf[iii] << (7-(iii-1)));
      } 
      else// 1
      {  
        if ((iii>9)&&(iii<17)) 
        {
          outbuf[1] += (buf[iii] << (15-(iii-1)));
        }
        else // 2
        {
          if ((iii>16)&&(iii<25)) 
          {
            outbuf[2] += (buf[iii] << (23-(iii-1)));
          }
          else // 3
          {
            //if ((iii>24)&&(iii<33))
            outbuf[3] += (buf[iii] << (31-(iii-1)));
          } // else 3
        } // else 2
      } // else 1
    }// for

  if ((sum1 % 2) != buf[0]) *error = 1;
  if ((sum2 % 2) == buf[len-1]) *error = 1; 
    
    
}

void Wiegand_42_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf, unsigned char* error)
{
// 0 1-8 9-16 17-24 25-32 33-40 41  

 unsigned char half = len/2;
 unsigned char sum1 = 0;
 unsigned char sum2 = 0;
    
    *error = 0;

  
    for (unsigned char iii = 0; iii<(MAX_WIGAND_ARRAY_SIZE/8); iii++)
      outbuf[iii] = 0;
    
    for (unsigned char iii = 1; iii<len-1; iii++)
    {


      // -----------------------------------------------------------------------
      if (iii<half) sum1+=buf[iii]; else sum2+=buf[iii];
      // -----------------------------------------------------------------------

      if (iii<9) // первый байт
      {
        outbuf[0] += (buf[iii] << (7-(iii-1)));
      } 
      else// 1
      {  
        if ((iii>9)&&(iii<17)) 
        {
          outbuf[1] += (buf[iii] << (15-(iii-1)));
        }
        else // 2
        {
          if ((iii>16)&&(iii<25)) 
          {
            outbuf[2] += (buf[iii] << (23-(iii-1)));
          }
          else // 3
          {
            if ((iii>24)&&(iii<33))
            {  
              outbuf[3] += (buf[iii] << (31-(iii-1)));
            }
            else // 4
            {
              outbuf[3] += (buf[iii] << (39-(iii-1)));
            } // 4 
          } // else 3
        } // else 2
      } // else 1
    }// for

  if ((sum1 % 2) != buf[0]) *error = 1;
  if ((sum2 % 2) == buf[len-1]) *error = 1; 
    
    
}


void Wiegand_58_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf, unsigned char* error)
{
// 0 1-8 9-16 17-24 25-32 33-40 41-48 49-56 57  

 unsigned char half = len/2;
 unsigned char sum1 = 0;
 unsigned char sum2 = 0;
    
    *error = 0;

  
    for (unsigned char iii = 0; iii<(MAX_WIGAND_ARRAY_SIZE/8); iii++)
      outbuf[iii] = 0;
    
    for (unsigned char iii = 1; iii<len-1; iii++)
    {

      // -----------------------------------------------------------------------
      if (iii<half) sum1+=buf[iii]; else sum2+=buf[iii];
      // -----------------------------------------------------------------------

      if (iii<9) // первый байт
      {
        outbuf[0] += (buf[iii] << (7-(iii-1)));
      } 
      else// 1
      {  
        if ((iii>9)&&(iii<17)) 
        {
          outbuf[1] += (buf[iii] << (15-(iii-1)));
        }
        else // 2
        {
          if ((iii>16)&&(iii<25)) 
          {
            outbuf[2] += (buf[iii] << (23-(iii-1)));
          }
          else // 3
          {
            if ((iii>24)&&(iii<33))
            {  
              outbuf[3] += (buf[iii] << (31-(iii-1)));
            }
            else // 4
            {
              if ((iii>32)&&(iii<41))
              {
                outbuf[4] += (buf[iii] << (39-(iii-1)));
              }
              else
              { // 5
                if ((iii>40)&&(iii<49))
                {
                  outbuf[5] += (buf[iii] << (47-(iii-1)));
                }  
                else // 6
                {
                  outbuf[6] += (buf[iii] << (55-(iii-1)));
                }  // else 6
              } // else 5
            } // else 4 
          } // else 3
        } // else 2
      } // else 1
    }// for

  if ((sum1 % 2) != buf[0]) *error = 1;
  if ((sum2 % 2) == buf[len-1]) *error = 1; 
    
    
}
*/



// универсальный Wiegand с проверкой четности
// 0 - все OK           1 - не распознано
unsigned char Wiegand_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf, unsigned char* error)
{

 unsigned char half = len/2;
 unsigned char sum1 = 0;
 unsigned char sum2 = 0;
    
    *error = 0;

    if ((len!=26)&&(len!=34)&&(len!=42)&&(len!=50)&&(len!=58)) {*error = 1;return 1;} // (  |  )
    if (len > MAX_WIGAND_ARRAY_SIZE) {*error = 1;return 1;}
  
    for (unsigned char iii = 0; iii<(MAX_WIGAND_ARRAY_SIZE/8); iii++)
      outbuf[iii] = 0;
    
    for (unsigned char iii = 1; iii<len-1; iii++)
    {

      // -----------------------------------------------------------------------
      if (iii<half) sum1+=buf[iii]; else sum2+=buf[iii];// для подсчета четности/нечетности
      // -----------------------------------------------------------------------
        
      
        outbuf[iii/8 - (iii%8 ? 0 : 1)] += buf[iii] << ((8*(iii/8 + (iii%8 ? 1 : 0))) - iii);
    }
    
  if ((sum1 % 2) != buf[0]) *error = 1;    // Первый бит чётности (старшей половины кода) ставится в 1 если количество единиц в его половине кода нечётное. 
  if ((sum2 % 2) == buf[len-1]) *error = 1;// Последний бит чётности (младшей половины кода) ставится в 1 если количество единиц в его половине кода чётное. 
    
  return 0;
} 

 unsigned char res = 0;
unsigned char Wiegand_Keyboard_Converting(unsigned char idx, unsigned short key, unsigned char* error)
{

 
  
  
/*

  *error = 0;
  /// ТУПО ЗАБИЛИ НЕКОТОРЫЕ РИДЕРЫ дя отладки osdp отдачи  osdp_KEYPAD
  switch (key)
  {
    // принцип такой - пробую распознать известные мне коды считывателей

    // ------------------- HID -------------------------------------------------
    // на самом деле тут 4 бита прямо и 4 инверсно - но мне то один хрен 
    case 0xF0: res = 0; break;
    case 0xE1: res = 1; break;
    case 0xD2: res = 2; break;
    case 0xC3: res = 3; break;
    case 0xB4: res = 4; break;
    case 0xA5: res = 5; break;
    case 0x96: res = 6; break;
    case 0x87: res = 7; break;
    case 0x78: res = 8; break;
    case 0x69: res = 9; break;
    case 0x5A: res = KEY_ESCAPE; break;
    case 0x4B: res = KEY_ENTER;  break;
    
    // ------------------ -HID -------------------------------------------------
    // ------------------ strazh -----------------------------------------------  
    case 0x00: res = 0; break;
    case 0x10: res = 1; break;
    case 0x20: res = 2; break;
    case 0x30: res = 3; break;
    case 0x40: res = 4; break;
    case 0x50: res = 5; break;
    case 0x60: res = 6; break;
    case 0x70: res = 7; break;
    case 0x80: res = 8; break;
    case 0x90: res = 9; break;
    case 0xA0: res = KEY_ESCAPE; break;
    case 0xB0: res = KEY_ENTER;  break;

    // ----------------- - strazh ----------------------------------------------  
    
    default: *error = 1; break;
    
  }// switch  
*/  


  *error = 1;
  
  if (IS_VIRGIN)
  {
    if (back_card_array_length[idx] == LIMIT_KEYBOARD_DETECTING_LO_4) // Wiegand-4
    {
      switch (key) 
      {
        case BCD_KEY_0: case BCD_KEY_1: case BCD_KEY_2: 
        case BCD_KEY_3: case BCD_KEY_4: case BCD_KEY_5: 
        case BCD_KEY_6: case BCD_KEY_7: case BCD_KEY_8:  
        case BCD_KEY_9: case BCD_KEY_ENTER:  
        case BCD_KEY_ESCAPE: res = key; *error = 0;break;
        default: break;
      }// switch    
    }
      
    if (back_card_array_length[idx] == LIMIT_KEYBOARD_DETECTING_LO_6)  // Wiegand 6-Bit (Rosslare Format)
    {
      *error = 0;
      switch (key)
      {
        case 0x34:
          res = 0x00;
          break;
        case 0x02:
          res = 0x01;
          break;
        case 0x04:
          res = 0x02;
          break;      
        case 0x07:
          res = 0x03;
          break;
        case 0x29:
          res = 0x04;
          break;
        case 0x2A:
          res = 0x05;
          break;   
        case 0x2C:
          res = 0x06;
          break;
        case 0x2F:
          res = 0x07;
          break;
        case 0x31:
          res = 0x08;
          break;      
        case 0x32:
          res = 0x09;
          break;
        case 0x37:
          res = 0x0A; // '*'
          break;
        case 0x19:
          res = 0x0B; // '#'
          break; 
        default: 
          *error = 1; 
          break;            
      }// switch       
    }   
     
    if (back_card_array_length[idx] == LIMIT_KEYBOARD_DETECTING_LO_8)  // Wiegand 8-Bit
    {
      *error = 0;
      switch (key)
      {
        case 0xF0:
          res = 0x00;
          break;
        case 0xE1:
          res = 0x01;
          break;
        case 0xD2:
          res = 0x02;
          break;      
        case 0xC3:
          res = 0x03;
          break;
        case 0xB4:
          res = 0x04;
          break;
        case 0xA5:
          res = 0x05;
          break;   
        case 0x96:
          res = 0x06;
          break;
        case 0x87:
          res = 0x07;
          break;
        case 0x78:
          res = 0x08;
          break;      
        case 0x69:
          res = 0x09;
          break;
        case 0x5A:
          res = 0x0A; // '*'
          break;
        case 0x4B:
          res = 0x0B; // '#'
          break; 
        default: 
          *error = 1; 
          break;            
      }// switch     
    }
  }
  else // OWN CALIB
  {
    if (back_card_array_length[idx] != KeyPadCalib[idx].bits_length) *error = 1;// если размер посылки не соответсвует требуемому (при калибровке)
    else
    for (unsigned char iii = 0; iii < KEY_COUNT; iii++)
    {
      if (key == KeyPadCalib[idx].key[iii])
      {  
        *error = 0;
        
        res = iii;
        
        break;// 1 раз нашли - выходим из FOR
        
      }// if
    }// for
  }  
  
  return res;
  
}// func




void Process_Wiegand(void)
{
// -----------------------------------------------------------------------------
// канал 1-2
  
  for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
  if (complete_card[idx])
  {
    complete_card[idx] = 0; 
    
    Card_Error[idx] = 0;
    Be_Raw[idx] = 0;
    
    for (unsigned char iii = 0; iii<card_array_length[idx]; iii++)
    back_card_array_channel[idx][iii] = card_array_channel[idx][iii];

    back_card_array_length[idx] = card_array_length[idx];
    card_array_length[idx] = 0;

    
    
    
    // ----------------------------- Карточная часть ----------------------------------------------------------
    if (back_card_array_length[idx]>LIMIT_KEYBOARD_DETECTING_HI)
    {
      wiegand_keyboard_digits_count[idx] = 0; // если пришла карта, а ввод не закончили - то сами себе злобные буратины
      time_key_sequence_present[idx] = 0;
      Polling_Reason.key_sequence[idx] = 0;
      
      
      Be_Raw[idx] = Wiegand_Converting(&back_card_array_channel[idx][0],back_card_array_length[idx],&Card[idx][0],&Card_Error[idx]);

      
      if (Card_Error[idx]) Be_Raw[idx] = 1;
  
      //if (!Be_Raw[idx]) Any_Card_Connect[idx] = 1;
      if (back_card_array_length[idx] >= LIMIT_CARD_AUTONOMOUS_DETECTING)  Any_Card_Connect[idx] = 1;

      
      
      
      Polling_Reason.card[idx] = 1;
  
      time_card_present[idx] = GetTickCount();
    
    }// card
    // -------------------------------------------------------------------------
    // ---------------------------- Клавиатурная часть ---------------------------------------------------------
    else
    {
      unsigned short tmp_key = 0;
      unsigned char recognition_key = 0;
      
    


      // ----------- из 0 и 1 - получаем число
      for (unsigned char iii = 0; iii < back_card_array_length[idx]; iii++)
      { 
        if (back_card_array_channel[idx][iii]) tmp_key|=(1 << ((back_card_array_length[idx]-1)-(iii%8)));
      }

      
      recognition_key = Wiegand_Keyboard_Converting(idx, tmp_key,&Card_Error[idx]);
      
      //Card_Error[idx] = 1;
      if (!Card_Error[idx]) 
      {
        // -----------------------------------------------------------------------
        //запоминаем в буфер ANY KEY
        if (wiegand_keyboard_digits_count[idx] == MAX_WIGAND_KEYBOARD_ARRAY_SIZE) wiegand_keyboard_digits_count[idx] = 0; // чтобы переполнения не было
        wiegand_keyboard_sequence_data[idx][wiegand_keyboard_digits_count[idx]++] = recognition_key; 
        
        
        Polling_Reason.key_sequence[idx] = 1;
        
        // -----------------------------------------------------------------------
      }// Card_Error  
      else // не распознали ни калиброванный кейпад, ни ВDC
      {
        // 30.11.2020
        if (back_card_array_length[idx] >= LIMIT_KEYBOARD_DETECTING_LO_4)
        {
          // - делать нечего - попробуем RAW
          time_card_present[idx] = GetTickCount(); // запомним время для TTL
          Polling_Reason.card[idx] = 1;
        }
        
      }  

      time_key_sequence_present[idx] = GetTickCount();
      
      
      // -----------------------------------------------------------------------
      if (CAN_CALIB) // условие для калибровки подходящие, погода, время суток
      { // ------------ calib sequence -----------------------------------------  
        unsigned char modulo; // остаток от деления
        unsigned char non_unique = 0;
        
        // ----- 30.10.2020 // все одинаковые? даваете запомним - проверять все длины 
        back_calib_bits_length[idx] = back_card_array_length[idx];
        // ----------------


        if (wiegand_keyboard_calib_digits_count[idx] < FULL_SEQUENCE_KEY_COUNT_IN_CALIB)
        wiegand_keyboard_calib_sequence_data[idx][wiegand_keyboard_calib_digits_count[idx]++] = tmp_key;
        
        // проверяем четность/нечетность 
        modulo = wiegand_keyboard_calib_digits_count[idx] % 2;// 0 или 1

        
        
        // проверяем только четные количества - именно это вторые числа
        if (!modulo)
        {// четное    2 4 6 8 10 12
          
          // проверка на равенство предыдущему (все ранние уже проверены тут же на прошлых шагах)
          if (wiegand_keyboard_calib_sequence_data[idx][wiegand_keyboard_calib_digits_count[idx]-1] != 
              wiegand_keyboard_calib_sequence_data[idx][wiegand_keyboard_calib_digits_count[idx]-2])
              wiegand_keyboard_calib_digits_count[idx] = 0;
          
          
          // уникальность
          if (wiegand_keyboard_calib_digits_count[idx] > 2)// ниже нет смысла
            for (unsigned char iii = wiegand_keyboard_calib_digits_count[idx]; iii > 0; iii -= 2)
            {
              if (non_unique) break;
              for (unsigned char jjj = 2; jjj < iii ; jjj+=2)
                if (iii != jjj)
                  if (wiegand_keyboard_calib_sequence_data[idx][iii-1] == wiegand_keyboard_calib_sequence_data[idx][jjj-1]) 
                  {non_unique = 1; break;}
            }
          if (non_unique) wiegand_keyboard_calib_digits_count[idx] = 0;
          
          
          if (FULL_SEQUENCE_KEY_COUNT_IN_CALIB == wiegand_keyboard_calib_digits_count[idx])
          {// последовательность соблюдена
            need_keys_calib[idx] = 1;     
          }  
          
          
        } 
        // нечетное  1 3 5 7 9 11
        //else {}      
        

      } // ----------
      // -----------------------------------------------------------------------
        
    }// else [keyboard part] 
    // -------------------------------------------------------------------------
    
    
    count_ch1_0 = 0;
    count_ch2_1 = 0;
    count_ch3_1 = 0;
    count_ch4_0 = 0;
      
    __NOP();// брейкпоинт ставить тут
    
    
  }// if complete_card
// -----------------------------------------------------------------------------

  
            
   // --------------- TTL Карт -------------------------------------------------     
   for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
   if (time_card_present[idx]) // 
   {
     if ((GetTickCount()-time_card_present[idx])>TTL_CARD)// карта просрочена, а ее еще не опросили
     {
       time_card_present[idx]   = 0;
       Any_Card_Connect[idx]    = 0;
       Polling_Reason.card[idx] = 0;
       
       //for (unsigned char iii = 0; iii<back_card_array_length[idx]; iii++)
       //  back_card_array_channel[idx][iii] = 0;    
       
       //back_card_array_length[idx] = 0;
       
     }  
   }// if  
  // ---------------------------------------------------------------------------
   // --------------- TTL Клавиш -------------------------------------------------     
   for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
   if (time_key_sequence_present[idx]) // 
   {
     if ((GetTickCount()-time_key_sequence_present[idx])>TTL_KEY)// клавиатура просрочена, а еще не ввели ENTER
     {
       time_key_sequence_present[idx] = 0;    // время обнулили
       
       wiegand_keyboard_digits_count[idx] = 0;// количество обнулили
       wiegand_keyboard_calib_digits_count[idx] = 0; // количество калибровочное тоже
         
       Polling_Reason.key_sequence[idx] = 0;  
       
       need_keys_calib[idx] = 0;
       
       
       //we_are_the_champions[idx] = 0;
       
       
     }  
   }// if  
  // ---------------------------------------------------------------------------
  
  
}// end Process



#define LIMIT_TIME_SUCCESS_CALIB_ILLUMINATION 200UL
unsigned long time_success_calib_illumination[READER_CHANNELS] = {0UL,0UL};
unsigned char fase_success_calib_illumination[READER_CHANNELS] = {0,0};

// -----------------------------------------------------------------------------
void Process_KEY_Calib(void)
{
  
  if (CAN_CALIB)// проверим тупо есть ли разрешение на калибровку (временное) - если нет - то и нафиг
  for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
  if (need_keys_calib[idx])
  {  
    need_keys_calib[idx] = 0;
    wiegand_keyboard_calib_digits_count[idx] = 0;
    
    // 112233445566778899**00##     
    KeyPadCalib[idx].key[1] = wiegand_keyboard_calib_sequence_data[idx][0];
    KeyPadCalib[idx].key[2] = wiegand_keyboard_calib_sequence_data[idx][2];
    KeyPadCalib[idx].key[3] = wiegand_keyboard_calib_sequence_data[idx][4];
    KeyPadCalib[idx].key[4] = wiegand_keyboard_calib_sequence_data[idx][6];
    KeyPadCalib[idx].key[5] = wiegand_keyboard_calib_sequence_data[idx][8];
    KeyPadCalib[idx].key[6] = wiegand_keyboard_calib_sequence_data[idx][10];
    KeyPadCalib[idx].key[7] = wiegand_keyboard_calib_sequence_data[idx][12];
    KeyPadCalib[idx].key[8] = wiegand_keyboard_calib_sequence_data[idx][14];
    KeyPadCalib[idx].key[9] = wiegand_keyboard_calib_sequence_data[idx][16];
    
    KeyPadCalib[idx].key[10] = wiegand_keyboard_calib_sequence_data[idx][18];      // "*"
    KeyPadCalib[idx].key[0]  = wiegand_keyboard_calib_sequence_data[idx][20];     // "0"
    KeyPadCalib[idx].key[11] = wiegand_keyboard_calib_sequence_data[idx][22];     // "#" 
   
    KeyPadCalib[idx].bits_length = back_calib_bits_length[idx];


    Save_KeyPad_Calib(idx);
    calib_restore_succesful[idx] = 1; // теперь можно пользоваться калибровками 
    
    // illumination 
    time_success_calib_illumination[idx] = GetTickCount();
    fase_success_calib_illumination[idx] = 0;
  }  
 
  
  
  
  // ---------------------------------------------------------------------------
  for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
  if (time_success_calib_illumination[idx])// 0 - ничего не надо
  if ((GetTickCount()-time_success_calib_illumination[idx])>LIMIT_TIME_SUCCESS_CALIB_ILLUMINATION)
  {
    time_success_calib_illumination[idx] = GetTickCount();
    
    switch (fase_success_calib_illumination[idx])
    {
      case 0: case 2: case 4: case 6: case 8:  // вкл  
      case 10: case 12: case 14: case 16: case 18: 
      {
        if (!idx){BEEP1_ON();GREEN_LED1_ON();}
        else     {BEEP2_ON();GREEN_LED2_ON();} 
      }break;
      
      case 1: case 3: case 5: case 7: case 9:// выкл
      case 11: case 13: case 15: case 17: case 19:  
      {
        if (!idx){BEEP1_OFF();GREEN_LED1_OFF();}
        else     {BEEP2_OFF();GREEN_LED2_OFF();} 
      }break;
      case 20: default:
      {
        time_success_calib_illumination[idx] = 0UL;
        fase_success_calib_illumination[idx] = 0;
      }break;  
    }// switch  
            
    fase_success_calib_illumination[idx]++; 
    

  }//LIMIT_TIME_SUCCESS_CALIB_ILLUMINATION
}// Process_KEY_Calib
// -----------------------------------------------------------------------------

