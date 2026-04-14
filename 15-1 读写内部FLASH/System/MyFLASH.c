#include "stm32f10x.h"

/*读取FLASH中数据
读取指定地址的数据，并返回字Word、半字HalfWord、字节Byte
Address一直是32位的，与指针的类型是32/16/8位无关，因为地址的固定的，FLASH的地址是从0x08000000开始
这里读取不需要解保护
*/
/**
  * 函    数：FLASH读取一个32位的字
  * 参    数：Address 要读取数据的字地址
  * 返 回 值：指定地址下的数据
  */
uint32_t MyFLASH_ReadWord(uint32_t Address)
{
	return *((__IO uint32_t *)(Address));	//使用指针访问指定地址下的数据并返回
}

/**
  * 函    数：FLASH读取一个16位的半字
  * 参    数：Address 要读取数据的半字地址
  * 返 回 值：指定地址下的数据
  */
uint16_t MyFLASH_ReadHalfWord(uint32_t Address)
{
	return *((__IO uint16_t *)(Address));	//使用指针访问指定地址下的数据并返回
}

/**
  * 函    数：FLASH读取一个8位的字节
  * 参    数：Address 要读取数据的字节地址
  * 返 回 值：指定地址下的数据
  */
uint8_t MyFLASH_ReadByte(uint32_t Address)
{
	return *((__IO uint8_t *)(Address));	//使用指针访问指定地址下的数据并返回
}

/*擦除FLASH中数据
全擦除、页擦除、对FLASH进行解锁
*/
/**
  * 函    数：FLASE全擦除
  * 参    数：无
  * 返 回 值：无
  * 说    明：调用此函数后，FLASE的所有页都会被擦除，包括程序文件本身，擦除后，程序将不复存在
  */
void MyFLASH_EraseAllPages(void)
{
	FLASH_Unlock();			//先解锁
	FLASH_EraseAllPages();	//全擦除，具体擦除操作在这个库函数中都已经写好，直接调用
	FLASH_Lock();			//加锁
}

/**
  * 函    数：FLASE页擦除
  * 参    数：PageAddress 要擦除页的页地址
  * 返 回 值：无
  */
void MyFLASH_ErasePage(uint32_t PageAddress)
{
	FLASH_Unlock();					//先解锁
	FLASH_ErasePage(PageAddress);	//页擦除，在指定的页进行擦除
	FLASH_Lock();					//加锁
}

/*编程
写入字Word、半字HalfWord
这里写入最低要写入一个半字，如果要写入一个字节，只能把整页读取到RAM，之后再RAM中写对应的字节，之后在写入到FLASH中
*/
/**
  * 函    数：FLASH编程字
  * 参    数：Address 要写入数据的字地址
  * 参    数：Data 要写入的32位数据
  * 返 回 值：无
  */
void MyFLASH_ProgramWord(uint32_t Address, uint32_t Data)
{
	FLASH_Unlock();						//先解锁
	FLASH_ProgramWord(Address, Data);	//在指定地址写一个32位数据
	FLASH_Lock();						//加锁
}

/**
  * 函    数：FLASH编程半字
  * 参    数：Address 要写入数据的半字地址
  * 参    数：Data 要写入的16位数据
  * 返 回 值：无
  */
void MyFLASH_ProgramHalfWord(uint32_t Address, uint16_t Data)
{
	FLASH_Unlock();							//先解锁
	FLASH_ProgramHalfWord(Address, Data);	//在指定地址写一个16位数据
	FLASH_Lock();							//加锁
}