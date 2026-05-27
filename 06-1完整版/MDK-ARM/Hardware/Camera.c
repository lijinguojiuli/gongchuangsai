#include "Camera.h"

/*
 * 摄像头坐标系 (320×240)
 * 
 *         X=0                          X=319
 *         ┌───────────────────────────────┐
 *         │                               │
 *         │    (-160,-120)                │   (159,-120)
 *         │         *                     │
 *         │                               │
 *         │                               │
 *         │              (0,0)            │
 *         │                + 中心点       │
 *         │                               │
 *         │                               │
 *         │                               │
 *         │    (-160,119)                 │   (159,119)
 *         │                               │
 *         └───────────────────────────────┘
 * 
 *  坐标说明：
 *  - 图像左上角像素坐标为 (0,0)
 *  - 图像中心像素坐标为 (160,120)
 *  - 偏移量 = 实际像素坐标 - 中心坐标
 *    例如：目标在 (200,80) → 偏移量 (40, -40)
 *         目标在中心右侧40像素，上方40像素
 *  - X偏移量：正值=右，负值=左
 *  - Y偏移量：正值=下，负值=上
 *	摄像头简图。
 */

/*循环缓冲区+软件CRC32*/
// 指令的最小长度
#define COMMAND_MIN_LENGTH 7	//一字节包头0xAA，一字节包长度，至少一字节数据，四字节CRC32

// 循环缓冲区大小
#define BUFFER_SIZE 256
// 循环缓冲区
uint8_t buffer[BUFFER_SIZE];
// 循环缓冲区读索引
uint8_t readIndex = 0;
// 循环缓冲区写索引
uint8_t writeIndex = 0;

#define MaixcamTransmitData_SIZE	128
#define MaixcamReceiveData_SIZE		128

uint8_t MaixcamTransmitData[MaixcamTransmitData_SIZE];
uint8_t MaixcamReceiveData[MaixcamReceiveData_SIZE];

uint8_t Camera_WuLiaoRxFlag,Camera_SeHuanRxFlag;//物料,色环接收完成标志位
int16_t Camera_WuLiao[3][2]={0};				//物料坐标
int16_t Camera_SeHuan[3][2]={0};				//色环坐标

/**
* @brief 摄像头初始化
*/
void Camera_Init(void)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&huart3, MaixcamReceiveData, MaixcamReceiveData_SIZE);
}

/**
* @brief 增加读索引
* @param length 要增加的长度
*/
void Command_AddReadIndex(uint8_t length) {
    readIndex += length;
    readIndex %= BUFFER_SIZE;
}

/**
* @brief 读取第i位数据 超过缓存区长度自动循环
* @param i 要读取的数据索引
*/

uint8_t Command_Read(uint8_t i) {
    uint8_t index = i % BUFFER_SIZE;
    return buffer[index];
}

/**
* @brief 计算未处理的数据长度
* @return 未处理的数据长度
* @retval 0 缓冲区为空
* @retval 1~BUFFER_SIZE-1 未处理的数据长度
* @retval BUFFER_SIZE 缓冲区已满
*/
//uint8_t Command_GetLength() {
//  // 读索引等于写索引时，缓冲区为空
//  if (readIndex == writeIndex) {
//    return 0;
//  }
//  // 如果缓冲区已满,返回BUFFER_SIZE
//  if (writeIndex + 1 == readIndex || (writeIndex == BUFFER_SIZE - 1 && readIndex == 0)) {
//    return BUFFER_SIZE;
//  }
//  // 如果缓冲区未满,返回未处理的数据长度
//  if (readIndex <= writeIndex) {
//    return writeIndex - readIndex;
//  } else {
//    return BUFFER_SIZE - readIndex + writeIndex;
//  }
//}

uint8_t Command_GetLength() {
    return (writeIndex + BUFFER_SIZE - readIndex) % BUFFER_SIZE;
}


/**
* @brief 计算缓冲区剩余空间
* @return 剩余空间
* @retval 0 缓冲区已满
* @retval 1~BUFFER_SIZE-1 剩余空间
* @retval BUFFER_SIZE 缓冲区为空
*/
uint8_t Command_GetRemain() {
    return BUFFER_SIZE - Command_GetLength();
}

/**
* @brief 向缓冲区写入数据
* @param data 要写入的数据指针
* @param length 要写入的数据长度
* @return 写入的数据长度
*/
uint8_t Command_Write(uint8_t *data, uint8_t length) {
    // 如果缓冲区不足 则不写入数据 返回0
    if (Command_GetRemain() < length) {
        return 0;
    }
    // 使用memcpy函数将数据写入缓冲区
    if (writeIndex + length < BUFFER_SIZE) {
        memcpy(buffer + writeIndex, data, length);
        writeIndex += length;
    } 
	else {
        uint8_t firstLength = BUFFER_SIZE - writeIndex;
        memcpy(buffer + writeIndex, data, firstLength);
        memcpy(buffer, data + firstLength, length - firstLength);
        writeIndex = length - firstLength;
    }
    return length;
}

