#include "stm32f10x.h"
#include "PWM.h"
#include "stm32f10x_usart.h"
#include "ADC.h"
#include <stdio.h>

static volatile uint8_t step_flag = step_no;
static uint8_t duty_flag = 0; // 对频率变化时 读取当前占空比的标志位 

// TIM2作用：产生PWM信号 
// @note 上计数  分辨率1us  周期4khz == 250us
void driv_TIM2_Init(void)
{
    // #0.初始化PA1
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
     GPIO_InitTypeDef GPIO_InitStruct;
     GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
     GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
     GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz;

     GPIO_Init(GPIOA,&GPIO_InitStruct);
	 // #1.初始化时基单元
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitInitStruct = {0};

    TIM_TimeBaseInitInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;// 滤波用的 不用管
    TIM_TimeBaseInitInitStruct.TIM_CounterMode = TIM_CounterMode_Up;// 上计数
    TIM_TimeBaseInitInitStruct.TIM_Prescaler = 72-1; // 分频后1MHZ 
    TIM_TimeBaseInitInitStruct.TIM_RepetitionCounter = 0;// 重复计数器 高级定时器专属 随便给个值

    // #1.1  初始化ARR 默认上电低频模式  low_period-1
    TIM_TimeBaseInitInitStruct.TIM_Period = low_period-1;

    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitInitStruct);

    // #2. 开启arr预加载
    TIM_ARRPreloadConfig(TIM2, ENABLE);

    // #4. 初始化CH2的OC  输出比较通道
    TIM_OCInitTypeDef TIM_OCInitStruct = {0};

    TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;// 极性选择
    TIM_OCInitStruct.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_Pulse = 0;

    TIM_OC2Init(TIM2, &TIM_OCInitStruct);


    // #6. 开启OC2预加载
    TIM_OC2PreloadConfig(TIM2,TIM_OCPreload_Enable);

    // #7. 初始化CCR2的值 一开始先%10占空比 ccr = 250*0.1
    TIM_SetCompare2(TIM2, 25);

    // #3. 使能总开关
    TIM_Cmd(TIM2, ENABLE);
	 
}


// TIM4作用：提供频率变化间隔 
// 原理：通过Update中断 周期性对step_flag赋1
void driv_TIM4_Init(void)
{
    // #1.初始化时基单元
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitInitStruct = {0};

    TIM_TimeBaseInitInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;// 滤波用的 不用管
    TIM_TimeBaseInitInitStruct.TIM_CounterMode = TIM_CounterMode_Up;// 上计数
    TIM_TimeBaseInitInitStruct.TIM_Prescaler = 72-1; // 分频后1MHZ 
    TIM_TimeBaseInitInitStruct.TIM_Period = 1000-1;// 1ms
    TIM_TimeBaseInitInitStruct.TIM_RepetitionCounter = 0;// 重复计数器 高级定时器专属 随便给个值
    

    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitInitStruct);

    // #2. 开启arr预加载
    TIM_ARRPreloadConfig(TIM4, ENABLE);

    // #3. 开启Update中断
    TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);

    // #4. 配置Update中断
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = TIM4_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&NVIC_InitStruct);

    // #5. 使能总开关
    TIM_Cmd(TIM4, ENABLE);
}

void TIM4_IRQHandler(void)
{
    static uint16_t ms_cut = 0;
    if(TIM_GetITStatus(TIM4,TIM_IT_Update) == SET)
    {
        // #0. 一次中断1ms 累加
        ms_cut++;
        if(ms_cut>=160)
        {
            // #1. 达到变化时间间隔，将频率步进标志位置1
            step_flag = step_yse;
            // #2. 清除ms_cut
            ms_cut = 0;
        }       
        // #3. 清除中断标志位
        TIM_ClearITPendingBit(TIM4, TIM_IT_Update);
    }
}


// PWM频率变化函数
uint8_t PWM_Freq(uint16_t mode)
{
    uint16_t arr_value;
    uint16_t CCR;// CCR寄存器值
    static uint16_t Current_duty = 100;
    static uint16_t PWM_HZ = low_frequency;
    // #0. 低频模式
    if(mode == high_mode)
    {       
        
        // #1. 判断step_flag标志位
        if(step_flag == step_yse)
        {
            // #2. 修改频率 ----加到高频就停止
            if(PWM_HZ < high_frequency)
            {
                PWM_HZ +=Step_size;
                if(duty_flag == 0)
                    {
                        duty_flag = 1;
                        // 读取当前占空比  只需要读一次
                        Current_duty = duty_calc();
                    }
                // #3. 修改ARR
                arr_value = (1000000UL/PWM_HZ) -1; // 取频率倒数 转换us arr = period-1
                TIM_SetAutoreload(TIM2,arr_value);

                // #4. 保持占空比不变
                // #4.1 计算CCR的值 duty = CCR/(ARR+1) *100%
                CCR = ((arr_value+1)*Current_duty)/1000;
                // #4.2 改变CCR
                TIM_SetCompare2(TIM2, CCR);
            }
            else 
            {
                step_flag = step_no;
                duty_flag = 0;
                return Switching_completed;
            }
            
        }
    }
    // #0. 高频模式
    if(mode == low_mode)
    {        
        // #1. 判断step_flag标志位
        if(step_flag == step_yse)
        {
            // #2. 修改频率 ----减到低频就停止
            if(PWM_HZ > low_frequency)
            {
                PWM_HZ -=Step_size;
                if(duty_flag == 0)
                    {
                        duty_flag = 1;
                        // 读取当前占空比  只需要读一次
                        Current_duty = duty_calc();
                    }
                // #3. 修改ARR
                arr_value = (1000000UL/PWM_HZ ) -1; // 取频率倒数 转换us arr = period-1
                TIM_SetAutoreload(TIM2,arr_value); 
                
                // #4. 保持占空比不变
                // #4.1 计算CCR的值 duty = CCR/(ARR+1) *100%
                CCR = ((arr_value+1)*Current_duty)/1000;

                // #4.2 改变CCR
                TIM_SetCompare2(TIM2, CCR);
            }
            else
            {
                step_flag = step_no;
                duty_flag = 0;
                return Switching_completed;
            }
            
        }        
    }    

     step_flag = step_no;
    return Switching;
}


/**
  * @brief  占空比调节 用千分比表示
  * @param  None
  * @retval None
  * @note 随电压变化 函数：duty = (0.375*v - 0.275)*1000
  */
  
uint16_t duty_calc(void)
{    
    static uint16_t duty = 100;
    // #1. 获取当前电压
    voltage_read();

    // #2.   占空比计算
    // #2.1  10%占空比
    if(voltage < 1)
    duty = 100;    
    // #2.2  呈线性变化
    else if(voltage >= 1 && voltage <=3)
    duty = (uint16_t)( (0.375*voltage - 0.275)*1000 );
    // #2.3  85%占空比
    else
    duty =850;

    // #3. 返回占空比的值
    return duty;
}

uint16_t duty_change(uint8_t mode)
{
    uint16_t Duty = 0;
    uint16_t ccr2 = 25;
    // #1. 获取占空比
    Duty = duty_calc();

    // #2. 改变CCR2的值

    // #2.1 高频
    if(mode == low_mode)
    {
        ccr2 = (low_period*Duty)/1000;
        TIM_SetCompare2(TIM2, ccr2);
    }    
    // #2.2 低频
    else if(mode == high_mode)
    {
        ccr2 = (high_period*Duty)/1000;
        TIM_SetCompare2(TIM2, ccr2);
    }  
    
    return Duty;
}

















