#include "oled_242.h"
#include "oledfont_242.h" 

// 显存（与原来相同）
uint8_t OLED242_GRAM[144][8];

// --------------------- 底层 SPI 发送 ---------------------
void OLED242_WR_Byte(uint8_t dat, uint8_t cmd)
{
    if(cmd == OLED242_DATA) OLED242_DC_Set();
    else                    OLED242_DC_Clr();

    OLED242_CS_Clr();

    for(uint8_t i = 0; i < 8; i++)
    {
        OLED242_SCK_Clr();
        if(dat & 0x80) OLED242_SDA_Set();
        else           OLED242_SDA_Clr();
        OLED242_SCK_Set();
        dat <<= 1;
    }

    OLED242_CS_Set();
    OLED242_DC_Set();   // 恢复 DC 为高
}

/**
  * 函    数：更新显存到屏幕
  * 参    数：无
  * 返 回 值：无
  */
void OLED242_Update(void)
{
    for(uint8_t i = 0; i < 8; i++)
    {
        OLED242_WR_Byte(0xB0 + i, OLED242_CMD); // 页地址
        OLED242_WR_Byte(0x00, OLED242_CMD);     // 低列地址
        OLED242_WR_Byte(0x10, OLED242_CMD);     // 高列地址
        for(uint8_t n = 0; n < 128; n++)
            OLED242_WR_Byte(OLED242_GRAM[n][i], OLED242_DATA);
    }
}

// --------------------- 清屏 ---------------------
void OLED242_Clear(void)
{
    for(uint8_t i = 0; i < 8; i++)
        for(uint8_t n = 0; n < 128; n++)
            OLED242_GRAM[n][i] = 0;
    OLED242_Update();
}

// --------------------- 画点 ---------------------
void OLED242_DrawPoint(uint8_t x, uint8_t y, uint8_t t)
{
    uint8_t i = y / 8;
    uint8_t m = y % 8;
    uint8_t n = 1 << m;
    if(t) OLED242_GRAM[x][i] |= n;
    else  OLED242_GRAM[x][i] &= ~n;
}

// --------------------- 显示字符（支持 6x8, 6x12, 8x16, 12x24） ---------------------
void OLED242_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size1, uint8_t mode)
{
    uint8_t i, m, temp, size2, chr1;
    uint8_t x0 = x, y0 = y;
    if(size1 == 8) size2 = 6;
    else size2 = (size1/8 + ((size1%8)?1:0)) * (size1/2);
    chr1 = chr - ' ';
    for(i = 0; i < size2; i++)
    {
        if(size1 == 8)      temp = asc2_0806[chr1][i];
        else if(size1 == 12)temp = asc2_1206[chr1][i];
        else if(size1 == 16)temp = asc2_1608[chr1][i];
        else if(size1 == 24)temp = asc2_2412[chr1][i];
        else return;
        for(m = 0; m < 8; m++)
        {
            if(temp & 0x01) OLED242_DrawPoint(x, y, mode);
            else            OLED242_DrawPoint(x, y, !mode);
            temp >>= 1;
            y++;
        }
        x++;
        if((size1 != 8) && ((x - x0) == size1/2))
        {
            x = x0;
            y0 = y0 + 8;
        }
        y = y0;
    }
}

// --------------------- 显示字符串 ---------------------
void OLED242_ShowString(uint8_t x, uint8_t y, uint8_t *chr, uint8_t size1, uint8_t mode)
{
    while((*chr >= ' ') && (*chr <= '~'))
    {
        OLED242_ShowChar(x, y, *chr, size1, mode);
        if(size1 == 8) x += 6;
        else x += size1/2;
        chr++;
    }
}

// --------------------- 显示数字 ---------------------
uint32_t OLED242_Pow(uint8_t m, uint8_t n)
{
    uint32_t result = 1;
    while(n--) result *= m;
    return result;
}

void OLED242_ShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len, uint8_t size1, uint8_t mode)
{
    uint8_t t, temp, m = 0;
    if(size1 == 8) m = 2;
    for(t = 0; t < len; t++)
    {
        temp = (num / OLED242_Pow(10, len-t-1)) % 10;
        OLED242_ShowChar(x + (size1/2 + m)*t, y, temp + '0', size1, mode);
    }
}

// --------------------- 显示图片 ---------------------
void OLED242_ShowPicture(uint8_t x, uint8_t y, uint8_t sizex, uint8_t sizey, uint8_t BMP[], uint8_t mode)
{
    uint16_t j = 0;
    uint8_t i, n, temp, m;
    uint8_t x0 = x, y0 = y;
    sizey = sizey / 8 + ((sizey % 8) ? 1 : 0);
    for(n = 0; n < sizey; n++)
    {
        for(i = 0; i < sizex; i++)
        {
            temp = BMP[j++];
            for(m = 0; m < 8; m++)
            {
                if(temp & 0x01) OLED242_DrawPoint(x, y, mode);
                else            OLED242_DrawPoint(x, y, !mode);
                temp >>= 1;
                y++;
            }
            x++;
            if((x - x0) == sizex)
            {
                x = x0;
                y0 = y0 + 8;
            }
            y = y0;
        }
    }
}

