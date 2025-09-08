#include "central_parse_advdata.h"
#include "main.h"

// Number of scan results
// uint8_t centralScanRes;

ble_device_info_t ble_device_info[max_devices];
ble_adv_parse_t ble_adv_parse;
struct {
  u8 pair_cnt;  // 配对标志
} ble_rc;

void ble_rc_start_pair(void) {
  ble_rc.pair_cnt = 150;  // 设置配对标志
  flash.rf_addr = 0;
  flash.rf_addr_h2 = 0;
  WT588F_Play_Index(16);
}

u8 is_ble_rc_pair(void) { return ble_rc.pair_cnt != 0; }

void ble_rc_tick(void) { APPROACH_ZERO(ble_rc.pair_cnt); }

void insert_flag_data(ble_adv_parse_t *ble_adv_parse, uint8_t flag) {
  ble_adv_parse->ad_flags = flag;
}

void insert_16bit_uuid_data(ble_adv_parse_t *ble_adv_parse, uint16_t uuid) {
  ble_adv_parse->ad_16bit_service_uuid = uuid;
}

void insert_local_name_data(ble_adv_parse_t *ble_adv_parse, uint8_t len,
                            uint8_t *data) {
  ble_adv_parse->ad_local_name_len = len;
  tmos_memcpy(ble_adv_parse->ad_local_name, data, len);
}

void insert_manufacture_specific_data(ble_adv_parse_t *ble_adv_parse,
                                      uint8_t len, uint8_t *data) {
  ble_adv_parse->ad_specific_data_len = len;
  tmos_memcpy(ble_adv_parse->ad_specific_data, data, len);
}

u8 is_been_paired(void) {
  // 如果flash中存储的地址是全零，则表示未配对
  if (flash.rf_addr == 0 && flash.rf_addr_h2 == 0) {
    return 0;  // 未配对
  }
  return 1;  // 已配对
}

