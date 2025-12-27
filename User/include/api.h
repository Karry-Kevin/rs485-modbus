#include "main.h"
#ifndef __API_H__
#define __API_H__
static inline u8 get_temp_set(void) { return flash.temp_set; }

static inline void set_temp_set(u8 temp) {
  if (temp > 35 || temp < 8) return;
  flash.temp_set = temp;
  temp_set_is_changed();
  flash_save();
}
static inline void temp_set_change(i8 change) {
  u8 last_temp_set = flash.temp_set;
  if (flash.temp_type == TEMP_TYPE_AUTO)
    limit_value_u8(&flash.temp_set, change, 8, 35);
  else
    limit_value_u8(&flash.temp_set, change * 3, 8, 35);
  temp_set_is_changed();
  flash_save();
  if (flash.temp_set > last_temp_set) {
    WT588F_Play_Index(3);
  } else if (flash.temp_set < last_temp_set) {
    WT588F_Play_Index(4);
  }
}

static inline u8 get_temp_lv(void) { return (get_temp_set() - 8) / 3 + 1; }

static inline u8 get_temp_type(void) { return flash.temp_type; }

static inline void temp_type_change(void) {
  if (flash.temp_type == TEMP_TYPE_AUTO) {
    flash.temp_type = TEMP_TYPE_MAMUAL;
    flash.auto_control = 0;
  }
  else
    flash.temp_type = TEMP_TYPE_AUTO;
  flash_save();
  WT588F_Play_Index(flash.temp_type == TEMP_TYPE_AUTO ? 19 : 18);
}
static inline void temp_type_set(u8 type) {
  if (flash.temp_type != type)
    WT588F_Play_Index(type == TEMP_TYPE_AUTO ? 19 : 18);

  if (type == TEMP_TYPE_AUTO || type == TEMP_TYPE_MAMUAL)
    flash.temp_type = type;
  if (type == TEMP_TYPE_MAMUAL) {
    flash.auto_control = 0;
  }
  flash_save();
}

static inline void language_change(void) {
  CYCLE_0(flash.language, 4);
  flash_save();
  WT588F_Play_Index(1);
}

static inline u8 get_rf_protocal(void) { return flash.rf_protocal; }
// weak static inline void rf_protocal_set(u8 protocal) {
//  flash.rf_protocal = protocal;
//  flash_save();
// }
// static inline u8 is_rf_paring(void) {}
// static inline void rf_start_paring(void) {}

void mb_oilpump_set(u8 is_on);
u8 get_mb_oilpump_status(void);

static inline void sound_mute_change(void) {
  flash.sound_switch = 1 - flash.sound_switch;
  flash_save();
}
//static inline void language_change(void) {
//  flash.language = (flash.language + 1) % 4;
//  flash_save();
//  WT588F_Play_Index(1);
//}

static inline void auto_control_change(void) {
  page_jump_to_show(0,100);
  flash.auto_control = 1 - flash.auto_control;
  if(flash.auto_control == 0x01)
  {
    auto_control_ex_on(0);
    flash.temp_type = TEMP_TYPE_AUTO;
  }

  flash_save();
}
static inline void auto_control_set(uint8_t en) {
  page_jump_to_show(0,100);
  flash.auto_control = en;
  if(flash.auto_control == 0x01)
  {
    auto_control_ex_on(0);
    flash.temp_type = TEMP_TYPE_AUTO;
  }
  flash_save();
}
static inline void hot_mode_change(void) {
  page_jump_to_show(1,100);
  flash.hot_mode = 3 - flash.hot_mode;
  flash_save();
}
static inline void hot_mode_set(uint8_t en) {
  page_jump_to_show(1,100);
  flash.hot_mode = en;
  flash_save();
}

u8 is_power_off(void);
void mb_power_on(void);
void mb_power_off(void);
void mb_power_change(void);

u8 is_run_status_set_on(void);
u8 is_error(void);
u8 get_error(void);
i16 get_temp_shell(void);
u16 get_altitude(void);
u16 get_vol(void);
u8 get_ignition_current(void);

u8 is_mb_oilpump(void);

#endif

