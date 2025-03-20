#include <ble_multiCentPeri/include/ble_mode_centPeri.h>
#include "main.h"
#include "multiPeripheral.h"
#include "ble_app.h"
#include "gattprofile.h"

typedef struct {
  u8 is_received;
  // u8 data[SIMPLEPROFILE_CHAR2_LEN];
  // u8 len;
} ble_recv_status_t;

ble_recv_status_t ble_st;

u8 ble_conn_flag = 0;

u8 get_ble_conn(void) { return ble_conn_flag; }

void ble_recevived(u8* data, u8 len) {
  ble_st.is_received = 1;
  ble_frame_process(data, len);
}

int ble_noti(u16 connHandle, u8* data, u8 len) {
  attHandleValueNoti_t noti;
  noti.len = len;
  noti.pValue =
      GATT_bm_alloc(connHandle, ATT_HANDLE_VALUE_NOTI, noti.len, NULL, 0);
  if (noti.pValue == NULL) {
    PRINT("failed to alloc noti to connHandle[%u]\n", connHandle);
    return -1;  // 内存分配失败
  }
  tmos_memcpy(noti.pValue, data, noti.len);
  if (simpleProfile_Notify(connHandle, &noti) != SUCCESS) {
    PRINT("failed to send noti to connHandle[%u]\n", connHandle);
    GATT_bm_free((gattMsg_t*)&noti, ATT_HANDLE_VALUE_NOTI);
    return -2;  // 通知发送失败
  }
  // GATT_bm_free((gattMsg_t*)&noti, ATT_HANDLE_VALUE_NOTI);  // 释放内存?
  PRINT("noti to connHandle[%u]\n", connHandle);
  print_hex_ex(NULL, data, len);
  return 1;  // 通知发送成功
}

int ble_noti_all_conn(u8* data, u8 len) {
  int ret = 1;
  peripheralConnItem_t* conn_items = get_peripheralConnList();

  for (u16 i = 0; i < PERIPHERAL_MAX_CONNECTION; ++i) {
    if (conn_items[i].connHandle == GAP_CONNHANDLE_INIT) {
      // PRINT("connHandle[%u] is_not_ready\n", conn_items[i].connHandle);
      continue;
    }
    if (!ble_noti(conn_items[i].connHandle, data, len)) {
      ret = -1;
      PRINT("failed to noti_all_conn to connHandle[%u]\n",
            conn_items[i].connHandle);
    }
  }
  return ret;
}

void ble_init(void) { ble_mode_centPeri_init(); }
