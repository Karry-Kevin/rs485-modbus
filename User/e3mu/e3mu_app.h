#pragma once

#define TEMP_TYPE_AUTO 1    // 0x32
#define TEMP_TYPE_MAMUAL 0  // 0xCD

typedef enum {
  EE_LANGUAGE,
  EE_RF_ADDRESS,
  EE_RF_ADDRESS_H2,
  EE_RF_PROTOCAL,
  EE_PASSWORD,
  EE_TEMP_TYPE,
  EE_FUEL_TYPE,
  EE_POWER,
  EE_TEMP_SET,
  EE_OIL_L,
  EE_OIL_H,
  EE_FANSPD_L,
  EE_FANSPD_H,
  EE_VOL,
  EE_AUTO_CONTROL,
  EE_TEMP_L,
  EE_TEMP_H,
  EE_OIL_CAPACITY,
  EE_OIL_FLOW,
  EE_SOUND_SWITCH,
  EE_HOT_MODE,
  EE_MODEBUS_ADDR,
  EE_PARA_VERSION,
} EE_ADDR;

typedef struct {
  u8 language;
  u32 rf_addr;
  u32 rf_addr_h2;
  u8 rf_protocal;
  u16 password;
  u8 temp_type;
  u8 fuel_type;
  u8 power;
  u8 temp_set;
  u8 oil_l;
  u8 oil_h;
  u16 fanspd_l;
  u16 fanspd_h;
  u8 vol;
  u8 auto_control;
  u8 temp_l;
  u8 temp_h;
  u8 oil_capacity;
  u8 oil_flow;
  u8 sound_switch;
  u8 hot_mode;
  u8 temp_unit;
  u8 modebus_addr;
  u32 para_version;
} Flash;
extern Flash flash;

void e3mu_init(void);
// bool e3mu_set(EE_ADDR ee_addr, u32 value);
// u32 e3mu_get(EE_ADDR ee_addr);
void flash_save(void);
// void test_eeprom(void);
