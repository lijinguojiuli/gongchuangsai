#include "QR.h"

#define QR_RX_BUF_SIZE      128     // DMA 接收缓冲大小
#define QR_BUFFER_SIZE      256     // 环形缓冲区大小
#define COMMAND_MIN_LENGTH  7       // 最小包长：AA + Len + 1字节数据 + CRC32

/* ========== 独立的环形缓冲区 ========== */
static uint8_t QR_Buffer[QR_BUFFER_SIZE];
static uint8_t QR_ReadIdx  = 0;
static uint8_t QR_WriteIdx = 0;

/* ========== DMA 接收缓冲 ========== */
static uint8_t QR_RxBuf[QR_RX_BUF_SIZE];

/* ========== 全局变量定义 ========== */
uint8_t QR_RxFlag       = 0;
uint8_t QR_TaskCode[8]  = {0};

/* ========== CRC32 表与计算（与 Camera 模块完全一致） ========== */
static uint32_t crc32_table[256];
static uint8_t  crc32_table_ok = 0;

static void crc32_init(void) {
    if (crc32_table_ok) return;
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
    crc32_table_ok = 1;
}

static uint32_t crc32_calc(const uint8_t *data, uint8_t len) {
    crc32_init();
    uint32_t crc = 0xFFFFFFFF;
    for (uint8_t i = 0; i < len; i++) {
        crc = (crc >> 8) ^ crc32_table[(crc ^ data[i]) & 0xFF];
    }
    return ~crc;
}

/* ========== 环形缓冲区操作 ========== */
static uint8_t Buf_GetLength(void) {
    return (QR_WriteIdx + QR_BUFFER_SIZE - QR_ReadIdx) % QR_BUFFER_SIZE;
}

static uint8_t Buf_GetRemain(void) {
    return QR_BUFFER_SIZE - Buf_GetLength();
}

static void Buf_Write(const uint8_t *data, uint8_t len) {
    if (Buf_GetRemain() < len) return;  // 空间不足则丢弃
    if (QR_WriteIdx + len <= QR_BUFFER_SIZE) {
        memcpy(QR_Buffer + QR_WriteIdx, data, len);
        QR_WriteIdx += len;
    } else {
        uint8_t first = QR_BUFFER_SIZE - QR_WriteIdx;
        memcpy(QR_Buffer + QR_WriteIdx, data, first);
        memcpy(QR_Buffer, data + first, len - first);
        QR_WriteIdx = len - first;
    }
}

static void Buf_Skip(uint8_t n) {
    QR_ReadIdx = (QR_ReadIdx + n) % QR_BUFFER_SIZE;
}

/* ========== 从环形缓冲区提取一个 CRC 校验正确的包 ========== */
static uint8_t Command_GetCommand(uint8_t *payload) {
    while (Buf_GetLength() >= COMMAND_MIN_LENGTH) {
        // 1. 找包头 0xAA
        if (QR_Buffer[QR_ReadIdx] != 0xAA) {
            Buf_Skip(1);
            continue;
        }

        // 2. 读包长
        uint8_t pkt_len = QR_Buffer[(QR_ReadIdx + 1) % QR_BUFFER_SIZE];
        if (pkt_len < COMMAND_MIN_LENGTH || pkt_len > QR_BUFFER_SIZE) {
            Buf_Skip(1);
            continue;
        }

        // 3. 缓冲区数据不够一个完整包
        if (Buf_GetLength() < pkt_len) return 0;

        // 4. 将完整包复制到临时数组
        uint8_t temp[QR_BUFFER_SIZE];
        if (QR_ReadIdx + pkt_len <= QR_BUFFER_SIZE) {
            memcpy(temp, QR_Buffer + QR_ReadIdx, pkt_len);
        } else {
            uint8_t first = QR_BUFFER_SIZE - QR_ReadIdx;
            memcpy(temp, QR_Buffer + QR_ReadIdx, first);
            memcpy(temp + first, QR_Buffer, pkt_len - first);
        }

        // 5. 计算 CRC（对除了末尾 4 字节之外的全部数据）
        uint32_t calc_crc = crc32_calc(temp, pkt_len - 4);

        // 6. 提取包内 CRC（小端）
        uint32_t recv_crc = (uint32_t)temp[pkt_len-4] |
                           ((uint32_t)temp[pkt_len-3] << 8) |
                           ((uint32_t)temp[pkt_len-2] << 16) |
                           ((uint32_t)temp[pkt_len-1] << 24);

        // 7. 校验失败则跳过当前包头
        if (calc_crc != recv_crc) {
            Buf_Skip(1);
            continue;
        }

        // 8. 提取有效载荷（从 temp[2] 开始，长度 = pkt_len - 6）
        uint8_t data_len = pkt_len - 6;
        for (uint8_t i = 0; i < data_len; i++) {
            payload[i] = temp[2 + i];
        }

        // 9. 从环形缓冲区移除该包
        Buf_Skip(pkt_len);
        return data_len;
    }
    return 0;
}

