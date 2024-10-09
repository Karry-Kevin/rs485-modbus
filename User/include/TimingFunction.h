/*
 * TimingFunction.h
 *
 *  Created on: 2023年9月23日
 *      Author: Administrator
 */

#ifndef HAL_USER_INC_TIMINGFUNCTION_H_
#define HAL_USER_INC_TIMINGFUNCTION_H_

////////////////闹钟时间/////////////////////////////
//AlarmTime[1] 第一组小时
//AlarmTime[2] 第一组分钟

//AlarmTime[3] 第二组小时
//AlarmTime[4] 第二组分钟
typedef union{
    uint8_t Time[4];
    struct{
        uint8_t ON_HourTime;
        uint8_t ON_MinuteTime;
        //------------------------
        uint8_t OFF_HourTime;
        uint8_t OFF_MinuteTime;
    }Config;
}Type_Timing;

extern Type_Timing  Alarm;//定时功能
//-------------------------------------------------------------------
void AlarmDataInit(void);
void AlarmProcess(void);


#endif /* HAL_USER_INC_TIMINGFUNCTION_H_ */
