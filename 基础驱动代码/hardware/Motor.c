#include "stm32f10x.h"                  // Device header
#include "PWM.h"

void Motor_Init(void)
{
	PWM_Init();
}

void Motor_SetPWM(uint8_t n,int8_t PWM)//1表左，2表右
{
	if(n==1)
	{
	  if (PWM >= 0)
	  {
	  	PWM_SetCompare4(PWM);
			PWM_SetCompare3(0);
	  }
	  else
	  {
		  PWM_SetCompare3(-PWM);
			PWM_SetCompare4(0);
	  }
	}
	else if(n==2)
	{
		if (PWM >= 0)
	  {
	  	PWM_SetCompare1(PWM);
			PWM_SetCompare2(0);
	  }
	  else
	  {
		  PWM_SetCompare2(-PWM);
			PWM_SetCompare1(0);
	  }
	}
	
}
