/*
 * WT588Fxx.c
 *
 *  Created on: 2023��9��23��
 *      Author: Administrator
 */
#include "main.h"

/*********************************************************************************************/
// #define WT588F_BUSY     GPIOB
#define WT588F_BUSY_Pin GPIO_Pin_4

// #define WT588F_CLK      GPIOB
#define WT588F_CLK_Pin  GPIO_Pin_5

// #define WT588F_SDA      GPIOB
#define WT588F_SDA_Pin  GPIO_Pin_15

//-----------------------------------------------------------------------------
#define GPIO_WT588F_CLK_H   GPIOA_SetBits(WT588F_CLK_Pin)
#define GPIO_WT588F_CLK_L   GPIOA_ResetBits(WT588F_CLK_Pin)

#define GPIO_WT588F_SDA_H   GPIOA_SetBits(WT588F_SDA_Pin)
#define GPIO_WT588F_SDA_L   GPIOA_ResetBits(WT588F_SDA_Pin)

#define GPIO_WT588F_BUSY_IN     GPIOA_ReadPortPin(WT588F_BUSY_Pin)

//-----------------------------------------------------------------------------
Uion_Audio AudioData;
uint8_t Audio_Flag;

//-----------------------------------------------------------------------------
/*********************************************************************************************/
// ��������  : Line_IIC_WT588F
// ��������  : ʵ�ֶ��ߴ���ͨ�ź���
// �������  : Data -- Ϊ��������.
// �������  : None.
// ���ز���  : None.
/*********************************************************************************************/
void Line_IIC_WT588F(uint8_t Data) {
    uint8_t Count;
//    PRINT("\n .. IIC data: %x .. :",Data);
    GPIO_WT588F_CLK_L; // ʱ����
    GPIO_WT588F_SDA_H; // ������
    DelayMs(5);
    for (Count = 0; Count < 8; Count++) {
        GPIO_WT588F_CLK_L; // ����
        if (Data & 0x01) {
            GPIO_WT588F_SDA_H;
//            PRINT("1");
        } else {
            GPIO_WT588F_SDA_L;
//            PRINT("0");
        }
        DelayMs(3); // ��ʱ200uS
        GPIO_WT588F_CLK_H; // ����
        DelayMs(3); // ��ʱ200uS
        Data = Data >> 1;
    }
//    PRINT("\n");
}

/*********************************************************************************************/
// ��������  : WT588F_Play_Initial
// ��������  : ��� ���� ��������
// �������  : audio_index -- ��������.
// �������  : None.
// ���ز���  : None.
/*********************************************************************************************/
void WT588F_Play_Initial(void) {
    GPIOA_ModeCfg(GPIO_Pin_4,GPIO_ModeIN_Floating);
    GPIOA_ModeCfg(GPIO_Pin_5,GPIO_ModeOut_PP_5mA);
    GPIOA_ModeCfg(GPIO_Pin_15,GPIO_ModeOut_PP_5mA);

    AudioData.AudioSwitch = Enable_Play; //Ĭ���ϵ翪����������
    AudioData.AudioIndex = 0x00;
    AudioData.AudioPlayCount = 0;
    // ������������������
    GPIO_WT588F_CLK_H;
    GPIO_WT588F_SDA_H;
    Line_IIC_WT588F(AudioData.AudioVolume);
}

