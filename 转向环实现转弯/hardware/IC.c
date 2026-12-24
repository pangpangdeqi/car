#include "stm32f10x.h"                  // Device header


void IC_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_InternalClockConfig(TIM3);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;		//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);
	
	/*初始化输入捕获单元*/
	TIM_ICInitTypeDef tim_ic;
	tim_ic.TIM_Channel=TIM_Channel_1;
	tim_ic.TIM_ICFilter=0xF;//滤波
	tim_ic.TIM_ICPolarity=TIM_ICPolarity_Rising;
	tim_ic.TIM_ICPrescaler=TIM_ICPSC_DIV1;
	tim_ic.TIM_ICSelection=TIM_ICSelection_DirectTI;//直连通道
	TIM_ICInit(TIM3,&tim_ic);
	
	TIM_SelectInputTrigger(TIM3,TIM_TS_TI1FP1);
	TIM_SelectSlaveMode(TIM3,TIM_SlaveMode_Reset);
	
	TIM_PWMIConfig(TIM3,&tim_ic);//与下面代码效果相同
	
//	tim_ic.TIM_Channel=TIM_Channel_2;
//	tim_ic.TIM_ICFilter=0xF;
//	tim_ic.TIM_ICPolarity=TIM_ICPolarity_Falling;
//	tim_ic.TIM_ICPrescaler=TIM_ICPSC_DIV1;
//	tim_ic.TIM_ICSelection=TIM_ICSelection_IndirectTI;//交叉通道
//	TIM_ICInit(TIM3,&tim_ic);
	
	
	TIM_Cmd(TIM3,ENABLE);
}

uint32_t IC_GetFreq(void)
{
	return 1000000/(TIM_GetCapture1(TIM3)+1);
}
uint32_t IC_GetDuty(void)
{
	return (TIM_GetCapture2(TIM3)+1)*100/(TIM_GetCapture1(TIM3)+1);
}