/* ========== 任务码解析 ========== */
static void QR_ParsePayload(uint8_t *data, uint8_t len) {
    if (len < 7) return;
    if (data[0] > '0' && data[3] == '+') {
        Test[0] = data[0];
        Test[1] = data[1];
        Test[2] = data[2];
        Test[3] = data[3];
        Test[4] = data[4];
        Test[5] = data[5];
        Test[6] = data[6];
        Test[7] = '\0';
        QR_RxFlag = 1;
    }
}

/* ========== 处理环形缓冲区中的所有完整包 ========== */
static void QR_Process(void) {
    uint8_t payload[32];
    uint8_t len;
    while ((len = Command_GetCommand(payload)) > 0) {
        QR_ParsePayload(payload, len);
    }
}

/*
 *函数简介:二维码模块初始化（HAL库，仅接收，DMA+空闲中断）
 *参数说明:无
 *返回类型:无
 *备注:使用 huart5（UART5），已在 CubeMX 中配置好
 */
void QR_Init(void)
{
    // 启动 DMA 空闲中断接收（与 Camera 模块调用方式完全相同）
    HAL_UARTEx_ReceiveToIdle_DMA(&huart5, QR_RxBuf, QR_RX_BUF_SIZE);
    // 禁止半满中断，仅保留空闲中断
    __HAL_DMA_DISABLE_IT(&hdma_uart5_rx, DMA_IT_HT);
}

/*
 *函数简介:二维码模块扫描任务码
 *参数说明:无
 *返回类型:无
 *备注:如果任务码数组中有任务码则会跳过扫描
 */
void QR_Scan(void)
{
	if(Test[0]!=0)return;
	
	while(1)
	{
		if(Test[0]!=0)break;
	}
}

/*
 *函数简介:接收空闲中断回调（由 HAL_UARTEx_RxEventCallback 调用）
 *参数说明:Size : 本次 DMA 接收到的字节数
 *返回类型:无
 *备注:模仿 Camera 的做法，在回调中写环形缓冲区并解析
 */
void QR_Callback(uint16_t Size)
{
    if (Size == 0) return;
    
    // 如果已经收到任务码，可选择停止接收（这里保留继续接收，主程序自行判断 QR_RxFlag）
    // if (QR_RxFlag) return;

    // 1. 停止 DMA，把收到的数据写入环形缓冲区
    HAL_UART_DMAStop(&huart5);
    Buf_Write(QR_RxBuf, Size);

    // 2. 重新启动 DMA 接收（准备下一帧）
    HAL_UARTEx_ReceiveToIdle_DMA(&huart5, QR_RxBuf, QR_RX_BUF_SIZE);
    __HAL_DMA_DISABLE_IT(&hdma_uart5_rx, DMA_IT_HT);

    // 3. 立刻解析环形缓冲区中所有完整的协议包
    QR_Process();
}
