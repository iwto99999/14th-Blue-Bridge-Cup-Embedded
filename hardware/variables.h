
//全局变量

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __VARIABLES_H
#define __VARIABLES_H


#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"


extern uint8_t switch_flag; 
extern uint32_t Current_TIME;  // 当前时间
extern uint32_t Last_TIME;	  	 // 记录时间
extern uint32_t led_LastTime;  // LED上次时间
extern uint8_t Current_MODE;
extern uint8_t Target_MODE;
extern uint8_t  mode_lock ;
extern uint8_t  duty_lock;
extern char MODE_DISPLAY ;
extern uint16_t duty_realtime;
extern uint16_t switch_num ;
extern uint8_t para_R;					
extern uint8_t para_K;
extern float speed_s ;
extern uint8_t speed_record;
extern float max_speed_low;
extern float max_speed_high;


