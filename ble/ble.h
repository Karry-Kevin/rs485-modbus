#ifndef BLE_BLE_H_
#define BLE_BLE_H_

#include "CONFIG.h"
#include "ble_mode_centPeri.h"
#include "gattprofile.h"
#include "ble_pair.h"

typedef struct {
  unsigned char* name;
  unsigned char name_len;
} ble_scan_res_data_t;

typedef struct {
  //* when scan respond device informations
  ble_scan_res_data_t pScanResData;

  //! fn_callback
  //* Whenever the device changes state
  gapRolesStateNotify_t pfnStateChange;
  //* When a valid RSSI is read from controller
  gapRolesRssiRead_t pfnRssiRead;
  //* When the connection parameteres are updated
  gapRolesParamUpdateCB_t pfnParamUpdate;
  //* when a characteristic value has changed
  simpleProfileChange_t pfnSimpleProfileChange;
} ble_peripheral_init_t;

typedef struct {
  //* RSSI callback.
  gapRolesRssiRead_t rssiCB;
  //* Event callback.
  pfnGapCentralRoleEventCB_t eventCB;
  //* Length Change Event Callback .
  pfnHciDataLenChangeEvCB_t ChangCB;
  //* Passcode callback
  pfnPasscodeCB_t passcodeCB;
  //* Pairing state callback
  pfnPairStateCB_t pairStateCB;
  //* oob callback
  pfnOobCB_t oobCB;
} ble_central_init_t;

void ble_init(void);

void ble_recevived(u8* data, u8 len);

int ble_noti(u16 connHandle, u8* data, u8 len);

int ble_noti_all_conn(u8* data, u8 len);

u8 get_ble_conn(void);

#endif /* BLE_BLE_H_ */
