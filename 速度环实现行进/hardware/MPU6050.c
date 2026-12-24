#include "stm32f10x.h"                  // Device header
#include "soft_I2C.h"
#include "MPU6050_Reg.h"

void MPU6050_w_register(uint8_t register_add,uint8_t data)
{
	soft_I2C_start();
	soft_I2C_sendbyte(0xD0);
	soft_I2C_receiveACK();//可以对应答进行处理
	soft_I2C_sendbyte(register_add);
	soft_I2C_receiveACK();
	soft_I2C_sendbyte(data);
	soft_I2C_receiveACK();//多个字节？循环然后搞一个数组
	soft_I2C_stop();
}
uint8_t MPU6050_r_register(uint8_t register_add)
{
	uint8_t data;
	soft_I2C_start();
	soft_I2C_sendbyte(0xD0);
	soft_I2C_receiveACK();
	soft_I2C_sendbyte(register_add);//I2C只能根据从机地址去读写，不能读具体寄存器，通过写寄存器地址可以让它读指定寄存器
	soft_I2C_receiveACK();
	//转入读的模式，必须重新转入读时序，必须重新起始
	soft_I2C_start();
	soft_I2C_sendbyte(0xD0|0x01);
	soft_I2C_receiveACK();
	data=soft_I2C_receivebyte();
	soft_I2C_sendACK(1);//最后一个才给应答，其他给非应答（NAK高电平）
	soft_I2C_stop();
	
	return data;
}

void MPU6050_Init(void)
{
   soft_I2C_Init();
	 
	 MPU6050_w_register(MPU6050_PWR_MGMT_1,0x01);
	 MPU6050_w_register(MPU6050_PWR_MGMT_2,0x00);
   MPU6050_w_register(MPU6050_SMPLRT_DIV,0x07);//刷新速率8kHz/（1+7）->数据手册
	 MPU6050_w_register(MPU6050_CONFIG,0x00);
	 MPU6050_w_register(MPU6050_ACCEL_CONFIG,0x18);
	 MPU6050_w_register(MPU6050_GYRO_CONFIG,0x18);
}

//void MPU6050_get_data(int16_t*AccX,int16_t*AccY,int16_t*AccZ,int16_t*GyroX,int16_t*GyroY,int16_t*GyroZ)
//	
//	//需要读取多个寄存器的值，需要返回一共6个值_1)定义6个全局变量_2)使用指针_3)结构体
//{
//	uint8_t data_h,data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_ACCEL_XOUT_H);
//	data_l=MPU6050_r_register(MPU6050_ACCEL_XOUT_L);
//  *AccX=(data_h<<8)|data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_ACCEL_YOUT_H);
//	data_l=MPU6050_r_register(MPU6050_ACCEL_YOUT_L);
//  *AccY=(data_h<<8)|data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_ACCEL_ZOUT_H);
//	data_l=MPU6050_r_register(MPU6050_ACCEL_ZOUT_L);
//  *AccZ=(data_h<<8)|data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_GYRO_XOUT_H);
//	data_l=MPU6050_r_register(MPU6050_GYRO_XOUT_L);
//  *GyroX=(data_h<<8)|data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_GYRO_YOUT_H);
//	data_l=MPU6050_r_register(MPU6050_GYRO_YOUT_L);
//  *GyroY=(data_h<<8)|data_l;
//	
//	data_h=MPU6050_r_register(MPU6050_GYRO_ZOUT_H);
//	data_l=MPU6050_r_register(MPU6050_GYRO_ZOUT_L);
//  *GyroZ=(data_h<<8)|data_l;
//}

uint8_t MPU6050_GetID(void)
{
	return MPU6050_r_register(MPU6050_WHO_AM_I);
}

void MPU6050_r_registers(uint8_t register_add,uint8_t*data_array,uint8_t count)
{
	uint8_t i;
	soft_I2C_start();
	soft_I2C_sendbyte(0xD0);
	soft_I2C_receiveACK();
	soft_I2C_sendbyte(register_add);//I2C只能根据从机地址去读写，不能读具体寄存器，通过写寄存器地址可以让它读指定寄存器
	soft_I2C_receiveACK();
	//转入读的模式，必须重新转入读时序，必须重新起始
	soft_I2C_start();
	soft_I2C_sendbyte(0xD0|0x01);
	soft_I2C_receiveACK();
	for(i=0;i<count;i++)
	{
	  data_array[i]=soft_I2C_receivebyte();
		if(i<count-1)
		{
	    soft_I2C_sendACK(0);//最后一个才给应答，其他给非应答（NAK高电平）
		}
		else
		{
			soft_I2C_sendACK(1);
		}
	}
	soft_I2C_stop();
	
}

void MPU6050_get_data(int16_t*AccX,int16_t*AccY,int16_t*AccZ,int16_t*GyroX,int16_t*GyroY,int16_t*GyroZ)
{
	uint8_t data[14];
	
	MPU6050_r_registers(MPU6050_ACCEL_XOUT_H,data,14);
	*AccX=(data[0]<<8)|data[1];
	*AccY=(data[2]<<8)|data[3];
	*AccZ=(data[4]<<8)|data[5];
	*GyroX=(data[8]<<8)|data[9];
	*GyroY=(data[10]<<8)|data[11];
	*GyroZ=(data[12]<<8)|data[13];
	
}//读取效率提高了
