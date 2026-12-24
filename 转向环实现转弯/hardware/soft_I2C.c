#include "stm32f10x.h"                  // Device header
#include "Delay.h"


//也可以
//#define scl_port          GPIOB
//#define scl_pin           GPIO_Pin_10
//#define sda_port          GPIOB
//#define sda_pin           GPIO_Pin_11//要多次使用端口，避免下次使用修改繁琐，故进行定义

//或者也可以：
//#define w_scl             GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)(x))
//#define w_sda             GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)(x))
void I2C_scl_w(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_10,(BitAction)BitValue);
	//Delay_us(10);
}

void I2C_sda_w(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOB,GPIO_Pin_11,(BitAction)BitValue);
	//Delay_us(10);
}

uint8_t I2C_sda_r(void)
{
	uint8_t BitValue;
	BitValue=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11);
	//Delay_us(10);
	return BitValue;
}

void soft_I2C_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef gpio_tb = {0};
	gpio_tb.GPIO_Pin   = GPIO_Pin_10|GPIO_Pin_11;
	gpio_tb.GPIO_Mode  = GPIO_Mode_Out_OD;
	gpio_tb.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &gpio_tb);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_10|GPIO_Pin_11);//总线空闲时高电平
}

void soft_I2C_start(void)
{
	I2C_sda_w(1);
	I2C_scl_w(1);
	I2C_sda_w(0);
	I2C_scl_w(0);//先释放两条线，再依次拉低sda，scl
}

void soft_I2C_stop(void)
{
	I2C_sda_w(0);
	I2C_scl_w(1);
	I2C_sda_w(1);
}
void soft_I2C_sendbyte(uint8_t byte)
{
	for(uint8_t i=0;i<8;i++)
	{
		I2C_sda_w(byte&(0x80>>i));//写的非0即1，只要不是0就是1
	  I2C_scl_w(1);//从机读取数据中...
	  I2C_scl_w(0);
	}
}
uint8_t soft_I2C_receivebyte(void)
{
	uint8_t byte=0x00;
	for(uint8_t i=0;i<8;i++)
	{
	  I2C_sda_w(1);//主机释放sda供从机写
	  I2C_scl_w(1);
	  if(I2C_sda_r()==1){byte|=(0x80>>i);}
	  I2C_scl_w(0);
	}
	return byte;
}
void soft_I2C_sendACK(uint8_t ACKbit)
{
  I2C_sda_w(ACKbit);
	I2C_scl_w(1);
	I2C_scl_w(0);
}
uint8_t soft_I2C_receiveACK(void)
{
	uint8_t ACKbit;
	I2C_sda_w(1);
	I2C_scl_w(1);
	ACKbit=I2C_sda_r();
  I2C_scl_w(0);
	return ACKbit;
}
