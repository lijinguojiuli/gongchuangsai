#ifndef __ARM_H
#define __ARM_H

#include <stdint.h>
#include "zpc_zxc_Parameter.h"
#include "zpc_zxc_Typedef.h"
#include "StepMotor.h"
#include "Steer.h"

#define Arm_Arm				5			//升降台步进ID

typedef enum
{
	OUT=0,			//伸出来
	Back,			//回去
}Arm_YawStatus;//Yaw舵机状态枚举

typedef enum
{
	IDLE=0,			//空闲
	Catch,			//抓取
	Open,			//张开
}Arm_GripperStatus;//夹爪状态枚举

typedef enum
{
	Init=0,			//初始
	Ground,			//地面
	Plate,			//转盘
	Store_Up,		//物料盘上
	Store_Down,		//物料盘下
	MaDuo_Up,		//码垛上
	MaDuo_Down,		//码垛下
	Watch,			//观察
}Arm_ArmStatus;//升降台位置设置

void Arm_Init(void);													//爪臂初始化
void Arm_YawSet(Arm_YawStatus YawStatus, zpc_zxc_Color Color);			//Yaw轴设置
void Arm_GripperSet(Arm_GripperStatus GripperStatus);					//夹爪设置
void Arm_ArmSet(Arm_ArmStatus ArmStatus,uint16_t Speed);				//升降台位置设置
void Arm_ArmSetExt(Arm_ArmStatus ArmStatus,uint16_t Speed,uint8_t Acc);	//升降台位置设置(扩展)

#endif
