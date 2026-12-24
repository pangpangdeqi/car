#include "stm32f10x.h"                  // Device header
#include "Timer.h"

volatile uint8_t count;

void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

void LED_ON(void)
{
	GPIO_ResetBits(GPIOC, GPIO_Pin_13);
}

void LED_OFF(void)
{
	GPIO_SetBits(GPIOC, GPIO_Pin_13);
}

void LED_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOC, GPIO_Pin_13) == 0)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_13);
	}
	else
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
	}
}


void LED_Tick(void)
{
	count++;
}

void LED_slowflash(void)
{
	if(count<=500)
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
	}
	if(count>500)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_13);
	}
	count%=1000;
}

void LED_fastflash(void)
{
	if(count<=50)
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
	}
	if(count>50)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_13);
	}
	count%=100;
}

void LED_tickflash(void)
{
	if(count<=100)
	{
		GPIO_ResetBits(GPIOC, GPIO_Pin_13);
	}
	if(count>100)
	{
		GPIO_SetBits(GPIOC, GPIO_Pin_13);
	}
	count%=1000;
}
