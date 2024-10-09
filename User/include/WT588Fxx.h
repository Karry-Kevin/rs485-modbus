
/*
 * WT588Fxx.h
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */

#ifndef HAL_INCLUDE_WT588FXX_H_
#define HAL_INCLUDE_WT588FXX_H_

#define Enable_Play     0xAA//开启语言播报
#define Disable_Play    0x00//关闭语言播报

/*********************************************************************************************/
#define Multilingual    1//多种语言
#define Korean          2//韩语
#define Chinese         3//中文

#define VoiceType   Multilingual//定义适配的语言类型---要跟语音芯片匹配
/*********************************************************************************************/
typedef struct{
    unsigned char AudioSwitch;
    unsigned char AudioVolume;
    unsigned char AudioIndex;
    unsigned char AudioPlayCount;
}Uion_Audio;

extern Uion_Audio   AudioData;

extern uint8_t  Audio_Flag;

void Line_IIC_WT588F(unsigned char Data);

void WT588F_Play_Initial(void);
void WT588F_Play_Index(unsigned char Index);
void WT588F_AudioPlay(void);
/*********************************************************************************************/

#endif /* HAL_INCLUDE_WT588FXX_H_ */
