#include "stm32f10x.h"                  // Device header

uint16_t CountSensor_Count;	//全局变量，用于计数
/**
  * 函    数：计数传感器初始化
  * 参    数：无
  * 返 回 值：无
  */
void CountSensor_Init(void)
{
	/*
	外部中断信号从：GPIO->AFIO->EXTI->NVIC->CPU
	*/
	
	//1.配置时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);	//开启GPIOB外设时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);	//开启AFIO外设时钟，外部中断必须开启AFIO的时钟
	//EXTI和NVIC 外设的时钟一直开着，不需要我们打开。NVIC是内核外设，内核外设都不需要开启时钟
	
	//2.配置GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;	//EXTI外设需要浮空或上拉或下拉输入，这里使用上拉
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);	/*设置GPIO初始化后的默认电平*/
	
	//3.配置AFIO外设，AFIO选择中断引脚
	//AFIO的第14个数据选择器被拨好；输入端为GPIOB外设，对应14号引脚；输出端固定连接EXTI的第14个中断线路
	//将外部中断的14号线映射到GPIOB，即选择PB14为外部中断引脚
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB, GPIO_PinSource14);
	
	//4.配置EXTI外设
	EXTI_InitTypeDef EXTI_InitStructure;						//定义结构体变量
	EXTI_InitStructure.EXTI_Line = EXTI_Line14;					//选择配置外部中断的14号线
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;					//指定外部中断线使能
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;			//指定外部中断线为中断模式
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;		//指定外部中断线为下降沿触发
	EXTI_Init(&EXTI_InitStructure);								//将结构体变量交给EXTI_Init，配置EXTI外设

	
	//5.配置NVIC
	/*优先级分组为2，分组方式整个芯片只能使用一种，分组的代码整个工程只需要执行一次，
	如果在模块中进行分组，那需要确保每个模块分组选择同一个。或者把分组代码放在主函数的最开始，这样模块内不需要分组*/
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);	//配置NVIC为分组2
													//即抢占优先级范围：0~3，响应优先级范围：0~3
													//此分组配置在整个工程中仅需调用一次
													//若有多个中断，可以把此代码放在main函数内，while循环之前
													//若调用多次配置分组的代码，则后执行的配置会覆盖先执行的配置

	/*NVIC配置*/
	NVIC_InitTypeDef NVIC_InitStructure;						//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;		//选择配置NVIC的EXTI15_10线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	//指定NVIC线路的抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;			//指定NVIC线路的响应优先级为1
	NVIC_Init(&NVIC_InitStructure);								//将结构体变量交给NVIC_Init，配置NVIC外设
}

/**
  * 函    数：获取计数传感器的计数值
  * 参    数：无
  * 返 回 值：计数值，范围：0~65535
  */
uint16_t CountSensor_Get(void)
{
	return CountSensor_Count;
}

/*
1.
中断函数，在startup_stm32f10x_md.s文件中可以找到，有IRQHandler这个的都是中断函数。
中断函数都是无参数无返回值的，中断函数名是固定的
由于这里是EXTI15_10，所以要确定是哪个中断线进来，进行中断标志位的判断，确保是我们想要的中断源触发的函数
使用EXTI_GetITStatus()函数
2.
中断程序结束后，一定要调用清除中断标志位的函数，因为只要中断标志位置1，程序就会跳转到中断函数。
若不清除标志位，则程序会不断响应中断，执行中断函数，程序卡死在中断函数中。因此，每次中断结束后都要清除中断标志位
*/
/**
  * 函    数：EXTI15_10外部中断函数
  * 参    数：无
  * 返 回 值：无
  * 注意事项：此函数为中断函数，无需调用，中断触发后自动执行
  *           函数名为预留的指定名称，可以从启动文件复制
  *           请确保函数名正确，不能有任何差异，否则中断函数将不能进入
  */
void EXTI15_10_IRQHandler(void)
{
	if (EXTI_GetITStatus(EXTI_Line14) == SET)		//判断是否是外部中断14号线触发的中断
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
		{
			CountSensor_Count ++;					//计数值自增一次
		}
		EXTI_ClearITPendingBit(EXTI_Line14);		//清除外部中断14号线的中断标志位
													//中断标志位必须清除
													//否则中断将连续不断地触发，导致主程序卡死
	}
}
