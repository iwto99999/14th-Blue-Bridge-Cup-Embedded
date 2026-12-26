#include "stm32f10x.h"
#include "key.h"
#include "IC.h"
#include "systime.h"
#include <my_usart.h>
#include "display.h"
#include "variables.h"

// 宏定义

/* key序号宏 */
#define key_none    0
#define key_1       1
#define key_2       2
#define key_3       3
#define key_4       4

/* key引脚宏 */
#define key_rcc RCC_APB2Periph_GPIOB
#define key_port GPIOB
#define key1_pin GPIO_Pin_12
#define key2_pin GPIO_Pin_13
#define key3_pin GPIO_Pin_14
#define key4_pin GPIO_Pin_15

/* 引脚电平 */
#define high    Bit_SET
#define low     Bit_RESET


/* 触发时间阈值(ms) */
#define long_time     2000   // 正常800ms 按照实际或题目来设置 

/* 按键状态 */
typedef enum
{
    idle,
    press_debounce,
    pressed,
    wait_long,
    release_debounce
}KEY_STATUS;


/* 按键事件 */
typedef enum
{
    IDLE,
    CLICK,
    LONG_PRESS
}KEY_EVENT;

// 变量定义
static uint32_t Last_time = 0;
static uint32_t Current_time = 0;

static KEY_STATUS key_status = idle;
static KEY_EVENT  key_event = IDLE;

static uint8_t click_flag = 0;
static uint8_t long_flag = 0;
static uint8_t long_reached = 0;

static uint8_t Current_key = 0;
uint16_t key_group[4] = {key1_pin, key2_pin, key3_pin, key4_pin};

// KEY IO初始化
void key_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_APB2PeriphClockCmd(key_rcc, ENABLE);
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStruct.GPIO_Pin = key1_pin | key2_pin | key3_pin | key4_pin;

    GPIO_Init(key_port, &GPIO_InitStruct);
    // 初始状态高电平
    GPIO_WriteBit(key_port, key1_pin, Bit_SET);
    GPIO_WriteBit(key_port, key2_pin, Bit_SET);
    GPIO_WriteBit(key_port, key3_pin, Bit_SET);
    GPIO_WriteBit(key_port, key4_pin, Bit_SET);
}

/* 
    函数： 判断KEY电平状态
    参数： keyx_pin: key1_pin, key2_pin, key3_pin, key4_pin
*/
uint8_t key_bitval(uint16_t key)
{
    if(GPIO_ReadInputDataBit(key_port, key) == Bit_SET)
    {
        return high;
    }
    else
    {
        return low;
    }
}





/* 
    函数： KEY 状态判断
    参数： keyx_pin: key1_pin, key2_pin, key3_pin, key4_pin
*/
void key_status_determination(uint16_t key)
{
    switch (key_status)
    {
        case idle:
        {
            // #1. 判断电平状态
            if(key_bitval(key) == low)
            {
                key_status = press_debounce;
                // #2. 记录变化时间
                Last_time = get_systime_ms();
            }
            break;
        }

        case press_debounce:
        {
            // #0. 获取当前时间
            Current_time = get_systime_ms();
            // #1. 判断电平状态
            if(key_bitval(key) == low)
            {                
                // #2. 判断消抖时间
                if(Current_time - Last_time >= 20)
                {
                    key_status = pressed;
                    Last_time = get_systime_ms();
                }                    
            }
            else
            {
                key_status = idle;
            }
            break;
        }
        case pressed:
        {
            // 0. 获取当前时间
            Current_time = get_systime_ms();
            // #1. 电平高进入消抖
            if(key_bitval(key) == high)
            {                
                key_status = release_debounce;
                Last_time = get_systime_ms();
            }
            else if(Current_time - Last_time >= long_time)
            {
                key_status = wait_long;
                long_reached = 1;
            }
            break;
        }
        case wait_long:
        {
            if(key_bitval(key) == high)
            {
                key_status = release_debounce;
                Last_time = get_systime_ms();
            }
            break;
        }
        case release_debounce:
        {
            // #0. 获取当前时间
            Current_time = get_systime_ms();

            // #1. 电平判断
            if(key_bitval(key) == high)
            {
                if((long_flag == 0) && (long_reached == 1))
                {
                    if(Current_time - Last_time >= 20)
                    {   
                        long_flag = 1;
                        long_reached = 0;                     
                        key_status = idle;
                        key_event = LONG_PRESS;
                        
                    }
                }
                else if(click_flag == 0)
                {
                    if(Current_time - Last_time >= 20)
                    {
                        click_flag = 1;
                        key_status = idle;
                        key_event = CLICK;
                    }
                }
            }
            else
            {
                if((long_flag == 0) && (long_reached == 1))
                {
                    key_status = wait_long;
                }
                else if(click_flag == 0)
                {
                    key_status = pressed;
                }
            }
            break;
       }
       default:                                                                                                                                   
       {
        key_status = idle;
       }
         break;      
   }
       
 }


