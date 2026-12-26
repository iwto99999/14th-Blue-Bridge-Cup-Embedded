/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PWM_H
#define __PWM_H


/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

/********************************************************************/

/*define*/

// PWM模式标志位的值
#define low_mode     0
#define high_mode    1


// 频率宏定义 4khz=250us   8khz=125us 
// 宏定义重装计数器的值
#define low_frequency     4000
#define high_frequency    8000
#define low_period        250
#define high_period       125


#define Step_size     160 // 频率步进值 单位hz
#define Step_period   160000 // 频率步进间隔 单位us


// 频率步进标志位
#define step_yse    1
#define step_no     0


// 模式标志位
#define Switching_completed    1  //切换完成
#define Switching    0            //切换ing

/********************************************************************/


/*函数*/


void driv_TIM2_Init(void);     // TIM2初始化
void driv_TIM4_Init(void);     // 初始化TIM4


// 模式切换
uint8_t PWM_Freq(uint16_t mode); 
uint16_t duty_calc(void); 
uint16_t duty_change(uint8_t mode);


#endif




