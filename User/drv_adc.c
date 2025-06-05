#include "drv_adc.h"
#include "main.h"
signed short RoughCalib_Value = 0; // ADC粗调偏差值


//------------------------------------------------------------------------
#define Difference	25//允许 正负 波动
#define SAMPLE_COUNT_0	13//2次平均值

//----------------------------------------------------
unsigned char CHAN_Index;//通道切换
//----------------------------------------------------
unsigned char CHAN0_Count;
unsigned int CHAN0_Sample[SAMPLE_COUNT_0];

unsigned char CHAN0_Index;
unsigned int CHAN0_Array[SAMPLE_COUNT_0];
/////////
#define TempDifference		6
#define TempArrayLenght		15
unsigned char	TempArrayIndex;
unsigned int TempArray[TempArrayLenght];	//温度转换值 缓冲区
//----------------------------------------------------
union{
	unsigned char Array[2];
	unsigned int DATA;//内部温度采集
}AD_CHAN0;

unsigned int ad_data;
//------------------------------------------------------------------------
unsigned char Temper_DelayCount;
signed char ptc_temp;//外部温度值   -50 -- +50
//------------------------------------------------------------------------
//--------------------------------    -39   -38   -37   -36   -35   -34   -33   -32   -31   -30 
unsigned int Temp_W_Code[] ={0x03C,0x040,0x044,0x048,0x04D,0x051,0x056,0x05B,0x061,0x066,//-30
									 0x06C,0x072,0x079,0x07F,0x086,0x08D,0x095,0x09C,0x0A4,0x0AD,//-20
									 0x0B5,0x0BE,0x0C7,0x0D0,0x0DA,0x0E3,0x0ED,0x0F7,0x102,0x10D,//-10
									 0x117,0x123,0x12E,0x139,0x145,0x151,0x15C,0x168,0x175,0x181,//0
//------------------------------------ 1 --- 2 --- 3 --- 4 --- 5 --- 6 --- 7 --- 8 --- 9 --- 10 ---
									 0x18D,0x199,0x1A6,0x1B2,0x1BF,0x1CB,0x1D8,0x1E4,0x1F1,0x1FD,//10
									 0x209,0x215,0x221,0x22D,0x239,0x245,0x250,0x25B,0x267,0x272,//20
									 0x27C,0x287,0x291,0x29C,0x2A6,0x2AF,0x2B9,0x2C2,0x2CC,0x2D5,//30
									 0x2DD,0x2E6,0x2EE,0x2F6,0x2FE,0x306,0x30D,0x315,0x31C,0x322,//40
									 0x329,0x330,0x336,0x33C,0x342,0x347,0x34D,0x352,0x357,0x35C,//50
};//外部温度范围，适配分压电阻 200K ,  -40度 -- +49度

