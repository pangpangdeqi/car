#include "stm32f10x.h"                  // Device header

void soft_SPI_w_SS(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_4,(BitAction)BitValue);
}

void soft_SPI_w_SCK(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_5,(BitAction)BitValue);
}

void soft_SPI_w_MOSI(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_7,(BitAction)BitValue);
}

uint8_t soft_SPI_r_MISO(void)
{
	return GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6);
}
//不用延时，SPI速度非常快
void soft_SPI_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef gpio_tb = {0};
	gpio_tb.GPIO_Pin   = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_7;
	gpio_tb.GPIO_Mode  = GPIO_Mode_Out_OD;
	gpio_tb.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio_tb);
	
	gpio_tb.GPIO_Pin   = GPIO_Pin_6;
	gpio_tb.GPIO_Mode  = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &gpio_tb);
	
	soft_SPI_w_SS(1);//高电平->不选中从机
	soft_SPI_w_SCK(0);//默认低电平
}

void soft_SPI_start(void)
{
	soft_SPI_w_SS(0);
}

void soft_SPI_stop(void)
{
	soft_SPI_w_SS(1);
}

uint8_t soft_SPI_rw_byte(uint8_t bytesend)
{
	uint8_t i,bytereceive=0x00;
	
	//下降沿是触发移出的条件
	//模式0下SS已经有一次下降沿，直接写MOSI了现在
	
	for(i=0;i<8;i++)
	{
		soft_SPI_w_MOSI(bytesend&(0x80>>i));//具有非0即1的特征，否则要右移
	  soft_SPI_w_SCK(1);
	
	  //上升沿时，主机要读数据
	  if(soft_SPI_r_MISO()==1){bytereceive|=(0x80>>i);}
	  soft_SPI_w_SCK(0);
		
	}
	
	return bytereceive;
}
