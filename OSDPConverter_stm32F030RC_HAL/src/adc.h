// --------------------------------------------------------------
//                          adc.h   
// --------------------------------------------------------------
#ifndef __ADC_H__
#define __ADC_H__


extern unsigned char success_measurement;

extern unsigned short U_Power;

void Init_ADC(void);
  
void Process_ADC(void);

#endif