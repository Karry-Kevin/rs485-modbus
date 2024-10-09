/*
 * CRC_16_Check.h
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */

#ifndef HAL_INCLUDE_CRC_16_CHECK_H_
#define HAL_INCLUDE_CRC_16_CHECK_H_

typedef union{//Array[1]=MSB,Array[0]=LSB, STM8的编译器中 Array[0]=MSB,Array[1]=LSB
    uint8_t CRC_Array[2];
    uint16_t CRC_REG;//CRC值
 }typedef_CRC;//----存储CRC 计算结果


extern volatile typedef_CRC CRC_DATA;//----存储CRC 计算结果
//-----------------------------------------------------------------------------
void RunData_Copy(uint8_t *Purpose,uint8_t *Source,uint8_t Check,uint8_t Lenght);
void CRC16_CHECK(uint8_t *Message, uint8_t Length);

#endif /* HAL_INCLUDE_CRC_16_CHECK_H_ */
