
// LED驱动

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __LED_H
#define __LED_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"


void led_init(void);
void led1_Toggle(uint8_t Bit_vaule);
void led3_Toggle(uint8_t Bit_vaule);
void led2_Blink(uint8_t s);
