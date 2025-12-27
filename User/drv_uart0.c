#include "drv_uart0.h"
#include "main.h"

void uart3_init(void)
{
    uart_status_reset();
    GPIOB_SetBits(bTXD0);
    GPIOB_ModeCfg(bTXD0, GPIO_ModeIN_PU);  // RXD-配置上拉输入
    GPIOB_ModeCfg(bTXD0, GPIO_ModeOut_PP_5mA);
    UART0_DefInit();
    // GPIOPinRemap(ENABLE, RB_PIN_UART0);  // 使能串口0引脚重映射
    UART0_BaudRateCfg(9600);
    UART0_ByteTrigCfg(UART_7BYTE_TRIG);
    UART0_INTCfg(ENABLE, RB_IER_RECV_RDY | RB_IER_LINE_STAT);
    PFIC_EnableIRQ(UART0_IRQn);
    //  uart1
    GPIOA_ModeCfg(GPIO_Pin_5, GPIO_ModeOut_PP_5mA);
}

