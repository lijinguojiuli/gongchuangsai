#ifndef __OLED_242_H
#define __OLED_242_H

#include "main.h"      
#include <stdint.h>
#include <stdlib.h>

// --------------------- 引脚操作宏 ---------------------
#define OLED242_SCK_Clr()  HAL_GPIO_WritePin(OLED242_SCK_GPIO_Port, OLED242_SCK_Pin, GPIO_PIN_RESET)
#define OLED242_SCK_Set()  HAL_GPIO_WritePin(OLED242_SCK_GPIO_Port, OLED242_SCK_Pin, GPIO_PIN_SET)

#define OLED242_SDA_Clr()  HAL_GPIO_WritePin(OLED242_SDA_GPIO_Port, OLED242_SDA_Pin, GPIO_PIN_RESET)
#define OLED242_SDA_Set()  HAL_GPIO_WritePin(OLED242_SDA_GPIO_Port, OLED242_SDA_Pin, GPIO_PIN_SET)

#define OLED242_CS_Clr()   HAL_GPIO_WritePin(OLED242_CS_GPIO_Port, OLED242_CS_Pin, GPIO_PIN_RESET)
#define OLED242_CS_Set()   HAL_GPIO_WritePin(OLED242_CS_GPIO_Port, OLED242_CS_Pin, GPIO_PIN_SET)

#define OLED242_DC_Clr()   HAL_GPIO_WritePin(OLED242_DC_GPIO_Port, OLED242_DC_Pin, GPIO_PIN_RESET)
#define OLED242_DC_Set()   HAL_GPIO_WritePin(OLED242_DC_GPIO_Port, OLED242_DC_Pin, GPIO_PIN_SET)

#define OLED242_RST_Clr()  HAL_GPIO_WritePin(OLED242_RST_GPIO_Port, OLED242_RST_Pin, GPIO_PIN_RESET)
#define OLED242_RST_Set()  HAL_GPIO_WritePin(OLED242_RST_GPIO_Port, OLED242_RST_Pin, GPIO_PIN_SET)

#define OLED242_CMD  0
#define OLED242_DATA 1

// --------------------- 函数声明 ---------------------
void OLED242_WR_Byte(uint8_t dat, uint8_t cmd);
void OLED242_Init(void);
void OLED242_Clear(void);
void OLED242_Update(void);
void OLED242_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size1, uint8_t mode);
void OLED242_ShowString(uint8_t x, uint8_t y, uint8_t *chr, uint8_t size1, uint8_t mode);
void OLED242_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size1, uint8_t mode);
void OLED242_ShowPicture(uint8_t x, uint8_t y, uint8_t sizex, uint8_t sizey, uint8_t BMP[], uint8_t mode);
void OLED_ShowSmallTestNum(char *String);   
void OLED_ShowTestNum(char *String);

#endif
