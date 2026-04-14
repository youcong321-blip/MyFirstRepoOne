#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"


int main(void)
{
	/*模块初始化*/
	OLED_Init();
	Key_Init();
	
	OLED_ShowString(1, 1, "WWDG TEST");
	/*判断复位信号来源*/
	if (RCC_GetFlagStatus(RCC_FLAG_WWDGRST) == SET)	//如果是独立看门狗复位
	{
		OLED_ShowString(2, 1, "WWDGRST");			//OLED闪烁WWDGRST字符串
		Delay_ms(500);
		OLED_ShowString(2, 1, "       ");
		Delay_ms(100);
		
		RCC_ClearFlag();							//清除标志位
	}
	else											//否则，即为其他复位
	{
		OLED_ShowString(3, 1, "RST");				//OLED闪烁RST字符串
		Delay_ms(500);
		OLED_ShowString(3, 1, "   ");
		Delay_ms(100);
	}
	
	/*初始化窗口看门狗*/
	//1.开启时钟，窗口看门狗需要PCLK1时钟，来自APB1
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_WWDG, ENABLE);
	//2.设置预分频和窗口值
	/*
	超时时间 T_WWDG = T_PCLK1 * 4096 * WDGTB预分频系数 * (T[5:0] + 1)		T[5:0]:重装值
	窗口时间 T_WIN = T_PCLK1 * 4096 * WDGTB预分频系数 * (T[5:0] - W[5:0])	W[5:0]:窗口值
	T_PCLK1 = 1 / F_PCLK1
	*/
	//这里设置 超时时间 = 50ms，窗口时间 = 30ms，所以预分频只能选择WDGTB = 3，预分频系数=2^3=8，计算可得重装值=54，窗口值=21
	WWDG_SetPrescaler(WWDG_Prescaler_8);
	WWDG_SetWindowValue(0x40 | 21);		//窗口时间30ms，超时时间50ms
	//3.使能看门狗
	WWDG_Enable(0x40 | 54);		//这里0x40是第6位的值，也就是溢出位，小于0x40时（即0x3F）就会复位

	while(1)
	{	
		Key_GetNum();								//调用阻塞式的按键扫描函数，模拟主循环卡死
		
//		OLED_ShowString(4, 1, "FEED");				//OLED闪烁FEED字符串
//		Delay_ms(20);								//喂狗间隔为200+600=800ms
//		OLED_ShowString(4, 1, "    ");
//		Delay_ms(20);
		
		Delay_ms(49);		//测试，过快喂狗，使用30,31,49,50ms时间进行测试
		
		//窗口时间30ms，超时时间50ms，所以主循环中喂狗周期为30~50ms内
		WWDG_SetCounter(0x40 | 54);					//重装计数器，喂狗
	}
}
