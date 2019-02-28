#include "wiegand.h"
#include "timers.h"


unsigned char complete_card_1 = 0;
unsigned char complete_card_2 = 0;

unsigned long time_start_card_1 = 0;
unsigned long time_start_card_2 = 0;

unsigned char card_array_channel_1[MAX_WIGAND_ARRAY_SIZE];
unsigned char card_array_channel_2[MAX_WIGAND_ARRAY_SIZE];

unsigned char back_card_array_channel_1[MAX_WIGAND_ARRAY_SIZE];
unsigned char back_card_array_channel_2[MAX_WIGAND_ARRAY_SIZE];


unsigned short card_array_length_1 = 0;
unsigned short card_array_length_2 = 0;

unsigned short back_card_array_length_1 = 0;
unsigned short back_card_array_length_2 = 0;


unsigned char Card1[3];
unsigned char Card2[3];


void Wiegand_26_Converting(unsigned char* buf, unsigned char len, unsigned char* outbuf)
{
    outbuf[0] = 0; outbuf[1] = 0; outbuf[2] = 0;
    for (unsigned char iii = 1; iii<len-1; iii++)
    {
      if (iii<9) // первый байт
      {
        outbuf[0] += (buf[iii] << (7-(iii-1)));
      } 
      else
      {  
        if (iii>16) // последний байт
        {
          outbuf[2] += (buf[iii] << (23-(iii-1)));
        }
        else // средний байт
        {
          outbuf[1] += (buf[iii] << (15-(iii-1)));
        }  
      } // else 1
    }

}


void Process_Wiegand(void)
{

// -----------------------------------------------------------------------------
// канал 1
  if (complete_card_1)
  {
    for (unsigned char iii = 0; iii<card_array_length_1; iii++)
    back_card_array_channel_1[iii] = card_array_channel_1[iii];

    back_card_array_length_1 = card_array_length_1;
    card_array_length_1 = 0;

    if (back_card_array_length_1 == 26) 
    Wiegand_26_Converting(back_card_array_channel_1,back_card_array_length_1,Card1);
    
    complete_card_1 = 0; 
    
    
    ////back_CCR1 = back_CCR2 = 0;
  }// if
// -----------------------------------------------------------------------------
// канал 2
  if (complete_card_2)
  {
    for (unsigned char iii = 0; iii<card_array_length_2; iii++)
    back_card_array_channel_2[iii] = card_array_channel_2[iii];

    back_card_array_length_2 = card_array_length_2;
    card_array_length_2 = 0;
    
    if (back_card_array_length_2 == 26) 
    Wiegand_26_Converting(back_card_array_channel_2,back_card_array_length_2,Card2);
    
    complete_card_2 = 0;
    
    ////back_CCR3 = back_CCR4 = 0;
    
  }// if 
}