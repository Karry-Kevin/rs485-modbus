#ifndef TM1650_CONFIG_H_
#define TM1650_CONFIG_H_
 
#include "main.h"
 
//==========【配置IIC驱动引脚】========
 
//配置驱动SCL的gpio为开漏输出模式
#define  TM1650_IIC_SCL_MODE_OD   \
do{ GPIOA_ModeCfg(GPIO_Pin_15, GPIO_ModeOut_PP_5mA); \
}while(0)
 
//配置驱动SDA的gpio为开漏输出模式
#define  TM1650_IIC_SDA_MODE_OD  \
do{ GPIOA_ModeCfg(GPIO_Pin_14, GPIO_ModeOut_PP_5mA); \
}while(0)
 
//=====================================
 
 
//========【配置IIC总线的信号读写和时序】=======
//主机拉高SCL
#define TM1650_IIC_SCL_HIGH     GPIOA_SetBits(GPIO_Pin_15)
 
//主机拉低SCL
#define TM1650_IIC_SCL_LOW      GPIOA_ResetBits(GPIO_Pin_15)
 
 
//主机拉高SDA
#define TM1650_IIC_SDA_HIGH     GPIOA_SetBits(GPIO_Pin_14)
 
//主机拉低SDA
#define TM1650_IIC_SDA_LOW      GPIOA_ResetBits(GPIO_Pin_14)
 
//参数b为0时主机拉低SDA，非0则拉高SDA
#define TM1650_IIC_SDA_WR(b)    do{                                       \
                               if(b) TM1650_IIC_SDA_HIGH;   \
                               else  TM1650_IIC_SDA_LOW; \
                              }while(0)
 
 
//主机读取SDA线电平状态，返回值为0为低电平，非0则为高电平
#define TM1650_IIC_SDA_RD()    GPIOA_ReadPortPin(GPIO_Pin_14)
 
//软件延时2us
#define TM1650_IIC_DELAY_2US   do{for(int ii_=0;ii_<22;ii_++);}while(0)
 
//软件延时4us
#define TM1650_IIC_DELAY_4US   do{for(int ii_=0;ii_<40;ii_++);}while(0)
//================================
 
 
#endif //TM1650_CONFIG_H_
