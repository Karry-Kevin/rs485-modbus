#include "main.h"

typedef struct {
  u8 count;
} ble_app_t;

ble_app_t ble_app;

void ble_frame_process(const u8 *data, size_t len) {
  u16 check = SWAP16(crc16_modbus(data, len - 2));
  if (tmos_memcmp(&data[len - 2], check, 2)) return;

  if (len < 2) {
    PRINT("Error: Frame too short\n");
    return;
  }
  u8 head = data[0];
  print_hex_ex("[ble_frame]", data, len);
  switch (head) {
    case 0xA5: {
      if (len < sizeof(frame_A5_t)) {
        PRINT("Error: Frame A5 too short\n");
        return;
      }
      frame_A5_t *ftr = (frame_A5_t *)data;
      // 处理 A5 帧
      if (ftr->run_status_set == 0x5A) {
        // power on
        mb_power_on();
      } else if (ftr->run_status_set == 0x5C) {
        // power off
        mb_power_off();
      } else if (ftr->run_status_set == 0x51) {
        // set ftr->temp_type
        temp_type_set(ftr->temp_type == 1 ? TEMP_TYPE_MAMUAL : TEMP_TYPE_AUTO);
        // set ftr->temp_set
        u8 fore_temp = flash.temp_set;
        set_temp_set(ftr->temp_set);
        if (flash.temp_set > fore_temp)
          WT588F_Play_Index(3);
        else if (flash.temp_set < fore_temp)
          WT588F_Play_Index(4);
        // break;
      // } else if (ftr->run_status_set == 0xA1) {  // 清理模式
      //   mb_clean();
      } else if (ftr->run_status_set == 0xAB) {  // 通风模式
        mb_only_fan();
      } else if (ftr->run_status_set == 0x50) {  // 燃油百分比复位
        mb_reset_oil();
      } else if (ftr->run_status_set == 0x53) {  // 手动泵油
      } else if (ftr->run_status_set == 0x55) {  // 停止泵油
      }

      frame_5A_t ftw;
      frame_5A_init(&ftw);
      ble_noti_all_conn(&ftw, sizeof(ftw));
      break;
    }

    case 0x29: {
      if (len < sizeof(frame_29_t)) {
        PRINT("Error: Frame 29 too short\n");
        return;
      }
      frame_29_t *ftr = (frame_29_t *)data;
      // 处理 29 帧
      ble_pair_password_ready(SWAP32(ftr->password));
      // PRINT("[timestamp]:%lu \n", &ftr->timestamp);

      switch (ftr->query_cmd) {
        case 0: {
          break;
        }
        case 0xff: {
          frame_A5_t ftw;
          ftw.head = 0xA5;
          ftw.len = 9;
          ftw.product_id = 1;
          ftw.run_status_set = 0;
          ftw.temp_type = 1;
          ftw.temp_set = 20;
          ftw.altitude = SWAP16(100);
          ftw.cnt = ble_app.count++;
          ftw.check = SWAP16(crc16_modbus(&ftw, sizeof(ftw) - 2));
          ble_noti_all_conn(&ftw, sizeof(ftw));
          break;
        }
        case 0x5C: {
          ble_pair_just_linked();
          // frame_5C_t ftw;
          // frame_5C_init(&ftw);
          // PRINT("[password]:%08X\n", SWAP32(ftw.password));
          // ble_noti_all_conn(&ftw, sizeof(ftw));

          break;
        }
        case 0x5D: {  // 读取主板信息
          frame_5D_t ftw;
          frame_5D_init(&ftw);
          ble_noti_all_conn(&ftw, sizeof(ftw));
          break;
        }
      }
      break;
    }

    case 0x26: {
      if (len < sizeof(frame_26_t)) {
        PRINT("Error: Frame 26 too short\n");
        return;
      }
      frame_26_t *frame_26 = (frame_26_t *)data;
      // 处理 26 帧
      // set flash para
      flash.fuel_type = frame_26->fuel_type; /* 燃油类型 */
      flash.temp_l = frame_26->temp_l;
      flash.temp_h = frame_26->temp_h;
      flash.oil_l = frame_26->oil_l;                   /* 最小泵油量 */
      flash.oil_h = frame_26->oil_h;                   /* 最大泵油量 */
      flash.fanspd_l = SWAP16(frame_26->fanspd_l);     /* 最小风速 */
      flash.fanspd_h = SWAP16(frame_26->fanspd_h);     /* 最大风速 */
      flash.power = frame_26->ignition_power * 5 + 65; /* 点火塞功率 */
      flash.oil_capacity = frame_26->oil_capacity;     /* 油箱容量选择 */
      flash.oil_flow = frame_26->oil_flow;             /* 油箱流量选择 */
      u8 last_auto_control = flash.auto_control;
      flash.auto_control = frame_26->auto_control;     /* 自动启停 */
      if(flash.auto_control != last_auto_control) auto_control_set(flash.auto_control);
      if (flash.auto_control == 1) {
        flash.temp_type = TEMP_TYPE_AUTO;
        auto_control_ex_on(0);
      }
      //! hot mode
      u8 last_hot_mode = flash.hot_mode;
      flash.hot_mode = frame_26->hot_mode;
      if(flash.hot_mode != last_hot_mode) hot_mode_set(flash.hot_mode);
      flash_save();
      frame_5C_t ftw;
      frame_5C_init(&ftw);
      // PRINT("[password]:%08X\n", SWAP32(ftw.password));
      ble_noti_all_conn(&ftw, sizeof(ftw));

      extern void reset_standby_time(void);
      reset_standby_time();
      break;
    }

    case 0x25: {
      break;
    }
    case 0x28: {
      if (len < sizeof(frame_28_t)) {
        PRINT("Error: Frame 28 too short\n");
        return;
      }
      frame_28_t *frame_28 = (frame_28_t *)data;
      
      flash.sound_switch = frame_28->sound_switch; /* 声音开关 0:关闭 1:开启 */
      flash_save();

      extern void reset_standby_time(void);
      reset_standby_time();
      break;
    }

    default:
      PRINT("Error: Unknown frame type %02X\n", head);
      break;
  }
}