static uint32_t crc32_table[256];
static uint8_t crc32_table_initialized = 0;

static void crc32_init_table(void) {
    if (crc32_table_initialized) return;
    uint32_t poly = 0xEDB88320;
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t crc = i;
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ poly;
            else
                crc >>= 1;
        }
        crc32_table[i] = crc;
    }
    crc32_table_initialized = 1;
}

static uint32_t crc32_compute(const uint8_t *data, uint8_t len) {
    crc32_init_table();
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t i = 0; i < len; i++) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ data[i]) & 0xFF];
    }
    return ~crc;   // 取反，与硬件CRC结果一致
}
// ----------------------------------------------------------------------------

/**
 * @brief 尝试获取一条指令（带软件CRC校验）
 * @param command 指令存放指针
 * @return 有效载荷长度，0表示未获取到
 */
uint8_t Command_GetCommand(uint8_t *command) {
    while (Command_GetLength() >= COMMAND_MIN_LENGTH) {
        // 检查包头
        if (buffer[readIndex] != 0xAA) {
            Command_AddReadIndex(1);
            continue;
        }

        uint8_t pkt_len = buffer[(readIndex + 1) % BUFFER_SIZE];
        if (pkt_len < COMMAND_MIN_LENGTH || pkt_len > BUFFER_SIZE) {
            Command_AddReadIndex(1);
            continue;
        }

        if (Command_GetLength() < pkt_len) {
            return 0;  // 数据不足
        }

        // 将完整数据包复制到临时数组
        uint8_t temp_pkt[BUFFER_SIZE];
        if (readIndex + pkt_len <= BUFFER_SIZE) {
            memcpy(temp_pkt, buffer + readIndex, pkt_len);
        } else {
            uint8_t first = BUFFER_SIZE - readIndex;
            memcpy(temp_pkt, buffer + readIndex, first);
            memcpy(temp_pkt + first, buffer, pkt_len - first);
        }

        // 计算CRC（软件）
        uint32_t calc_crc = crc32_compute(temp_pkt, pkt_len - 4);

        // 提取包内CRC（小端格式）
        uint32_t recv_crc = (uint32_t)temp_pkt[pkt_len-4] |
                            ((uint32_t)temp_pkt[pkt_len-3] << 8) |
                            ((uint32_t)temp_pkt[pkt_len-2] << 16) |
                            ((uint32_t)temp_pkt[pkt_len-1] << 24);

        if (calc_crc != recv_crc) {
            // CRC校验失败，跳过当前包头
            Command_AddReadIndex(1);
            continue;
        }

        // CRC正确，提取有效载荷
        uint8_t payload_len = pkt_len - 6;
        for (uint8_t i = 0; i < payload_len; i++) {
            command[i] = temp_pkt[2 + i];
        }

        Command_AddReadIndex(pkt_len);
        return payload_len;
    }
    return 0;
}

/**
 * @brief 解析出的数据以数据包形式重新打包，回传给Maixcam
 * @param huart 发送的UART
 * @param data  发送的数据（不是数据包）
 * @param len   数据长度
 */
void Command_SendData_CRC(UART_HandleTypeDef *huart, uint8_t *data, uint8_t len)
{
    uint8_t tx_buffer[BUFFER_SIZE];  	// 临时发送缓冲区
    uint8_t pkt_len = len + 6;        	// 总包长 = 1包头 + 1包长 + len数据 + 4CRC

    // 1. 填充包头和包长
    tx_buffer[0] = 0xAA;
    tx_buffer[1] = pkt_len;

    // 2. 复制数据
    memcpy(tx_buffer + 2, data, len);

    // 3. 计算CRC（从包头到数据末尾，长度 = len + 2）
    uint32_t crc = crc32_compute(tx_buffer, len + 2);

    // 4. 以小端格式追加CRC
    tx_buffer[pkt_len - 4] = (uint8_t)(crc & 0xFF);
    tx_buffer[pkt_len - 3] = (uint8_t)((crc >> 8) & 0xFF);
    tx_buffer[pkt_len - 2] = (uint8_t)((crc >> 16) & 0xFF);
    tx_buffer[pkt_len - 1] = (uint8_t)((crc >> 24) & 0xFF);

    // 5. 通过串口发送
    HAL_UART_Transmit(huart, tx_buffer, pkt_len, HAL_MAX_DELAY);
}

/**
 * @brief  发送模式切换指令（新协议封装）
 * @param  Mode : 模式枚举
 */
