#include "Steer.h"

#define songkai 125
#define zhuazhu 70

/*
 *函数简介:舵机初始化
 */
void Steer_Init(void)
{
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	
	Steer_SetAngle(Steer1, songkai);
}

/*
 *函数简介:舵机设置占空比
 *参数说明:Steerx		舵机编号（当前仅使用 Steer1）
 *参数说明:Duty			占空比		2.5f~12.5f
 *返回类型:无
 *备注:占空比会默认折算到20ms(50Hz)时的占空比
 */
void Steer_SetDuty(Steer_TypeDef Steerx, float Duty)
{
	if (Duty > 12.5f) {Duty = 12.5f;}
	if (Duty < 2.5f) {Duty = 2.5f;}
    switch(Steerx)
    {
        case Steer1: __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)(Steer_DutyRange*(Duty/100.0f)*(Steer_Freq/50.0f))); break;
    }
}

/*
 *函数简介:舵机设置角度
 *参数说明:Steerx		舵机编号（当前仅使用 Steer1）
 *参数说明:angle		角度		0-180
 *返回类型:无
 */
void Steer_SetAngle(Steer_TypeDef Steerx, uint8_t angle)
{
    if (angle > 180) angle = 180;  
    float duty = 2.5f + angle / 18.0f;
    Steer_SetDuty(Steerx, duty);
}

/**
  * 函    数：舵机抓住物块
  * 参    数：无
  * 返 回 值：无
  */
void Steer_zhuazhu(void)
{
	Steer_SetAngle(Steer1, zhuazhu);
}

/**
  * 函    数：舵机松开物块
  * 参    数：无
  * 返 回 值：无
  */
void Steer_songkai(void)
{
	Steer_SetAngle(Steer1, songkai);
}
