#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "AD.h"

uint16_t AD0, AD1, AD2, AD3;	//定义AD值变量

int main(void)
{
	/*模块初始化*/
	OLED_Init();
	AD_Init();
	
	OLED_ShowString(1, 1, "AD0:");
	OLED_ShowString(2, 1, "AD1:");
	OLED_ShowString(3, 1, "AD2:");
	OLED_ShowString(4, 1, "AD3:");
	
	while(1)
	{
		//ADC连续扫描+DMA循环转运时注释下行代码
//		AD_GetValue();  ADC单次扫描+DMA单次转运
		
		OLED_ShowNum(1, 5, AD_Value[0], 4);				//显示通道0的转换结果AD0
		OLED_ShowNum(2, 5, AD_Value[1], 4);				//显示通道1的转换结果AD1
		OLED_ShowNum(3, 5, AD_Value[2], 4);				//显示通道2的转换结果AD2
		OLED_ShowNum(4, 5, AD_Value[3], 4);				//显示通道3的转换结果AD3
		
		Delay_ms(100);			//延时100ms，手动增加一些转换的间隔时间
	}
}
