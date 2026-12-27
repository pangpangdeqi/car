#include "stm32f10x.h"                  // Device header

void encoder_Init(void)
{
	/*TIM3*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;		//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);
	
	/*初始化输入捕获单元*/
	TIM_ICInitTypeDef tim_ic;
	TIM_ICStructInit(&tim_ic);//初始化那些不用用到的参数，虽然没用但也不能悬空
	tim_ic.TIM_Channel=TIM_Channel_1;
	tim_ic.TIM_ICFilter=0xF;//滤波
	TIM_ICInit(TIM3,&tim_ic);
	
	tim_ic.TIM_Channel=TIM_Channel_2;
	tim_ic.TIM_ICFilter=0xF;//滤波
	TIM_ICInit(TIM3,&tim_ic);
	
	/*初始化编码器*/
	TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);
	
	TIM_Cmd(TIM3,ENABLE);
	
	/*TIM4*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;		//ARR
	TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;		//PSC
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseStructInit(&TIM_TimeBaseInitStructure);   // 加这一句，或显式赋下一行
  TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;

	
	/*初始化输入捕获单元*/
	TIM_ICStructInit(&tim_ic);//初始化那些不用用到的参数，虽然没用但也不能悬空
	tim_ic.TIM_Channel=TIM_Channel_1;
	tim_ic.TIM_ICFilter=0xF;//滤波
	TIM_ICInit(TIM4,&tim_ic);
	
	tim_ic.TIM_Channel=TIM_Channel_2;
	tim_ic.TIM_ICFilter=0xF;//滤波
	TIM_ICInit(TIM4,&tim_ic);
	
	/*初始化编码器*/
	TIM_EncoderInterfaceConfig(TIM4,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);
	
	TIM_Cmd(TIM4,ENABLE);
}

int16_t Encoder_Get(uint8_t n)//强制转化为有符号类型
{
	if(n==1)
	{
		int16_t temp;
	  temp=TIM_GetCounter(TIM3);
	  TIM_SetCounter(TIM3,0);//读一次清一次
	  return temp;//取CNT值
	}
	else if(n==2)
	{
		int16_t temp;
	  temp=TIM_GetCounter(TIM4);
	  TIM_SetCounter(TIM4,0);//读一次清一次
	  return temp;//取CNT值
	}
	return 0;
}


