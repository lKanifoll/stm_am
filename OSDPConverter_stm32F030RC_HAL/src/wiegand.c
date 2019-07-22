#include "wiegand.h"
#include "timers.h"
#include "system.h"


#define TTL_CARD 5000UL

unsigned long time_card_present[READER_CHANNELS] = {0,0};// сколько времени прошло с момента активации карты, если ее никто не запросил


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

    
    Be_Raw[idx] = Wiegand_Converting(&back_card_array_channel[idx][0],back_card_array_length[idx],&Card[idx][0],&Card_Error[idx]);
    
    if (Card_Error[idx]) Be_Raw[idx] = 1;
    
//    if (back_card_array_length_1 == 26) 
//    Wiegand_26_Converting(back_card_array_channel_1,back_card_array_length_1,Card1,&Card1_Error);

//    if (back_card_array_length_1 == 34) 
//    Wiegand_34_Converting(back_card_array_channel_1,back_card_array_length_1,Card1,&Card1_Error);
     
//    if (back_card_array_length_1 == 42) 
//    Wiegand_42_Converting(back_card_array_channel_1,back_card_array_length_1,Card1,&Card1_Error);

//    if (back_card_array_length_1 == 58) 
//    Wiegand_58_Converting(back_card_array_channel_1,back_card_array_length_1,Card1,&Card1_Error);
    
    
    
  
    Polling_Reason.card[idx] = 1;
  
    time_card_present[idx] = GetTickCount();
    
    __NOP();// брейкпоинт ставить тут

    count_ch1_0 = 0;
    count_ch2_1 = 0;
    count_ch3_1 = 0;
    count_ch4_0 = 0;
      
    
    
    ////back_CCR1 = back_CCR2 = 0;
  }// if
// -----------------------------------------------------------------------------

  
            
   // --------------- TTL Карт -------------------------------------------------     
   for (unsigned char idx = 0;idx < READER_CHANNELS; idx++)
   if (time_card_present[idx]) // 
   {
     if ((GetTickCount()-time_card_present[idx])>TTL_CARD)// карта просрочена, а ее еще не опросили
     {
       time_card_present[idx] = 0;
       
       Polling_Reason.card[idx] = 0;
       
       //for (unsigned char iii = 0; iii<back_card_array_length[idx]; iii++)
       //  back_card_array_channel[idx][iii] = 0;    
       
       //back_card_array_length[idx] = 0;
       
     }  
   }// if  
  
  // ---------------------------------------------------------------------------
  
  
}// end Process