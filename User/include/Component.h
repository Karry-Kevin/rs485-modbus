
#ifndef __COMPONENT_H_
#define __COMPONENT_H_
//--------------------------------------------------------------
typedef union {
    uint8_t DATA[2];
    uint16_t DutyCycle;
}typedef_PWM;

typedef union{
    uint8_t Array[2];
    int16_t DATA;
}typedef_Int;

typedef union{
    uint8_t Array[2];
    uint16_t DATA;
}typedef_Uint;

typedef union{
    uint8_t Array[4];
    int32_t DATA;
}typedef_Long;

typedef union{
    uint8_t Array[4];
    uint32_t DATA;
}typedef_Ulong;

typedef union{
    uint8_t FLAG;
    struct{
        uint8_t BIT_01:1;
        uint8_t BIT_02:1;
        uint8_t BIT_03:1;
        uint8_t BIT_04:1;
        uint8_t BIT_05:1;
        uint8_t BIT_06:1;
        uint8_t BIT_07:1;
        uint8_t BIT_08:1;
    }BIT;
}typedef_BIT;

typedef union{
    uint8_t FLAG;
    struct{
        uint8_t BIT_0:1;
        uint8_t BIT_1:1;
        uint8_t BIT_2:1;
        uint8_t BIT_3:1;
        uint8_t BIT_4:1;
        uint8_t BIT_5:1;
        uint8_t BIT_6:1;
        uint8_t BIT_7:1;
    }BIT;
}typedef_UART;


typedef union{
    uint8_t DATA;
    struct{
        uint8_t BIT_1:1;
        uint8_t BIT_2:1;
        uint8_t BIT_3:1;
        uint8_t BIT_4:1;
        uint8_t BIT_5:1;
        uint8_t BIT_6:1;
        uint8_t BIT_7:1;
        uint8_t BIT_8:1;
    }BIT;
}typedef_DIS;

//--------------------------------------------------------------
enum {
    TASK_IdleMode       = 0x00, //待机
    TASK_Self_Test      = 0x01, //自检(准备工作前，自检所有驱动部件)
    TASK_Ignition       = 0x02, //点火启动
    TASK_Ignition_Fail  = 0x03, //点火失败 (进行2次重启)
    TASK_RapidWarming   = 0x04, //快速升温
    TASK_Normal_Run     = 0x05, //正常运行
    TASK_Turn_Off       = 0x06, //准备关机
    TASK_Wait_Off       = 0x07, //等待关机
    TASK_Shutdown       = 0x08, //关机结束
    TASK_Pump_Oil       = 0xAC, //手动泵油
    TASK_OnlyFanRun     = 0xAB, //通风模式
    TASK_Cleaning       = 0xAA,
    TASK_AUTO_SS        = 0xA0
};

enum {
    New_Extensive   =0xFF,  //广播读取
    New_Synchrodata =0xD6, //根据面板数据运行       //76
    New_FixedData   =0xD5,  //根据主板数据运行
    //-------------------------------------------
    New_Null = 0x00,//无效状态
    New_PumpOil = 0x53,//手动泵油
    New_ExitPumpOil = 0x55,//退出泵油
    New_PowerOn = 0x5A,//开机
    New_PowerOff = 0x5C,//关机
};
enum {
    Old_Extensive   =0xFF,  //广播读取
    Old_Synchrodata =0x76, //根据面板数据运行
    Old_FixedData   =0x78,  //根据主板数据运行
    //-------------------------------------------
    Old_Null = 0x00,//无效状态
    Old_PumpOil = 0x5A,//手动泵油
    Old_ExitPumpOil = 0x55,//退出泵油
    Old_PowerOn = 0xA0,//开机
    Old_PowerOff = 0x05,//关机
    Old_FuelReset = 0x50,
    START_CLEANING_MODE = 0xA1,
    STOP_CLEANING_MODE = Old_PowerOff,
	Start_only_fan = 0xAB,
	Stop_only_fan = Old_PowerOff,
	Reset_oil = 0x50,
    Add_need_board_info = 0xEF,
};

