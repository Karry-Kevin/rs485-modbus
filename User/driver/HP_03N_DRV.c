/*
 * HP_03N_DRV.c
 *
 *  Created on: 2023��9��23��
 *      Author: Administrator
 */

#include "main.h"
//-----------------------------------------------------------------------------
// pb12
// #define HP20X_IIC_SCL   GPIOB
#define HP20X_IIC_SCL_Pin   GPIO_Pin_12
// pb13
// #define HP20X_IIC_SDA   GPIOB
#define HP20X_IIC_SDA_Pin   GPIO_Pin_13

#define IIC_SCL_SET     GPIOB_SetBits(HP20X_IIC_SCL_Pin);
#define IIC_SCL_CLR     GPIOB_ResetBits(HP20X_IIC_SCL_Pin);

#define IIC_SDA_SET     GPIOB_SetBits(HP20X_IIC_SDA_Pin);
#define IIC_SDA_CLR     GPIOB_ResetBits(HP20X_IIC_SDA_Pin);

#define IIC_SDA_InData  GPIOB_ReadPortPin(HP20X_IIC_SDA_Pin)

#define SDA_DIR_OUT GPIOB_ModeCfg(HP20X_IIC_SDA_Pin,GPIO_ModeOut_PP_5mA)
#define SDA_DIR_IN GPIOB_ModeCfg(HP20X_IIC_SDA_Pin,GPIO_ModeIN_Floating)

//HP20X_IIC_SDA->INDR & HP20X_IIC_SDA_Pin     //��ȡ�˿� ��ƽֵ
//GPIO_ReadInputDataBit(HP20X_IIC_SDA,HP20X_IIC_SDA_Pin)

//-----------------------------------------------------------------------------
uint8_t HP20X_ReadTime;
uint16_t ChipDetectTime;//����Ƿ���оƬ���ڣ�����ACK ״̬�ж�

int32_t Temperature;;

#define PressureBufLength   8
uint8_t PressureIndex;
int32_t PressureBuf[PressureBufLength];
int32_t AvgPressure;

#define AltitudeBufLength   8
uint8_t AltitudeIndex;
int32_t AltitudeBuf[AltitudeBufLength];

Type_Altitude   Int_AvgAltitude;

#define ErrorCountHold  49
uint8_t AltitudeErrorCount;//�߶ȴ���
uint8_t PressureErrorCount;//ѹ������

//-----------------------------------------------------------------------------
void IIC_Start(void)
{
    IIC_SDA_SET;
    DelayUs(10);
    IIC_SCL_SET;
    DelayUs(10);
    IIC_SDA_CLR;
    DelayUs(10);
    IIC_SCL_CLR;
    DelayUs(10);

}
//-----------------------------------------------------------------------------
void IIC_Stop(void)
{
    IIC_SCL_CLR;
    DelayUs(10);
    IIC_SDA_CLR;
    DelayUs(10);
    IIC_SCL_SET;
    DelayUs(10);
    IIC_SDA_SET;
    DelayUs(500);

}
//-----------------------------------------------------------------------------
void IIC_W_ACK(void)
{
    DelayUs(10);
    IIC_SDA_SET;//SDA ��·�������Ϊ 1���ͷŹܽţ��ȴ� HP203 ACK �ź�����
    IIC_SCL_SET;
    ChipDetectTime = 300;
    //-------------------------------------------
    do{
        if(IIC_SDA_InData != 1)
        {   ChipDetectTime = 0x01;//оƬ��������
        }
        else
        {   if(ChipDetectTime  < 0x08)
            {   IIC_Stop();
                ChipDetectTime = 0x05;//û�к���оƬ
            }
        }
    }while(ChipDetectTime-- >5);
    DelayUs(10);
    IIC_SCL_CLR; // ʱ�����0
}
void IIC_A_ACK(void)
{
    IIC_SDA_CLR;
    DelayUs(10);
    IIC_SCL_SET;
    DelayUs(30);
    IIC_SCL_CLR;
    DelayUs(10);
    IIC_SDA_SET;
}
//-----------------------------------------------------------------------------
void IIC_NoAck(void)
{
    IIC_SCL_CLR;
    DelayUs(10);
    IIC_SDA_SET;
    DelayUs(30);
    IIC_SCL_SET;
    DelayUs(10);
    IIC_SCL_CLR;
}

