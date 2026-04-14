#include "stm32f10x.h"                  // Device header

/**
  * 函    数：AD初始化
  * 参    数：无
  * 返 回 值：无
  */
void AD_Init(void)
{	
	//1.配置ADC1、GPIOA时钟，配置ADCCLK时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	
	/*设置ADC时钟*/
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);		//选择时钟6分频，ADCCLK = 72MHz / 6 = 12MHz
	
	//2：初始化GPIO
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入，ADC专属输入模式。
														//在AIN模式下，GPIO口是无效的，断开GPIO，防止GPIO的输入输出对模拟电压造成干扰
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &GPIO_InitStructure);		//将PA0引脚初始化为模拟输入
	
	/*3.不在此处配置规则组序列，而是在每次AD转换前配置，这样可以灵活更改AD转换的通道*/

	//3.选择规则组的输入通道配置
	//ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_55Cycles5); //规则组序列1的位置，配置为通道0
																				//这里是PA0一个通道，非扫描模式，因此Rank=1。
																				//ADC_SampleTime_55Cycles5:采样时间为55.5个周期，还有转换时间12.5个周期，所以采样加转换总周期为68个周期
	//4.结构体初始化ADC
	ADC_InitTypeDef ADC_InitStructure;									//定义结构体变量
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;					//模式，选择独立模式，即单独使用ADC1
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;				//数据对齐，选择右对齐
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	////外部触发，使用软件触发，不需要外部触发
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;					//单次转换。是否连续转换模式，失能，每转换一次规则组序列后停止
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;						//非扫描模式。是否扫描模式，失能，只转换规则组的序列1这一个位置。
	ADC_InitStructure.ADC_NbrOfChannel = 1;								//通道数，为1，仅在扫描模式下，才需要指定大于1的数，在非扫描模式下，只能是1
																		//通道数目，扫描模式下使用几个通道
	ADC_Init(ADC1, &ADC_InitStructure);									//将结构体变量交给ADC_Init，配置ADC1

	//中断
	//模拟看门狗
	
	//给ADC上电，ADC使能
	ADC_Cmd(ADC1, ENABLE);		//使能ADC1，ADC开始运行
	
	//校准ADC
	ADC_ResetCalibration(ADC1);		//固定流程，内部有电路会自动执行校准
	while (ADC_GetResetCalibrationStatus(ADC1) == SET);
	ADC_StartCalibration(ADC1);
	while (ADC_GetCalibrationStatus(ADC1) == SET);
	//根据上述控制代码，此时ADC处于准备就绪状态
	
//	ADC_SoftwareStartConvCmd(ADC1, ENABLE);	//连续扫描时这里直接启动，初始化完成后只需要触发一次，后续连续扫描
}

//启动转换，获取结果
/**
  * 函    数：获取AD转换的值
  * 参    数：ADC_Channel 指定AD转换的通道，范围：ADC_Channel_x，其中x可以是0/1/2/3
  * 返 回 值：AD转换的值，范围：0~4095
  */
uint16_t AD_GetValue(uint8_t ADC_Channel)
{
	ADC_RegularChannelConfig(ADC1, ADC_Channel, 1, ADC_SampleTime_55Cycles5);	//在每次转换前，根据函数形参灵活更改规则组的通道1
	
	//启动，软件触发AD转换一次
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//这里是单次扫描时在这里启动，触发一次启动一次
	//等待EOC标志位，即等待AD转换结束
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET);	//这里等待转换的时间是：(55.5+12.5)个周期/12MHz=5.6us
	
	//获取结果
	return ADC_GetConversionValue(ADC1);		//读数据寄存器，得到AD转换的结果
}
