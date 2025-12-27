#ifndef __MB_RTU_SLAVE_H
#define __MB_RTU_SLAVE_H

#include <stdint.h>
#include <stdbool.h>

/* 从机地址 & 寄存器数量 */
// #ifndef MB_SLAVE_ADDR
// #define MB_SLAVE_ADDR   0x01
// #endif
#ifndef REG_MAX
#define REG_MAX         256
#endif



void MB_Slave_Init(uint32_t baud);
void MB_Slave_Poll(void);     // 放主循环，非阻塞

#endif