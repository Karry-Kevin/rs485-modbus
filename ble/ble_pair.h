#ifndef BLE_PAIR_H
#define BLE_PAIR_H

void ble_pair_password_ready(u32 password);

void ble_pair_just_linked(void);
void ble_pair_accept(void);
void ble_pair_reject(void);

void ble_pair_without_password_fsm(void);

void ble_rc_start_pair(void);
u8 is_ble_rc_pair(void);
void ble_rc_tick(void);
#endif