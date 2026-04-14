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
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//3：使用输出或输入函数控制GPIO口
//	GPIO_ResetBits(GPIOA,GPIO_Pin_0);			//输出低电平,LED亮
//	GPIO_SetBits(GPIOA,GPIO_Pin_0);				//输出高电平,LED灭
//	GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);	//写入单个引脚的值,设置指定端口的单个引脚为高电平(Bit_SET)或低电平(Bit_RESET)。

	while(1)
	{
		//LED闪烁，方式一
//		GPIO_ResetBits(GPIOA,GPIO_Pin_0);
//		Delay_ms(500);
//		GPIO_SetBits(GPIOA,GPIO_Pin_0);
//		Delay_ms(500);
		
		//LED闪烁，方式二
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_RESET);
//		Delay_ms(500);
//		GPIO_WriteBit(GPIOA,GPIO_Pin_0,Bit_SET);
//		Delay_ms(500);
		
		//LED闪烁，方式三
		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)0);	//这里需要强制类型转换为：(BitAction)0
		Delay_ms(500);
		GPIO_WriteBit(GPIOA,GPIO_Pin_0,(BitAction)1);
		Delay_ms(500);
	}
}