//---------------------------------------------------------
//函数名:	ADC_init
//功能描述：初始化ADC功能
//输入参数：adc_ref 	ADC参考电压设置
//			adc_int		ADC中断设置
//			amp_sw		是否开启运放功能
//			gain		运放增益
//---------------------------------------------------------
void adc_var_init(void)
{
    for(CHAN0_Count=0x00;CHAN0_Count<SAMPLE_COUNT_0;)
    {	CHAN0_Sample[CHAN0_Count]  = 0x0000;
		CHAN0_Array[CHAN0_Count++] = 0x0000;
	}
	//------------------------------------------------
	CHAN0_Count = 0x00;
	CHAN0_Index = 0x00;//初始化所有状态
	AD_CHAN0.DATA = 0x0000;
	//------------------------------------------------
	ptc_temp = 25;
	Temper_DelayCount = 100;
}
//---------------------------------------------------------
//求平均值滤波，降低电压波动对温度的影响
//---------------------------------------------------------
void Temperature_Filter(signed int TemperatureData)
{ signed int TempData = 0x0000;//累计的数据
//----------------------------------------------------
	if((TempArrayIndex >0x00)&&(TempArrayIndex < TempArrayLenght))//存储后退出
    {	if(((TemperatureData +TempDifference) <TempArray[TempArrayIndex -1])///太小
		 ||((TempArray[TempArrayIndex -1] +TempDifference) <TemperatureData))//太大
		{	TempArrayIndex = 0x00;	    }//重新采集整组数据
	}
	//----------------------------------------------
	if(TempArrayIndex < TempArrayLenght)//存储后退出
	{	TempArray[TempArrayIndex++] = TemperatureData;		}
	else
	{	for (TempArrayIndex =0;TempArrayIndex < TempArrayLenght;)
		{	TempData += TempArray[TempArrayIndex++];		}//获得稳定的转换值
		ptc_temp = TempData /TempArrayLenght;//获得平均温度
		TempArrayIndex = 0x00;//采样下一组
	}
}
//---------------------------------------------------------
//函数名:	ADC_ConverProcess
//功能描述：获取ADC转换数值
//---------------------------------------------------------
void adc_handle(void)
{union{
	unsigned char ARRAY[2];
	long DATA;
 }AD;
 signed char Temp_Index = 0x00;//从0 度检索
	//------------------------------------------------ 
    // GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating);
	AD.DATA = (ADC_ExcutSingleConver() + ADC_DataCalib_Rough() - 1024)/3.15;    //3/(3.15/3.3)  //3*(3.15/3.3) 3.142857   //2.8636   ///(5/3.15)/3.15 = 0.332577
	ad_data = AD.DATA ;
    //----------------------------------------------
    if((CHAN0_Count >0x00)&&(CHAN0_Count < SAMPLE_COUNT_0))//存储后退出
    {	if(((AD.DATA +Difference) <CHAN0_Sample[CHAN0_Count -1])///太小
            ||((CHAN0_Sample[CHAN0_Count -1] +Difference) <AD.DATA))//太大
        {	CHAN0_Count = 0x00;	    }//重新采集整组数据
    }
    //----------------------------------------------
    if(CHAN0_Count < SAMPLE_COUNT_0)//存储后退出
    {	CHAN0_Sample[CHAN0_Count++] = AD.DATA;			}
    else
    {	AD.DATA = 0x0000;//准备计算平均值
        for(CHAN0_Count=0x00;CHAN0_Count<SAMPLE_COUNT_0;)
        {	AD.DATA += CHAN0_Sample[CHAN0_Count++];		}
    //---------------------------------------------------
        if(CHAN0_Index >= SAMPLE_COUNT_0){	CHAN0_Index = 0x00;	}
        CHAN0_Array[CHAN0_Index++] = AD.DATA /SAMPLE_COUNT_0;
        AD.DATA = 0x0000;//准备计算平均值
    //---------------------------------------------------
        for(CHAN0_Count=0x00;CHAN0_Count<SAMPLE_COUNT_0;)
        {	AD.DATA += CHAN0_Array[CHAN0_Count++];	}
        AD_CHAN0.DATA = (unsigned long)(AD.DATA /SAMPLE_COUNT_0);
    //---------------------------------------------------
        CHAN0_Count=0x00;//采样下一组数据
//---------------------------------------------------
        if(AD_CHAN0.DATA < Temp_W_Code[0])//低于 -40度
        {  Temp_Index =  0;			}//标定为 -40度
        else if(AD_CHAN0.DATA >Temp_W_Code[89])//50度
        {   Temp_Index = 89;		}
        else
        {	if(AD_CHAN0.DATA >Temp_W_Code[79]){  Temp_Index =80; }//提高检索效率
            else if(AD_CHAN0.DATA >Temp_W_Code[69]){  Temp_Index =70; }
            else if(AD_CHAN0.DATA >Temp_W_Code[59]){  Temp_Index =60; }
            else if(AD_CHAN0.DATA >Temp_W_Code[49]){  Temp_Index =50; }
            else if(AD_CHAN0.DATA >Temp_W_Code[39]){  Temp_Index =40; }
            else if(AD_CHAN0.DATA >Temp_W_Code[29]){  Temp_Index =30; }
            else if(AD_CHAN0.DATA >Temp_W_Code[19]){  Temp_Index =20; }
            else if(AD_CHAN0.DATA >Temp_W_Code[ 9]){  Temp_Index =10; }
            //-------------------------------------------------
            while(AD_CHAN0.DATA >Temp_W_Code[Temp_Index])	{	Temp_Index++;	}
            //-------------------------------------------------
        }

        //-----------------------------------------------------
        if(Temper_DelayCount >2)//避免闪烁400mS 更新一次
        {   Temper_DelayCount = 0x00;
            if(Temp_Index >39)//外部温度值
            {	Temperature_Filter(Temp_Index -39);			}//正温度
            else
            {	Temperature_Filter(0 -(39 -Temp_Index));	}//负温度
        }
    }
}
void adc_init(void)
{
    adc_var_init();
    // GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating);
    // ADC_ExtSingleChSampInit(SampleFreq_3_2, ADC_PGA_0);
    // ADC_ChannelCfg(0);

    // GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_PD);
    // GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeOut_PP_5mA);
    // GPIOA_ResetBits(GPIO_Pin_4);

    GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating);
    ADC_ExtSingleChSampInit(SampleFreq_8, ADC_PGA_1_2);
    ADC_ChannelCfg(0);

    // RoughCalib_Value = ADC_DataCalib_Rough(); // 用于计算ADC内部偏差，记录到全局变量 RoughCalib_Value中

    // ADC_ExcutSingleConver() + RoughCalib_Value; // 连续采样20次

//    TKY_SaveAndStop();

}


//单独开 GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating); 电压正常
//单独开 ADC_ChannelCfg(0); 电压正常
//单独开 ADC_ExtSingleChSampInit(SampleFreq_3_2, ADC_PGA_0); 电压正常

//开 GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating); ADC_ExtSingleChSampInit(SampleFreq_3_2, ADC_PGA_0); 电压正常
//开 GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_Floating); ADC_ChannelCfg(0); 电压正常
//全开 电压异常


#define ADC_TICK_TIME 50
#define SYS_TICK_TIME 10
void adc_ticks(void)
{
    static uint16_t adc_tick = ADC_TICK_TIME/SYS_TICK_TIME;
    static uint16_t  tick_count = 0x00;
    if(++tick_count < adc_tick)
    {
        return ;
    }
    tick_count = 0x00;
    //-----------------------
    Temper_DelayCount++;
}



