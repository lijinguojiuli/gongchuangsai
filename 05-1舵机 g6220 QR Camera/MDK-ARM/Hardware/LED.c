#include "LED.h"

/**
  * 函    数：LED初始化
  * 参    数：无
  * 返 回 值：无
  */
void LED_Init(void)
{
	LED_OFF();
	
	LEDN_Init();
}

/**
  * 函    数：板载LED开启
  * 参    数：无
  * 返 回 值：无
  */
void LED_ON(void)
{
	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
}

/**
  * 函    数：板载LED关闭
  * 参    数：无
  * 返 回 值：无
  */
void LED_OFF(void)
{
	HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
}

/**
  * 函    数：板载LED状态翻转
  * 参    数：无
  * 返 回 值：无
  */
void LED_Turn(void)
{
	if (HAL_GPIO_ReadPin(LED_GPIO_Port, LED_Pin) == 0)
	{
		HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);
	}
}

/**
  * 函    数：外部LED初始化
  * 参    数：无
  * 返 回 值：无
  */
static void LEDN_Init(void)
{
    LEDN_OFF(1);
    LEDN_OFF(2);
    LEDN_OFF(3);
}

/**
  * 函    数：外部LED开启
  * 参    数：外部LED序号，范围：1~3
  * 返 回 值：无
  */
void LEDN_ON(uint8_t N)
{
    switch (N) {
        case 1: HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_SET); break;
        case 2: HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_SET); break;
        case 3: HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_SET); break;
        default: break;
    }
}

/**
  * 函    数：外部LED关闭
  * 参    数：外部LED序号，范围：1~3
  * 返 回 值：无
  */
void LEDN_OFF(uint8_t N)
{
    switch (N) {
        case 1: HAL_GPIO_WritePin(LED1_GPIO_Port, LED1_Pin, GPIO_PIN_RESET); break;
        case 2: HAL_GPIO_WritePin(LED2_GPIO_Port, LED2_Pin, GPIO_PIN_RESET); break;
        case 3: HAL_GPIO_WritePin(LED3_GPIO_Port, LED3_Pin, GPIO_PIN_RESET); break;
        default: break;
    }
}

/**
  * 函    数：外部LED状态翻转
  * 参    数：外部LED序号，范围：1~3
  * 返 回 值：无
  */
void LEDN_Turn(uint8_t N)
{
    switch (N) {
        case 1: HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin); break;
        case 2: HAL_GPIO_TogglePin(LED2_GPIO_Port, LED2_Pin); break;
        case 3: HAL_GPIO_TogglePin(LED3_GPIO_Port, LED3_Pin); break;
        default: break;
    }
}
