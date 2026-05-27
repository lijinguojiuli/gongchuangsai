#ifndef __BLUE_SERIAL_H
#define __BLUE_SERIAL_H

#include "usart.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "zpc_zxc_Headfile.h"

extern char BlueSerial_RxPacket[];
extern uint8_t BlueSerial_RxFlag;

void BlueSerial_Init(void);
void BlueSerial_SendByte(uint8_t Byte);
void BlueSerial_SendArray(uint8_t *Array, uint16_t Length);
void BlueSerial_SendString(char *String);
void BlueSerial_SendNumber(uint32_t Number, uint8_t Length);
void BlueSerial_Printf(char *format, ...);

uint8_t BlueSerial_Key_GetNum(void);

void BlueSerialCommand(void);

//extern uint8_t Key_Num;

#endif
