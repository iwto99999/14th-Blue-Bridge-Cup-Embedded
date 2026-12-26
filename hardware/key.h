/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __KEY_H
#define __KEY_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"


extern uint8_t index;
extern uint8_t RK_index;

void key_init(void);
uint8_t key_bitval(uint16_t key );
void key_status_determination(uint16_t key);
void key_event_scan(void);
void key_event_process(void);

