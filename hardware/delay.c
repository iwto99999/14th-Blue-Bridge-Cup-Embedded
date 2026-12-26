
#include "delay.h"
#include "stm32f10x.h"    

#define SYSCLK_HZ 72000000UL

void Delay_Init(void)
{
    // 开启 DWT 和 CoreDebug
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    // 清零计数器
    DWT->CYCCNT = 0;

    // 开启周期计数器
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void Delay_us(uint32_t us)
{
    uint32_t ticks = us * (SYSCLK_HZ / 1000000UL);
    uint32_t start = DWT->CYCCNT;

    while ((DWT->CYCCNT - start) < ticks);
}

void Delay_ms(uint32_t ms)
{
    while (ms--)
    {
        Delay_us(1000);
    }
}

