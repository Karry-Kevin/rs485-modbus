//============================================================================
#include "main.h"
RunParm RunData;

uint8_t SystemRunIndex;
uint8_t SystemRunState;
//////
uint8_t SystemStateTime;
//-----------------------------------------------------------------------------
uint8_t SystemErrorIndex;

uint8_t OilpumpSwitch;
uint8_t OilPumpFrequency; // 油泵频率
//-----------------------------------------------------------------------------
uint8_t LearnHoldTime;
uint8_t BackLightTime;

uint8_t OneSecondTime;
uint8_t OneMinuteTime;
//============================================================================
//============================================================================

void u8_clear(uint8_t * data,uint8_t len)
{
    uint8_t i = 0;
    for(i = 0 ; i < len ; i++)
    {
        *data = 0x00;
        data++;
    }
}

void RunData_Init(void)
{
    u8_clear((uint8_t *)&RunData,sizeof(RunParm));
}

//============================================================================


void GPIO_Init(GPIOx gpio,uint32_t pin, GPIOModeTypeDef mode)
{
    switch(gpio)
    {
    case GPIOA: GPIOA_ModeCfg(pin , mode);break;
    case GPIOB: GPIOA_ModeCfg(pin , mode);break;
    }
}


void GPIO_SetBits(GPIOx gpio,uint32_t pin)
{
    switch(gpio)
    {
    case GPIOA: GPIOA_SetBits(pin);break;
    case GPIOB: GPIOB_SetBits(pin);break;
    }
}

void GPIO_ResetBits(GPIOx gpio,uint32_t pin)
{
    switch(gpio)
    {
    case GPIOA: GPIOA_ResetBits(pin);break;
    case GPIOB: GPIOB_ResetBits(pin);break;
    }
}

uint8_t GPIO_ReadInputBit(GPIOx gpio,uint32_t pin)
{
    uint8_t bit_temp = 0x00;
    switch(gpio)
    {
    case GPIOA: bit_temp = GPIOA_ReadPortPin(pin);break;
    case GPIOB: bit_temp = GPIOB_ReadPortPin(pin);break;
    }
    return bit_temp;
}

uint8_t GPIO_ReadInputDataBit(GPIOx gpio,uint32_t pin)
{
    return GPIO_ReadInputBit(gpio,pin);
}

//============================================================================



//============================================================================

void delay_1us(uint32_t xus)
{
    while(xus --)
    {
        uint16_t i = 0, j = 100;
        do{
            for(i = 0 ; i < 10 ; i ++);

        }while(j--);
    }
}

void delay_10us(uint32_t x10us)
{
    while(x10us --)
    {
        delay_1us(10);
    }
}

void delay_100us(uint32_t x100us)
{
    while(x100us --)
    {
        delay_10us(10);
    }
}
//============================================================================



