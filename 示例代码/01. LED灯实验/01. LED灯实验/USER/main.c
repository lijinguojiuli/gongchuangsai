//*********************实验1：LED灯实验***********************************************
//****************程序编写方式 采样库函数方式*****************************************
#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"

 int main(void)
 {	
	delay_init(168);	    //延时函数初始化	  
	LED_Init();		  	//初始化与LED连接的硬件接口
	while(1)
	{ 
//			GPIO_SetBits(GPIOA,GPIO_Pin_8);  
//			delay_ms(500);  		       
//			GPIO_ResetBits(GPIOA,GPIO_Pin_8);	   
//			delay_ms(500);        
	}
 }
