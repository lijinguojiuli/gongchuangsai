#include "BlueSerial.h"

char BlueSerial_RxPacket[100];
uint8_t BlueSerial_RxFlag;

static uint8_t RxState = 0;
static uint8_t pRxPacket = 0;

static uint8_t Key_Num = 0;

/**
  * 函    数：蓝牙初始化
  * 参    数：无
  * 返 回 值：无
  */
void BlueSerial_Init(void)
{
    HAL_UART_Receive_IT(&huart1, (uint8_t *)&BlueSerial_RxPacket[pRxPacket], 1);
}

void BlueSerial_SendByte(uint8_t Byte)
{
    HAL_UART_Transmit(&huart1, &Byte, 1, HAL_MAX_DELAY);
}

void BlueSerial_SendArray(uint8_t *Array, uint16_t Length)
{
    HAL_UART_Transmit(&huart1, Array, Length, HAL_MAX_DELAY);
}

void BlueSerial_SendString(char *String)
{
    HAL_UART_Transmit(&huart1, (uint8_t*)String, strlen(String), HAL_MAX_DELAY);
}

uint32_t BlueSerial_Pow(uint32_t X, uint32_t Y)
{
    uint32_t Result = 1;
    while (Y --)
    {
        Result *= X;
    }
    return Result;
}

void BlueSerial_SendNumber(uint32_t Number, uint8_t Length)
{
    uint8_t i;
    for (i = 0; i < Length; i ++)
    {
        BlueSerial_SendByte(Number / BlueSerial_Pow(10, Length - i - 1) % 10 + '0');
    }
}

/**
  * 函    数：自己封装的prinf函数
  * 参    数：format 格式化字符串
  * 参    数：... 可变的参数列表
  * 返 回 值：无
  */
void BlueSerial_Printf(char *format, ...)
{
    char String[100];
    va_list arg;
    va_start(arg, format);
    vsprintf(String, format, arg);
    va_end(arg);
    BlueSerial_SendString(String);
}

uint8_t BlueSerial_GetRxFlag(void)
{
    if (BlueSerial_RxFlag == 1)
    {
        BlueSerial_RxFlag = 0;
        return 1;
    }
    return 0;
}

char* BlueSerial_GetRxPacket(void)
{
    return BlueSerial_RxPacket;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
//	if (huart == &huart1)		//Serial
//    {
//        Serial_RxFlag = 1;  
//        
//        HAL_UART_Receive_IT(&huart1, &Serial_RxData, 1);
//    }
	
    if (huart == &huart1)		//BlueSerial
    {
        uint8_t RxData = BlueSerial_RxPacket[pRxPacket];
        
        if (RxState == 0)
        {
            if (RxData == '[' && BlueSerial_RxFlag == 0)
            {
                RxState = 1;
                pRxPacket = 0;
            }
        }
        else if (RxState == 1)
        {
            if (RxData == ']')
            {
                RxState = 0;
                BlueSerial_RxPacket[pRxPacket] = '\0';
                BlueSerial_RxFlag = 1;
            }
            else
            {
                BlueSerial_RxPacket[pRxPacket] = RxData;
				pRxPacket ++;
            }
        }
		
        HAL_UART_Receive_IT(&huart1, (uint8_t *)&BlueSerial_RxPacket[pRxPacket], 1);
    }
}

/**
  * 函    数：获取哪个按键点击,与Key中函数一致
  * 参    数：无
  * 返 回 值：返回按键值。无按键返回0
  */
uint8_t BlueSerial_Key_GetNum(void)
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
  * 函    数：蓝牙控制，调整PID和控制小车急停
  * 参    数：无
  * 返 回 值：无
  */
