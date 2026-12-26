

#include "stm32f10x.h"
#include "systime.h"



/**
  * @brief  TIM1 初始化
  * @param  None
  * @retval None
  * @note 分辨率1us 周期1000us （1ms）
  */
void TIM1_INIT(void)// TIM1初始化
{
    // #0. 开启TIM1时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);

    // #1. 初始化时基单元
    TIM_TimeBaseInitTypeDef TimeBaseInitStruct = {0};
    TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TimeBaseInitStruct.TIM_Prescaler = 72-1;  // 对72Mhz时钟分频 PSC = 
    TimeBaseInitStruct.TIM_Period = 1000-1;
    TimeBaseInitStruct.TIM_RepetitionCounter = 0;// 重复计数器

    TIM_TimeBaseInit(TIM1, &TimeBaseInitStruct);

    // #2. 开启Update中断
    TIM_ITConfig(TIM1, TIM_IT_Update, ENABLE);

    // #3. 使能NVIC的TIM1中断
    NVIC_InitTypeDef NVIC_InitStruct;
    NVIC_InitStruct.NVIC_IRQChannel = TIM1_UP_IRQn; // TIM1更新中断
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&NVIC_InitStruct);

    // #4. 使能TIM1总开关
    TIM_Cmd(TIM1,ENABLE);

}

static volatile uint32_t get_tick_ms = 0;
/**
  * @brief  TIM1 Update中断处理函数
  * @param  None
  * @retval None
  * @note 分辨率1us 周期1000us （1ms）
  * 每触发一次则ms+1
  */
void TIM1_UP_IRQHandler(void)
{
    if(TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
      get_tick_ms++;
      TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
    

}


/**
  * @brief 
  * @param  None
  * @retval 当前ms值
  */
uint32_t get_systime_ms(void)
{
    return get_tick_ms;
}

