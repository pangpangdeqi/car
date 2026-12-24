#ifndef __BT_H
#define __BT_H

#include <stdio.h>

extern char BT_RxPacket[];
extern uint8_t BT_RxFlag;

void BT_Init(void);
void BT_SendByte(uint8_t Byte);
void BT_SendArray(uint8_t *Array, uint16_t Length);
void BT_SendString(char *String);
void BT_SendNumber(uint32_t Number, uint8_t Length);
void BT_Printf(char *format, ...);

#endif
