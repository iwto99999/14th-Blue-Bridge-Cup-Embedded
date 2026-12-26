/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __DISPLAY_H
#define __DISPLAY_H


/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"

/********************************************************************/



/* 界面序号 */
#define data_index    1
#define para_index    2
#define recd_index    3

/* 参数序号 */
#define R_index    1
#define K_index    2




/* Function */
void Data_Interface(void);                  // 数据界面
void Parameter_Interface(void);             // 参数界面
void Record_Interface(void);                // 统计界面
uint8_t Interface_switch(uint8_t Index);
void Refresh_Page(void);






#endif


