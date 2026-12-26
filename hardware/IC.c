

// 脉冲捕获驱动


#include "stm32f10x.h"
#include "IC.h"
#include "stm32f10x_usart.h"
#include <stdio.h>
#include "variables.h"

// 使用TIM3_CH2对脉冲进行捕获
void TIM3_INIT(void)
{
    // #0.初始化PA7
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
     GPIO_InitTypeDef GPIO_InitStruct;
     GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
     GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPD;

     GPIO_Init(GPIOA,&GPIO_InitStruct);
    // #1.初始化时基单元
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
    TIM_TimeBaseInitStruct.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period = 65535;
    TIM_TimeBaseInitStruct.TIM_Prescaler = 0;
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;

    // #2.开启arr预加载
    TIM_ARRPreloadConfig(TIM3,ENABLE);

    // #3.初始化 
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStruct);

    // #4.初始化IC2
    TIM_ICInitTypeDef TIM_ICInitStruct = {0};
    TIM_ICInitStruct.TIM_Channel = TIM_Channel_2;
    TIM_ICInitStruct.TIM_ICFilter = 0; // 滤波系数
    TIM_ICInitStruct.TIM_ICPolarity = TIM_ICPolarity_Rising; // 边沿检测
    TIM_ICInitStruct.TIM_ICSelection = TIM_ICSelection_DirectTI; // 极性选择
    TIM_ICInitStruct.TIM_ICPrescaler = TIM_ICPSC_DIV1; // 依旧分频1

    TIM_ICInit(TIM3, &TIM_ICInitStruct);
    // #4.1初始化IC1
    TIM_ICInitStruct.TIM_Channel = TIM_Channel_1;
    TIM_ICInitStruct.TIM_ICFilter = 0; // 滤波系数
    TIM_ICInitStruct.TIM_ICPolarity = TIM_ICPolarity_Falling; // 边沿检测
    TIM_ICInitStruct.TIM_ICSelection = TIM_ICSelection_IndirectTI; // 输出方式
    TIM_ICInitStruct.TIM_ICPrescaler = TIM_ICPSC_DIV1; // 依旧分频1

    TIM_ICInit(TIM3, &TIM_ICInitStruct);

    // #5. 初始化从模式控制器
    // #5.1 选择TRGI来源
    TIM_SelectInputTrigger(TIM3,TIM_TS_TI2FP2);// 通道2直接输出
    // #5.2 选择TRGI工作模式
    TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_Reset);// 复位模式

    TIM_Cmd(TIM3,ENABLE);
}

//  测量频率
float HZ_TEST(void)
{
    // #1. 对Trigger标志位清0
    TIM_ClearFlag(TIM3,TIM_FLAG_Trigger);

    // #2. 等待Trigger为1
    while(TIM_GetFlagStatus(TIM3,TIM_FLAG_Trigger) == RESET);

    // #3.读取ccr2
	uint16_t ccr2 = TIM_GetCapture2(TIM3);
    uint16_t ccr1 = TIM_GetCapture1(TIM3);   

    // #4. 计算周期 （频率）
    // float duty = (float)ccr1/(float)ccr2*100; // 占空比
    // float period = (float)ccr2 * 1.0e-3f ;// 微妙换毫秒
    // float fren = 1.0/period * 1.0e3f; // 频率计算

    // float period = (float)ccr2 / 72000.0f;  // ms
    float fren = 72000000.0f / ccr2;        // Hz
    // printf("Period:%.3fms\r\n", period);
    // printf("Duty:%.1f%\r\n", duty);
    // printf("fren:%.1f%\r\n", fren);

    return fren;
}


// 速度测量
float Speed_Measure(void)
{
    float f = HZ_TEST();

    float speed = f*2*3.14*para_R/100.0*para_K;
    return speed;

}


//  参数R
void paraR_adjust(uint8_t Operation)
{
    // ++
    if(Operation == Add)
    {
        if(++para_R > 10)
        {
            para_R = 1;
        }
    }

    // --
    if(Operation == Minus)
    {
        if(--para_R < 1)
        {
            para_R = 10;
        }
    }

}

//参数K
void paraK_adjust(uint8_t Operation)
{
    // ++
    if(Operation == Add)
    {
        if(++para_K > 10)
        {
            para_K = 1;
        }
    }

    // --
    if(Operation == Minus)
    {
        if(--para_K < 1)
        {
            para_K = 10;
        }
    }

}






