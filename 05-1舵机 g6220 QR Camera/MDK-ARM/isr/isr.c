#include "isr.h"


//115200	Camera
//115200	HWT101
//115200	QR
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
	if (huart == &huart3) 
	{
        Camera_Callback(Size);
    }
	
    if (huart == &huart4) 
	{
        HWT101_RxCallback(Size);
    }
	
	if (huart == &huart5)
	{
		QR_Callback(Size);
	}
}




////	3		0
//void TIM7_IRQHandler(void)
//{
//	if(TIM_GetITStatus(TIM7,TIM_IT_Update)==SET)//检测TIM7更新
//	{
//		TIM_ClearITPendingBit(TIM7,TIM_IT_Update);//清除标志位
//		
//		Arm_Steer_Callback();
//	}
//}

//1ms			按键中断
//2ms七次		步进电机
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim == &htim6)	//1ms
    {
		Key_Tick();
    }
	
	if (htim == &htim7)	//285.714us
	{
		StepMotor_Callack();
	}
}

//1m			步进电机
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (hcan == &hcan1)
    {
        StepMotor_RxCallack();  
    }
}
