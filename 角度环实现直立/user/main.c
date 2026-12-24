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
#include "pid.h"
#include "string.h"
#include "stdlib.h"
extern volatile uint32_t sys_ms,MPU_tick,Encoder_tick,OLED_tick,BT_tick;


/*MPU6050测试*/
int16_t Ax,Ay,Az,Gx,Gy,Gz;
uint8_t ID;
uint32_t last_mpu_tick,dt_mpu;

uint8_t KeyNum,RunFlag;

float angleACC,angleGyro,angle;

int16_t L_PWM,R_PWM;
int16_t ave_PWM,dif_PWM;

pid_t anglepid={
	.kp=0,
	.ki=0,
	.kd=0,
	
	.outmax=100,
	.outmin=-100,
	
};

int main(void)
{
	SysTick_1ms_Init();//
	OLED_Init();
	MPU6050_Init();
	BT_Init();
	LED_Init();
	Key_Init();
	Motor_Init();
	encoder_Init();
	
	last_mpu_tick=sys_ms;
	
	while(1)
	{
		if(RunFlag)
		{
			LED_ON();
		}
		else
		{
			LED_OFF();
		}
		KeyNum=Key_GetNum();
		if(KeyNum==1)
		{
			if(RunFlag==0)
			{
				pid_Init(&anglepid);
				RunFlag=1;
			}
			else
			{
				RunFlag=0;
			}
		
	 }
	  if(MPU_tick>=10)
		{
			dt_mpu=sys_ms-last_mpu_tick;
			last_mpu_tick=sys_ms;
			
		  MPU6050_get_data(&Ax,&Ay,&Az,&Gx,&Gy,&Gz);
			MPU_tick-=10;
			
			Gy-=16;
			
			angleACC=-atan2(Ax,Az)/3.14159*180;
		
		  angleGyro=angle+Gy/32768.0*2000*dt_mpu*0.01;//°/s*s
			
			float Alpha=0.01;
			angle=Alpha*angleACC+(1-Alpha)*angleGyro;
			
			if(angle>50||angle<-50)
			{
				RunFlag=0;
			}
			if(RunFlag)
			{
				anglepid.actual=angle;
				pid_update(&anglepid);
				anglepid.out=ave_PWM;//pid输出作用于平均pwm
				
				L_PWM=ave_PWM+dif_PWM/2;
				R_PWM=ave_PWM-dif_PWM/2;
				
				if(L_PWM>100)
				{
					L_PWM=100;
				}
				else if(L_PWM<-100)
				{
					L_PWM=-100;
				}
				
				if(R_PWM>100)
				{
					R_PWM=100;
				}
				else if(R_PWM<-100)
				{
					R_PWM=-100;
				}
				
				Motor_SetPWM(1,L_PWM);
				Motor_SetPWM(2,R_PWM);
			}
			else
			{
				Motor_SetPWM(1,0);
				Motor_SetPWM(2,0);
			}
		}
		
		
		if(OLED_tick>=100)
		{
			OLED_Clear();//防止留尾巴的现象
			
		  OLED_Printf(0,0,OLED_6X8,"angle");
		  OLED_Printf(0,8,OLED_6X8,"p:%05.2f",anglepid.kp);
		  OLED_Printf(0,16,OLED_6X8,"i:%05.2f",anglepid.ki);
		  OLED_Printf(0,24,OLED_6X8,"d:%05.2f",anglepid.kd);
		  OLED_Printf(0,32,OLED_6X8,"t:%+05.2f",anglepid.target);
		  OLED_Printf(0,40,OLED_6X8,"a:%+05.2f",angle);//angle.actual只有Runflag==1才刷新，而angle每次进入程序都会刷新
			OLED_Printf(0,64,OLED_6X8,"o:%+05.2f",anglepid.out);
		
		  OLED_Update();
			OLED_tick-=100;
		}
		
		if(BT_tick>=15)
		{
		  BT_Printf("[plot,%f,%f]",anglepid.target,angle);
			BT_tick-=15;
			
			if (BT_RxFlag == 1)
      {

	     //strtok strcmp atoi/atof
	
	     char *Tag = strtok(BT_RxPacket, ",");
	     if (strcmp(Tag, "key") == 0)
	     {
		     char *Name = strtok(NULL, ",");
		     char *Action = strtok(NULL, ",");
	     }	
	     else if (strcmp(Tag, "slider") == 0)
	     {
		     char *Name = strtok(NULL, ",");
		     char *Value = strtok(NULL, ",");
		
		     if(strcmp(Name,"angleKp")==0)
	     	 {
			     anglepid.kp=atof(Value);
		     }
		     else if(strcmp(Name,"angleKi")==0)
		     {
			     anglepid.ki=atof(Value);
		     }
		     else if(strcmp(Name,"angleKd")==0)
		     {
			     anglepid.kd=atof(Value);
		     }
	      }
	     else if (strcmp(Tag, "joystick") == 0)
	     {
         int8_t LH=atoi(strtok(NULL,","));
		     int8_t LV=atoi(strtok(NULL,","));
	       int8_t RH=atoi(strtok(NULL,","));
		     int8_t RV=atoi(strtok(NULL,","));
						 
		     anglepid.target=LV/10;//LV范围是-100~100，角度要缩放一下
		     dif_PWM=RH/2;
       }
      }
	
	    BT_RxFlag = 0;
     }
		}

}

