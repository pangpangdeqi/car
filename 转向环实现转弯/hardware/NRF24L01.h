#ifndef __NRF24L01_H
#define __NRF24L01_H

void NRF24L01_w_CE(uint8_t BitValue);
void NRF24L01_w_CSN(uint8_t BitValue);

void NRF24L01_w_SCK(uint8_t BitValue);

void NRF24L01_w_MOSI(uint8_t BitValue);

uint8_t NRF24L01_r_MISO(void);

void NRF24L01_GPIO_Init(void);
//通信协议
uint8_t NRF24L01_SPI_swapbyte(uint8_t byte);

void NRF24L01_w_reg(uint8_t Reg_addr,uint8_t data);
uint8_t NRF24L01_r_reg(uint8_t Reg_addr);
//读写多字节

void NRF24L01_w_regs(uint8_t Reg_addr,uint8_t *data,uint8_t count);

void NRF24L01_r_regs(uint8_t Reg_addr,uint8_t *data,uint8_t count);


//读写FIFO

void NRF24L01_w_Playload(uint8_t *data,uint8_t count);

void NRF24L01_r_Playload(uint8_t *data,uint8_t count);

//清空发送/接收FIFO

void NRF24L01_Flush_Tx(void);


void NRF24L01_Flush_Rx(void);
//快速读取寄存器
uint8_t NRF24L01_r_status(void);
//功能函数

void NRF24L01_powerdown(void);

void NRF24L01_standby1(void);

void NRF24L01_RX(void);

void NRF24L01_TX(void);

//功能实现

void NRF24L01_Init(void);
void NRF24L01_send(void);
uint8_t NRF24L01_Receive(void);

#endif
