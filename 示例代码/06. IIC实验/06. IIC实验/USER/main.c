//**********************************************06. iic实验程序******************************
//*******************************************************************************************
//**注意：24C02不能持续的在主函数里面写，会导致芯片报废的。
//**所以测试程序只在初始化的时候 写 然后读出来。。。

#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "lcd.h"
#include "usart.h"
#include "24cxx.h"	

static void Delay ( __IO uint32_t nCount )
{
  for ( ; nCount != 0; nCount -- );
	
}
const u8 TEXT_Buffer[]={"STM32 IIC TEST"};
#define SIZE sizeof(TEXT_Buffer)
	
 int main(void)
 {	 
		u8 t=0;	
		u8 datatemp[SIZE];
		delay_init(168);	    	 //延时函数初始化	  
		ILI9341_Init (); 
		ILI9341_GramScan ( 6 );	
		AT24CXX_Init();			//IIC初始化 
			 
		while(AT24CXX_Check())//检测不到24c02
		{
			LCD_SetFont(&Font8x16);
			LCD_SetColors(RED,WHITE);
			ILI9341_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);	/* 清屏，显示全黑 */  
			ILI9341_DispStringLine_EN(LINE(10),"24C02 NO FOUND");
			delay_ms(500);
			ILI9341_DispStringLine_EN(LINE(11),"PLEASE CHECK");
			delay_ms(500);
			
		}
		
		AT24CXX_Write(0,(u8*)TEXT_Buffer,SIZE);
		ILI9341_DispStringLine_EN(LINE(8),"24C02 WRITE OK");
		delay_ms(500);
		AT24CXX_Read(0,datatemp,SIZE);
		ILI9341_DispStringLine_EN(LINE(10),datatemp);
		delay_ms(500);	
		while(1)	
		{	

							
		} 
 }
 
 

