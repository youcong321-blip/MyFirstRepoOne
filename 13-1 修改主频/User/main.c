#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"

/* 修改主频
在system_stm32f10x.c文件中的第106行选择对应的主频即可，其余注释
*/

int main(void)
{
	/*模块初始化*/
	OLED_Init();
	
	OLED_ShowString(1, 1, "SYSCLK:");
	OLED_ShowNum(1, 8, SystemCoreClock, 8);	//显示SystemCoreClock变量
											//SystemCoreClock的值表示当前的系统主频频率
	
	while(1)
	{
		OLED_ShowString(2, 1, "Running");	//闪烁Running，指示当前主循环运行的快慢
		Delay_ms(500);
		OLED_ShowString(2, 1, "       ");
		Delay_ms(500);
	}
}
