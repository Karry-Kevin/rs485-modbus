#ifndef __MB_CONFIG_H
#define __MB_CONFIG_H

#define MB_USART        USART1
#define MB_USART_CLK    RCC_APB2Periph_USART1
#define MB_GPIO_CLK     RCC_APB2Periph_GPIOA
#define MB_TX_PIN       GPIO_Pin_9
#define MB_RX_PIN       GPIO_Pin_10
#define MB_EN_PIN       GPIO_Pin_1
#define MB_GPIO_PORT    GPIOA
#define MB_BAUD         9600
#define MB_T35_US       (3500000u * 11 / MB_BAUD)



/* 从机地址 */
#define MB_SLAVE_ADDR   0x01

/* 寄存器映射（示例 0x0000~0x00FF） */
#define REG_MAX         256
extern uint16_t holdingReg[REG_MAX];

#endif