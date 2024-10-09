/*
 * CRC_16_Check.c
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */
#include "main.h"
//==================================================================================
volatile typedef_CRC    CRC_DATA;//----存储CRC 计算结果
//==================================================================================
//ANSI CRC-16的生成多项式为：x16 + x15 + x2 + 1 , 先传输 LSB 方式
void CRC16_CHECK(uint8_t *Message, uint8_t Length)
{uint16_t LoopCount;uint8_t ShiftCount, CarryFlag ;
//--------------------------------------------------------------
    CRC_DATA.CRC_REG = 0xFFFF;//CRC 初值
//--------------------------------------------------------------
    for(LoopCount=0x00;LoopCount<Length;LoopCount++)            //IAR   Keil
    {   CRC_DATA.CRC_Array[0] = (CRC_DATA.CRC_Array[0]^*Message);
        for(ShiftCount=0x00;ShiftCount<0x08;ShiftCount++)
        {   CarryFlag = (CRC_DATA.CRC_Array[0] & 0x01);
            CRC_DATA.CRC_REG >>= 0x01;//CRC值右移一位
            if(CarryFlag == 0x01)//进位为1 与多项式值 异或
            {   CRC_DATA.CRC_REG = (CRC_DATA.CRC_REG ^ 0xA001);
            }
        }
        Message++;//下一地址
    }//不同编译器下，需注意union 结构高字节，低字节存储方式
}
//==================================================================================
void RunData_Copy(uint8_t *Purpose,uint8_t *Source,uint8_t Check,uint8_t Lenght)
{uint8_t Count;
    for(Count = 0x00;Count < Lenght;Count++)
    {   *Purpose++ = *Source++ ^Check;      }
}


