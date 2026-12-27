#include "stm32f10x.h"                  // Device header
#include "Key.h"

//uint8_t flag_1ms,count;
volatile uint32_t sys_ms,MPU_tick,Encoder_tick,OLED_tick,BT_tick,Encoder_tick;   // 在 SysTick_Handler 里递增
void SysTick_1ms_Init(void)
{
    SysTick_Config(SystemCoreClock / 1000);
		NVIC_SetPriority(SysTick_IRQn,0);
}

 //每 1ms 系统会自动跑进这个函数
void SysTick_Handler(void)
{
  sys_ms++;
  MPU_tick++;
	Key_Tick();
	Encoder_tick++;
  OLED_tick++;  
	BT_tick++;
	Encoder_tick++;
}