void BlueSerialCommand(void)
{
//	if (BlueSerial_RxFlag == 1)
//	{
//		char *Tag = strtok(BlueSerial_RxPacket, ",");
//		
//		/* ========== 按键命令 ========== */
//		if (strcmp(Tag, "key") == 0)
//		{
//			char *Name = strtok(NULL, ",");
//			char *Action = strtok(NULL, ",");
//			
//			// 按键 1：一键启动完整流程
//			if (strcmp(Name, "1") == 0 && strcmp(Action, "down") == 0)
//			{
////				zpc_zxc_StartToPlate();
////				zpc_zxc_GetWuLiao(0);
////				zpc_zxc_PlateToSeHuan1();
////				zpc_zxc_SeHuan1Process(0);
////				zpc_zxc_SeHuan1ToSeHuan2(0);
////				zpc_zxc_SeHuan2Process(0);
////				zpc_zxc_SeHuan2ToPlate();
////				zpc_zxc_GoHome();
//			}
//			// 按键 2：紧急停止
//			else if (strcmp(Name, "2") == 0 && strcmp(Action, "down") == 0)
//			{
//				Chassis_InverseMotionControl(0, 0, 0);
//			}
//			// 按键 3：陀螺仪复位
//			else if (strcmp(Name, "3") == 0 && strcmp(Action, "down") == 0)
//			{
//				Chassis_Reset();
//			}
//			// 按键 4：测试红色色环定位
//			else if (strcmp(Name, "4") == 0 && strcmp(Action, "down") == 0)
//			{
//				BlueSerial_Printf("Test SeHuan Red\r\n");
//				Camera_GotoMode(SeHuan_R);
//				Delay_ms(200);
//				Chassis_SeHuanOrientate(&Chassis_SeHuanOrientation[Red], Red, 2000);
//				BlueSerial_Printf("SeHuan Red test finished\r\n");
//			}
//			// 按键 5：测试色环上红色物料定位
//			else if (strcmp(Name, "5") == 0 && strcmp(Action, "down") == 0)
//			{
//				BlueSerial_Printf("Test WuLiao On SeHuan (Red)\r\n");
//				Camera_GotoMode(WuLiao);
//				Delay_ms(200);
//				Chassis_WuLiaoOrientate(&Chassis_WuLiaoOnSeHuanOrientation, Red, 2000);
//				BlueSerial_Printf("WuLiao On SeHuan test finished\r\n");
//			}
//		}
//		
//		/* ========== 滑条调参（静默修改，使用精简短名） ========== */
//		else if (strcmp(Tag, "slider") == 0)
//		{
//			char *Name = strtok(NULL, ",");
//			char *Value = strtok(NULL, ",");
//			float val = atof(Value);
//			
//			// ===== 底盘转向 PID =====
//			if (strcmp(Name, "AKp") == 0)       Chassis_AnglePID.Kp = val;
//			else if (strcmp(Name, "AKi") == 0)  Chassis_AnglePID.Ki = val;
//			else if (strcmp(Name, "AKd") == 0)  Chassis_AnglePID.Kd = val;
//			else if (strcmp(Name, "AN") == 0)   Chassis_AnglePID.Need_Value = val;
//			
//			// ===== 转盘物料定位 PID (X) =====
//			else if (strcmp(Name, "PXp") == 0)  Chassis_PlateOrientation.OrientationX.Kp = val;
//			else if (strcmp(Name, "PXi") == 0)  Chassis_PlateOrientation.OrientationX.Ki = val;
//			else if (strcmp(Name, "PXd") == 0)  Chassis_PlateOrientation.OrientationX.Kd = val;
//			else if (strcmp(Name, "PXn") == 0)  Chassis_PlateOrientation.OrientationX.Need_Value = val;
//			// 转盘 Y
//			else if (strcmp(Name, "PYp") == 0)  Chassis_PlateOrientation.OrientationY.Kp = val;
//			else if (strcmp(Name, "PYi") == 0)  Chassis_PlateOrientation.OrientationY.Ki = val;
//			else if (strcmp(Name, "PYd") == 0)  Chassis_PlateOrientation.OrientationY.Kd = val;
//			else if (strcmp(Name, "PYn") == 0)  Chassis_PlateOrientation.OrientationY.Need_Value = val;
//			
//			// ===== 色环定位 PID (红色环 X/Y) =====
//			else if (strcmp(Name, "SRXp") == 0) Chassis_SeHuanOrientation[Red].OrientationX.Kp = val;
//			else if (strcmp(Name, "SRXi") == 0) Chassis_SeHuanOrientation[Red].OrientationX.Ki = val;
//			else if (strcmp(Name, "SRXd") == 0) Chassis_SeHuanOrientation[Red].OrientationX.Kd = val;
//			else if (strcmp(Name, "SRXn") == 0) Chassis_SeHuanOrientation[Red].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "SRYp") == 0) Chassis_SeHuanOrientation[Red].OrientationY.Kp = val;
//			else if (strcmp(Name, "SRYi") == 0) Chassis_SeHuanOrientation[Red].OrientationY.Ki = val;
//			else if (strcmp(Name, "SRYd") == 0) Chassis_SeHuanOrientation[Red].OrientationY.Kd = val;
//			else if (strcmp(Name, "SRYn") == 0) Chassis_SeHuanOrientation[Red].OrientationY.Need_Value = val;
//			
//			// ===== 色环定位 PID (绿色环 X/Y) =====
//			else if (strcmp(Name, "SGXp") == 0) Chassis_SeHuanOrientation[Green].OrientationX.Kp = val;
//			else if (strcmp(Name, "SGXi") == 0) Chassis_SeHuanOrientation[Green].OrientationX.Ki = val;
//			else if (strcmp(Name, "SGXd") == 0) Chassis_SeHuanOrientation[Green].OrientationX.Kd = val;
//			else if (strcmp(Name, "SGXn") == 0) Chassis_SeHuanOrientation[Green].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "SGYp") == 0) Chassis_SeHuanOrientation[Green].OrientationY.Kp = val;
//			else if (strcmp(Name, "SGYi") == 0) Chassis_SeHuanOrientation[Green].OrientationY.Ki = val;
//			else if (strcmp(Name, "SGYd") == 0) Chassis_SeHuanOrientation[Green].OrientationY.Kd = val;
//			else if (strcmp(Name, "SGYn") == 0) Chassis_SeHuanOrientation[Green].OrientationY.Need_Value = val;
//			
//			// ===== 色环定位 PID (蓝色环 X/Y) =====
//			else if (strcmp(Name, "SBXp") == 0) Chassis_SeHuanOrientation[Blue].OrientationX.Kp = val;
//			else if (strcmp(Name, "SBXi") == 0) Chassis_SeHuanOrientation[Blue].OrientationX.Ki = val;
//			else if (strcmp(Name, "SBXd") == 0) Chassis_SeHuanOrientation[Blue].OrientationX.Kd = val;
//			else if (strcmp(Name, "SBXn") == 0) Chassis_SeHuanOrientation[Blue].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "SBYp") == 0) Chassis_SeHuanOrientation[Blue].OrientationY.Kp = val;
//			else if (strcmp(Name, "SBYi") == 0) Chassis_SeHuanOrientation[Blue].OrientationY.Ki = val;
//			else if (strcmp(Name, "SBYd") == 0) Chassis_SeHuanOrientation[Blue].OrientationY.Kd = val;
//			else if (strcmp(Name, "SBYn") == 0) Chassis_SeHuanOrientation[Blue].OrientationY.Need_Value = val;
//			
//			// ===== 色环上物料定位 PID (X/Y) =====
//			else if (strcmp(Name, "WXp") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Kp = val;
//			else if (strcmp(Name, "WXi") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Ki = val;
//			else if (strcmp(Name, "WXd") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Kd = val;
//			else if (strcmp(Name, "WXn") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Need_Value = val;
//			else if (strcmp(Name, "WYp") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Kp = val;
//			else if (strcmp(Name, "WYi") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Ki = val;
//			else if (strcmp(Name, "WYd") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Kd = val;
//			else if (strcmp(Name, "WYn") == 0)  Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Need_Value = val;
//			
//			// ===== 码垛定位 PID (红色环 X/Y) =====
//			else if (strcmp(Name, "MRXp") == 0) Chassis_MaDuoOrientation[Red].OrientationX.Kp = val;
//			else if (strcmp(Name, "MRXi") == 0) Chassis_MaDuoOrientation[Red].OrientationX.Ki = val;
//			else if (strcmp(Name, "MRXd") == 0) Chassis_MaDuoOrientation[Red].OrientationX.Kd = val;
//			else if (strcmp(Name, "MRXn") == 0) Chassis_MaDuoOrientation[Red].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "MRYp") == 0) Chassis_MaDuoOrientation[Red].OrientationY.Kp = val;
//			else if (strcmp(Name, "MRYi") == 0) Chassis_MaDuoOrientation[Red].OrientationY.Ki = val;
//			else if (strcmp(Name, "MRYd") == 0) Chassis_MaDuoOrientation[Red].OrientationY.Kd = val;
//			else if (strcmp(Name, "MRYn") == 0) Chassis_MaDuoOrientation[Red].OrientationY.Need_Value = val;
//			
//			// ===== 码垛定位 PID (绿色环 X/Y) =====
//			else if (strcmp(Name, "MGXp") == 0) Chassis_MaDuoOrientation[Green].OrientationX.Kp = val;
//			else if (strcmp(Name, "MGXi") == 0) Chassis_MaDuoOrientation[Green].OrientationX.Ki = val;
//			else if (strcmp(Name, "MGXd") == 0) Chassis_MaDuoOrientation[Green].OrientationX.Kd = val;
//			else if (strcmp(Name, "MGXn") == 0) Chassis_MaDuoOrientation[Green].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "MGYp") == 0) Chassis_MaDuoOrientation[Green].OrientationY.Kp = val;
//			else if (strcmp(Name, "MGYi") == 0) Chassis_MaDuoOrientation[Green].OrientationY.Ki = val;
//			else if (strcmp(Name, "MGYd") == 0) Chassis_MaDuoOrientation[Green].OrientationY.Kd = val;
//			else if (strcmp(Name, "MGYn") == 0) Chassis_MaDuoOrientation[Green].OrientationY.Need_Value = val;
//			
//			// ===== 码垛定位 PID (蓝色环 X/Y) =====
//			else if (strcmp(Name, "MBXp") == 0) Chassis_MaDuoOrientation[Blue].OrientationX.Kp = val;
//			else if (strcmp(Name, "MBXi") == 0) Chassis_MaDuoOrientation[Blue].OrientationX.Ki = val;
//			else if (strcmp(Name, "MBXd") == 0) Chassis_MaDuoOrientation[Blue].OrientationX.Kd = val;
//			else if (strcmp(Name, "MBXn") == 0) Chassis_MaDuoOrientation[Blue].OrientationX.Need_Value = val;
//			else if (strcmp(Name, "MBYp") == 0) Chassis_MaDuoOrientation[Blue].OrientationY.Kp = val;
//			else if (strcmp(Name, "MBYi") == 0) Chassis_MaDuoOrientation[Blue].OrientationY.Ki = val;
//			else if (strcmp(Name, "MBYd") == 0) Chassis_MaDuoOrientation[Blue].OrientationY.Kd = val;
//			else if (strcmp(Name, "MBYn") == 0) Chassis_MaDuoOrientation[Blue].OrientationY.Need_Value = val;
//		}
//		
//		/* ========== 摇杆控制：实时底盘运动 + plot 速度 ========== */
//		else if (strcmp(Tag, "joystick") == 0)
//		{
//			int8_t LH = atoi(strtok(NULL, ","));
//			int8_t LV = atoi(strtok(NULL, ","));
//			int8_t RH = atoi(strtok(NULL, ","));
//			int8_t RV = atoi(strtok(NULL, ","));
//			
//			float vx = LH / 127.0f * 100.0f;
//			float vy = LV / 127.0f * 100.0f;
//			float w  = RH / 127.0f * 100.0f;
//			
//			Chassis_InverseMotionControl(vx, vy, w);
//			BlueSerial_Printf("[plot,%f,%f,%f]\r\n", vx, vy, w);
//		}
//		
//		BlueSerial_RxFlag = 0;
//	}
}

