#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "MyDMA.h"

const uint8_t Data_A[] = {0x01, 0x02, 0x03, 0x04};			//定义测试数组Data_A，为数据源(如果是Flash中的数据转运到SRAM，则需要加const表示数据保存在Flash中)
uint8_t Data_B[] = {0, 0, 0, 0};							//定义测试数组Data_B，为数据目的地

int main(void)
{
	/*模块初始化*/
	OLED_Init();
	MyDMA_Init((uint32_t)Data_A, (uint32_t)Data_B, 4);		//DMA初始化，把源数组和目的数组的地址传入
	
	/*显示静态字符串*/
	OLED_ShowString(1, 1, "DataA");
	OLED_ShowString(3, 1, "DataB");
	
	/*显示数组的首地址*/
	OLED_ShowHexNum(1, 8, (uint32_t)Data_A, 8);
	OLED_ShowHexNum(3, 8, (uint32_t)Data_B, 8);
	
	OLED_ShowHexNum(2, 1, Data_A[0], 2);
	OLED_ShowHexNum(2, 4, Data_A[1], 2);
	OLED_ShowHexNum(2, 7, Data_A[2], 2);
	OLED_ShowHexNum(2, 10, Data_A[3], 2);
	OLED_ShowHexNum(4, 1, Data_B[0], 2);
	OLED_ShowHexNum(4, 4, Data_B[1], 2);
	OLED_ShowHexNum(4, 7, Data_B[2], 2);
	OLED_ShowHexNum(4, 10, Data_B[3], 2);
	
	while(1)
	{
//		Data_A[0] ++;		//变换测试数据，如果是Flash转运到SRAM，则数据不可改变
//		Data_A[1] ++;
//		Data_A[2] ++;
//		Data_A[3] ++;
		
		OLED_ShowHexNum(2, 1, Data_A[0], 2);		//显示数组Data_A
		OLED_ShowHexNum(2, 4, Data_A[1], 2);
		OLED_ShowHexNum(2, 7, Data_A[2], 2);
		OLED_ShowHexNum(2, 10, Data_A[3], 2);
		OLED_ShowHexNum(4, 1, Data_B[0], 2);		//显示数组Data_B
		OLED_ShowHexNum(4, 4, Data_B[1], 2);
		OLED_ShowHexNum(4, 7, Data_B[2], 2);
		OLED_ShowHexNum(4, 10, Data_B[3], 2);
		
		Delay_ms(1000);				//延时1s，观察转运前的现象
		
		MyDMA_Transfer();			//使用DMA转运数组，从Data_A转运到Data_B
		
		OLED_ShowHexNum(2, 1, Data_A[0], 2);		//显示数组Data_A
		OLED_ShowHexNum(2, 4, Data_A[1], 2);
		OLED_ShowHexNum(2, 7, Data_A[2], 2);
		OLED_ShowHexNum(2, 10, Data_A[3], 2);
		OLED_ShowHexNum(4, 1, Data_B[0], 2);		//显示数组Data_B
		OLED_ShowHexNum(4, 4, Data_B[1], 2);
		OLED_ShowHexNum(4, 7, Data_B[2], 2);
		OLED_ShowHexNum(4, 10, Data_B[3], 2);
		
		Delay_ms(1000);				//延时1s，观察转运后的现象
	}
}
