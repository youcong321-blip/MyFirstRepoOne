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
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	//2：使用GPIO_Init函数初始化GPIO
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStruct);
	
	while(1)
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(100);
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(100);
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(100);
		GPIO_SetBits(GPIOB, GPIO_Pin_12);
		Delay_ms(700);
	}
}
