#include "main.h"

typedef enum {
  PAIR_IDLE,
  PAIR_AUTO_LOGIN,
  /* if autologin fail */
  PAIR_WAIT_PASSWORD,
  PAIR_WAIT_TBC,
} ble_pair_state_t;

typedef struct {
  ble_pair_state_t state;
  u32 password_tbc;
  u32 password_true;
  u8 is_just_linked;
  u8 is_password_ready;
  u8 is_ble_pair_accept;
  u8 is_ble_pair_reject;
} ble_pair_fsm_t;

ble_pair_fsm_t fsm = {.state = PAIR_IDLE};

/* signal */
void ble_pair_just_linked(void);
void ble_pair_password_ready(u32 password);
void ble_pair_accept(void);
void ble_pair_reject(void);
/* cb */
void ble_pair_linked_cb(void);
void ble_pair_success_cb(void);
void ble_pair_fail_cb(void);

void ble_pair_fsm(void) {
  switch (fsm.state) {
    case PAIR_IDLE: {
      if (SYNC(fsm.is_just_linked)) fsm.state = PAIR_AUTO_LOGIN;
      break;
    }
    case PAIR_AUTO_LOGIN: {
      if (!SYNC(fsm.is_password_ready)) break;
      if (fsm.password_tbc == fsm.password_true) {
        ble_pair_success_cb();
        fsm.state = PAIR_IDLE;
      } else {
        fsm.state = PAIR_WAIT_PASSWORD;
      }
      break;
    }
    case PAIR_WAIT_PASSWORD: {
      if (!SYNC(fsm.is_password_ready)) break;
      if (fsm.password_tbc == fsm.password_true) fsm.state = PAIR_WAIT_TBC;
      break;
    }
    case PAIR_WAIT_TBC: {
      if (SYNC(fsm.is_ble_pair_accept)) {
        ble_pair_success_cb();
        fsm.state = PAIR_IDLE;
      } else if (SYNC(fsm.is_ble_pair_reject)) {
        ble_pair_fail_cb();
        fsm.state = PAIR_IDLE;
      }
      break;
    }
  }
}

void ble_pair_without_password_fsm(void) {
  switch (fsm.state) {
    case PAIR_IDLE:
      if (SYNC(fsm.is_just_linked)) {
        ble_pair_linked_cb();
      }
      break;
    case PAIR_WAIT_TBC: {
      fsm.is_ble_pair_accept = 0x01;  //485中继 特定增加
      if (SYNC(fsm.is_ble_pair_accept)) {
        ble_pair_success_cb();
        fsm.state = PAIR_IDLE;
      } else if (SYNC(fsm.is_ble_pair_reject)) {
        ble_pair_fail_cb();
        fsm.state = PAIR_IDLE;
      }
      break;
    }
  }
}
void ble_pair_just_linked(void) { fsm.is_just_linked = 1; 

}
void ble_pair_accept(void) { fsm.is_ble_pair_accept = 1; }
void ble_pair_reject(void) { fsm.is_ble_pair_reject = 1; }

void ble_pair_password_ready(u32 password) {
  PRINT("[password_tbc]:%08X\n", password);
  fsm.password_tbc = password;
  fsm.is_password_ready = 1;
}

void ble_pair_linked_cb(void) {
  if (fsm.password_tbc != 100000000) {
    page_jump_to(PAGE_BLE_PAIR);
    fsm.state = PAIR_WAIT_TBC;
  } else {
    frame_5C_t ftw;
    frame_5C_init(&ftw);
    ble_noti_all_conn(&ftw, sizeof(ftw));
  }
}
void ble_pair_success_cb(void) {
  page_jump_to(PAGE_MAIN);
  frame_5C_t ftw;
  frame_5C_init(&ftw);
  ble_noti_all_conn(&ftw, sizeof(ftw));
}
void ble_pair_fail_cb(void) { page_jump_to(PAGE_MAIN); }