/*
    函数：扫描每个按键
*/
void key_event_scan(void)
{
    if(Current_key == key_none && key_event == IDLE)
    {
        // 扫描按键
        for(uint8_t i=0; i<4; i++)
        {
            if(key_bitval(key_group[i]) == low)
            {
                Current_key = i+1;
                key_status_determination(key_group[Current_key - 1]);
                break;
            }
        }        
    }
    // 有按键要处理 进行状态判断
    else if(Current_key != key_none)
    {
        key_status_determination(key_group[Current_key - 1]);
    }
}

uint8_t index = 1;
uint8_t RK_index = R_index;

void key_event_process(void)
{   
    switch (Current_key)
    {
    // “界面”按键
    case key_1:
        {
            // #1. 空闲事件 
            if(key_event == IDLE)
            {
                /* code */
            }
            else if(key_event == CLICK)
            {
                /* code */
                if(click_flag == 1)
                {
                    if(++index >recd_index)
                    {
                        index = data_index;
                    }
                    if(index == para_index)
                    {
                        RK_index = R_index;
                    }                                        
                    click_flag = 0;
                    key_event = IDLE;
                    Current_key = 0;
                }
               
            }
        }
        break;

    // “选择”按键
    case key_2:
        {
            // #1. 空闲事件 
            if(key_event == IDLE)
            {
                /* code */
            }
            else if(key_event == CLICK)
            {
                /* code */
                if(click_flag == 1)
                {    
                    // #1. 数据界面 切换模式                                  
                    if(index == data_index)
                    {
                        // 判断是否能切换
                        if((switch_flag == 0) && (mode_lock == 0))
                        {
                            Last_TIME = get_systime_ms();
                            Target_MODE ^= 1;
                            mode_lock = 1;
                            switch_flag = 1;
                            
                        }  
                    }
                    // #2. 参数界面 选择 R or K 参数
                    else if(index == para_index)
                    {
								
								if(++RK_index >2)
								{  
									RK_index = R_index;
								}
                    }
                    click_flag = 0;
                    key_event = IDLE;
                    Current_key = 0;
                }
               
            }
        }
        break;

    case key_3:
        {
            // #1. 空闲事件 
            if(key_event == IDLE)
            {
                /* code */
            }
            else if(key_event == CLICK)
            {
                /* code */
					 if(index == para_index)
					 {
						 if(RK_index == R_index)
						 {
							paraR_adjust(Add);
						 }
                         else if(RK_index == K_index)
                         {
                            paraK_adjust(Add);
                         }
					 }
			    click_flag = 0;
                key_event = IDLE;
                Current_key = 0;
            }
            else if(key_event == LONG_PRESS)
            {
                /* code */
                key_event = IDLE;
                Current_key = 0;
            }
        }
        break;  

    case key_4:
        {
            // #1. 空闲事件 
            if(key_event == IDLE)
            {
                /* code */
            }
            else if(key_event == CLICK)
            {
                /* code */
                // #1. 参数界面
                 if(index == para_index)
					 {
						 if(RK_index == R_index)
						 {
							paraR_adjust(Minus);
						 }
                         else if(RK_index == K_index)
                         {
                            paraK_adjust(Minus);
                         }
					 }
                // #2. 数据界面
                else if(index == data_index)
                {
                    if(duty_lock == 1)
                    {
                        duty_lock = 0;
                    }
                }
                click_flag = 0;
                key_event = IDLE;
                Current_key = 0;
            }
            else if(key_event == LONG_PRESS)
            {
                /* code */
                if(index == data_index)
                {
                    duty_lock = 1;
                }
                long_flag = 0;
                key_event = IDLE;
                Current_key = 0;
            }
        }
        break;

    default:
        break;
    }
}


