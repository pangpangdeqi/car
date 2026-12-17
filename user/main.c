#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "NRF24L01.h"
#include "Timer.h"
#include "LED.h"
#include "Encoder.h"
#include "Serial.h"
#include "Motor.h"
#include "Key.h"
#include "MPU6050.h"
#include "Serial.h"
#include "BT.h"
extern volatile uint32_t sys_ms,MPU_tick,Encoder_tick;

/*串口和蓝牙串口测试*/
int main(void)
{
	OLED_Init();
	Serial_Init();
	BT_Init();
	
	Serial_SendString("Hello");
	Serial_Printf("World");
	
	BT_SendString("Hello");
	while(1)
	{
		if(Serial_GetRxFlag()==1)
		{
			uint8_t Rxdata=Serial_GetRxData();
		}
		if(BT_RxFlag==1)
		{
			OLED_Printf(0,16,OLED_6X8,"%s",BT_RxPacket);
			
			BT_RxFlag=0;
		}
	}
}

/*电机和编码器测试*/
//int8_t PWM_L,PWM_R;
//uint8_t KeyNum;
//int16_t SpeedL,SpeedR;

//int main(void)
//{
//	OLED_Init();
//	SysTick_1ms_Init();
//	Motor_Init();
//	Key_Init();
//	encoder_Init();
//	
//	while(1)
//	{
//		KeyNum=Key_GetNum();
//		if(KeyNum==1)
//		{
//			PWM_L+=10;
//		}
//		if(KeyNum==2)
//		{
//			PWM_L-=10;
//		}
//		if(KeyNum==3)
//		{
//			PWM_R+=10;
//		}
//		if(KeyNum==4)
//		{
//			PWM_R-=10;
//		}
//		Motor_SetPWM(1,PWM_L);
//		Motor_SetPWM(2,PWM_R);
//		
//		if(Encoder_tick%50==0)
//		{
//			SpeedL=Encoder_Get(1);
//			SpeedR=Encoder_Get(2);
//			
//		}
//		
//		OLED_Printf(0,0,OLED_8X16,"PWML:%+04d",PWM_L);
//		OLED_Printf(0,16,OLED_8X16,"PWMR:%+04d",PWM_R);
//		OLED_Printf(0,0,OLED_8X16,"SpeedL:%+04d",SpeedL);
//		OLED_Printf(0,16,OLED_8X16,"SpeedR:%+04d",SpeedR);
//		OLED_Printf(0,32,OLED_8X16,"%16d",sys_ms);
//		OLED_Update();
//	}
//}


/*MPU6050测试*/
//int16_t Ax,Ay,Az,Gx,Gy,Gz;
//uint8_t ID;
//int main(void)
//{
//	SysTick_1ms_Init();//
//	OLED_Init();
//	MPU6050_Init();
//	
//	ID=MPU6050_GetID();
//	
//	while(1)
//	{
//		if(MPU_tick%2==0)
//		{
//		  MPU6050_get_data(&Ax,&Ay,&Az,&Gx,&Gy,&Gz);
//			MPU_tick=0;
//		}
//		
//		OLED_Printf(0,0,OLED_8X16,"%+06d",Ax);
//		OLED_Printf(0,16,OLED_8X16,"%+06d",Ay);
//		OLED_Printf(0,32,OLED_8X16,"%+06d",Az);
//		OLED_Printf(64,0,OLED_8X16,"%+06d",Gx);
//		OLED_Printf(64,16,OLED_8X16,"%+06d",Gy);
//		OLED_Printf(64,32,OLED_8X16,"%+06d",Gz);
//		
//		OLED_Update();
//		
////		Delay_s(1);
//	}
//}
