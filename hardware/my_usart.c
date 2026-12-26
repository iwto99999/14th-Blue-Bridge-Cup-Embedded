#include "stm32f10x.h" 
#include <stdio.h>
#include <my_usart.h>
#include "variables.h"



void APP_USART_Init(void)
{
   // #1.初始化PB6 PB7
	
	// #1.1 使能AFIO  对USART1进行重映射
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_USART1, ENABLE);
	
	// #1.2 初始化PB6--AF_PP PB7--IPU or IN_FLOATING;全双工模式  
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	// PB6
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_10MHz ;
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	// PB7
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;// 输入上拉
	
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	
	 // #2.初始化USART1
	 RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	 
	 USART_InitTypeDef USART_InitStruct = {0};
	 USART_InitStruct.USART_BaudRate = 115200;
	 USART_InitStruct.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
	 USART_InitStruct.USART_WordLength = USART_WordLength_8b;
	 USART_InitStruct.USART_Parity = USART_Parity_No;
	 USART_InitStruct.USART_StopBits = USART_StopBits_1;
	 USART_InitStruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	 
	 USART_Init(USART1, &USART_InitStruct);
	 
	 // #3.闭合总开关
	 USART_Cmd(USART1, ENABLE);
}


int fputc(int ch, FILE *f)
{
    USART_SendData(USART1, (uint8_t)ch);

    while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);

    return ch;
}


void USART_Printf(uint8_t x)
{
	if(x == 1)
	printf("999");
	else if(x == 2)
	printf("changan");
	else if(x == 3)
	printf("longreached");
	else if(x == 10)
	{
		printf("mode_lock: %d\r\n",mode_lock);
		printf("switch_flag: %d\r\n",switch_flag);
		printf("Target_MODE: %d\r\n",Target_MODE);
	}
	else if(x == 11)
	{
		printf("locking");
	}
	
}
