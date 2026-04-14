#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "Buzzer.h"
#include "LightSensor.h"

uint8_t KeyNum;	//定义用于接收按键键码的变量

int main(void)
{
	Buzzer_Init();
	LightSensor_Init();
	
	while(1)
	{
		if(LightSensor_Get()==1)	//如果当前光敏输出1
		{
			Buzzer_ON();			//光线暗，蜂鸣器开启
		}
		else
		{
			Buzzer_OFF();			//光线亮，蜂鸣器关闭
		}
	}
}
