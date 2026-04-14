#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "LED.h"
#include "Key.h"

uint8_t KeyNum;	//定义用于接收按键键码的变量

int main(void)
{
	/*模块初始化*/
	LED_Init();
	Key_Init();
	while(1)
	{
//		LED1_ON();
//		LED2_OFF();
//		Delay_ms(500);
//		LED1_OFF();
//		LED2_ON();
//		Delay_ms(500);
		
		KeyNum = Key_GetNum();
		if(KeyNum==1)
		{
			LED1_Turn();	//LED1翻转
		}
		if(KeyNum==2)
		{
			LED2_Turn();	//LED2翻转
		}
	}
}
