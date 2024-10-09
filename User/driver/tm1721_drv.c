#include "main.h"

#define H(x) GPIOA_SetBits(x)
#define L(x) GPIOA_ResetBits(x)

#define CS_H H(GPIO_Pin_12)
#define CS_L L(GPIO_Pin_12)
#define CLK_H H(GPIO_Pin_13)
#define CLK_L L(GPIO_Pin_13)
#define SDA_H H(GPIO_Pin_14)
#define SDA_L L(GPIO_Pin_14)

#define SDA_DIR_INPUT GPIOA_ModeCfg(GPIO_Pin_14, GPIO_ModeIN_PU)
#define SDA_DIR_OUTPUT GPIOA_ModeCfg(GPIO_Pin_14, GPIO_ModeOut_PP_5mA)
#define READ_SDA GPIOA_ReadPortPin(GPIO_Pin_14)

#define RD_KEY_DAT 0x42  // 读键扫数据
#define RD_SW_DATA 0x43  // 读SW开关输入口数据
#define WR_ADD_DAT 0x44  // 固定地址模式
#define WR_PWM_REG 0x45  // 写数据到PWM寄存器
#define WR_DISP_ON 0x97  // 开显示

#define LCD_MAX_RAM (32 / 2)  // 显示缓存是8位为一组的，显示输出是4位为一组

typedef enum {
  DIS_MOD = 0x00,
  ADD_CMD = 0xC0,
} CMD_TypeDef;

typedef enum {
  PWM_DIS = 0x00,
  PWM_CH_xxx3 = 0x10,
  PWM_CH_xx23 = 0x20,
  PWM_CH_0123 = 0x30,
} PWM_TypeDef;
typedef enum {
  PWM_ADR_0 = 0x00,
  PWM_ADR_1 = 0x01,
  PWM_ADR_2 = 0x02,
  PWM_ADR_3 = 0x03,
} PWMADR_TypeDef;

typedef enum {
  KEY_DIS = 0x00,
  KEY_CH_xxx3 = 0x04,
  KEY_CH_xx23 = 0x08,
  KEY_CH_0123 = 0x0C,
} KEY_TypeDef;

typedef enum {
  SW_DIS = 0x00,
  SW_CH_xxx3 = 0x01,
  SW_CH_xx23 = 0x02,
  SW_CH_0123 = 0x03,
} SW_TypeDef;

void tm1721_delay_us(uint16_t nus) {
  // do {
  //   uint8_t i = 20;
  //   while (--i);
  // } while (nus--);
  // DelayUs(nus);
}

void tm1721_hw_init(void) {
  GPIOA_ModeCfg(GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14, GPIO_ModeOut_PP_5mA);
}

void tm1721_send_u8(u8 byte) {
  SDA_DIR_OUTPUT;
  // CS_L;
  for (u8 i = 0; i < 8; i++) {
    if ((byte & 0x01) != 0) {
      SDA_H;
    } else {
      SDA_L;
    }
    CLK_L;
    tm1721_delay_us(1);
    CLK_H;
    tm1721_delay_us(1);
    byte >>= 1;  // 准备下一位
  }
  // CS_H;
}

void tm1721_recv_u8(u8* byte) {
  u8 data = 0;
  // CS_L;
  SDA_DIR_INPUT;
  for (u8 i = 0; i < 8; i++) {
    data >>= 1;
    CLK_L;
    tm1721_delay_us(1);
    CLK_H;
    if (READ_SDA) {
      data |= 0x80;
    }
    tm1721_delay_us(1);
  }
  // CS_H;
  *byte = data;
}

void tm1721_write_pwm(u8 duty) {
  // 数值范围，00 ==0 , 0x01--0x3E (62级亮度) ，0c3F ==1
  CS_L;
  tm1721_send_u8(WR_PWM_REG);
  CS_H;
  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(ADD_CMD | PWM_ADR_3);
  tm1721_send_u8(duty);
  CS_H;
  // CS_L;
  // tm1721_send_u8(WR_DISP_ON);  // 设置显示控制,显示开,1/3偏压,工作电压=VCC
  // CS_H;
  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(DIS_MOD | PWM_CH_xxx3 | KEY_CH_0123 | SW_DIS);  // 设置显示模式
  CS_H;
  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(WR_ADD_DAT);  // 固定地址模式
  CS_H;

  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(WR_DISP_ON);  // 设置显示控制,显示开,1/3偏压,工作电压=VCC
  CS_H;
}

void tm1721_read_key(u8* data) {
  CS_L;
  tm1721_send_u8(RD_KEY_DAT);
  for (u8 i = 0; i < 1; i++) {
    tm1721_recv_u8(&data[i]);
  }
  CS_H;
}

void tm1721_write_reg(u8 addr, u8 data) {
  CS_L;
  tm1721_send_u8(ADD_CMD | addr);
  tm1721_send_u8(data);
  CS_H;
}

void tm1721_clear(void) {
  for (u8 i = 0; i < LCD_MAX_RAM; i++) tm1721_write_reg(i, 0);  // 清除LCD
}

void tm1721_init(void) {
  tm1721_hw_init();
  CS_H;
  SDA_H;
  CLK_H;

  // tm1721_write_pwm(0);
  CS_L;
  tm1721_send_u8(WR_PWM_REG);
  CS_H;
  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(ADD_CMD | PWM_ADR_3);
  tm1721_send_u8(0);
  CS_H;

  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(DIS_MOD | PWM_CH_xxx3 | KEY_CH_0123 | SW_DIS);  // 设置显示模式
  CS_H;
  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(WR_ADD_DAT);  // 固定地址模式
  CS_H;

  tm1721_delay_us(2);
  CS_L;
  tm1721_send_u8(WR_DISP_ON);  // 设置显示控制,显示开,1/3偏压,工作电压=VCC
  CS_H;

  tm1721_delay_us(2);
  tm1721_clear();

  PRINT("tm1721 init succ \n");
}
