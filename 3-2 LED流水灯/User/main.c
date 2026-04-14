#include "stm32f10x.h"                  // Device header
#include "Delay.h"

/*
操作STM32的GPIO需要3个步骤：
1：使用RCC开启GPIO时钟
2：使用GPIO_Init函数初始化GPIO
3：使用输出或输入函数控制GPIO口
这里总共设计了RCC和GPIO两个外设
*/

int main(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	//1：使用RCC开启GPIO时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	//2：使用GPIO_Init函数初始化GPIO
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_All;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//3：使用输出或输入函数控制GPIO口
//	GPIO_ResetBits(GPIOA,GPIO_Pin_0);			//输出低电平,LED亮
//	GPIO_SetBits(GPIOA,GPIO_Pin_0);				//输出高电平,LED灭
//	GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);	//写入单个引脚的值,设置指定端口的单个引脚为高电平(Bit_SET)或低电平(Bit_RESET)。

	while(1)
	{
//		uint16_t LEDArr[8]={0x0001,0x0002,0x0004,0x0008,0x0010,0x0020,0x0040,0x0080};
//		
//		GPIO_Write(GPIOA,~LEDArr[0]);	//0000 0000 0000 0001,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[1]);	//0000 0000 0000 0010,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[2]);	//0000 0000 0000 0100,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[3]);	//0000 0000 0000 1000,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[4]);	//0000 0000 0001 0000,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[5]);	//0000 0000 0010 0000,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[6]);	//0000 0000 0100 0000,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
//		GPIO_Write(GPIOA,~LEDArr[7]);	//0000 0000 1000 0000,对应PA0~PA15端口，低电平点亮
//		Delay_ms(100);
		
		uint16_t i;
		for(i=0;i<8;i++)
		{
			GPIO_Write(GPIOA,~(0x0001<<i));
			Delay_ms(100);
		}
	}
}