/**
  * 函    数：2.42寸OLED初始化
  * 参    数：无
  * 返 回 值：无
  */
void OLED242_Init(void)
{
    // 复位
    OLED242_RST_Clr();
//    HAL_Delay(10);
    OLED242_RST_Set();
//    HAL_Delay(10);

    // 初始化命令序列（与原来完全相同）
    OLED242_WR_Byte(0xFD, OLED242_CMD);
    OLED242_WR_Byte(0x12, OLED242_CMD);
    OLED242_WR_Byte(0xAE, OLED242_CMD);
    OLED242_WR_Byte(0xD5, OLED242_CMD);
    OLED242_WR_Byte(0xA0, OLED242_CMD);
    OLED242_WR_Byte(0xA8, OLED242_CMD);
    OLED242_WR_Byte(0x3F, OLED242_CMD);
    OLED242_WR_Byte(0xD3, OLED242_CMD);
    OLED242_WR_Byte(0x00, OLED242_CMD);
    OLED242_WR_Byte(0x40, OLED242_CMD);
    OLED242_WR_Byte(0xA1, OLED242_CMD);
    OLED242_WR_Byte(0xC8, OLED242_CMD);
    OLED242_WR_Byte(0xDA, OLED242_CMD);
    OLED242_WR_Byte(0x12, OLED242_CMD);
    OLED242_WR_Byte(0x81, OLED242_CMD);
    OLED242_WR_Byte(0x7F, OLED242_CMD);
    OLED242_WR_Byte(0xD9, OLED242_CMD);
    OLED242_WR_Byte(0x82, OLED242_CMD);
    OLED242_WR_Byte(0xDB, OLED242_CMD);
    OLED242_WR_Byte(0x34, OLED242_CMD);
    OLED242_WR_Byte(0xA4, OLED242_CMD);
    OLED242_WR_Byte(0xA6, OLED242_CMD);
    OLED242_Clear();
    OLED242_WR_Byte(0xAF, OLED242_CMD);
}

/**
  * 函    数：显示小任务码（12x24 大字体，居中）
  * 参    数：任务码数组
  * 返 回 值：无
  */
void OLED_ShowSmallTestNum(char *String)
{
    uint8_t x = 22;          // 水平居中（128 - 7*12 = 44，一半为22）
    uint8_t y = 20;          // 垂直居中（64 - 24 = 40，一半为20）
    uint8_t size1 = 24;      // 12x24 字体
    uint8_t mode = 1;        // 正常显示

    while(*String != '\0')
    {
        OLED242_ShowChar(x, y, *String, size1, mode);
        x += 12;
        String++;
    }
}

// 显示一个 18x36 的大字符（逐行式，高位在前）
// 显示一个 18x36 的大字符（逐行式，高位在前）
static void OLED242_ShowChar_18x36(uint8_t x, uint8_t y, char chr)
{
    uint8_t idx;
    if (chr >= '0' && chr <= '9')
        idx = 16 + (chr - '0');   // '0' -> 16, '1' -> 17 ...
    else if (chr == '+')
        idx = 11;
    else if (chr == '-')
        idx = 13;
    else
        return;

    const unsigned char *p = asc2_1836[idx];   // 108 字节

    // 逐行绘制：共 36 行
    for (uint8_t row = 0; row < 36; row++)
    {
        uint8_t page = (y + row) / 8;          // 页地址 (0~7)
        uint8_t bit  = (y + row) % 8;          // 页内位偏移
        uint8_t col = x;
        // 当前行的 3 字节数据（18 像素）
        uint8_t b0 = p[row * 3];
        uint8_t b1 = p[row * 3 + 1];
        uint8_t b2 = p[row * 3 + 2];

        // 处理 18 个像素，从高位到低位（逐行式，高位在前）
        for (uint8_t i = 0; i < 18; i++)
        {
            uint8_t bit_val;
            if (i < 8)
				bit_val = (b0 >> i) & 0x01;
			else if (i < 16)
				bit_val = (b1 >> (i - 8)) & 0x01;
			else
				bit_val = (b2 >> (i - 16)) & 0x01;

            if (bit_val)
                OLED242_GRAM[col][page] |= (1 << bit);
            else
                OLED242_GRAM[col][page] &= ~(1 << bit);
            col++;
        }
    }
}

/**
  * 函    数：显示任务码（18x36 大字体，自动居中）
  * 参    数：任务码数组
  * 返 回 值：无
  */
void OLED_ShowTestNum(char *String)
{
    uint8_t len = 0;
    while (String[len] != '\0') len++;
    if (len == 0) return;

    uint8_t total_width = len * 18;                     // 总宽度
    uint8_t start_x = (128 - total_width) / 2;          // 水平居中
    uint8_t start_y = (64 - 36) / 2;                    // 垂直居中 = 14

    for (uint8_t i = 0; i < len; i++)
    {
        OLED242_ShowChar_18x36(start_x + i * 18, start_y, String[i]);
    }
}
