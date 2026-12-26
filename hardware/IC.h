
// 脉冲捕获驱动

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __IC_H
#define __IC_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

#define Add         1
#define Minus       0
// 
void TIM3_INIT(void);
float HZ_TEST(void);
float Speed_Measure(void);
void paraR_adjust(uint8_t Operation);
void paraK_adjust(uint8_t Operation);


