#include "main.h"
#include "eeprom_emulation.h"
#include "eeprom_emulation_port.h"

#define PARA_VERSION 1

static void e3mu_save(void);

Flash flash;

u8 flash_save_flag = 0;

bool e3mu_set(EE_ADDR ee_addr, u32 value) {
  bool success = EE_Write(ee_addr, value);
  return success;
}
u32 e3mu_get(EE_ADDR ee_addr) {
  u32 value = 0;
  if (!EE_Read(ee_addr, &value)) value = 0;
  return value;
}

static void e3mu_set_default(void) {
  // e3mu_set(EE_RF_ADDRESS, 0);
  // e3mu_set(EE_RF_PROTOCAL, 1);
  // //  e3mu_set(EE_LANGUAGE, ENGLISH);
  // e3mu_set(EE_FUEL_TYPE, 0);
  // e3mu_set(EE_TEMP_SET, 20);
  // e3mu_set(EE_TEMP_TYPE, TEMP_TYPE_AUTO);
  // e3mu_set(EE_PASSWORD, 1688);
  // e3mu_set(EE_POWER, 90);
  // e3mu_set(EE_OIL_L, 15);
  // e3mu_set(EE_OIL_H, 55);
  // e3mu_set(EE_FANSPD_L, 1550);
  // e3mu_set(EE_FANSPD_H, 4550);
  // e3mu_set(EE_VOL, 24);
  // e3mu_set(EE_AUTO_CONTROL, 0);

  flash.rf_addr = 0;
  flash.rf_addr_h2 = 0;
  flash.rf_protocal = 1;
  flash.language = 0;
  flash.fuel_type = 1;
  flash.temp_set = 20;
  flash.temp_type = TEMP_TYPE_AUTO;
  flash.password = 1688;
  flash.power = 90;
  flash.oil_l = 15;
  flash.oil_h = 55;
  flash.fanspd_l = 1550;
  flash.fanspd_h = 4500;
  flash.vol = 24;
  flash.auto_control = 0;
  flash.temp_l = 8;
  flash.temp_h = 35;
  flash.oil_capacity = 5;
  flash.oil_flow = 1;
  flash.sound_switch = 1;
  flash.hot_mode = 1;
  flash.modebus_addr = 0x05;
  flash.para_version = PARA_VERSION;
  e3mu_save();
}

static void e3mu_get_all(void) {
  flash.rf_addr = e3mu_get(EE_RF_ADDRESS);
  flash.rf_addr_h2 = e3mu_get(EE_RF_ADDRESS_H2);
  flash.rf_protocal = e3mu_get(EE_RF_PROTOCAL);
  flash.language = e3mu_get(EE_LANGUAGE);
  flash.fuel_type = e3mu_get(EE_FUEL_TYPE);
  flash.temp_set = e3mu_get(EE_TEMP_SET);
  flash.temp_type = e3mu_get(EE_TEMP_TYPE);
  flash.password = e3mu_get(EE_PASSWORD);
  flash.power = e3mu_get(EE_POWER);
  flash.oil_l = e3mu_get(EE_OIL_L);
  flash.oil_h = e3mu_get(EE_OIL_H);
  flash.fanspd_l = e3mu_get(EE_FANSPD_L);
  flash.fanspd_h = e3mu_get(EE_FANSPD_H);
  flash.vol = e3mu_get(EE_VOL);
  flash.auto_control = e3mu_get(EE_AUTO_CONTROL);
  flash.temp_l = e3mu_get(EE_TEMP_L);
  flash.temp_h = e3mu_get(EE_TEMP_H);
  flash.oil_capacity = e3mu_get(EE_OIL_CAPACITY);
  flash.oil_flow = e3mu_get(EE_OIL_FLOW);
  flash.sound_switch = e3mu_get(EE_SOUND_SWITCH);
  flash.hot_mode = e3mu_get(EE_HOT_MODE);
  flash.modebus_addr = e3mu_get(EE_MODEBUS_ADDR);
  flash.para_version = e3mu_get(EE_PARA_VERSION);
}

