#ifndef __EEPROM_EMULATION_PORT_H__
#define __EEPROM_EMULATION_PORT_H__

#include "main.h"


#define EE_FLASH_BASE	0 		//0x00070000

#define EE_FLASH_END	0x7FFF  //0x00077FFF

#define EE_PAGE_SIZE	EEPROM_BLOCK_SIZE

#define EE_ITEM_SIZE	8		// 写入 4 字对齐

#define SW_LOG_INFO(...) //printf(__VA_ARGS__);


static inline void EE_FlashErase(uint32_t page)
{
	EEPROM_ERASE(EE_FLASH_BASE + EE_PAGE_SIZE * page, EE_PAGE_SIZE);
}


static inline void EE_FlashWrite(uint32_t page, uint32_t index, uint32_t ee_addr, uint32_t value)
{
	/* 先写数据后写地址，防止地址写入后数据还没来得及写入就突然掉电的情况 */
	uint32_t buffer[4] = { value, ee_addr, 0xFFFFFFFF, 0xFFFFFFFF };
	
	u8 s =EEPROM_WRITE(EE_FLASH_BASE + EE_PAGE_SIZE * page + EE_ITEM_SIZE * index, buffer, EE_ITEM_SIZE);

	SW_LOG_INFO("ee wr:%d s:%d \n",EE_FLASH_BASE + EE_PAGE_SIZE * page + EE_ITEM_SIZE * index,s);
}


static inline void EE_FlashRead(uint32_t page, uint32_t index, uint32_t * ee_addr, uint32_t * value)
{
	// uint32_t * pWord = (uint32_t *)(EE_FLASH_BASE + EE_PAGE_SIZE * page + EE_ITEM_SIZE * index);
	u32 pWord[2];
	EEPROM_READ(EE_FLASH_BASE + EE_PAGE_SIZE * page + EE_ITEM_SIZE * index,pWord,EE_ITEM_SIZE);
	
	*value   = pWord[0];
	*ee_addr = pWord[1];

	// SW_LOG_INFO("ee rd:%08x K:%04x V:%04x \n",EE_FLASH_BASE + EE_PAGE_SIZE * page + EE_ITEM_SIZE * index,pWord[1],pWord[0]);
}


#endif
