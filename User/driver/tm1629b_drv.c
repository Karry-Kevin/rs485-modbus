#include "main.h"

#define H(x) GPIOA_SetBits(x)
#define L(x) GPIOA_ResetBits(x)

#define CS_H H(GPIO_Pin_15)
#define CS_L L(GPIO_Pin_15)
#define CLK_H H(GPIO_Pin_5)
#define CLK_L L(GPIO_Pin_5)
#define SDA_H H(GPIO_Pin_4)
#define SDA_L L(GPIO_Pin_4)

#define SDA_DIR_INPUT GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeIN_PU)
#define SDA_DIR_OUTPUT GPIOA_ModeCfg(GPIO_Pin_4, GPIO_ModeOut_PP_5mA)
#define READ_SDA GPIOA_ReadPortPin(GPIO_Pin_4)

#define RD_KEY_DAT 0x42  // 读键扫数据
#define RD_SW_DATA 0x43  // 读SW开关输入口数据
#define WR_ADD_DAT 0x44  // 固定地址模式
// #define WR_PWM_REG 0x45  // 写数据到PWM寄存器
#define WR_DISP_ON 0x84  // 开显示

#define LCD_MAX_RAM (32 / 2)  // 显示缓存是8位为一组的，显示输出是4位为一组


typedef enum {
  DATA_CMD = 0x40,
  DIS_MOD = 0x80,
  ADD_CMD = 0xC0,
} CMD_TypeDef;

// typedef enum {
//   PWM_DIS = 0x00,
//   PWM_CH_xxx3 = 0x10,
//   PWM_CH_xx23 = 0x20,
//   PWM_CH_0123 = 0x30,
// } PWM_TypeDef;
// typedef enum {
//   PWM_ADR_0 = 0x00,
//   PWM_ADR_1 = 0x01,
//   PWM_ADR_2 = 0x02,
//   PWM_ADR_3 = 0x03,
// } PWMADR_TypeDef;

typedef enum {
  KEY_DIS = 0x00,
  KEY_CH_xxx3 = 0x04,
  KEY_CH_xx23 = 0x08,
  KEY_CH_0123 = 0x0C,
} KEY_TypeDef;

// typedef enum {
//   SW_DIS = 0x00,
//   SW_CH_xxx3 = 0x01,
//   SW_CH_xx23 = 0x02,
//   SW_CH_0123 = 0x03,
// } SW_TypeDef;


typedef enum
{
  Disp_Mode_GRID1 = 0x00,       
  Disp_Mode_GRID2  = 0x02,       
  Disp_Mode_GRID3  = 0x04,
  Disp_Mode_GRID4  = 0x06,
  Disp_Mode_GRID5  = 0x08,
  Disp_Mode_GRID6  = 0x0A,
  Disp_Mode_GRID7  = 0x0C,
  Disp_Mode_GRID8  = 0x0E,
}Disp_Mode_t;

//写数据地址模式枚举类型
typedef enum
{
    Write_Data_Addr_Auto_Add = 0x40,    //自动地址增加
    Write_Data_Addr_Fix      = 0x44     //固定地址
}Write_Data_Addr_Mode_t;

//辉度等级枚举类型
typedef enum
{
    Brightness_level_0  =   0x80,       //显示关
    Brightness_level_1  =   0x88,       //脉冲宽度为1/16
    Brightness_level_2  =   0x89,       //脉冲宽度为2/16
    Brightness_level_3  =   0x8A,       //脉冲宽度为4/16
    Brightness_level_4  =   0x8B,       //脉冲宽度为10/16
    Brightness_level_5  =   0x8C,       //脉冲宽度为11/16
    Brightness_level_6  =   0x8D,       //脉冲宽度为12/16
    Brightness_level_7  =   0x8E,       //脉冲宽度为13/16
    Brightness_level_8  =   0x8F,       //脉冲宽度为14/16
}Brightness_level_t;

//显示寄存器地址枚举类型    —>    位选GRID的地址
typedef enum
{
    Disp_SFR_Addr_Num   =   (uint8_t)15,

    Disp_SFR_Addr_00H   =   0xC0, 
    Disp_SFR_Addr_01H   =   0xC1,
    Disp_SFR_Addr_02H   =   0xC2,
    Disp_SFR_Addr_03H   =   0xC3,
    Disp_SFR_Addr_04H   =   0xC4,
    Disp_SFR_Addr_05H   =   0xC5,
    Disp_SFR_Addr_06H   =   0xC6,
    Disp_SFR_Addr_07H   =   0xC7,
    Disp_SFR_Addr_08H   =   0xC8,
    Disp_SFR_Addr_09H   =   0xC9,
    Disp_SFR_Addr_0AH   =   0xCA,
    Disp_SFR_Addr_0BH   =   0xCB,
    Disp_SFR_Addr_0CH   =   0xCC,
    Disp_SFR_Addr_0DH   =   0xCD,
    Disp_SFR_Addr_0EH   =   0xCE,
    Disp_SFR_Addr_0FH   =   0xCF,

}Disp_SFR_Addr_t;


#define TM1629B_LIGHT Brightness_level_8

