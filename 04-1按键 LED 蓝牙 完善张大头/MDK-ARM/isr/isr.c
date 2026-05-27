#include "isr.h"

////	0		0
//void UART4_IRQHandler(void)
//{
//	if(USART_GetITStatus(UART4,USART_IT_RXNE)==SET)//查询空闲中断标志位
//	{
//		USART_ClearITPendingBit(UART4,USART_IT_RXNE);//清除接收中断标志位
//		
//		QR_Callback();
//	}
//}

//115200	HWT101
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart == &huart4) 
	{
        HWT101_RxCallback(Size);
    }
}

//	2		0
//void UART5_IRQHandler(void)
//{
//	if(USART_GetITStatus(UART5,USART_IT_IDLE)==SET)//查询空闲中断标志位
//	{		
//		(void)UART5->SR;
//		(void)UART5->DR;//清除空闲中断标志位
//		
//		Camera_Callback();
//	}
//}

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
