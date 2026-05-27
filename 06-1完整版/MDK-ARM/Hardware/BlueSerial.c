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
	if (BlueSerial_RxFlag == 1)
	{
		char *Tag = strtok(BlueSerial_RxPacket, ",");
		
		/* ========== 按键命令 ========== */
		if (strcmp(Tag, "key") == 0)
		{
			char *Name = strtok(NULL, ",");
			char *Action = strtok(NULL, ",");

			// 按键 1：打开 LED
			if (strcmp(Name, "1") == 0 && strcmp(Action, "down") == 0)
			{
				LEDN_ON(1);
			}
			// 按键 2：紧急停止
			else if (strcmp(Name, "2") == 0 && strcmp(Action, "down") == 0)
			{
				Chassis_InverseMotionControl(0, 0, 0);
			}
			// 按键 3：陀螺仪复位
			else if (strcmp(Name, "3") == 0 && strcmp(Action, "down") == 0)
			{
				Chassis_Reset();
			}
			// 按键 4：红色色环定位
			else if (strcmp(Name, "4") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(SeHuan_R);
				Delay_ms(200);
				Chassis_SeHuanOrientate(&Chassis_SeHuanOrientation[Red], Red, 20000);
			}
			// 按键 5：绿色色环定位
			else if (strcmp(Name, "5") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(SeHuan_G);
				Delay_ms(200);
				Chassis_SeHuanOrientate(&Chassis_SeHuanOrientation[Green], Green, 20000);
			}
			// 按键 6：蓝色色环定位
			else if (strcmp(Name, "6") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(SeHuan_B);
				Delay_ms(200);
				Chassis_SeHuanOrientate(&Chassis_SeHuanOrientation[Blue], Blue, 20000);
			}
			// 按键 7：红色物料定位（色环上）
			else if (strcmp(Name, "7") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(WuLiao);
				Delay_ms(200);
				Chassis_WuLiaoOrientate(&Chassis_WuLiaoOnSeHuanOrientation, Red, 20000);
			}
			// 按键 8：绿色物料定位（色环上）
			else if (strcmp(Name, "8") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(WuLiao);
				Delay_ms(200);
				Chassis_WuLiaoOrientate(&Chassis_WuLiaoOnSeHuanOrientation, Green, 20000);
			}
			// 按键 9：蓝色物料定位（色环上）
			else if (strcmp(Name, "9") == 0 && strcmp(Action, "down") == 0)
			{
				Camera_GotoMode(WuLiao);
				Delay_ms(200);
				Chassis_WuLiaoOrientate(&Chassis_WuLiaoOnSeHuanOrientation, Blue, 20000);
			}
			// 按键 12：底盘右转
			else if (strcmp(Name, "12") == 0 && strcmp(Action, "down") == 0)
			{
				Chassis_TurnRight();
			}
		}
		
		/* ========== 滑条调参（静默修改，使用精简短名） ========== */
		else if (strcmp(Tag, "slider") == 0)
		{
			char *Name = strtok(NULL, ",");
			char *Value = strtok(NULL, ",");

			// ==================== 底盘转向 PID ====================
			if (strcmp(Name, "ak") == 0)
				Chassis_AnglePID.Kp = atof(Value);
			else if (strcmp(Name, "ai") == 0)
				Chassis_AnglePID.Ki = atof(Value);
			else if (strcmp(Name, "ad") == 0)
				Chassis_AnglePID.Kd = atof(Value);

			// ==================== 转盘物料定位 PID（X/Y 独立） ====================
			else if (strcmp(Name, "pxk") == 0)
				Chassis_PlateOrientation.OrientationX.Kp = atof(Value);
			else if (strcmp(Name, "pxi") == 0)
				Chassis_PlateOrientation.OrientationX.Ki = atof(Value);
			else if (strcmp(Name, "pxd") == 0)
				Chassis_PlateOrientation.OrientationX.Kd = atof(Value);
			else if (strcmp(Name, "pyk") == 0)
				Chassis_PlateOrientation.OrientationY.Kp = atof(Value);
			else if (strcmp(Name, "pyi") == 0)
				Chassis_PlateOrientation.OrientationY.Ki = atof(Value);
			else if (strcmp(Name, "pyd") == 0)
				Chassis_PlateOrientation.OrientationY.Kd = atof(Value);
			else if (strcmp(Name, "pxt") == 0)
				Chassis_PlateOrientation.OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "pyt") == 0)
				Chassis_PlateOrientation.OrientationY.Need_Value = atof(Value);

			// ==================== 色环定位 PID（X/Y 独立，共用 Kp/Ki/Kd） ====================
			else if (strcmp(Name, "sxk") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationX.Kp = atof(Value);
			else if (strcmp(Name, "sxi") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationX.Ki = atof(Value);
			else if (strcmp(Name, "sxd") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationX.Kd = atof(Value);
			else if (strcmp(Name, "syk") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationY.Kp = atof(Value);
			else if (strcmp(Name, "syi") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationY.Ki = atof(Value);
			else if (strcmp(Name, "syd") == 0)
				for (int i = 0; i < 3; i++) Chassis_SeHuanOrientation[i].OrientationY.Kd = atof(Value);

			else if (strcmp(Name, "srx") == 0)
				Chassis_SeHuanOrientation[Red].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "sry") == 0)
				Chassis_SeHuanOrientation[Red].OrientationY.Need_Value = atof(Value);
			else if (strcmp(Name, "sgx") == 0)
				Chassis_SeHuanOrientation[Green].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "sgy") == 0)
				Chassis_SeHuanOrientation[Green].OrientationY.Need_Value = atof(Value);
			else if (strcmp(Name, "sbx") == 0)
				Chassis_SeHuanOrientation[Blue].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "sby") == 0)
				Chassis_SeHuanOrientation[Blue].OrientationY.Need_Value = atof(Value);

			// ==================== 色环上物料定位 PID（X/Y 独立） ====================
			else if (strcmp(Name, "wxk") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Kp = atof(Value);
			else if (strcmp(Name, "wxi") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Ki = atof(Value);
			else if (strcmp(Name, "wxd") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Kd = atof(Value);
			else if (strcmp(Name, "wyk") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Kp = atof(Value);
			else if (strcmp(Name, "wyi") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Ki = atof(Value);
			else if (strcmp(Name, "wyd") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Kd = atof(Value);
			else if (strcmp(Name, "wxt") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "wyt") == 0)
				Chassis_WuLiaoOnSeHuanOrientation.OrientationY.Need_Value = atof(Value);

			// ==================== 码垛物料定位 PID（X/Y 独立，共用 Kp/Ki/Kd） ====================
			else if (strcmp(Name, "mxk") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationX.Kp = atof(Value);
			else if (strcmp(Name, "mxi") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationX.Ki = atof(Value);
			else if (strcmp(Name, "mxd") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationX.Kd = atof(Value);
			else if (strcmp(Name, "myk") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationY.Kp = atof(Value);
			else if (strcmp(Name, "myi") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationY.Ki = atof(Value);
			else if (strcmp(Name, "myd") == 0)
				for (int i = 0; i < 3; i++) Chassis_MaDuoOrientation[i].OrientationY.Kd = atof(Value);

			else if (strcmp(Name, "mrx") == 0)
				Chassis_MaDuoOrientation[Red].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "mry") == 0)
				Chassis_MaDuoOrientation[Red].OrientationY.Need_Value = atof(Value);
			else if (strcmp(Name, "mgx") == 0)
				Chassis_MaDuoOrientation[Green].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "mgy") == 0)
				Chassis_MaDuoOrientation[Green].OrientationY.Need_Value = atof(Value);
			else if (strcmp(Name, "mbx") == 0)
				Chassis_MaDuoOrientation[Blue].OrientationX.Need_Value = atof(Value);
			else if (strcmp(Name, "mby") == 0)
				Chassis_MaDuoOrientation[Blue].OrientationY.Need_Value = atof(Value);
		}
		
		/* ========== 摇杆控制：实时底盘运动 + plot 速度 ========== */
		else if (strcmp(Tag, "joystick") == 0)
		{
			int8_t LH = atoi(strtok(NULL, ","));
			int8_t LV = atoi(strtok(NULL, ","));
			int8_t RH = atoi(strtok(NULL, ","));
			int8_t RV = atoi(strtok(NULL, ","));
			
			float vx = LH / 127.0f * 100.0f;
			float vy = LV / 127.0f * 100.0f;
			float w  = RH / 127.0f * 100.0f;
			
			Chassis_InverseMotionControl(vx, vy, w);
			BlueSerial_Printf("[plot,%f,%f,%f]\r\n", vx, vy, w);
		}
		
		BlueSerial_RxFlag = 0;
	}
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
