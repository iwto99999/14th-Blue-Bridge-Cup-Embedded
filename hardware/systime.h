

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SYSTIME_H
#define __SYSTIME_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

// 变量声明

extern  volatile uint32_t get_tick_ms;

void TIM1_INIT(void);// TIM1初始化
uint32_t get_systime_ms(void);// 获取当前ms

