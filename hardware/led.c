
#include "stm32f10x.h"                  // Device header
#include "PWM.h"
#include "IC.h"
#include "ADC.h"
#include "my_usart.h"
#include "key.h"
#include "systime.h"
#include "OLED.h"
#include "display.h"
#include "led.h"
#include "delay.h"
#include "variables.h"



void led_init(void)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz;
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_10; 

    GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_WriteBit(GPIOB, GPIO_Pin_0, Bit_RESET);
    GPIO_WriteBit(GPIOB, GPIO_Pin_1, Bit_RESET);
    GPIO_WriteBit(GPIOB, GPIO_Pin_10, Bit_RESET);

}



void led1_Toggle(uint8_t Bit_vaule)
{
    if(Bit_vaule == Bit_SET)
	 {
		GPIO_SetBits(GPIOB, GPIO_Pin_0);
	 }
	 else
	 {
		GPIO_ResetBits(GPIOB, GPIO_Pin_0);
	 }
}

void led3_Toggle(uint8_t Bit_vaule)
{
    if(Bit_vaule == Bit_SET)
	 {
		GPIO_SetBits(GPIOB, GPIO_Pin_10);
	 }
	 else
	 {
		GPIO_ResetBits(GPIOB, GPIO_Pin_10);
	 }
}

void led2_Blink(uint8_t s)
{
    if(s == 1)
    {
        if(get_systime_ms() - led_LastTime >= 100 )
        {
             if(GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1) == Bit_RESET)
				 {
					 GPIO_SetBits(GPIOB, GPIO_Pin_1);
				 }
				 else
				 {
					GPIO_ResetBits(GPIOB, GPIO_Pin_1);
				 }
					led_LastTime = get_systime_ms();
		  }        
    }    
    else
    GPIO_WriteBit(GPIOB, GPIO_Pin_1, Bit_RESET);
}


