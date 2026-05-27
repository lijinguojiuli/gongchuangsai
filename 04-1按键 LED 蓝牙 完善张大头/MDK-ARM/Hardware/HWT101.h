#ifndef __HWT101_H
#define __HWT101_H

#include <stdint.h>

extern uint8_t HWT101_wRxFlag, HWT101_AngleRxFlag;	//角速度,角度接收完成标志位
extern float HWT101_Yaw_W;							//Yaw轴角速度(°/s)
extern float HWT101_Yaw;							//Yaw轴角度(°)
extern float HWT101_CheckYaw;						//Yaw轴角度校验值

void HWT101_Init(void);					//HWT101初始化（必须在 MX_UART4_Init 之后调用）
void HWT101_AngleCheck(void);			//HWT101角度校验
void HWT101_RxCallback(uint16_t size);	//HWT101回调函数（由 UART4 空闲中断调用）
float HWT101_GetUpdateRate(void);		//获取陀螺仪数据刷新率(Hz)(原代码无此函数)

#endif