//-----------------------------------------------------------------------------
void IIC_WriteByte (uint8_t DATA)
{uint8_t Count;
    //-------------------------------------------
    for(Count=0x00;Count<0x08;Count++)
    {   if((DATA & 0x80) == 0x80)
        {   IIC_SDA_SET;    }
        else
        {   IIC_SDA_CLR;    }
        DATA <<= 0x01;
        DelayUs(10);
        IIC_SCL_SET;
        DelayUs(10);
        IIC_SCL_CLR;
    }
}

//-----------------------------------------------------------------------------
uint8_t IIC_ReadByte(void)
{
    uint8_t Count,DATA=0x00;

//    RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB, ENABLE );

    SDA_DIR_IN;
    DelayUs(10);
    //-------------------------------------------
    for(Count=0x00;Count<0x08;Count++)
    {   IIC_SCL_SET;
        DelayUs(20);
        DATA <<= 0x01;
        if(IIC_SDA_InData != 0)
        {   DATA = (DATA | 0x01);   }
        else
        {   DATA = (DATA & 0xFE);   }
        IIC_SCL_CLR;
        DelayUs(10);
    }
    //-------------------------------------------
    SDA_DIR_OUT;
    //-------------------------------------------
    return (DATA);
}
//===================================================================
void HP20X_IIC_WriteCmd(uint8_t Cmd)
{
    SDA_DIR_OUT;
    //-------------------------------------------
    IIC_Start();
    IIC_WriteByte(HP20X_WR_ID_0xEC);
    IIC_W_ACK();//�ȴ�Ӧ���ź�
    IIC_WriteByte(Cmd);
    IIC_W_ACK();//�ȴ�Ӧ���ź�
    IIC_Stop();
}

//===================================================================
uint32_t HP20X_IIC_Read_3_Byte(void)
{union{
    uint8_t Array[4];
    uint32_t Data;
}Long;
    Long.Data = 0x00000000;//��ֵ
    Long.Array[2] = IIC_ReadByte();
    IIC_A_ACK();//д��Ӧ���ź�
    Long.Array[1] = IIC_ReadByte();
    IIC_A_ACK();//д��Ӧ���ź�
    Long.Array[0] = IIC_ReadByte();
    if(Long.Data & 0x00800000)//��ֵ������
    {   Long.Data |= 0xFF000000;    }
    return Long.Data;
}