void frame_5A_init(frame_5A_t *f) {
  f->head = 0x5A;
  f->len = sizeof(frame_5A_t) - 2;
  f->product_id = 1;
  f->state_run = mbfr.run_status_get;
  if(mbfr.run_status_get == 0 && is_auto_control_ex() == 1) {
    f->state_run = TASK_AUTO_SS;
  }
  u8 err = get_error();
  f->error = err >= 1 ? err + 1 : err;
  f->vol_supply = SWAP16(mbfr.vol);
  f->fanspd = SWAP16(mbfr.fanspd);
  f->vol_fan = SWAP16(mbfr.fanvol);
  f->vol_ignition = SWAP16(mbfr.ignition_power);
  f->cur_ignition = SWAP16(mbfr.ignition_curr);
  f->temp_set = get_temp_set();
  f->oilpump_rate = mbfr.oilrate;
  f->oil_remaining = mbfr.oilpercent;
  f->temp_shell = SWAP16(mbfr.temp_shell);
  f->temp_inside = SWAP16(0);
  f->temp_water = SWAP16(0);
  f->cur_waterpump = SWAP16(0);
  f->time_remaining = 0;
  f->state_waterpump = 0;
  f->time_running = SWAP32(0);
  f->altitude = SWAP16(get_altitude() / 10);
  f->temp_type = get_temp_type() == TEMP_TYPE_MAMUAL ? 1 : 2;
  f->temp_env = get_temp_env();
  f->cnt = ble_app.count++;
  f->check = SWAP16(crc16_modbus(f, sizeof(frame_5A_t) - 2));
}

void frame_5C_init(frame_5C_t *f) {
  f->head = 0x5C;
  f->len = sizeof(frame_5C_t) - 2;
  f->product_id = 1;
  f->fuel_type = flash.fuel_type;
  f->temp_l = flash.temp_l;
  f->temp_h = flash.temp_h;
  f->oil_l = flash.oil_l;
  f->oil_h = flash.oil_h;
  f->fanspd_l = SWAP16(flash.fanspd_l);
  f->fanspd_h = SWAP16(flash.fanspd_h);
  f->ignition_power = (flash.power - 65) / 5;
  f->hot_mode = flash.hot_mode;;
  f->auto_control = flash.auto_control;
  f->oil_capacity = flash.oil_capacity;
  f->oil_flow = flash.oil_flow;
  f->password = SWAP32(100000000);
  f->cnt = ble_app.count++;
  f->check = SWAP16(crc16_modbus(f, sizeof(frame_5C_t) - 2));
}
void frame_5D_init(frame_5D_t *f) {
  f->head = 0x5D;
  f->len = sizeof(frame_5D_t) - 2;
  f->product_id = 1;
  tmos_memcpy(f->uuid, mb_info.uuid, 8);
  tmos_memcpy(f->runtime, mb_info.runtime, 4);
  f->ignition_cnt = SWAP16(mb_info.ignition_cnt);
  f->temperature_unit = 1;
  f->altitude_unit = 1;
  f->language = 0xFF;
  f->reserved[0] = flash.sound_switch;
  f->reserved[1] = 0xFF;
  f->reserved[2] = 0xFF;
  // f->reserved[3] = 0xFF;

  f->cnt = ble_app.count++;
  f->check = SWAP16(crc16_modbus(f, sizeof(frame_5D_t) - 2));
}
