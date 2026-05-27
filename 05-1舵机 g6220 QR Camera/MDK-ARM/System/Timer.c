#include "Timer.h"

/**
  * 函    数：所有时钟初始化
  * 参    数：无
  * 返 回 值：无
  */
void Timer_Init(void)
{
	HAL_TIM_Base_Init(&htim6);
	HAL_TIM_Base_Start_IT(&htim6);
	
	HAL_TIM_Base_Init(&htim7);
	HAL_TIM_Base_Start_IT(&htim7);
	
	DWT_Init();
}

/*
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == &htim1)
    {
		
    }
}
*/
