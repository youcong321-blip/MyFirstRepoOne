#include "stm32f10x.h"                  // Device header

/**
  * 函    数：PWM初始化
  * 参    数：无
  * 返 回 值：无
  */
void PWM_Init(void)
{	
	//1.开启时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);	//TIM2
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);	//GPIO
	
	//更改复用引脚，若要将PA15、PB3、PB4这三个引脚作为GPIO使用，则需要下面代码
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);	//AFIO,引脚重映射
//	GPIO_PinRemapConfig(GPIO_PartialRemap1_TIM2, ENABLE);	//部分重映射，将默认复用功能TIM2_CH1_ETR所在的PA0引脚复用到PA15
//	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);//将JTAG引脚失能，作为普通GPIO引脚使用。因为这里PA15还是JTAG调试引脚，所以要解除调试端口

	//使用GPIO_Init函数初始化GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//这里是使用定时器来控制引脚，所以就需要使用复用推挽输出，引脚控制权交给片上外设
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;	//若要重映射引脚，则改为Pin_15
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);	//将PA0引脚初始化为复用推挽输出

	//2.选择时基单元的时钟
	TIM_InternalClockConfig(TIM2);	//选择内部时钟
	//3.配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;					//计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 720 - 1;				//预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);             //将结构体变量交给TIM_TimeBaseInit，配置TIM2的时基单元
	
	TIM_ClearFlag(TIM2, TIM_FLAG_Update);	//清除 更新中断 标志位
	
	//3.初始化 输出比较单元
	//频率1K，占空比50%。则PSC=720，ARR+1=100，CCR=50
	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_OCStructInit(&TIM_OCInitStructure);	//给结构体赋初始值，防止未使用的结构体参数未被使用时出现错误
											//结构体初始化，若结构体没有完整赋值
											//则最好执行此函数，给结构体所有成员都赋一个默认值
											//避免结构体初值不确定的问题

	//之后只需要修改用到的参数值
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;	//设置输出比较的模式为PWM1，带N的参数都是高级定时器才需要使用的
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;	//设置输出比较的极性，输出极性，选择为高，若选择极性为低，则输出高低电平取反
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;	//设置输出使能
	TIM_OCInitStructure.TIM_Pulse = 0;	//设置CCR，初始的CCR值
	TIM_OC1Init(TIM2, &TIM_OCInitStructure);	//输出比较通道与GPIO口相对应，这里使用的是PA0端口的通道1
												//将结构体变量交给TIM_OC1Init，配置TIM2的输出比较通道1
	//6.启动定时器
	TIM_Cmd(TIM2, ENABLE);
}

//设置CCR寄存器的值，从而间接改变占空比
/**
  * 函    数：PWM设置CCR
  * 参    数：Compare 要写入的CCR的值，范围：0~100
  * 返 回 值：无
  * 注意事项：CCR和ARR共同决定占空比，此函数仅设置CCR的值，并不直接是占空比
  *           占空比Duty = CCR / (ARR + 1)
  */          
void PWM_SetCompare1(uint16_t Compare)
{
	TIM_SetCompare1(TIM2, Compare);	//设置CCR1的值
}
