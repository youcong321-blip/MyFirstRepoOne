#include "stm32f10x.h"
#include "MyFLASH.h"

/*
用SRAM缓存数组来管理FLASH的最后一页，实现参数的任意读写和保存
*/

#define STORE_START_ADDRESS		0x0800FC00		//存储的起始地址
#define STORE_COUNT				512				//存储数据的个数
uint16_t Store_Data[STORE_COUNT];	//定义SRAM数组，跟闪存的半字统一才定义SRAM数组为uint16_t

/*
第一次使用Store_Init()时，闪存默认全是FF，参数和SRAM一般默认为0
所以第一次使用要给闪存的各个参数置0，定义一个标志位判断是不是第一次使用，把闪存的最后一页的第一个半字当做标志位，判断
*/
/**
  * 函    数：参数存储模块初始化
  * 参    数：无
  * 返 回 值：无
  */
void Store_Init(void)
{	
	//闪存的最后一页的第一个半字如果不是0xA5A5，就说明第一次使用
	/*判断是不是第一次使用*/
	if (MyFLASH_ReadHalfWord(STORE_START_ADDRESS) != 0xA5A5)	//读取第一个半字的标志位，if成立，则执行第一次使用的初始化
																//0xA5A5：自己定义的一个标志位
	{
		MyFLASH_ErasePage(STORE_START_ADDRESS);					//擦除指定页
		MyFLASH_ProgramHalfWord(STORE_START_ADDRESS, 0xA5A5);	//在第一个半字写入自己规定的标志位，用于判断是不是第一次使用
		for	(uint16_t i = 1; i < STORE_COUNT; i ++)	//之后把剩余的存储空间置为默认值0，i从1开始，别把标志位清0
		{	
			//循环STORE_COUNT次，除了第一个标志位
			//除了标志位的有效数据全部清0
			MyFLASH_ProgramHalfWord(STORE_START_ADDRESS + i * 2, 0x0000);	//每个半字（16位）占用两个地址
		}
	}
	//上电后把闪存的数据全都转存到SRAM数组中，转到数组的过程中就是上电的时候恢复数据，实现数据掉电不丢失
	/*上电时，将闪存数据加载回SRAM数组，实现SRAM数组的掉电不丢失*/
	for (uint16_t i = 0; i < STORE_COUNT; i ++)					//循环STORE_COUNT次，包括第一个标志位
	{
		Store_Data[i] = MyFLASH_ReadHalfWord(STORE_START_ADDRESS + i * 2);		//将闪存的数据加载回SRAM数组
	}
}

//把SRAM中的数据备份保存到闪存中
/**
  * 函    数：参数存储模块保存数据到闪存
  * 参    数：无
  * 返 回 值：无
  */
void Store_Save(void)
{
	MyFLASH_ErasePage(STORE_START_ADDRESS);				//擦除指定页
	for (uint16_t i = 0; i < STORE_COUNT; i ++)			//循环STORE_COUNT次，包括第一个标志位
	{
		MyFLASH_ProgramHalfWord(STORE_START_ADDRESS + i * 2, Store_Data[i]);	//将SRAM数组的数据备份保存到闪存
	}
}

/**
  * 函    数：参数存储模块将所有有效数据清0
  * 参    数：无
  * 返 回 值：无
  */
void Store_Clear(void)
{	//i从1开始，别把标志位清0
	for (uint16_t i = 1; i < STORE_COUNT; i ++)			//循环STORE_COUNT次，除了第一个标志位
	{
		Store_Data[i] = 0x0000;							//SRAM数组有效数据清0
	}
	Store_Save();										////归0后，必须把SRAM数组的值更新到闪存中。每次修改完数组都需保存到闪存中
}
