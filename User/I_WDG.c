/*
 * I_WDG.c
 *
 *  Created on: 2023��9��23��
 *      Author: Administrator
 */

#include "main.h"

typedef_Uint IWDG_Count;
//typedef union{
//  uint8_t FLAG;
//  struct{
//      uint8_t Bit_0:1;//RF    ��������
//      uint8_t Bit_1:1;//UART  ��������
//      uint8_t Bit_2:1;//TIME  ��������
//      uint8_t Bit_3:1;//HP203N��������
//      uint8_t Bit_4:1;//TFT�� ��������
//      uint8_t Bit_5:1;//
//      uint8_t Bit_6:1;//
//      uint8_t Bit_7:1;//
//  }BIT;
//}typedef_BIT;
typedef_BIT IWDG_State;//ϵͳ���е�״̬��־


void Write_Iwdg_ON(uint8_t IWDG_Prescaler, uint16_t IWDG_Reload) //������Ź�����Ҫ����ϲ��
{
    //    IWDG_WriteAccessCmd(IWDG_WriteAccess);
    //  set reload value
    //  timeout = reload_value * (divider / lick_freq )    (s)

    //  lick_freq    = 40000 Hz
    //  divider      = 4
    //  reload_value = 3000
    //  timeout = 3000 * (4 / 40000 ) = 0.3s = 300ms

    //32000/64 = 500Hz = 2ms
    
//    IWDG_WriteAccessCmd( IWDG_WriteAccess_Enable );
//    IWDG_SetPrescaler(IWDG_Prescaler);
//    while(IWDG_GetFlagStatus(IWDG_FLAG_PVU));
//    IWDG_SetReload(IWDG_Reload);
//    while(IWDG_GetFlagStatus(IWDG_FLAG_RVU));
//    IWDG_ReloadCounter();
//    IWDG_Enable();
//    if(IWDG_Count.DATA >999){   IWDG_Count.DATA = 0x000;    }
//    IWDG_Count.DATA++;//ÿ��λһ�Σ�����һ��
}


/*******************************************************************************
* @name   : Write_Iwdg_RL
* @brief  : Reload function
* @param  : None
* @retval : void
*******************************************************************************/


void Write_Iwdg_RL(void)
{   if((IWDG_State.FLAG &0x1F) ==0x00)  //0001 1111
    {   IWDG_State.FLAG = 0xFF;

        IWDG_ReloadCounter();
    }//���б�־���ԣ�֤�������������������ñ�־
    else
    {

    }
}
