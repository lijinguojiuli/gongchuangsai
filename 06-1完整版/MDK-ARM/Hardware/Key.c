#include "Key.h"

uint8_t Key_Num;

/**
  * 函    数：获取哪个按键点击
  * 参    数：无
  * 返 回 值：返回按键值。无按键返回0
  */
uint8_t Key_GetNum(void)
{
    uint8_t Temp;
    if (Key_Num)
    {
        Temp = Key_Num;
        Key_Num = 0;
        return Temp;
    }
    return 0;
}

/**
  * 函    数：得到返回的按键值，while循环内使用
  * 参    数：无
  * 返 回 值：返回按键值
  */
uint8_t Key_GetState(void)
{
    if (HAL_GPIO_ReadPin(Key_GPIO_Port, Key_Pin) == GPIO_PIN_RESET)
    {
        return 1;
    }
    if (HAL_GPIO_ReadPin(Key1_GPIO_Port, Key1_Pin) == GPIO_PIN_RESET)
    {
        return 2;
    }
    if (HAL_GPIO_ReadPin(Key2_GPIO_Port, Key2_Pin) == GPIO_PIN_RESET)
    {
        return 3;
    }
    if (HAL_GPIO_ReadPin(Key3_GPIO_Port, Key3_Pin) == GPIO_PIN_RESET)
    {
        return 4;
    }
	if (HAL_GPIO_ReadPin(Key4_GPIO_Port, Key4_Pin) == GPIO_PIN_RESET)
    {
        return 5;
    }
    return 0;
}

/**
  * 函    数：非阻塞式按键，1ms定时器中断调用
  * 参    数：无
  * 返 回 值：无
  */
void Key_Tick(void)
{
    static uint8_t Count = 0;
    static uint8_t CurrState = 0;
    static uint8_t PrevState = 0;
    
    Count++;
    if (Count >= 20)
    {
        Count = 0;
        
        PrevState = CurrState;
        CurrState = Key_GetState();
        
        if (CurrState == 0 && PrevState != 0)
        {
            Key_Num = PrevState;
        }
    }
}