void Camera_SendMode(Camera_Mode Mode)
{
    uint8_t data[2];
    uint8_t len;

    if (Mode == WuLiao) {
        data[0] = 0xB2;
        len = 1;
    } else if (Mode == SeHuan_R) {
        data[0] = 0xB3;
        data[1] = 0xC0;
        len = 2;
    } else if (Mode == SeHuan_G) {
        data[0] = 0xB3;
        data[1] = 0xC1;
        len = 2;
    } else if (Mode == SeHuan_B) {
        data[0] = 0xB3;
        data[1] = 0xC2;
        len = 2;
    } else {
        return;
    }

    Command_SendData_CRC(&huart3, data, len);
}

/**
 * @brief  切换摄像头模式并等待响应
 * @param  Mode : 目标模式
 * @note   会阻塞直到接收到对应模式的坐标帧
 */
void Camera_GotoMode(Camera_Mode Mode)
{
    // 清除旧标志
    Camera_WuLiaoRxFlag = 0;
    Camera_SeHuanRxFlag = 0;

    while (1)
    {
        Camera_SendMode(Mode);

        // 等待对应标志
        if (Mode == WuLiao && Camera_WuLiaoRxFlag == 1)
            break;
        if ((Mode == SeHuan_R || Mode == SeHuan_G || Mode == SeHuan_B) && Camera_SeHuanRxFlag == 1)
            break;

        HAL_Delay(10); 
    }
}

/**
 * @brief  解析 16 字节坐标 payload
 * @param  data : payload 指针
 * @param  len  : 数据长度，必须为 16
 * @note   payload 结构：
 *         [0]  Mode      (0xB2=物料, 0xB3=色环)
 *         [1]  0xC0      (红色标识)
 *         [2]  R_xL      [3]  R_xH
 *         [4]  R_yL      [5]  R_yH
 *         [6]  0xC1      (绿色标识)
 *         [7]  G_xL      [8]  G_xH
 *         [9]  G_yL      [10] G_yH
 *         [11] 0xC2      (蓝色标识)
 *         [12] B_xL      [13] B_xH
 *         [14] B_yL      [15] B_yH
 */
void Camera_DataProcess(uint8_t *data, uint8_t len)
{
    if (len != 16) return;  

    // 校验三个段标识
    if (data[1] != 0xC0 || data[6] != 0xC1 || data[11] != 0xC2)
        return;

    // 物料模式
    if (data[0] == 0xB2)
    {
        Camera_WuLiao[0][0] = (int16_t)((data[3] << 8) | data[2]);   // 红 X
        Camera_WuLiao[0][1] = (int16_t)((data[5] << 8) | data[4]);   // 红 Y
        Camera_WuLiao[1][0] = (int16_t)((data[8] << 8) | data[7]);   // 绿 X
        Camera_WuLiao[1][1] = (int16_t)((data[10]<< 8) | data[9]);   // 绿 Y
        Camera_WuLiao[2][0] = (int16_t)((data[13]<< 8) | data[12]);  // 蓝 X
        Camera_WuLiao[2][1] = (int16_t)((data[15]<< 8) | data[14]);  // 蓝 Y
        Camera_WuLiaoRxFlag = 1;
    }
    // 色环模式
    else if (data[0] == 0xB3)
    {
        Camera_SeHuan[0][0] = (int16_t)((data[3] << 8) | data[2]);
        Camera_SeHuan[0][1] = (int16_t)((data[5] << 8) | data[4]);
        Camera_SeHuan[1][0] = (int16_t)((data[8] << 8) | data[7]);
        Camera_SeHuan[1][1] = (int16_t)((data[10]<< 8) | data[9]);
        Camera_SeHuan[2][0] = (int16_t)((data[13]<< 8) | data[12]);
        Camera_SeHuan[2][1] = (int16_t)((data[15]<< 8) | data[14]);
        Camera_SeHuanRxFlag = 1;
    }
}

/*
 *函数简介:摄像头接收回调函数
 *参数说明:无
 *返回类型:无
 *备注:在UART5空闲中断调用,用以解算数据
 */
void Camera_Callback(uint16_t Size)
{
	    // 1. 停止 DMA 并写入环形缓冲区
    HAL_UART_DMAStop(&huart3);
    Command_Write(MaixcamReceiveData, Size);

    // 2. 重新启动 DMA 接收（准备下一帧）
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, MaixcamReceiveData, MaixcamReceiveData_SIZE);
    __HAL_DMA_DISABLE_IT(&hdma_usart3_rx, DMA_IT_HT);

    // 3. 立刻解析环形缓冲区中所有完整的协议包
    uint8_t payload[32];
    uint8_t len;
    while ((len = Command_GetCommand(payload)) > 0)
    {
        Camera_DataProcess(payload, len);   // 内部判断 len==16 才处理
    }
}