extern void page_main_dormancy_awake(void);
/*********************************************************************************************/
// ��������  : WT588F_Play_Index
// ��������  : ��� ���� ��������
// �������  : audio_index -- ��������.
// �������  : None.
// ���ز���  : None.
/*********************************************************************************************/
// void WT588F_Play_Index(uint8_t Index) {
// //    PRINT("\n .. WT588F_Play_Index .. \n");
//     page_main_dormancy_awake();
//     if (AudioData.AudioIndex!=Index || (AudioData.AudioIndex!=3 && AudioData.AudioIndex!=4) ) {
//         AudioData.AudioVolume = 0xEF; //�������
//         AudioData.AudioIndex = Index;
// #if (VoiceType == Multilingual) //��������
//         if ((Index > 5) && (Index < 16))
// #elif   (VoiceType == Korean)   //����
//                 if((Index >2)&&(Index <13))
// #elif   (VoiceType == Chinese)  //����
//                 if((Index >4)&&(Index <15))
// #endif
//                 {
//             AudioData.AudioPlayCount = 200;
//         } else {
//             AudioData.AudioPlayCount = 8;
//         }
//     } //�����������10����������
//     // WT588F_AudioPlay();
// }
/*********************************************************************************************/
// ��������  : WT588F_AutoPlay_Audio
// ��������  : ��������
// �������  :
// �������  : None.
// ���ز���  : None.
/*********************************************************************************************/
void WT588F_AudioPlay(void) {
//    PRINT("\n .. WT588F_AudioPlay .. \n");
    uint8_t audio_index;
//    if(Audio_Flag != 0)
//    {
//        switch(Audio_Flag)
//        {
//            case 1:goto AUDIO_1;break;
//            case 2:goto AUDIO_2;break;
//            case 3:goto AUDIO_3;break;
//        }
//    }
//    if (SystemParameter.Struct.ProductLanguage > 3) {
//        SystemParameter.Struct.ProductLanguage = 1;
//    } //Ĭ��ΪӢ��

#if (VoiceType != Multilingual) //��������
    SystemParameter.Struct.ProductLanguage = 0x00; //��������
#endif

    if (AudioData.AudioSwitch == 0x00) { //�����ر���������
        AudioData.AudioPlayCount = 0;
        AudioData.AudioIndex = 0;
    }

    if ((AudioData.AudioPlayCount > 0)
            && ((AudioData.AudioPlayCount & 0x07) == 0)) {
//        PRINT("\n .. AudioPlayCount :%02X .. \n", AudioData.AudioPlayCount);
//        PRINT("\n .. ProductLanguage :%02X .. \n",
//                SystemParameter.Struct.ProductLanguage);
//        PRINT("\n .. AudioVolume :%02X .. \n", AudioData.AudioVolume);
//        PRINT("\n .. AudioIndex :%02X .. \n", AudioData.AudioIndex);
//        PRINT("\n .. AudioPlayCount :%02X .. \n", AudioData.AudioPlayCount);
        audio_index = flash.language * 23; //��õ�ǰ���Եģ������׵�ַ 1������ռ 23�����Ŷ�
        audio_index += AudioData.AudioIndex; //���ϲ��ŵ�ַ
        // if (GPIO_WT588F_BUSY_IN == 1) {
        if (1) {
            // Line_IIC_WT588F(0xFE); //ֹͣ���ŵ�ǰ����
            // DelayMs(3);

//            Audio_Flag = 1;
//            tmos_start_task(halTaskID, TIM_3MS_EVENT, MS1_TO_SYSTEM_TIME(3)); //��ʱ3ms
//            return;
//AUDIO_1:
            // Line_IIC_WT588F(AudioData.AudioVolume); //����
            // DelayMs(3);
//            Audio_Flag = 2;
//            tmos_start_task(halTaskID, TIM_3MS_EVENT, MS1_TO_SYSTEM_TIME(3)); //��ʱ3ms
//            return;
//AUDIO_2:
            Line_IIC_WT588F(0xF3); //���벥��
            // DelayMs(3);
//            Audio_Flag = 3;
//            tmos_start_task(halTaskID, TIM_3MS_EVENT, MS1_TO_SYSTEM_TIME(3)); //��ʱ3ms
//            return;
//AUDIO_3:
            Line_IIC_WT588F(audio_index);
//            Audio_Flag = 0;
            AudioData.AudioPlayCount--; //�ȴ��������
        }
    }
    //Line_IIC_WT588F(0xAA);//ֹͣ���ŵ�ǰ����
}

