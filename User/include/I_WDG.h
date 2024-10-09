/*
 * I_WDG.h
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */

#ifndef HAL_INCLUDE_I_WDG_H_
#define HAL_INCLUDE_I_WDG_H_

extern typedef_Uint IWDG_Count;//看门狗溢出计数
extern typedef_BIT  IWDG_State;//看门狗 的状态标志

//-----------------------------------------------------------------------------
void Write_Iwdg_ON(uint8_t IWDG_Prescaler, uint16_t IWDG_Reload);
void Write_Iwdg_RL(void);

#endif /* HAL_INCLUDE_I_WDG_H_ */
