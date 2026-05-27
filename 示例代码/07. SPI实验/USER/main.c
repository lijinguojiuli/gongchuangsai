//**********************************************07. SPI实验程序******************************
//*******************************************************************************************
//**注意：W25Q16不能持续的在主函数里面写，会导致芯片报废的。
//**所以测试程序只在初始化的时候 写 然后读出来。。。
#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
#include "lcd.h"
#include "usart.h"
#include "w25qxx.h"	 
 
static void Delay ( __IO uint32_t nCount )
{
  for ( ; nCount != 0; nCount -- );
}
const u8 TEXT_Buffer[]={"STM32 SPI TEST"};
#define SIZE sizeof(TEXT_Buffer)	
	
 int main(void)
 {	 
		u8 t=0;	
		u8 datatemp[SIZE];
		u32 FLASH_SIZE;	 
		delay_init(168);	    	 //延时函数初始化	  
		ILI9341_Init (); 
		ILI9341_GramScan ( 6 );	
		W25QXX_Init();
		delay_ms(500);	
		while(W25QXX_TYPE!=W25Q16)	
		{
				LCD_SetFont(&Font8x16);
				LCD_SetColors(RED,WHITE);
				ILI9341_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);	/* 清屏，显示全黑 */  
				ILI9341_DispStringLine_EN(LINE(10),"W25Q16 NO FOUND");
				delay_ms(500);
				ILI9341_DispStringLine_EN(LINE(11),"PLEASE CHECK");
				delay_ms(500);
		}
		W25QXX_Erase_Chip();
		
		FLASH_SIZE=2*1024*1024;	//FLASH 大小为2M字节
		W25QXX_Write((u8*)TEXT_Buffer,FLASH_SIZE-100,SIZE);
		ILI9341_DispStringLine_EN(LINE(8)," W25Q16  WRITE OK");
		delay_ms(500);
		W25QXX_Read(datatemp,FLASH_SIZE-100,SIZE);
		ILI9341_DispStringLine_EN(LINE(10),datatemp);
		delay_ms(500);	
		while(1)	
		{	

							
		} 
 }
 
 

