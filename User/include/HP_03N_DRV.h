/*
 * HP_03N_DRV.h
 *
 *  Created on: 2023��9��23��
 *      Author: Administrator
 */

#ifndef HAL_INCLUDE_HP_03N_DRV_H_
#define HAL_INCLUDE_HP_03N_DRV_H_

#define HP20X_WR_ID_0xEC 0xEC  // CSB PIN is VDD
#define HP20X_RD_ID_0xED 0xED

// HP20X REGISTER AND COMMAND
#define HP20X_SOFT_RST_0x06 0x06
#define HP20X_CONV_CMD_0x40 0x40

#define HP20X_ANA_CAL_0x28 0x28  // �ڲ�У׼

#define HP20X_READ_P_0x30 0x30  // ��ѹ��ֵ  ***
#define HP20X_READ_A_0x31 0x31  // ���߶�ֵ
#define HP20X_READ_T_0x32 0x32  // ���¶�ֵ

#define HP20X_READ_PT_0x10 0x10  // ��ѹ���¶�ֵ
#define HP20X_READ_AT_0x11 0x11  // ���߶��¶�ֵ ***

#define HP20X_INT_REG_0x80 0x80  // ���ڲ��Ĵ���

#define HP20X_SRC_REG_0x0D 0x0D   // ��״̬�Ĵ���
#define HP20X_PARA_REG_0x0F 0x0F  // ������״̬

#define HP20X_OSR_CFG_0x08 0x08  // 1024 �����ʣ�ͬʱת��2��ͨ��
//-----------------------------------------------------------------------------
typedef union {
  uint8_t Array[4];
  uint32_t DATA;
} Type_Altitude;

extern uint8_t HP20X_ReadTime;
extern uint16_t ChipDetectTime;  // ����Ƿ���оƬ���ڣ�����ACK ״̬�ж�

extern int32_t Temperature;
extern Type_Altitude Int_AvgAltitude;  // ���θ߶�

#define HJ_Temperature ((Temperature % 10000) / 100)  // �����¶�

void HP20X_Initial(void);
void HP20X_DataProcess(void);

extern signed char ptc_temp;
// inline static i8 get_temp_env(void) { return HJ_Temperature; }
inline static i8 get_temp_env(void) { return ptc_temp; }
inline static u16 get_altitude(void) { return Int_AvgAltitude.DATA/10; }

#endif /* HAL_INCLUDE_HP_03N_DRV_H_ */
