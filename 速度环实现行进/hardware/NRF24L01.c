#include "stm32f10x.h"                  // Device header
#include "NRF24L01_Reg.h"

uint8_t RX_addr[5]={0x11,0x22,0x33,0x44,0x55};
uint8_t TX_addr[5]={0x11,0x22,0x33,0x44,0x55};

#define NRF24L01_RX_width   4
#define NRF24L01_TX_width   4

uint8_t send_data[NRF24L01_TX_width];
uint8_t rece_data[NRF24L01_RX_width];

void NRF24L01_w_CE(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)BitValue);
}

void NRF24L01_w_CSN(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_1,(BitAction)BitValue);
}

void NRF24L01_w_SCK(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_2,(BitAction)BitValue);
}

void NRF24L01_w_MOSI(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOA,GPIO_Pin_3,(BitAction)BitValue);
}

uint8_t NRF24L01_r_MISO(void)
{
	return GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_4);
}

void NRF24L01_GPIO_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef gpio_tb = {0};
	gpio_tb.GPIO_Pin   = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3;
	gpio_tb.GPIO_Mode  = GPIO_Mode_Out_PP;
	gpio_tb.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &gpio_tb);
	
	gpio_tb.GPIO_Pin   = GPIO_Pin_4;
	gpio_tb.GPIO_Mode  = GPIO_Mode_IPU;
	GPIO_Init(GPIOA, &gpio_tb);
	
	NRF24L01_w_CE(0);//默认低电平，退出收发模式
	
	NRF24L01_w_CSN(1);
	
	NRF24L01_w_SCK(0);
	
	NRF24L01_w_MOSI(0);//随便
	
}
//通信协议
uint8_t NRF24L01_SPI_swapbyte(uint8_t byte)//输入发送一个字节
{
	for(uint8_t i=0;i<8;i++)
	{
	  //SPI移出数据，到MOSI
	
    //与此同时，从机也会把数据移到MISO
	  if(byte&0x80)
	  {
		  NRF24L01_w_MOSI(1);
	  }
	  else
	  {
		  NRF24L01_w_MOSI(0);
	  }
	  byte<<=1;//不懂看spi代码部分的第一点
	  //SCK置高电平
	  NRF24L01_w_SCK(1);
	
	  //SPI移入数据，从MISO
	  if(NRF24L01_r_MISO())
	  {
		  byte|=0x01;//最低位置1
	  }
	  else
	  {
	   	byte&=~0x01;//?最低位清0,'~'为取反标识
		  //但左移之后最低一般补0，所以这段可以不用管
	  }
	
	  //SCK置低电平
	  NRF24L01_w_SCK(0);
	}
	return byte;
}

//指令实现

void NRF24L01_w_reg(uint8_t Reg_addr,uint8_t data)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_W_REGISTER|Reg_addr);//0x20->001XXXXX
	NRF24L01_SPI_swapbyte(data);
	NRF24L01_w_CSN(1);
}

uint8_t NRF24L01_r_reg(uint8_t Reg_addr)
{
	uint8_t data;
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_R_REGISTER|Reg_addr);
	data=NRF24L01_SPI_swapbyte(0xFF);
	NRF24L01_w_CSN(1);
	
	return data;
}

//读写多字节

void NRF24L01_w_regs(uint8_t Reg_addr,uint8_t *data,uint8_t count)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_W_REGISTER|Reg_addr);//0x20->001XXXXX
	for(uint8_t i=0;i<count;i++)
	{
	  NRF24L01_SPI_swapbyte(data[i]);
	}
	NRF24L01_w_CSN(1);
}

void NRF24L01_r_regs(uint8_t Reg_addr,uint8_t *data,uint8_t count)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_R_REGISTER|Reg_addr);
	for(uint8_t i=0;i<count;i++)
	{
	  data[i]=NRF24L01_SPI_swapbyte(0xFF);
	}
		NRF24L01_w_CSN(1);
}


//读写FIFO

void NRF24L01_w_Playload(uint8_t *data,uint8_t count)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_W_TX_PAYLOAD);//0x20->001XXXXX
	for(uint8_t i=0;i<count;i++)
	{
	  NRF24L01_SPI_swapbyte(data[i]);
	}
	NRF24L01_w_CSN(1);
}

void NRF24L01_r_Playload(uint8_t *data,uint8_t count)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_R_RX_PAYLOAD);
	for(uint8_t i=0;i<count;i++)
	{
	  data[i]=NRF24L01_SPI_swapbyte(0xFF);
	}
		NRF24L01_w_CSN(1);
}

//清空发送/接收FIFO

void NRF24L01_Flush_Tx(void)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_FLUSH_TX);
	NRF24L01_w_CSN(1);
}


void NRF24L01_Flush_Rx(void)
{
	NRF24L01_w_CSN(0);
	NRF24L01_SPI_swapbyte(NRF24L01_FLUSH_RX);
	NRF24L01_w_CSN(1);
}

