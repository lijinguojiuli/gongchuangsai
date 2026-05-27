//********************************实验2：按键输入控制LED***************************************
//***************************编写方式：采用库函数**********************************************
#include "led.h"
#include "delay.h"
#include "key.h"
#include "sys.h"
 int main(void)
 {
 		
	delay_init(168);	    	 //延时函数初始化	  
	LED_Init();		  		//初始化与LED连接的硬件接口
	KEY_Init();         	//初始化与按键连接的硬件接口				
	while(1)
	{
 		KEY_Scan();	//得到键值					   
	
			if(keyvalue==3)
			LED0=1;
			else
			LED0=0;
	}	 
}
 
