#ifndef __SOFT_SPI_H
#define __SOFT_SPI_H

void soft_SPI_w_SS(uint8_t BitValue);
void soft_SPI_w_SCK(uint8_t BitValue);

void soft_SPI_w_MOSI(uint8_t BitValue);

uint8_t soft_SPI_r_MISO(void);
void soft_SPI_Init(void);
void soft_SPI_start(void);

void soft_SPI_stop(void);
uint8_t soft_SPI_rw_byte(uint8_t bytesend);
#endif
