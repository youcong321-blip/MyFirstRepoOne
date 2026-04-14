#include "stm32f10x.h"                  // Device header

/*
操作STM32的GPIO需要3个步骤：
1：使用RCC开启GPIO时钟
2：使用GPIO_Init函数初始化GPIO
3：使用输出或输入函数控制GPIO口
这里总共设计了RCC和GPIO两个外设
*/

/**
  * 函    数：Buzzer初始化
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_Init(void)
{
	//1：使用RCC开启GPIOB时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//2：使用GPIO_Init函数初始化GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	/*设置GPIO初始化后的默认电平*/
	GPIO_Init(GPIOB, &GPIO_InitStructure);	//将PB12引脚初始化为推挽输出
	
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/**
  * 函    数：Buzzer开启
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_ON(void)
{
	GPIO_ResetBits(GPIOB, GPIO_Pin_12);
}

/**
  * 函    数：Buzzer关闭
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_OFF(void)
{
	GPIO_SetBits(GPIOB, GPIO_Pin_12);
}

/**
  * 函    数：Buzzer状态翻转
  * 参    数：无
  * 返 回 值：无
  */
void Buzzer_Turn(void)
{
	if (GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_12) == 0)		//获取输出寄存器的状态，如果当前引脚输出低电平
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_12);					//则设置PB12引脚为高电平
	}
	else													//否则，即当前引脚输出高电平
	{
		GPIO_ResetBits(GPIOB, GPIO_Pin_12);					//则设置PB12引脚为低电平
	}
}