enum {
    ERROR_Trouble_Free      = 0,    //没有故障
    ERROR_Normal_Run        = 1,    //正常运行
    //-------------------------------------------
    ERROR_Power_Low         = 2,    //电源欠压
    ERROR_Power_High        = 3,    //电源过压
    //-------------------------------------------
    ERROR_Ign_ShortCir      = 4,    //点火塞短路
    ERROR_Ign_Mismatch      = 4,    //点火功率不匹配
    ERROR_Ign_OpenCir       = 4,    //点火塞断路
    //-------------------------------------------
    ERROR_Pump_ShortCir     = 5,    //油泵短路
    ERROR_Pump_OpenCir      = 5,    //油泵断路
    //-------------------------------------------
    ERROR_Mot_Lockrotor     = 7,    //风扇电机堵转
    ERROR_Mot_Uncontrolled  = 7,    //风扇电机失控
    ERROR_Mot_OpenCir       = 7,    //风扇电机断路
    //-------------------------------------------
    ERROR_Command_Break     = 8,    //通信连接失败
    //-------------------------------------------
    ERROR_HeatTemp_Short    = 10,   //温度传感器短路
    ERROR_HeatTemp_Open     = 10,   //温度传感器开路
    //-------------------------------------------
    ERROR_HeatTemp_Over     = 6,    //加热温度过高
    //-------------------------------------------
    ERROR_Flame_Exting      = 9,    //火焰熄灭
    ERROR_IgnitionFailure   = 11,   //点火失败
    //-------------------------------------------
    ERROR_AltitudeFail      = 12,   //海拔高度传感器错误
};//原 精一智能科技 故障码

enum
{
    Error_UnderVoltage =1,
    Error_OverVoltage,
    Error_Ignition,
    Error_OilPump,
    Error_OverHeated,
    Error_Fan,
    Error_DisconnectBoard,
    Error_FireExtinguished,
    Error_TempSensor,
    Error_IgnitionFailed,
};


//enum {
//  ERROR_Trouble_Free      = 0,    //没有故障
//  //-------------------------------------------
//  ERROR_Power_Low         = 1,    //电源欠压
//  ERROR_Power_High        = 2,    //电源过压
//  //-------------------------------------------
//  ERROR_Ign_ShortCir      = 3,    //点火塞短路
//  ERROR_Ign_Mismatch      = 4,    //点火功率不匹配
//  ERROR_Ign_OpenCir       = 5,    //点火塞断路
//  //-------------------------------------------
//  ERROR_Pump_ShortCir     = 6,    //油泵短路
//  ERROR_Pump_OpenCir      = 7,    //油泵断路
//  //-------------------------------------------
//  ERROR_Mot_Lockrotor     = 8,    //风扇电机堵转
//  ERROR_Mot_Uncontrolled  = 9,    //风扇电机失控
//  ERROR_Mot_OpenCir       = 10,   //风扇电机断路
//  //-------------------------------------------
//  ERROR_Command_Break     = 11,   //通信连接失败
//  //-------------------------------------------
//  ERROR_HeatTemp_Short    = 12,   //温度传感器短路
//  ERROR_HeatTemp_Open     = 13,   //温度传感器开路
//  //-------------------------------------------
//  ERROR_HeatTemp_Over     = 14,   //加热温度过高
//  //-------------------------------------------
//  ERROR_Flame_Exting      = 15,   //火焰熄灭
//  ERROR_IgnitionFailure   = 16,   //点火失败
//};//新故障码  恒诚科技标准

enum {
    MODE_EnergyLevel = 0x01,//输出功率级别
    MODE_WorkingTime = 0x02,//工作时间
};

enum {
    MODE_Level_Temper = 0xCD,//档位控温
    MODE_Auto_Temper = 0x32,//自动控温
};

enum {
    Once = 0x01,//单次加热
    Cycle = 0x02,//循环加热
};
//-----------------------------------------------------

typedef enum
{
    GPIOA = 0x01<<0,
    GPIOB = 0x01<<1,
}GPIOx;

enum
{
    BIT_RESET = 0,
    BIT_SET = 1,
};

//-----------------------------------------------------
typedef struct
{
    typedef_Uint RunVoltage;
    typedef_Int KT;
    typedef_Uint RotateSpeed;
    typedef_Uint Set_Speed;
    typedef_Uint Fan_Vot;
    typedef_Uint Ignition_Vot;
    typedef_Uint Ignition_CUR;
}RunParm;
//------------------------------------------------------------------------
extern RunParm RunData;
//------------------------------------------------------------------------


extern uint8_t SystemRunIndex;
//////
extern uint8_t SystemRunState;
extern uint8_t SystemStateTime;
//////


extern uint8_t SystemErrorIndex;

extern uint8_t OilpumpSwitch;
extern uint8_t OilPumpFrequency;
extern uint8_t BackLightTime;


//------------------------------------------------------------------------


void delay_1us(uint32_t xus);
void delay_10us(uint32_t x10us);
void delay_100us(uint32_t x100us);

void GPIO_Init(GPIOx gpio,uint32_t pin, GPIOModeTypeDef mode);
void GPIO_SetBits(GPIOx gpio,uint32_t pin);
void GPIO_ResetBits(GPIOx gpio,uint32_t pin);
uint8_t GPIO_ReadInputBit(GPIOx gpio,uint32_t pin);
uint8_t GPIO_ReadInputDataBit(GPIOx gpio,uint32_t pin);


void SystemCountUpdate(void);
//------------------------------------------------------------------------


#endif /* HAL_INCLUDE_COMPONENT_H_ */
