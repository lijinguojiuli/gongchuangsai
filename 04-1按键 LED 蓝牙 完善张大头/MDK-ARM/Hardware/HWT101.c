#include "stm32f4xx_hal.h"                  // HAL 库头文件
#include <string.h>

/* 外部 UART4 句柄（CubeMX 已生成） */
extern UART_HandleTypeDef huart4;

/* 循环缓冲区（用于接收不定长帧） */
#define HWT101_BUF_SIZE  256
static uint8_t HWT101_RingBuf[HWT101_BUF_SIZE];
static uint16_t HWT101_RingRead  = 0;
static uint16_t HWT101_RingWrite = 0;

static uint8_t HWT101_DMA_Buf[64];   /* DMA 接收临时缓冲 */

uint8_t HWT101_wRxFlag, HWT101_AngleRxFlag;	//角速度,角度接收完成标志位
float HWT101_Yaw_W;						//Yaw轴角速度(°/s)
float HWT101_LastYaw, HWT101_ThisYaw, HWT101_R, HWT101_Yaw;	//Yaw轴角度(°)
float HWT101_CheckYaw;						//Yaw轴角度校验值

/* 频率测量相关变量 */
static uint32_t HWT101_AngleFrameCount = 0;
static uint32_t HWT101_LastTick   = 0;
static float    HWT101_UpdateRate = 0.0f;

/* ---------- 环形缓冲区操作（内部） ---------- */
static uint16_t HWT101_RingAvail(void) {
    return (HWT101_RingWrite - HWT101_RingRead + HWT101_BUF_SIZE) % HWT101_BUF_SIZE;
}

static void HWT101_RingPush(const uint8_t *data, uint16_t len) {
    for (uint16_t i = 0; i < len; i++) {
        HWT101_RingBuf[HWT101_RingWrite] = data[i];
        HWT101_RingWrite = (HWT101_RingWrite + 1) % HWT101_BUF_SIZE;
    }
}

static uint8_t HWT101_RingPeek(uint16_t offset) {
    return HWT101_RingBuf[(HWT101_RingRead + offset) % HWT101_BUF_SIZE];
}

static void HWT101_RingPop(uint16_t count) {
    HWT101_RingRead = (HWT101_RingRead + count) % HWT101_BUF_SIZE;
}

/* ---------- 启动 DMA 接收（内部） ---------- */
static void HWT101_StartDMA(void) {
    HAL_UARTEx_ReceiveToIdle_DMA(&huart4, HWT101_DMA_Buf, sizeof(HWT101_DMA_Buf));
    __HAL_DMA_DISABLE_IT(huart4.hdmarx, DMA_IT_HT);   /* 只使用空闲或满中断 */
}

/* ---------- 发送写寄存器命令（内部） ---------- */
//static void HWT101_WriteRegister(uint8_t addr, uint8_t dataL, uint8_t dataH)
//{
//    uint8_t cmd[5] = {0xFF, 0xAA, addr, dataL, dataH};
//    HAL_UART_Transmit(&huart4, cmd, 5, 100);
//}

/*
 *函数简介:HWT101初始化
 *参数说明:无
 *返回类型:无
 *备注:采用UART4空闲中断+DMA接收，配合循环缓冲区处理数据
 *      同时配置陀螺仪输出速率为200 Hz(仅一次)
 */
void HWT101_Init(void)
{
    /* 清除可能残留的接收状态 */
    HAL_UART_AbortReceive(&huart4);
    __HAL_UART_CLEAR_FLAG(&huart4, UART_FLAG_IDLE);

//    /* ----- 配置陀螺仪输出速率为 200 Hz ----- */		仅配置一次，如果有上位机可使用上位机配置，不必用这个配置
//    // 1. 解锁寄存器
//    HWT101_WriteRegister(0x69, 0x88, 0xB5);   // 解锁码 0xB588
//    HAL_Delay(200);

	//    // 2. 设置 RRATE 寄存器 (0x03) 为 0x0B (200 Hz)		//必须强调：配置200HZ但是显示250HZ，疑似手册上出错
//    HWT101_WriteRegister(0x03, 0x0B, 0x00);
//    HAL_Delay(100);

//    // 3. 保存配置 (写入寄存器 0x00 值 0x0000)
//    HWT101_WriteRegister(0x00, 0x00, 0x00);
//    HAL_Delay(200);

    /* 变量清零 */
    HWT101_wRxFlag = 0;
    HWT101_AngleRxFlag = 0;
    HWT101_CheckYaw = 0.0f;
    HWT101_LastYaw = 0.0f;
    HWT101_ThisYaw = 0.0f;
    HWT101_R = 0.0f;
    HWT101_Yaw = 0.0f;
    HWT101_Yaw_W = 0.0f;
    HWT101_RingRead  = 0;
    HWT101_RingWrite = 0;

    /* 频率测量初始化 */
    HWT101_AngleFrameCount = 0;
    HWT101_LastTick   = HAL_GetTick();
    HWT101_UpdateRate = 0.0f;

    HWT101_StartDMA();   /* 启动 DMA 接收，等待空闲中断 */
}

