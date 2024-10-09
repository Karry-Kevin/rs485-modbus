/*
 * Flash_Eeprom.h
 *
 *  Created on: 2023��9��23��
 *      Author: Administrator
 */

#ifndef HAL_INCLUDE_FLASH_EEPROM_H_
#define HAL_INCLUDE_FLASH_EEPROM_H_

typedef struct {
  uint8_t m;
  uint8_t h;
  uint8_t en;
  uint8_t once;
} Clock;
typedef struct {
  Clock ON;
  Clock OFF;
} Time, *pTime;
typedef struct {
  Time Mon;
  Time Tue;
  Time Wed;
  Time Thu;
  Time Fri;
  Time Sat;
  Time Sun;
  uint8_t cursor;
  uint8_t Now;
} TimeList;


//-----------------------------------------------------------------------------
#define SECTOR_SIZE     1024//һ�β�������С��ߴ磬����оƬ��ʵ������ ���� (������ M4 �ں� һ��������СΪ1024)

#define FLASH_08K       8192
#define FLASH_16K       16384
#define FLASH_32K       32768
#define FLASH_64K       65536
#define FLASH_128K      131072//оƬ�ߴ��С

#define MAX_08K_FLASH   (FLASH_08K / SECTOR_SIZE)
#define MAX_16K_FLASH   (FLASH_16K / SECTOR_SIZE)
#define MAX_32K_FLASH   (FLASH_32K / SECTOR_SIZE)
#define MAX_64K_FLASH   (FLASH_64K / SECTOR_SIZE)
#define MAX_128K_FLASH  (FLASH_128K / SECTOR_SIZE)//������������

//#define PAGE_SIZE      (1024*4)
#define PAGE_SIZE      (256)

#define FLASH_480K      (491520- 2048)//оƬ�ߴ��С
//#define FLASH_480K      489472//оƬ�ߴ��С
//#define FLASH_480K      460800//оƬ�ߴ��С

//#define MAX_480K_FLASH  (FLASH_480K / SECTOR_SIZE)//������������
#define MAX_480K_FLASH  (FLASH_480K / PAGE_SIZE)//������������



#define DATA_FLASH_USER     2//n * SECTOR_SIZE �ı������� Falsh������Ϊ�洢������
#define DATA_FLASH_START    (MAX_480K_FLASH -DATA_FLASH_USER)//�趨����

//#define ROM_ADDR_OFFSET     (DATA_FLASH_START *SECTOR_SIZE)//����ʵ�� ��ַ
#define ROM_ADDR_OFFSET     (DATA_FLASH_START *PAGE_SIZE)//����ʵ�� ��ַ


#define READ_DATA   0xAA//��ROM ����������
#define WRITE_DATA  0x55
//-----------------------------------------------------------------------------
//  ���涨��� ���������� 2�ı�������������
#define DEF_Chip_ID     4
#define DEF_Parameter   26 + 60
#define DEF_CRC_CHK     2

#define ROM_DATA_LENGHT     (DEF_Chip_ID +DEF_Parameter +DEF_CRC_CHK)//���ݳ���

//-----------------------------------------------------------------------------
#define ROM_Chip_ID     4
#define ROM_OTHERS      1 
#define ROM_CHECKSUM    2

#define ROM_CHECK_LENGHT    (ROM_DATA_LENGHT -ROM_Chip_ID -ROM_OTHERS -ROM_CHECKSUM)//ʵ���������Ч ���ݳ���

//-----------------------------------------------------------------------------
typedef union{
    uint8_t U8_DATA[ROM_DATA_LENGHT];//�����ܵĿռ�
    struct{
        uint16_t DATA[ROM_DATA_LENGHT /2][1];
    }U16;
    struct{
        uint32_t DATA[ROM_DATA_LENGHT /4][1];
    }U32;
    struct{//*****�ṹ�����Ҫע��4�ֽڶ��룬û�ж�����ʽ����³���������ͨ�����淴��У����**********
        union{
            uint8_t  Array[4];
            uint32_t DATA;
        }Chip_ID;//оƬ���к�У���Ľ��
        union{
            uint8_t  Array[4];
            uint32_t DATA;
        }RF_Address;//ң�ص�ַ��� -- 08
    //-------------------------------------------------
        union{
            uint8_t  Array[2];
            uint16_t DATA;
        }Password;//��������
    //-------------------------------------------------
        uint8_t ProductType;//��Ʒ����
        uint8_t ProductLanguage;//��Ʒ��������--12
    //-------------------------------------------------
        uint8_t SetupFuelType;//�趨��ȼ������
        uint8_t Ignition_Power;//���������
    //-------------------------------------------------
        uint8_t Temper_L_Limit;//�¶�����
        uint8_t Temper_H_Limit;//�¶����� -- 16
    //-------------------------------------------------
        uint8_t TemperatureType;//�¶����ͣ������ֶ�ѡ�����
        uint8_t SetupTemperature;//�趨�¶�
    //-------------------------------------------------
        uint8_t MIN_OilPumpCycle;//��ʼ������
        uint8_t MAX_OilPumpCycle;//�������� -- 20
    //-------------------------------------------------
        union{
            uint8_t Array[2];
            uint16_t DATA;
        }MIN_FanSpeed;//�趨����ʼת��
        union{
            uint8_t Array[2];
            uint16_t DATA;
        }MAX_FanSpeed;//�趨�����ת�� -- 24
    //-------------------------------------------------
        uint8_t PowerSupplyVolatge;//�趨������ѹ

        uint8_t WorkMode;     //ϵͳģʽ
        uint8_t SystemMode;     //ϵͳģʽ
        uint8_t OilTankCapacity;//��������ѡ��
        uint8_t OilPumpFlow;    //�ͱ�����ѡ��
        u8 auto_control;
        TimeList tl;

        // uint8_t Reserve[58];//���� 1�ֽڣ���֤4�ֽڶ���
        uint8_t Reserve2[2];//���� 1�ֽڣ���֤4�ֽڶ���
    //-------------------------------------------------
        union{
            uint8_t Array[2];
            uint16_t DATA;
        }CRC_DATA;//���ݵ�У���� -- 32
    }Struct;
}FN_Tpdef_Parameter;//��ů�Ķ���
//-----------------------------------------------------------------------------
extern FN_Tpdef_Parameter SystemParameter;
extern FN_Tpdef_Parameter ParameterCheck;//����У��

//----------------------------------------------------------------------------
void RunData_Initial(void);

uint32_t FlashDataRead_Word(uint32_t Address);
void IAP_Data_ReadWrite(uint8_t Type,uint8_t Sector,FN_Tpdef_Parameter *DataIndex,uint8_t DataLenght);


#endif /* HAL_INCLUDE_FLASH_EEPROM_H_ */
