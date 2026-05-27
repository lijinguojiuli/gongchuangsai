#include <math.h>
#include "Arm.h"
#include "G6220.h"
#include "Data.h"

/*
 *函数简介:爪臂初始化
 *参数说明:无
 *返回类型:无
 */
void Arm_Init(void)
{
	G6220_Init();
	Steer_Init();
}

float Arm_Yaw_NowDuty,Arm_Yaw_TargetDuty;	//Yaw轴舵机当前占空比以及目标占空比用以正弦加减速
uint8_t Arm_ChangeFlag=0;					//Yaw轴舵机占空比变化标志位 0-未变化 1-目标占空比发生变化

/*
 *函数简介:Yaw轴设置
 *参数说明:YawStatus		Yaw无刷电机状态 OUT-伸出来 Back-回去
 *参数说明:Color			不同颜色不同位置 Red-到达红色位置
 *返回类型:无
 */
void Arm_YawSet(Arm_YawStatus YawStatus, zpc_zxc_Color Color)
{	
	switch(YawStatus)
	{
		case OUT:
		{
			StepMotor_SetPositionExt(6, 100, 10, 0);
			G6220_Position(0, 0);
			break;	//伸出来
		}			
		
		case Back:	
		{
			StepMotor_SetPositionExt(6, 100, 10, 0);
			switch(Color)
			{
				case Red:		G6220_Position(0, 0);	break;
				case Green:		G6220_Position(0, 0);	break;
				case Blue:		G6220_Position(0, 0);	break;
				case None:								break;
			}
			break;	//回去
		}
	}
	Arm_ChangeFlag=1;
}

/*
 *函数简介:夹爪设置
 *参数说明:GripperStatus		夹爪状态 IDLE-空闲 Catch-抓取 Open-张开
 *返回类型:无
 *备注:无
 */
void Arm_GripperSet(Arm_GripperStatus GripperStatus)
{
	switch(GripperStatus)
	{
		case IDLE:	Steer_songkai();	break;	//空闲
		case Catch:	Steer_zhuazhu();	break;	//抓取
		case Open:	Steer_songkai();	break;	//张开
	}
}

/*
 *函数简介:升降台位置设置
 *参数说明:Arm_ArmStatus		升降台位置设置
 *参数说明:Speed				速度 单位RPM
 *返回类型:无
 *备注:无
 */
void Arm_ArmSet(Arm_ArmStatus ArmStatus,uint16_t Speed)
{
	Arm_ArmSetExt(ArmStatus,Speed,0);
}

/*
 *函数简介:升降台位置设置(扩展)
 *参数说明:Arm_ArmStatus		升降台位置设置
 *参数说明:Speed				速度 单位RPM
 *参数说明:Acc					加速度
 *返回类型:无
 *备注:无
 */
void Arm_ArmSetExt(Arm_ArmStatus ArmStatus,uint16_t Speed,uint8_t Acc)
{
	switch(ArmStatus)
	{
		case Init:			StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,0);break;						//初始
		case Ground:		StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,177000);break;					//地面
		//case Plate:			StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,79000);break;				//转盘(80mm)
		case Plate:			StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,-1225*PlateHigh+177000);break;	//转盘
		case Store_Up:		StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,30000);break;					//物料盘上
		case Store_Down:	StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,75000);break;					//物料盘下
		case MaDuo_Up:		StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,85000);break;					//码垛上
		
		#ifndef WuLiao1
			case MaDuo_Down:	StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,93000);break;	//码垛下
		#else
			case MaDuo_Down:	StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,96000);break;	//码垛下
		#endif
		
		case Watch:			StepMotor_SetPositionExt(Arm_Arm,Speed,Acc,100000);break;	//观察
	}
}