/*
 *函数简介:HWT101角度校验
 *参数说明:无
 *返回类型:无
 *备注:用于消除陀螺仪初始偏移
 */
void HWT101_AngleCheck(void)
{
    HWT101_CheckYaw = HWT101_Yaw + HWT101_CheckYaw;
}

/*
 *函数简介:HWT101数据处理
 *参数说明:无
 *返回类型:无
 *备注:从环形缓冲区中提取完整帧并解析
 *数据帧1:
 *		0x55 0x52 0x00 0x00 RWzL RWzH WzL WzH 0x00 0x00 SUM
 *	  RWzL	原始角速度Z低8位
 *    RWzH	原始角速度Z高8位
 *	  WzL	角速度Z低8位
 *	  WzH	角速度Z高8位
 *数据帧2:
 *		0x55 0x53 0x00 0x00 0x00 0x00 YawL YawH VL VH SUM
 *	  YawL	偏航角Z低8位
 *    YawH	偏航角Z高8位
 *	  VL	版本号低8位
 *	  VH	版本号高8位
 */
void HWT101_DataProcess(void)
{
    uint8_t pkg[11];

    while (HWT101_RingAvail() >= 11) {
        /* 检查帧头 */
        if (HWT101_RingPeek(0) != 0x55) {
            HWT101_RingPop(1);
            continue;
        }

        /* 读取完整 11 字节 */
        for (int i = 0; i < 11; i++)
            pkg[i] = HWT101_RingPeek(i);

        if (pkg[1] == 0x52) {
            /* 角速度帧校验 */
            uint8_t sum = (uint8_t)(0x55 + 0x52 + pkg[4] + pkg[5] + pkg[6] + pkg[7]);
            if (pkg[10] == sum) {
                HWT101_Yaw_W = (float)((int16_t)(pkg[7] << 8) | pkg[6]) / 32768.0f * 2000.0f;
                HWT101_wRxFlag = 1;
                HWT101_RingPop(11);
                // 角速度帧不计入角度刷新率统计
            } else {
                HWT101_RingPop(1);
            }
        }
        else if (pkg[1] == 0x53) {
            /* 角度帧校验 */
            uint8_t sum = (uint8_t)(0x55 + 0x53 + pkg[6] + pkg[7] + pkg[8] + pkg[9]);
            if (pkg[10] == sum) {
                HWT101_LastYaw = HWT101_ThisYaw;
                HWT101_ThisYaw = (float)((int16_t)(pkg[7] << 8) | pkg[6]) / 32768.0f * 180.0f;
                if (HWT101_LastYaw - HWT101_ThisYaw > 180.0f)
                    HWT101_R += 1.0f;
                else if (HWT101_LastYaw - HWT101_ThisYaw < -180.0f)
                    HWT101_R -= 1.0f;
                HWT101_Yaw = 360.0f * HWT101_R + HWT101_ThisYaw - HWT101_CheckYaw;
                HWT101_AngleRxFlag = 1;
                HWT101_RingPop(11);
                HWT101_AngleFrameCount++;   // 只统计角度帧
            } else {
                HWT101_RingPop(1);
            }
        }
        else {
            HWT101_RingPop(1);
        }
    }
}

/*
 *函数简介:获取陀螺仪数据刷新率
 *参数说明:无
 *返回类型:刷新率(float)，单位Hz
 */
float HWT101_GetUpdateRate(void)
{
    uint32_t now = HAL_GetTick();
    uint32_t diff = now - HWT101_LastTick;

    if (diff >= 1000) {
        HWT101_UpdateRate = (float)HWT101_AngleFrameCount / (diff / 1000.0f);
        HWT101_AngleFrameCount = 0;
        HWT101_LastTick = now;
    }
    return HWT101_UpdateRate;
}

/*
 *函数简介:HWT101回调函数（空闲中断时调用）
 *参数说明:size	本次接收到的字节数
 *返回类型:无
 *备注:在UART4空闲中断回调 HAL_UARTEx_RxEventCallback 中调用
 */
void HWT101_RxCallback(uint16_t size)
{
    if (size == 0) return;
    HWT101_RingPush(HWT101_DMA_Buf, size);
    HWT101_DataProcess();
    HWT101_StartDMA();
}