void tm1629b_delay_us(uint16_t nus) {
  // do {
  //   uint8_t i = 20;
  //   while (--i);
  // } while (nus--);
  DelayUs(nus*4);
  // DelayMs(nus*10);
}

void tm1629b_hw_init(void) {
  GPIOA_ModeCfg(GPIO_Pin_15 | GPIO_Pin_4 | GPIO_Pin_5, GPIO_ModeOut_PP_5mA);
}

void tm1629b_send_u8(u8 byte) {
  SDA_DIR_OUTPUT;
  // CS_L;
  for (u8 i = 0; i < 8; i++) {
    if ((byte & 0x01) != 0) {
      SDA_H;
    } else {
      SDA_L;
    }
    CLK_L;
    tm1629b_delay_us(1);
    CLK_H;
    tm1629b_delay_us(1);
    byte >>= 1;  // 准备下一位
  }
  // CS_H;
}

void tm1629b_recv_u8(u8* byte) {
  u8 data = 0;
  // CS_L;
  SDA_DIR_INPUT;
  for (u8 i = 0; i < 8; i++) {
    data >>= 1;
    CLK_L;
    tm1629b_delay_us(1);
    CLK_H;
    if (READ_SDA) {
      data |= 0x80;
    }
    tm1629b_delay_us(1);
  }
  // CS_H;
  *byte = data;
}

// void tm1629b_write_pwm(u8 duty) {
//   // 数值范围，00 ==0 , 0x01--0x3E (62级亮度) ，0c3F ==1
//   CS_L;
//   tm1629b_send_u8(WR_PWM_REG);
//   CS_H;
//   tm1629b_delay_us(2);
//   CS_L;

//   tm1629b_send_u8(Write_Data_Addr_Auto_Add);
//   // tm1629b_send_u8(ADD_CMD | PWM_ADR_3);
//   // tm1629b_send_u8(duty);
//   CS_H;
//   // CS_L;
//   // tm1629b_send_u8(WR_DISP_ON);  // 设置显示控制,显示开,1/3偏压,工作电压=VCC
//   // CS_H;
//   tm1629b_delay_us(2);
//   CS_L;
//   tm1629b_send_u8(DIS_MOD | PWM_CH_xxx3 | KEY_CH_0123 | SW_DIS);  // 设置显示模式


//   tm1629b_send_u8(Disp_SFR_Addr_00H);
//   for(i=0;i<Disp_SFR_Addr_Num;i++)
//   {
//       tm1629b_send_u8(0xFF);
//   }
//   CS_H;

//   CS_L;
//   tm1629b_send_u8(Brightness_level_4);
//   CS_H;
//   tm1629b_delay_us(2);
// }

void tm1629b_read_key(u8* data) {
  CS_L;
  tm1629b_send_u8(RD_KEY_DAT);
  for (u8 i = 0; i < 1; i++) {
    tm1629b_recv_u8(&data[i]);
  }
  CS_H;
}

void tm1629b_write_reg(u8 addr, u8 data) {
  // tm1629b_delay_us(3);
  // tm1629b_send_u8(Write_Data_Addr_Fix);
  tm1629b_delay_us(2);
  CS_L;
  tm1629b_send_u8(ADD_CMD | addr);
  // tm1629b_delay_us(2);
  // CS_H;
  // CS_L;
  tm1629b_send_u8(data);
  CS_H;

  tm1629b_delay_us(2);
}

void tm1629b_clear(void) {
  for (u8 i = 0; i < LCD_MAX_RAM; i++) tm1629b_write_reg(i, 0x00);  // 清除LCD
}

void tm1629b_full(void) {
  for (u8 i = 0; i < LCD_MAX_RAM; i++) tm1629b_write_reg(i, 0xFF);  // 
}

void  tm1629b_init(void) {
  uint8_t i = 0x00;
  tm1629b_hw_init();
  CS_H;
  SDA_H;
  CLK_H;
  DelayMs(100);
  // CS_L;
  // tm1629b_send_u8(Disp_Mode_GRID8);
  // CS_H;
  // CS_L;
  // tm1629b_send_u8(0x04);
  // CS_H;



  
  CS_L;
  tm1629b_send_u8(0x80);
  CS_H;
  tm1629b_delay_us(2);

  // CS_L;
  // tm1629b_send_u8(Write_Data_Addr_Auto_Add);
  // CS_H;
  // tm1629b_delay_us(2);
  // CS_L;
  // //清除显示寄存器，厂商要求
  // tm1629b_send_u8(Disp_SFR_Addr_00H);
  // for(i=0;i<Disp_SFR_Addr_Num;i++)
  // {
  //   tm1629b_send_u8(0x00);
  // }
  // CS_H;
  // tm1629b_delay_us(2);


  CS_L;
  tm1629b_send_u8(Write_Data_Addr_Fix);
  CS_H;
  tm1629b_delay_us(2);

  CS_L;
  tm1629b_full();
  CS_H;
  tm1629b_delay_us(2);

  CS_L;
  //显示默认辉度：level3
  tm1629b_send_u8(TM1629B_LIGHT);
  CS_H;
  tm1629b_delay_us(2);

  // PRINT("tm1629b init succ \n");
}
