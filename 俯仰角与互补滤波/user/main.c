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
#include "math.h"
extern volatile uint32_t sys_ms,MPU_tick,Encoder_tick,OLED_tick,BT_tick;


/*MPU6050测试*/
int16_t Ax,Ay,Az,Gx,Gy,Gz;
uint8_t ID;
uint32_t last_mpu_tick,dt_mpu;

float angleACC,angleGyro,angle;

int main(void)
{
	SysTick_1ms_Init();//
	OLED_Init();
	MPU6050_Init();
	BT_Init();
	
	last_mpu_tick=sys_ms;
	
	while(1)
	{
	  if(MPU_tick>=10)
		{
			dt_mpu=sys_ms-last_mpu_tick;
			last_mpu_tick=sys_ms;
			
		  MPU6050_get_data(&Ax,&Ay,&Az,&Gx,&Gy,&Gz);
			MPU_tick=0;
			
			Gy-=16;
			
			angleACC=-atan2(Ax,Az)/3.14159*180;
		
		  angleGyro=angle+Gy/32768.0*2000*dt_mpu*0.001;//°/s*s
			
			float Alpha=0.001;
			angle=Alpha*angleACC+(1-Alpha)*angleGyro;
		}
		
		
		if(OLED_tick>=100)
		{
		  OLED_Printf(0,0,OLED_8X16,"%+06d",Ax);
		  OLED_Printf(0,16,OLED_8X16,"%+06d",Ay);
		  OLED_Printf(0,32,OLED_8X16,"%+06d",Az);
		  OLED_Printf(64,0,OLED_8X16,"%+06d",Gx);
		  OLED_Printf(64,16,OLED_8X16,"%+06d",Gy);
		  OLED_Printf(64,32,OLED_8X16,"%+06d",Gz);
		
		  OLED_Update();
			OLED_tick=0;
		}
		
		if(BT_tick>=15)
		{
		  BT_Printf("[plot,%f,%f,%f]",angleACC,angleGyro,angle);
			BT_tick=0;
		}
//		Delay_s(1);
	}
}
