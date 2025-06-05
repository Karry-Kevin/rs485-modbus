#ifndef CENTRAL__PARSE_ADVDATA_H
#define CENTRAL__PARSE_ADVDATA_H
#include "CONFIG.h"

#define max_devices 50

typedef struct {
  uint8_t ad_flags;
  uint16_t ad_16bit_service_uuid;
  uint8_t ad_local_name_len;
  uint8_t ad_local_name[31];
  uint8_t ad_specific_data_len;
  uint8_t ad_specific_data[31];
} ble_adv_parse_t;

typedef struct {
  uint8_t eventType;         //!< Advertisement Type: @ref
                             //!< GAP_ADVERTISEMENT_REPORT_TYPE_DEFINES
  uint8_t addrType;          //!< address type: @ref GAP_ADDR_TYPE_DEFINES
  uint8_t addr[B_ADDR_LEN];  //!< Address of the advertisement or SCAN_RSP
  int8_t rssi;               //!< Advertisement or SCAN_RSP RSSI
  ble_adv_parse_t ble_adv_parse;
} ble_device_info_t;

extern void parse_advertising_data(ble_adv_parse_t *ble_adv_parse,
                                   uint8_t *adv_data, uint8_t adv_len,
                                   uint8_t *mac);

extern void central_add_device_info(uint8_t eventType, uint8_t addrType,
                                    uint8_t *pAddr, int rssi, uint8_t dataLen,
                                    uint8_t *pEvtData);

extern ble_device_info_t ble_device_info[max_devices];
extern ble_adv_parse_t ble_adv_parse;
extern uint8_t centralScanRes;

#endif
