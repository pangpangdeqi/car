#ifndef __SOFT_I2C_H
#define __SOFT_I2C_H

void I2C_scl_w(uint8_t BitValue);
void I2C_sda_w(uint8_t BitValue);

uint8_t I2C_sda_r(void);

void soft_I2C_Init(void);

void soft_I2C_start(void);

void soft_I2C_stop(void);

void soft_I2C_sendbyte(uint8_t);

uint8_t soft_I2C_receivebyte(void);

void soft_I2C_sendACK(uint8_t ACKbit);

uint8_t soft_I2C_receiveACK(void);

#endif
