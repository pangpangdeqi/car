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
extern volatile uint32_t sys_ms,MPU_tick,Encoder_tick,OLED_tick,BT_tick,Encoder_tick;


int16_t Ax,Ay,Az,Gx,Gy,Gz;
uint8_t ID;
uint32_t last_mpu_tick,dt_mpu;

uint8_t KeyNum,RunFlag;

float angleACC,angleGyro,angle;

int16_t L_PWM,R_PWM;
float L_speed,R_speed;
float ave_speed,dif_speed;
int16_t ave_PWM,dif_PWM;

pid_t anglepid={
	.kp=0,
	.ki=0,
	.kd=0,
	
	.outmax=100,
	.outmin=-100,
	
};

pid_t speedpid={
	.kp=0,
	.ki=0,
	.kd=0,
	
	.outmax=20,
	.outmin=-20,//角度20°就算倾斜很厉害了
	
};

pid_t turnpid={
	.kp=0,
	.ki=0,
	.kd=0,
	
	.outmax=50,
	.outmin=-50,
	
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
				pid_Init(&speedpid);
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
			OLED_Printf(50,0,OLED_6X8,"speed");
		  OLED_Printf(50,8,OLED_6X8,"%05.2f",speedpid.kp);
		  OLED_Printf(50,16,OLED_6X8,"%05.2f",speedpid.ki);
		  OLED_Printf(50,24,OLED_6X8,"%05.2f",speedpid.kd);
		  OLED_Printf(50,32,OLED_6X8,"%+05.2f",speedpid.target);
		  OLED_Printf(50,40,OLED_6X8,"%+05.2f",ave_speed);//angle.actual只有Runflag==1才刷新，而angle每次进入程序都会刷新
			OLED_Printf(50,64,OLED_6X8,"%+05.2f",speedpid.out);
		  OLED_Printf(88,0,OLED_6X8,"turn");
		  OLED_Printf(88,8,OLED_6X8,"%05.2f",turnpid.kp);
		  OLED_Printf(88,16,OLED_6X8,"%05.2f",turnpid.ki);
		  OLED_Printf(88,24,OLED_6X8,"%05.2f",turnpid.kd);
		  OLED_Printf(88,32,OLED_6X8,"%+05.2f",turnpid.target);
		  OLED_Printf(88,40,OLED_6X8,"%+05.2f",dif_speed);//angle.actual只有Runflag==1才刷新，而angle每次进入程序都会刷新
			OLED_Printf(88,64,OLED_6X8,"%+05.2f",turnpid.out);
			
		  OLED_Update();
			OLED_tick-=100;
		}
		
		if(BT_tick>=15)
		{
		 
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
						 else if(strcmp(Name,"speedKp")==0)
		          {
			           speedpid.kp=atof(Value);
		          }
		         else if(strcmp(Name,"speedKi")==0)
		          {
			           speedpid.ki=atof(Value);
		          }
		         else if(strcmp(Name,"speedKd")==0)
		          {
			           speedpid.kd=atof(Value);
		          }
						 else if(strcmp(Name,"turnKp")==0)
		          {
			           turnpid.kp=atof(Value);
		          }
		         else if(strcmp(Name,"turnKi")==0)
		          {
			           turnpid.ki=atof(Value);
		          }
		         else if(strcmp(Name,"turnKd")==0)
		          {
			           turnpid.kd=atof(Value);
		          }
	         }
	         else if (strcmp(Tag, "joystick") == 0)
	         {
             int8_t LH=atoi(strtok(NULL,","));
						 int8_t LV=atoi(strtok(NULL,","));
						 int8_t RH=atoi(strtok(NULL,","));
						 int8_t RV=atoi(strtok(NULL,","));
						 
						 speedpid.target=LV/25.0;//LV范围是-100~100，速度要缩放一下，不然太快了
						 turnpid.target=RH/25.0;
	         }
	
	         BT_RxFlag = 0;
         }
			 BT_Printf("[plot,%f,%f]",turnpid.target,dif_speed);
		}
		if(Encoder_tick>=50)//>10ms,但读取间隔不宜太大，会造成编码器测数据不准确
		{
			Encoder_tick-=50;
			
			L_speed=Encoder_Get(1)/44.0/0.05/35;
			R_speed=Encoder_Get(2)/44.0/0.05/35;
			
			ave_speed=(L_speed+R_speed)/2.0;
			dif_speed=L_speed-R_speed;
			
			if(RunFlag)
			{
				speedpid.actual=ave_speed;
				pid_update(&speedpid);
				anglepid.target=speedpid.out;
			
			  turnpid.actual=dif_speed;
				pid_update(&turnpid);
			  dif_PWM=turnpid.out;
				
			}
			
		}
//		Delay_s(1);
	}
}