u8 zero_mac[6] = {0, 0, 0, 0, 0, 0};
#define TARGET_NAME "HC-Y02-BLE"  // 目标设备名称
#define NAME_LEN 10
void central_add_device_info(uint8_t eventType, uint8_t addrType,
                             uint8_t *pAddr, int rssi, uint8_t dataLen,
                             uint8_t *pEvtData) {
  u8 flash_mac[6];
  tmos_memcpy(flash_mac, &flash.rf_addr, 4);
  tmos_memcpy(&flash_mac[4], &flash.rf_addr_h2, 2);

  // 配对后用mac地址来过滤
  if (is_been_paired()) {  // 非全零表示已配对
    PRINT("true Mac %02x %02x %02x %02x %02x %02x\n", flash_mac[0],
          flash_mac[1], flash_mac[2], flash_mac[3], flash_mac[4], flash_mac[5]);
    if (!tmos_memcmp(pAddr, flash_mac, B_ADDR_LEN)) {
      //   PRINT("rf %04x %08x \n", flash.rf_addr_h2,
      //         flash.rf_addr);
      PRINT("mac fail %x %x %x %x %x %x\n", pAddr[0], pAddr[1], pAddr[2],
            pAddr[3], pAddr[4], pAddr[5]);
      return;  // 非配对设备，忽略
    } else {
      PRINT("mac ok %x %x %x %x %x %x\n", pAddr[0], pAddr[1], pAddr[2],
            pAddr[3], pAddr[4], pAddr[5]);
    }
  }
  // uint8_t mac[6] = {0xf0, 0x4e, 0x2a, 0x7a, 0x4e, 0xe0};
  // if (0 == tmos_memcmp(pAddr, mac, B_ADDR_LEN)) {
  //   return;
  // }
  // PRINT("mac: %02x %02x %02x %02x %02x %02x\n", pAddr[0], pAddr[1], pAddr[2],
  //       pAddr[3], pAddr[4], pAddr[5]);
  ble_adv_parse_t ble_dev;

  // 解析名称和数据
  parse_advertising_data(&ble_dev, pEvtData, dataLen, pAddr);
  // 长度判定
  if (!is_been_paired() && ble_dev.ad_local_name_len != NAME_LEN) return;
  // 名称判定
  if (!is_been_paired() &&
      0 == tmos_memcmp(TARGET_NAME, ble_dev.ad_local_name, NAME_LEN))
    return;

  PRINT("name Filter SUcc!!!\n");

  if (ble_dev.ad_specific_data_len > 2 &&
      !(ble_dev.ad_specific_data[2] == 0xFF &&
        ble_dev.ad_specific_data[3] == 0xFF)) {
    if (ble_rc.pair_cnt != 0) {  // 有配对标志
      ble_rc.pair_cnt = 0;
      PRINT("learn SUcc!!!\n");
      tmos_memcpy(&flash.rf_addr, pAddr, 4);
      tmos_memcpy(&flash.rf_addr_h2, pAddr + 4, 2);
      flash_save();
      WT588F_Play_Index(17);
    }
    if (is_been_paired()) ad_data_user_cb(ble_dev.ad_specific_data, 4);
  }
}
// 广播包解析函数
void parse_advertising_data(ble_adv_parse_t *ble_adv_parse, uint8_t *adv_data,
                            uint8_t adv_len, uint8_t *mac) {
  uint8_t index = 0;
  while (index < adv_len) {
    // 1. 读取当前AD结构的长度
    uint8_t field_len = adv_data[index];
    if (field_len == 0 || (index + field_len) > adv_len) break;  // 安全校验

    // 2. 提取AD Type和Data起始位置
    uint8_t ad_type = adv_data[index + 1];
    uint8_t *ad_data = &adv_data[index + 2];
    uint8_t ad_data_len = field_len - 1;  // 减去AD Type占用的1字节

    // 3. 根据AD Type处理数据
    switch (ad_type) {
      case GAP_ADTYPE_FLAGS: {
        uint8_t flag = 0;
        // PRINT("Flag=%x\n", flag);
        insert_flag_data(ble_adv_parse, ad_data[0]);
        break;
      }
      // --- 设备名称 ---
      case GAP_ADTYPE_LOCAL_NAME_SHORT:
      case GAP_ADTYPE_LOCAL_NAME_COMPLETE: {
        char name[32];
        memcpy(name, ad_data, ad_data_len);
        name[ad_data_len] = '\0';  // 确保字符串终止
        // printf("Device Name: %s\n", name);
        insert_local_name_data(ble_adv_parse, ad_data_len, ad_data);
        break;
      }
      // --- 厂商数据 ---
      case GAP_ADTYPE_MANUFACTURER_SPECIFIC: {
        if (ad_data_len >= 2) {
          uint16_t company_id = (ad_data[1] << 8) | ad_data[0];  // 注意字节序
          // printf("Manufacturer ID: 0x%04X\n", company_id);

          // 处理自定义数据（假设剩余字节是厂商自定义内容）
          if (ad_data_len > 2) {
            insert_manufacture_specific_data(ble_adv_parse, ad_data_len,
                                             ad_data);
          }
        }
        break;
      }

      default:
        // 可扩展其他AD类型
        break;
    }

    // 4. 移动到下一个AD结构
    index += (field_len + 1);  // +1是因为Length字段自身占1字节
  }
}
#pragma((packed, 1))
typedef struct {
  u16 company_id;
  u8 temp_type : 1;
  u8 temp_set : 7;
  u8 pair : 1;
  u8 key : 7;
} Frame;
// 0x2904

void ad_data_user_cb(u8 *data, u8 len) {
  Frame f;
  f.company_id = (data[1] << 8) | data[0];
  f.pair = (data[3] & 0x80) >> 7;
  f.key = data[3] & 0x7F;

  // flash.temp_set = data[2] & 0x7F;
  // flash.temp_type = (data[2] & 0x80) >> 7;

  u8 fore_temp = flash.temp_set;
  set_temp_set(data[2] & 0x7F);
  if (flash.temp_set > fore_temp)
    WT588F_Play_Index(3);
  else if (flash.temp_set < fore_temp)
    WT588F_Play_Index(4);
  // temp_set_is_changed();

  temp_type_set(!(((data[2] & 0x80) >> 7) == 0) ? TEMP_TYPE_AUTO
                                                : TEMP_TYPE_MAMUAL);
  flash_save();
  if (f.key == 8) {
    mb_power_on();
  } else if (f.key == 4) {
    mb_power_off();
  }

  extern void reset_standby_time(void);
  reset_standby_time();

}