//快速读取寄存器
uint8_t NRF24L01_r_status(void)
{
	uint8_t status;
	NRF24L01_w_CSN(0);
	status=NRF24L01_SPI_swapbyte(NRF24L01_NOP);
	NRF24L01_w_CSN(1);
	
	return status;
}

//功能函数

void NRF24L01_powerdown(void)
{
	uint8_t config;
	NRF24L01_w_CE(0);//退出收发模式
	config=NRF24L01_r_reg(NRF24L01_CONFIG);
	config&=~0x02;//只部分修改而不全改
	NRF24L01_w_reg(NRF24L01_CONFIG,config);
	
}

void NRF24L01_standby1(void)
{
	uint8_t config;
	NRF24L01_w_CE(0);//退出收发模式
	config=NRF24L01_r_reg(NRF24L01_CONFIG);
	config|= 0x02;//只部分修改而不全改
	NRF24L01_w_reg(NRF24L01_CONFIG,config);
	
}

void NRF24L01_RX(void)
{
	uint8_t config;
	NRF24L01_w_CE(0);
	config=NRF24L01_r_reg(NRF24L01_CONFIG);
	config|= 0x03;//只部分修改而不全改
	NRF24L01_w_reg(NRF24L01_CONFIG,config);
	NRF24L01_w_CE(1);
}

void NRF24L01_TX(void)
{
	uint8_t config;
	NRF24L01_w_CE(0);
	config=NRF24L01_r_reg(NRF24L01_CONFIG);
	config|= 0x02;//只部分修改而不全改
	config&=~0x01;//pwr_up=0
	NRF24L01_w_reg(NRF24L01_CONFIG,config);
	NRF24L01_w_CE(1);
}

//功能实现

void NRF24L01_Init(void)
{
	NRF24L01_GPIO_Init();
	//接下来，初始化模块寄存器参数，速率等
	NRF24L01_w_reg(NRF24L01_CONFIG,0x08);//00001000,没有特殊需求，按默认去配置
	NRF24L01_w_reg(NRF24L01_EN_AA,0x3F);//开启哪几个自动应答
	NRF24L01_w_reg(NRF24L01_EN_RXADDR,0x01);//只开启接收通道0
	NRF24L01_w_reg(NRF24L01_SETUP_AW,0x03);//地址宽度(common for all data pipes)
	NRF24L01_w_reg(NRF24L01_SETUP_RETR,0x03);//重传时间次数大，更稳定
	NRF24L01_w_reg(NRF24L01_RF_CH,0x02);//也可写56->2.456GHz
	NRF24L01_w_reg(NRF24L01_RF_SETUP,0x0E);
	
	NRF24L01_w_regs(NRF24L01_RX_ADDR_P0,RX_addr,0x05);//将5字节地址写成数组，通过写入多字节写入
	
	NRF24L01_w_reg(NRF24L01_RX_PW_P0,NRF24L01_RX_width);
	
	NRF24L01_RX();//初始化后，直接进入接收模式，才能收到数据，若不需要接收，直接开掉电
}

void NRF24L01_send(void)
{
	uint8_t status;
	//1.写入发送通道地址，发送数据，和接收通道0地址
	NRF24L01_w_regs(NRF24L01_TX_ADDR,TX_addr,5);
	NRF24L01_w_Playload(send_data,NRF24L01_TX_width);
	NRF24L01_w_regs(NRF24L01_RX_ADDR_P0,TX_addr,NRF24L01_RX_width);//接收ACK时，设置的地址要和发送端地址一致，才能接收到
	//2.芯片进入发送模式
	NRF24L01_TX();
	//3.读取状态寄存器，等待TX_DS事件
	
	while(1)
	{
		status=NRF24L01_r_status();
		
		if(status&0x20)//5位是否1
		{
			//发送成功
			break;
		}
		else if(status&0x10)//发送失败
		{
			break;
		}
		//超时退出计数，避免卡死
	}
	NRF24L01_w_reg(NRF24L01_STATUS,0x30);//清零标志位
	
	NRF24L01_Flush_Tx();//清空发送FIFO
	
	NRF24L01_w_regs(NRF24L01_RX_ADDR_P0,RX_addr,NRF24L01_RX_width);//恢复地址
	
	NRF24L01_RX();
}

uint8_t NRF24L01_Receive(void)
{
	uint8_t status;
	status=NRF24L01_r_status();
	if(status&0x40)
	{
		NRF24L01_r_Playload(rece_data,NRF24L01_RX_width);
		
		NRF24L01_w_reg(NRF24L01_STATUS,0x40);//清零标志位
	
	  NRF24L01_Flush_Rx();//清空接收FIFO
		
		return 1;
	}
	return 0;
}//主函数反复调用，如果return 1，直接从rece_data取数据