//放入while里使用
//if (BlueSerial_RxFlag == 1)
//{
//	char *Tag = strtok(BlueSerial_RxPacket, ",");
//	if (strcmp(Tag, "key") == 0)				//按键
//	{
//		char *Name = strtok(NULL, ",");
//		char *Action = strtok(NULL, ",");
//		
//		if (strcmp(Name, "1") == 0 && strcmp(Action, "down") == 0)
//		{
//			Key_Num = 1;
//		}
//		else if (strcmp(Name, "2") == 0 && strcmp(Action, "down") == 0)
//		{
//			Key_Num = 2;
//		}
//		else if (strcmp(Name, "3") == 0 && strcmp(Action, "down") == 0)
//		{
//			Key_Num = 3;
//		}
//		else if (strcmp(Name, "4") == 0 && strcmp(Action, "down") == 0)
//		{
//			Key_Num = 4;
//		}
//	}
//	else if (strcmp(Tag, "slider") == 0)		//调参
//	{
//		char *Name = strtok(NULL, ",");
//		char *Value = strtok(NULL, ",");
//		
//		if (strcmp(Name, "AngleKp") == 0)		//蓝牙程序滑杆名为AngleKp
//		{
//			AnglePID.Kp = atof(Value);
//		}
//		else if (strcmp(Name, "AngleKi") == 0)
//		{
//			AnglePID.Ki = atof(Value);
//		}
//		else if (strcmp(Name, "AngleKd") == 0)
//		{
//			AnglePID.Kd = atof(Value);
//		}
//	}
//	else if (strcmp(Tag, "joystick") == 0)		//遥控器
//	{
//		int8_t LH = atoi(strtok(NULL, ","));
//		int8_t LV = atoi(strtok(NULL, ","));
//		int8_t RH = atoi(strtok(NULL, ","));
//		int8_t RV = atoi(strtok(NULL, ","));
//		
//		AnglePID.Target = LV / 10;
//		DifPWM = RH / 2;
//	}
//	
//	BlueSerial_RxFlag = 0;
//}

//BlueSerial_Printf("[plot,%f,%f]", AnglePID.Target, Angle);		//蓝牙程序显示值大小
