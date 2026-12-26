

#include "stm32f10x.h"
#include "ADC.h"

float  voltage;
// 使用注入序列对电平进行转换
void driv_ADC_Init(void)
{
    // #0. 配置PA0
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;// 模拟输入
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
    
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // #1. 对rcc分频
    RCC_ADCCLKConfig(RCC_PCLK2_Div6); // 六分频
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

    // #2. 初始化ADC1   
    ADC_InitTypeDef ADC_InitStruct = {0};
    ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;// 右对齐
    ADC_InitStruct.ADC_ContinuousConvMode = DISABLE; // 连续模式
    ADC_InitStruct.ADC_Mode = ADC_Mode_Independent; // 独立ADC
    ADC_InitStruct.ADC_NbrOfChannel = 1;    //常规序列通道数
    ADC_InitStruct.ADC_ScanConvMode = DISABLE; // 只用到一个序列 不用扫描
    ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None; // 不需要

    ADC_Init(ADC1, &ADC_InitStruct);

    // #3. 配置注入序列
    
    // #3.1 配置注入序列长度
    ADC_InjectedSequencerLengthConfig(ADC1, 1);// 1条

    // #3.2 配置注入序列通道
    ADC_InjectedChannelConfig(ADC1,ADC_Channel_0,1,ADC_SampleTime_13Cycles5);//  通道1

    // #3.3 选择外部触发信号来源
    ADC_ExternalTrigInjectedConvConfig(ADC1, ADC_ExternalTrigInjecConv_None); // 
    ADC_ExternalTrigInjectedConvCmd(ADC1,ENABLE);

    // #4. 闭合总开关  
    ADC_Cmd(ADC1,ENABLE) ;
}

void voltage_read(void)
{
    // #1. 清除JEOC标志位
		ADC_ClearFlag(ADC1,ADC_FLAG_JEOC);

		// #2. 闭合软件触发开关
		ADC_SoftwareStartInjectedConvCmd(ADC1, ENABLE);

		// #3. 等待转换完成
		while(ADC_GetFlagStatus(ADC1, ADC_FLAG_JEOC) == RESET);

		// #4. 读取转换结果
		uint16_t jeoc = ADC_GetInjectedConversionValue(ADC1, ADC_InjectedChannel_1);

		// #5. 输出电压值
		 voltage = jeoc *(3.3f / 4095.0f);		
}

