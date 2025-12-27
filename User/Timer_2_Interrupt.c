/*
 * Timer_2_Interrupt.c
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */
#include "main.h"
/********************************************************************************************************
 *
 *
 */

void Tim0_Init(void)  // 100us
{
  TMR0_TimerInit(FREQ_SYS / 1000);       // 设置定时时间 10 --100ms //10000  100us
  TMR0_ITCfg(ENABLE, TMR0_3_IT_CYC_END);  // 开启中断
  PFIC_EnableIRQ(TMR0_IRQn);
}

/********************************************************************************************************
 *  功能描述 ：定时器中断向量，优先级，计数模式初始化
 *
 */

volatile uint32_t sys_1ms = 0x00;

__INTERRUPT
__HIGH_CODE
void TMR0_IRQHandler(void)  // TMR0 定时中断
{
  if (TMR0_GetITFlag(TMR0_3_IT_CYC_END)) {
    TMR0_ClearITFlag(TMR0_3_IT_CYC_END);  // 清除中断标志
    // rf_rx_sm();
    // EC11_Update();
    sys_1ms += 1;
  }
}
