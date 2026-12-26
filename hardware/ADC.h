/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __ADC_H
#define __ADC_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

extern float voltage;
void driv_ADC_Init(void);      // ADC初始化
void voltage_read(void);
