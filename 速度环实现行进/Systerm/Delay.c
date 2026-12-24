#include "stm32f10x.h"

extern volatile uint32_t sys_ms;   // 在 SysTick_Handler 里递增

void Delay_us(uint32_t us)
{
    uint32_t ticks = us * 72;     // 72MHz：1us = 72 个节拍
    uint32_t told = SysTick->VAL;
    uint32_t tnow;
    uint32_t tcnt = 0;

    while (tcnt < ticks)
    {
        tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
                tcnt += told - tnow;
            else
                tcnt += 72000 - tnow + told;  // 处理回绕
            told = tnow;
        }
    }
}

void Delay_ms(uint32_t ms)
{
    uint32_t start = sys_ms;
    while ((sys_ms - start) < ms);
}

void Delay_s(uint32_t s)
{
    Delay_ms(s * 1000);
}