static void e3mu_save(void) {
  e3mu_set(EE_RF_ADDRESS, flash.rf_addr);
  e3mu_set(EE_RF_ADDRESS_H2, flash.rf_addr_h2);
  e3mu_set(EE_RF_PROTOCAL, flash.rf_protocal);
  e3mu_set(EE_LANGUAGE, flash.language);
  e3mu_set(EE_FUEL_TYPE, flash.fuel_type);
  e3mu_set(EE_TEMP_SET, flash.temp_set);
  e3mu_set(EE_TEMP_TYPE, flash.temp_type);
  e3mu_set(EE_PASSWORD, flash.password);
  e3mu_set(EE_POWER, flash.power);
  e3mu_set(EE_OIL_L, flash.oil_l);
  e3mu_set(EE_OIL_H, flash.oil_h);
  e3mu_set(EE_FANSPD_L, flash.fanspd_l);
  e3mu_set(EE_FANSPD_H, flash.fanspd_h);
  e3mu_set(EE_VOL, flash.vol);
  e3mu_set(EE_AUTO_CONTROL, flash.auto_control);
  e3mu_set(EE_TEMP_L, flash.temp_l);
  e3mu_set(EE_TEMP_H, flash.temp_h);
  e3mu_set(EE_OIL_CAPACITY, flash.oil_capacity);
  e3mu_set(EE_OIL_FLOW, flash.oil_flow);
  e3mu_set(EE_SOUND_SWITCH, flash.sound_switch);
  e3mu_set(EE_HOT_MODE, flash.hot_mode);
  e3mu_set(EE_MODEBUS_ADDR,flash.modebus_addr);
  e3mu_set(EE_PARA_VERSION, PARA_VERSION); // 必须在最后
}

void flash_save(void) { flash_save_flag = 30; }

void flash_proc(void) {
  if (flash_save_flag > 0) {
    flash_save_flag--;
    if (flash_save_flag == 0) {
      e3mu_save();
    }
  }
}

// void e3mu_init(void) {
//   if (!EE_Init()) {
//     PRINT("EE_INIT!!\n");
//     EE_Format();
//     e3mu_set_default();
//   }

//   // EEPROM_ERASE(0, EEPROM_BLOCK_SIZE);
//   // uint8_t TestBuf[4000];
//   // uint32_t buffer[4] = {0x55950210, 0x13626558, 0xFFFFFFFF, 0xFFFFFFFF};
//   // // for (u8 i = 0; i < 200; i++) TestBuf[i] = 0x0 + i;
//   // EEPROM_WRITE(0, buffer, 16);
//   // EEPROM_WRITE(16, buffer, 4);

//   // PRINT("EEPROM_WRITE=%02x\n", s);
//   // PRINT("EEPROM_READ...\n");
//   // EEPROM_READ(0, TestBuf, 4000);
//   // for (u16 i = 0; i < 4000; i++) {
//   //   PRINT("%02x ", TestBuf[i]);
//   // }
//   // PRINT("\n");

//   // e3mu_set(EE_FANSPD_H, e3mu_get(EE_FANSPD_H) + 1);
//   // e3mu_set(EE_FANSPD_L, e3mu_get(EE_FANSPD_L) + 2);

//   e3mu_get_all();

//   PRINT("EE_FANSPD_H :%d\n", flash.fanspd_h);
//   PRINT("EE_FANSPD_L :%d\n", flash.fanspd_l);
// }

static void e3mu_para_need_update(void) {
  // u32 para_version = e3mu_get(EE_PARA_VERSION);
  // flash.para_version
  if (flash.para_version < PARA_VERSION) {
    e3mu_set_default();
  }
}

void e3mu_init(void) {
  if (!EE_Init()) {
    PRINT("EE_INIT!!\n");
    EE_Format();
    e3mu_set_default();
  }
  e3mu_get_all();
  e3mu_para_need_update();

  PRINT("PASSWORD :%d\n", flash.password);
  PRINT("EE_FANSPD_H :%d\n", flash.fanspd_h);
  PRINT("EE_FANSPD_L :%d\n", flash.fanspd_l);
}
