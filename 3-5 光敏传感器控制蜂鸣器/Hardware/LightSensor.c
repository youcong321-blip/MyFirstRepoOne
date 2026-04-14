#include "stm32f10x.h"                  // Device header

/*
操作STM32的GPIO需要3个步骤：
1：使用RCC开启GPIO时钟
2：使用GPIO_Init函数初始化GPIO
3：使用输出或输入函数控制GPIO口
这里总共设计了RCC和GPIO两个外设
*/

/**
  * 函    数：光敏传感器初始化
  * 参    数：无
  * 返 回 值：无
  */
void LightSensor_Init(void)
{
	//1：使用RCC开启GPIOB时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	//2：使用GPIO_Init函数初始化GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	/*设置GPIO初始化后的默认电平*/
	GPIO_Init(GPIOB, &GPIO_InitStructure);	//将PB13引脚初始化为推挽输出
}

/**
  * 函    数：获取当前光敏传感器输出的高低电平
  * 参    数：无
  * 返 回 值：光敏传感器输出的高低电平，范围：0/1
  */
uint8_t LightSensor_Get(void)
{
	return GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13);		//返回PB13输入寄存器的状态
}


