#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Key.h"
#include "Store.h"
//#include "MyFLASH.h"

uint8_t KeyNum;

int main(void)
{
	/*模块初始化*/
	OLED_Init();
	Key_Init();
	Store_Init();
	
	OLED_ShowString(1, 1, "Flag:");
	OLED_ShowString(2, 1, "Data:");
	
	while(1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			Store_Data[1] ++;
			Store_Data[2] += 2;
			Store_Data[3] += 3;
			Store_Data[4] += 4;
			Store_Save();
		}
		if (KeyNum == 2)
		{
			Store_Clear();
		}
		
		OLED_ShowHexNum(1, 6, Store_Data[0], 4);
		OLED_ShowHexNum(3, 1, Store_Data[1], 4);
		OLED_ShowHexNum(3, 6, Store_Data[2], 4);
		OLED_ShowHexNum(4, 1, Store_Data[3], 4);
		OLED_ShowHexNum(4, 6, Store_Data[4], 4);
	}
}

//uint8_t KeyNum;

//int main(void)
//{
//	/*模块初始化*/
//	OLED_Init();
//	Key_Init();
//	
//	OLED_ShowHexNum(1, 1, MyFLASH_ReadWord(0x08000010), 8);
//	OLED_ShowHexNum(2, 1, MyFLASH_ReadHalfWord(0x08000010), 4);
//	OLED_ShowHexNum(3, 1, MyFLASH_ReadByte(0x08000010), 2);
//	
//	//为了不破坏程序，写入数据的时候尽量在最后一页写入，这样不会影响程序，这里是64K的闪存，所以最后一页起始地址是0x0800FC00
//	//写入之前必须要擦除，因为FLASH只能由1写0，不能由0写1
//	MyFLASH_ErasePage(0x0800FC00);	//擦除
//	MyFLASH_ProgramWord(0x0800FC20, 0x12345678);
//	MyFLASH_ProgramHalfWord(0x0800FC30, 0xABCD);
//	
//	while(1)
//	{
//		KeyNum = Key_GetNum();
//		if (KeyNum == 1)
//		{
//			MyFLASH_ErashAllPages();
//		}
//		if (KeyNum == 2)
//		{
//			MyFLASH_ErashPage(0x08000400);
//		}
//	}
//}

