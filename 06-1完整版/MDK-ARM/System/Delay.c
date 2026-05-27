#include "Delay.h"

/*
 *函数简介:DWT初始化
 *参数说明:无
 *返回类型:无
 *备注:无
 */
void DWT_Init(void)
{
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk)) {
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    }
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;
}

/*
 *函数简介:微秒级延时
 *参数说明:延时时长,单位us
 *返回类型:无
 *备注:参数范围:0~4294967295
 */
void Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (SystemCoreClock / 1000000U);
    while ((DWT->CYCCNT - start) < ticks);
}

/*
 *函数简介:毫秒级延时
 *参数说明:延时时长,单位ms
 *返回类型:无
 *备注:参数范围:0~4294967295
 */
void Delay_ms(uint32_t ms)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = ms * (SystemCoreClock / 1000U);
    while ((DWT->CYCCNT - start) < ticks);
}
 
/*
 *函数简介:秒级延时
 *参数说明:延时时长,单位s
 *返回类型:无
 *备注:参数范围:0~4294967295
 */
void Delay_s(uint32_t s)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = s * SystemCoreClock;
    while ((DWT->CYCCNT - start) < ticks);
}
