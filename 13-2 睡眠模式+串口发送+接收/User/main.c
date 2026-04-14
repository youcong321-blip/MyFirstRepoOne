#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"

uint8_t RxData;

int main(void)
{
	/*模块初始化*/
	OLED_Init();
	OLED_ShowString(1, 1, "RxData:");
	
	Serial_Init();	//串口初始化

	while(1)
	{
		if (Serial_GetRxFlag() == 1)			//检查串口接收数据的标志位
		{
			RxData = Serial_GetRxData();		//获取串口接收的数据
			Serial_SendByte(RxData);			//串口将收到的数据回传回去，用于测试
			OLED_ShowHexNum(1, 8, RxData, 2);	//显示串口接收的数据
		}
		OLED_ShowString(2, 1, "Runing");
		Delay_ms(100);
		OLED_ShowString(2, 1, "      ");
		Delay_ms(100);
		
		//使用睡眠模式（需配置寄存器：SLEEPDEEP = 0，SLEEPONEXIT = 0，立刻睡眠）
		__WFI();	//中断唤醒 睡眠模式。执行WFI指令，CPU睡眠，并等待中断唤醒
//		__WFE();	//事件唤醒 睡眠模式
	}
}
