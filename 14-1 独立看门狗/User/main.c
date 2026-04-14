#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"


int main(void)
{
	/*模块初始化*/
	OLED_Init();
	Key_Init();
	
	OLED_ShowString(1, 1, "IWDG TEST");
	/*判断复位信号来源*/
	if (RCC_GetFlagStatus(RCC_FLAG_IWDGRST) == SET)	//如果是独立看门狗复位
	{
		OLED_ShowString(2, 1, "IWDGRST");			//OLED闪烁IWDGRST字符串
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
	
	/*初始化独立看门狗*/
	//1.开启LSI时钟，这里不需要手动写，因为软件或硬件开启看门狗，会强制开启LSI时钟
	//2.解除写保护，使其可以对 预分频 和 重装值 寄存器进行写入
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);	//独立看门狗写使能
	//3.配置预分频和重装值，这里选择1000ms为IWDG超时时间，所以选择16分频，误差会更小，所以重装值为2500-1
	IWDG_SetPrescaler(IWDG_Prescaler_16);	//超时时间 T_IWDG = T_LSI * 预分频系数 * (RL + 1)  RL:重装值，T_LSI: 1/F_LSI
	IWDG_SetReload(2499);					//设置重装值为2499，独立看门狗的超时时间为1000ms
	//4.启动看门狗前先喂一次狗，这样启动后的第一个喂狗周期就是 1000ms
	IWDG_ReloadCounter();					//重装计数器，喂狗
	//5.启动看门狗，使能
	IWDG_Enable();	//喂狗和使能时会在键寄存器中写入0x5555(解除写保护)之外的值，这样就顺便给寄存器写保护了，之后就不要手动写保护了
	
	while(1)
	{	
		Key_GetNum();								//调用阻塞式的按键扫描函数，模拟主循环卡死
		
		IWDG_ReloadCounter();						//重装计数器，喂狗
		
		OLED_ShowString(4, 1, "FEED");				//OLED闪烁FEED字符串
		Delay_ms(200);								//喂狗间隔为200+600=800ms
		OLED_ShowString(4, 1, "    ");
		Delay_ms(600);
	
//		Delay_ms(997);		//测试。这里996之前不复位，997及以后会产生看门狗复位，是因为LSI时钟误差
	}
}