//===================================================================
uint8_t HP20X_IIC_ReadIntReg(uint8_t Reg_ID)//��ȡоƬ״̬
{uint8_t ChipState;
    HP20X_IIC_WriteCmd(HP20X_INT_REG_0x80 |Reg_ID);
    IIC_Start();
    IIC_WriteByte(HP20X_RD_ID_0xED);
    IIC_W_ACK();//�ȴ�Ӧ���ź�
    ChipState = IIC_ReadByte();
    IIC_NoAck();
    IIC_Stop();
    return ChipState;       //0xd6
}
//===================================================================
void HP20X_Initial(void)
{
    GPIOB_ModeCfg(GPIO_Pin_12,GPIO_ModeOut_PP_5mA);
    GPIOB_ModeCfg(GPIO_Pin_13,GPIO_ModeOut_PP_5mA);
    HP20X_ReadTime = 0x00;
    AltitudeIndex = 0x00;
    Int_AvgAltitude.DATA = 0x00;
    Temperature = 0x00;
    ChipDetectTime = 0xFFFF;
    AltitudeErrorCount = 0x00;//�߶ȴ���
    PressureErrorCount = 0x00;//ѹ������
    //-------------------------------------------
    HP20X_IIC_WriteCmd(HP20X_SOFT_RST_0x06);
}
//===================================================================
void HP20X_IIC_ReadPressure(void)
{int32_t    Pressure;
    if(HP20X_IIC_ReadIntReg(HP20X_SRC_REG_0x0D) == 0x40)    //0100 0000    0100 1010 0x4a
    {   HP20X_IIC_WriteCmd(HP20X_READ_P_0x30);
        IIC_Start();
        IIC_WriteByte(HP20X_RD_ID_0xED);
        IIC_W_ACK();//�ȴ�Ӧ���ź�
        Pressure = HP20X_IIC_Read_3_Byte();
        IIC_NoAck();
        IIC_Stop();
        //---------------�������ѹ��ƽ��ֵ
        if(PressureIndex <PressureBufLength)
        {   PressureBuf[PressureIndex++] = Pressure;    }
        else
        {   Pressure = 0x00000000;
            for(PressureIndex =0;PressureIndex <PressureBufLength;)
            {   Pressure += PressureBuf[PressureIndex++];   }//׼�������ֵ
            AvgPressure = (Pressure / PressureBufLength);
            //-----------------------------------
            PressureIndex =0;
        }
        PressureErrorCount = 0x00;//ѹ������
    }
//  else
//  {   if(++PressureErrorCount >ErrorCountHold)//ѹ������
//      {   SystemErrorIndex = ERROR_AltitudeFail;//���θ߶ȴ���������
//      }
//  }
}
//===================================================================
void HP20X_ReadAltitudeTemperature(void)
{int32_t    Altitude;
    if(HP20X_IIC_ReadIntReg(HP20X_SRC_REG_0x0D) == 0x40)    //0100 0000     0111 0100
    {   HP20X_IIC_WriteCmd(HP20X_READ_AT_0x11);
        IIC_Start();
        IIC_WriteByte(HP20X_RD_ID_0xED);
        IIC_W_ACK();//�ȴ�Ӧ���ź�
        Temperature = HP20X_IIC_Read_3_Byte();
        IIC_A_ACK();//д��Ӧ���ź�
        Altitude = HP20X_IIC_Read_3_Byte();
        IIC_NoAck();
        IIC_Stop();
        //---------------���㺣�θ߶�ƽ��ֵ
        if(AltitudeIndex <AltitudeBufLength)
        {   AltitudeBuf[AltitudeIndex++] = Altitude;    }
        else
        {   Altitude = 0x00000000;
            for(AltitudeIndex =0;AltitudeIndex <AltitudeBufLength;)
            {   Altitude += AltitudeBuf[AltitudeIndex++];   }//׼�������ֵ
            Int_AvgAltitude.DATA = (Altitude / AltitudeBufLength);
            //-----------------------------------
            if((Int_AvgAltitude.DATA & 0x80000000)== 0x80000000)//��ֵ������ת��
            {   Int_AvgAltitude.DATA = (~Int_AvgAltitude.DATA +1) &0x00FFFFFF;  }
//          //-----------------------------------
//          if(ChipDetectTime == 0x00)//оƬ��������
//          {   AvgAltitude.DATA = (Int_AvgAltitude.Data /100);
//          //-----------------------------------
//              if(UART_FailureTime == 0x00)//ͨ�����ݶ����������ڲ��¶ȼ��
//              {   Ext_HJ_Temperature = Int_HJ_Temperature;    }
//          }
            AltitudeIndex =0;
        }
        AltitudeErrorCount = 0x00;//�߶ȴ���
    }
//  else
//  {   if(++AltitudeErrorCount >ErrorCountHold)//�߶ȴ���
//      {   SystemErrorIndex = ERROR_AltitudeFail;//���θ߶ȴ���������
//      }
//  }
}
//===================================================================
void HP20X_DataProcess(void)
{   if(HP20X_ReadTime == 3)
    {   HP20X_ReadTime++;
        IWDG_State.BIT.BIT_03 = FALSE;//HP203N��������
        HP20X_IIC_WriteCmd(HP20X_ANA_CAL_0x28);//ִ���ڲ�У׼     //1110 1100         0010 1000   EC 28
    }
    if(HP20X_ReadTime == 6)//����ת��
    {   HP20X_ReadTime++;
        HP20X_IIC_WriteCmd(HP20X_CONV_CMD_0x40 |HP20X_OSR_CFG_0x08);    //1110 1100 0100 1000   48
    }
    if(HP20X_ReadTime == 13)//�ȴ�ѹ��ֵת�����
    {   HP20X_ReadTime++;
        HP20X_IIC_ReadPressure();       //1110 1100 1000 1101   8D  //1110 1101 ED 0100 0000
    }
    if(HP20X_ReadTime >= 14)//�ȴ��߶��¶�ת�����
    {   HP20X_ReadTime = 0x00;
        HP20X_ReadAltitudeTemperature();
    }
    HP20X_ReadTime++;
    // PRINT("T: %d A: %d \n",HJ_Temperature,Int_AvgAltitude.DATA);
}
